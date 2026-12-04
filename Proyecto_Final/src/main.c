#include <stdio.h>
#include <stdint.h>
#include "xparameters.h"
#include "xil_io.h"
#include "xil_printf.h"
#include "sleep.h"

/* =========================================================================
 * 1. DIRECCIONES BASE
 * ========================================================================= */
#ifdef XPAR_AXI_GPIO_0_BASEADDR
    #define GPIO_SENS_ACT_BASE  XPAR_AXI_GPIO_0_BASEADDR
#else
    #define GPIO_SENS_ACT_BASE  XPAR_XGPIO_0_BASEADDR
#endif

#ifdef XPAR_AXI_GPIO_1_BASEADDR
    #define GPIO_DHT11_BASE     XPAR_AXI_GPIO_1_BASEADDR
#else
    #define GPIO_DHT11_BASE     XPAR_XGPIO_1_BASEADDR
#endif

#ifdef XPAR_AXI_TIMER_0_BASEADDR
    #define TMR_SERVO1_BASE     XPAR_AXI_TIMER_0_BASEADDR
#else
    #define TMR_SERVO1_BASE     XPAR_XTMRCTR_0_BASEADDR
#endif

#ifdef XPAR_AXI_TIMER_1_BASEADDR
    #define TMR_SERVO2_BASE     XPAR_AXI_TIMER_1_BASEADDR
#else
    #define TMR_SERVO2_BASE     XPAR_XTMRCTR_1_BASEADDR
#endif

/* =========================================================================
 * 2. PARÁMETROS CONFIGURABLES DE LA CASA DOMÓTICA
 * ========================================================================= */
#define PL_CLK_HZ               50000000U  /* Reloj FCLK_CLK0 en Vivado (50 MHz) */
#define TICKS_POR_US            50U        /* 50 MHz = 50 ticks por microsegundo */
#define SERVO_PERIOD_TICKS      ((PL_CLK_HZ / 50U) - 2U)

/* Tiempo de retención de los 3 LEDs del PIR (100 ciclos x 50 ms = 5.0 segundos) */
#define CICLOS_LEDS_PIR_5S      100U

/* Umbrales de temperatura para encender el LED testigo en JE4 (ventilador) */
#define TEMP_ENCENDER_FAN       23         /* Enciende JE4 a >= 23 °C */
#define TEMP_APAGAR_FAN         21         /* Apaga JE4 a <= 21 °C */

/* Ángulos de las ventanas (0° a 180°) */
#define ANGULO_VENTANA_ABIERTA  90
#define ANGULO_VENTANA_CERRADA  0

/* Polaridad de módulos */
#define HUMEDAD_ACTIVO_BAJO     1
#define VENTILADOR_ACTIVO_BAJO  0

/* =========================================================================
 * 3. REGISTROS AXI GPIO Y AXI TIMER
 * ========================================================================= */
#define GPIO_CH1_DATA   0x00U
#define GPIO_CH1_TRI    0x04U
#define GPIO_CH2_DATA   0x08U
#define GPIO_CH2_TRI    0x0CU

#define TCSR0_OFF       0x00U
#define TLR0_OFF        0x04U
#define TCR0_OFF        0x08U
#define TCSR1_OFF       0x10U
#define TLR1_OFF        0x14U

/* =========================================================================
 * 4. CONTROL DE SERVOMOTORES POR HARDWARE (AXI TIMER PWM A 50 Hz)
 * ========================================================================= */
static uint32_t angulo_a_ticks(uint8_t angulo) {
    if (angulo > 180U) angulo = 180U;
    uint32_t pulse_us = 600U + ((uint32_t)angulo * 1800U) / 180U;
    return (TICKS_POR_US * pulse_us) - 2U;
}

static void servo_init(uint32_t base_addr, uint8_t angulo_inicial) {
    uint32_t high_ticks = angulo_a_ticks(angulo_inicial);

    Xil_Out32(base_addr + TCSR0_OFF, 0x00000000U);
    Xil_Out32(base_addr + TCSR1_OFF, 0x00000000U);

    Xil_Out32(base_addr + TLR0_OFF, SERVO_PERIOD_TICKS);
    Xil_Out32(base_addr + TLR1_OFF, high_ticks);

    Xil_Out32(base_addr + TCSR0_OFF, 0x00000020U);
    Xil_Out32(base_addr + TCSR1_OFF, 0x00000020U);

    Xil_Out32(base_addr + TCSR1_OFF, 0x00000296U);
    Xil_Out32(base_addr + TCSR0_OFF, 0x00000696U);
}

static void servo_set_angle(uint32_t base_addr, uint8_t angulo) {
    Xil_Out32(base_addr + TLR1_OFF, angulo_a_ticks(angulo));
}

/* =========================================================================
 * 5. DRIVER PROTOCOLO 1-WIRE PARA DHT11 (MEDICIÓN EXACTA CON TIMER 50 MHz)
 * ========================================================================= */
static int dht11_esperar_nivel(uint8_t nivel_esperado, uint32_t timeout_us) {
    uint32_t t_prev = Xil_In32(TMR_SERVO1_BASE + TCR0_OFF);
    uint32_t total_ticks = 0U;

    while ((Xil_In32(GPIO_DHT11_BASE + GPIO_CH1_DATA) & 0x1U) != nivel_esperado) {
        uint32_t t_curr = Xil_In32(TMR_SERVO1_BASE + TCR0_OFF);
        uint32_t delta = (t_prev >= t_curr)
                         ? (t_prev - t_curr)
                         : (t_prev + (SERVO_PERIOD_TICKS - t_curr));
        total_ticks += delta;
        t_prev = t_curr;

        if ((total_ticks / TICKS_POR_US) > timeout_us) {
            return -1;
        }
    }
    return (int)(total_ticks / TICKS_POR_US);
}

static int dht11_leer(uint8_t *humedad, uint8_t *temperatura) {
    uint8_t datos[5] = {0, 0, 0, 0, 0};

    /* 1. Pulso de arranque: mantener línea en bajo durante 20 ms */
    Xil_Out32(GPIO_DHT11_BASE + GPIO_CH1_DATA, 0x0U);
    Xil_Out32(GPIO_DHT11_BASE + GPIO_CH1_TRI,  0x0U);
    usleep(20000);

    /* 2. Liberar bus como entrada y esperar subida real a 3.3 V */
    Xil_Out32(GPIO_DHT11_BASE + GPIO_CH1_TRI,  0x1U);

    if (dht11_esperar_nivel(1, 100) < 0) return -10; /* Línea no subió a 3.3 V */
    if (dht11_esperar_nivel(0, 150) < 0) return -1;  /* Sensor no respondió */
    if (dht11_esperar_nivel(1, 150) < 0) return -2;  /* Fallo en respuesta alta */
    if (dht11_esperar_nivel(0, 150) < 0) return -3;  /* Fallo antes de bit 0 */

    for (int i = 0; i < 40; i++) {
        if (dht11_esperar_nivel(1, 120) < 0) return -4;
        int duracion_alto = dht11_esperar_nivel(0, 120);
        if (duracion_alto < 0) return -5;

        datos[i / 8] <<= 1;
        if (duracion_alto > 45) {
            datos[i / 8] |= 1U;
        }
    }

    uint8_t suma = (uint8_t)((datos[0] + datos[1] + datos[2] + datos[3]) & 0xFFU);
    if (suma != datos[4]) {
        return -6;
    }

    *humedad     = datos[0];
    *temperatura = datos[2];
    return 0;
}

/* =========================================================================
 * 6. PROGRAMA PRINCIPAL
 * ========================================================================= */
int main(void) {
    xil_printf("\r\n========================================\r\n");
    xil_printf("  CASA DOMOTICA - ZYBO Z7 (ARM + FPGA)\r\n");
    xil_printf("========================================\r\n");

    Xil_Out32(GPIO_SENS_ACT_BASE + GPIO_CH1_TRI, 0x3U);
    Xil_Out32(GPIO_SENS_ACT_BASE + GPIO_CH2_TRI, 0x0U);
    Xil_Out32(GPIO_DHT11_BASE    + GPIO_CH1_TRI, 0x1U);

    servo_init(TMR_SERVO1_BASE, ANGULO_VENTANA_ABIERTA);
    servo_init(TMR_SERVO2_BASE, ANGULO_VENTANA_ABIERTA);

    uint8_t  fan_encendido       = 0;
    uint8_t  leds_pir_encendidos = 0;
    uint16_t contador_leds_50ms  = 0;
    uint8_t  contador_dht_50ms   = 40;
    uint8_t  temp_actual = 0, hum_dht = 0;

    usleep(1500000);

    while (1) {
        /* --- ACCIÓN 1 y 2: Lectura de puente en JE1 (Humedad) y PIR en JE2 --- */
        uint32_t entradas = Xil_In32(GPIO_SENS_ACT_BASE + GPIO_CH1_DATA);

        uint8_t raw_hum = (uint8_t)(entradas & 0x1U);
        uint8_t humedad_detectada    = HUMEDAD_ACTIVO_BAJO ? (!raw_hum) : raw_hum;
        uint8_t movimiento_detectado = (uint8_t)((entradas >> 1) & 0x1U);

        /* Retención exacta de 5 segundos (100 ciclos de 50 ms) para los LEDs del PIR */
        if (movimiento_detectado) {
            contador_leds_50ms = CICLOS_LEDS_PIR_5S;
        }
        if (contador_leds_50ms > 0U) {
            leds_pir_encendidos = 1;
            contador_leds_50ms--;
        } else {
            leds_pir_encendidos = 0;
        }

        if (humedad_detectada) {
            servo_set_angle(TMR_SERVO1_BASE, ANGULO_VENTANA_CERRADA);
            servo_set_angle(TMR_SERVO2_BASE, ANGULO_VENTANA_CERRADA);
        } else {
            servo_set_angle(TMR_SERVO1_BASE, ANGULO_VENTANA_ABIERTA);
            servo_set_angle(TMR_SERVO2_BASE, ANGULO_VENTANA_ABIERTA);
        }

        /* --- ACCIÓN 3: Lectura del DHT11 cada 2 segundos (40 ciclos x 50 ms) --- */
        contador_dht_50ms++;
        if (contador_dht_50ms >= 40U) {
            contador_dht_50ms = 0U;

            int estado = dht11_leer(&hum_dht, &temp_actual);
            if (estado == 0) {
                if (temp_actual >= TEMP_ENCENDER_FAN) {
                    fan_encendido = 1;
                } else if (temp_actual <= TEMP_APAGAR_FAN) {
                    fan_encendido = 0;
                }

                xil_printf("DHT11 OK | Temp: %d C | Hum: %d %% | Fan/LED(JE4): %s | LEDs PIR: %s | Ventanas: %s\r\n",
                           temp_actual, hum_dht,
                           fan_encendido ? "ON" : "OFF",
                           leds_pir_encendidos ? "ON (5s)" : "OFF",
                           humedad_detectada ? "CERRADAS" : "ABIERTAS");
            } else {
                xil_printf("DHT11 Error (%d) | LEDs PIR: %s | Ventanas: %s\r\n",
                           estado,
                           leds_pir_encendidos ? "ON (5s)" : "OFF",
                           humedad_detectada ? "CERRADAS" : "ABIERTAS");
            }
        }

        /* --- Actualizar salidas (Bit 0: LED testigo en JE4, Bits 1-3: 3 LEDs PIR en JD1-JD3) --- */
        uint32_t salida_fan  = VENTILADOR_ACTIVO_BAJO ? (!fan_encendido) : fan_encendido;
        uint32_t salida_leds = leds_pir_encendidos ? 0x7U : 0x0U;
        uint32_t reg_salidas = (salida_leds << 1) | (salida_fan & 0x1U);

        Xil_Out32(GPIO_SENS_ACT_BASE + GPIO_CH2_DATA, reg_salidas);

        usleep(50000);
    }

    return 0;
}
