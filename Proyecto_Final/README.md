# 🏠 Sistema Domótico Asistencial en FPGA (Zybo Z7)

**Proyecto Final — Electrónica Digital II**  
**Autores:**
* Jordy Andrey Samudio Garcia
* Andrés Felipe Vega Bermeo
* Juan Carlos Salcedo Cabra

---

## 📋 Contextualización y Problemática

Los adultos mayores y las personas con discapacidades motoras o enfermedades degenerativas enfrentan severas barreras físicas para interactuar con los elementos básicos de su hogar.

* **Alcance global:** Cerca de 1.300 millones de personas (aproximadamente el 16 % de la población mundial) viven con alguna discapacidad significativa (OMS).
* **Contexto nacional:** En Colombia, el 7.1 % de la población presenta alguna limitación física o motora permanente (DANE).
* **Riesgo en el hogar:** Más del 60 % de los accidentes domésticos en este grupo poblacional ocurren al desplazarse a oscuras o por el esfuerzo físico que implican tareas cotidianas como cerrar una ventana ante cambios climáticos (Minsalud / SISPRO).

**Solución propuesta:** Implementación de una maqueta de vivienda domótica asistencial gobernada por un sistema embebido híbrido **ARM Cortex-A9 + Lógica Programable (PL)** sobre la tarjeta de desarrollo **Digilent Zybo Z7 (Zynq-7000)**, automatizando iluminación, ventilación y cierre de ventanas sin intervención física del usuario.

---

## ⚙️ Arquitectura del Sistema (Hardware - Vivado)

El diseño de hardware (`casa_domotica`) integra el sistema de procesamiento Zynq (`processing_system7_0`) operando con un reloj de fábrica **FCLK_CLK0 de 50 MHz**, conectado mediante **AXI SmartConnect** a cuatro periféricos principales en la lógica programable (PL):

![Diagrama de Bloques en Vivado](Docs/diag_bloq.jpeg)

1. **`axi_gpio_0` (Sensores y Actuadores):**
   * **Canal 1 (`sensores_in` - Entrada de 2 bits):** Lectura del sensor digital de humedad/lluvia y del sensor infrarrojo pasivo de movimiento (PIR).
   * **Canal 2 (`actuadores_out` - Salida de 4 bits):** Control del motoventilador / LED testigo (Bit 0) y de 3 LEDs de iluminación asistencial (Bits 1–3).
2. **`axi_gpio_1` (Bus Bidireccional DHT11):**
   * Interfaz de 1 bit (`dht11`) con control dinámico de tercer estado (`TRI`) para implementar el protocolo propietario 1-Wire del sensor DHT11.
3. **`axi_timer_0` (`servo1_pwm`):**
   * Generador PWM por hardware a 50 Hz para el control angular de la Ventana 1.
4. **`axi_timer_1` (`servo2_pwm`):**
   * Generador PWM por hardware a 50 Hz para el control angular de la Ventana 2.

---

## 🔌 Mapeo de Pines (PMOD Zybo Z7)

| Señal / Periférico | Puerto PMOD | Dirección | Descripción funcional |
| :--- | :---: | :---: | :--- |
| **Sensor de Humedad / Lluvia** | `JE1` | Entrada | Activo en bajo (`HUMEDAD_ACTIVO_BAJO = 1`). Detecta presencia de lluvia. |
| **Sensor PIR (Proximidad)** | `JE2` | Entrada | Activo en alto. Detecta presencia/movimiento en la estancia. |
| **Motoventilador / LED Testigo** | `JE4` | Salida | Activo en alto. Se activa por histéresis térmica. |
| **Iluminación Asistencial (3 LEDs)**| `JD1 - JD3` | Salida | Encendido automático durante 5 segundos al detectar movimiento. |
| **Sensor Temp/Hum (DHT11)** | PMOD dedicado | Bidireccional | Lectura de temperatura ambiente cada 2 segundos. |
| **Servomotor Ventana 1** | PWM Out 0 | Salida | 0° (Cerrada) / 90° (Abierta). |
| **Servomotor Ventana 2** | PWM Out 1 | Salida | 0° (Cerrada) / 90° (Abierta). |

---

## 🧠 Lógica de Control (Software - Vitis C)

El firmware bare-metal desarrollado en C ejecuta un lazo de control determinístico con base de tiempo de **50 ms**, apoyado en los contadores de hardware de 50 MHz (`20 ns` por tick) para mediciones de alta precisión:

* **Iluminación Asistencial (PIR):** Al detectar movimiento, enciende los 3 LEDs y mantiene un temporizador de retención de **5.0 segundos** (`100 ciclos × 50 ms`), evitando desplazamientos a oscuras.
* **Protección contra Lluvia (Servomotores):** Si el sensor de humedad detecta lluvia, ambos servomotores giran automáticamente a **0° (ventanas cerradas)**. En condiciones secas permanecen a **90° (ventanas abiertas)**.
* **Climatización con Histéresis (DHT11 + Ventilador):** Cada **2.0 segundos** (`40 ciclos × 50 ms`) se lee la temperatura vía protocolo 1-Wire medido con `TCR0` del Timer 0:
  * **Temperatura $\ge 23\text{ }^\circ\text{C}$:** Enciende el motoventilador.
  * **Temperatura $\le 21\text{ }^\circ\text{C}$:** Apaga el motoventilador (evitando conmutaciones erráticas en el umbral).

---

## 🎥 Demostración en Video




* [https://youtu.be/oDDmKsRD9P4 ] **Prueba 1:** Activación de iluminación asistencial (5s) mediante sensor PIR.
* [https://youtu.be/uiYF63_9yjw] **Prueba 2:** Cierre automático de ventanas (servomotores) ante detección de humedad.
* [https://youtu.be/5fs3jQ5ap5o] **Prueba 3:** Control térmico del motoventilador con sensor DHT11 y monitoreo por terminal UART (`115200 bps`).

---

## 🚀 Instrucciones de Despliegue

1. **Vivado:** Abrir el proyecto o reconstruir el *Block Design* ejecutando `source hardware/scripts/casa_domotica.tcl` en la consola Tcl de Vivado, generar el *Bitstream* y exportar el hardware (`File -> Export -> Export Hardware` incluyendo el bitstream `.xsa`).
2. **Vitis:** Crear un *Platform Project* a partir del archivo `.xsa` generado e importar `software/vitis_app/src/main.c`.
3. **Ejecución:** Conectar la Zybo Z7 vía USB-JTAG/UART, abrir una terminal serial a **115200 baudios** y ejecutar `Launch on Hardware`.

## 💻 Código Fuente (Vitis Bare-Metal C)

El firmware completo encargado de la lectura 1-Wire del sensor DHT11, el control PWM por hardware de los servomotores y la lógica de histéresis se encuentra disponible en:

* 📄 **[Ver código completo (`src/main.c`)](src/main.c)**
