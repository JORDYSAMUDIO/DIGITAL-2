# Arquitectura de hardware en Vivado

La imagen `../../media/diagrams/vivado_block_design.jpeg` muestra el Block Design denominado `casa_domotica`.

## Bloques identificables
- **ZYNQ7 Processing System (`processing_system7_0`):** sistema de procesamiento Zynq.
- **AXI SmartConnect (`axi_smc`):** interconexión de las interfaces AXI.
- **AXI GPIO 0 (`axi_gpio_0`):** interfaz de señales agrupadas de sensores y actuadores.
- **AXI GPIO 1 (`axi_gpio_1`):** interfaz GPIO destinada al bus de datos del DHT11.
- **AXI Timer 0 (`axi_timer_0`):** temporizador asociado a la salida PWM del primer servo.
- **AXI Timer 1 (`axi_timer_1`):** temporizador asociado a la salida PWM del segundo servo.
- **Processor System Reset (`rst_ps7_0_50M`):** distribución de señales de reinicio.

## Interfaces externas rotuladas en el diagrama
`servo1_pwm`, `servo2_pwm`, `dht11`, `sensores_in`, `actuadores_out`, `DDR` y `FIXED_IO`.

La descripción detallada de las direcciones AXI, asignación de pines físicos y parámetros de cada IP debe completarse con el proyecto fuente de Vivado y su archivo de restricciones, que no estaban incluidos en el ZIP recibido.
