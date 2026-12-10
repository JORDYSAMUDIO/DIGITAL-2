# Objetivos del proyecto

## Objetivo general
Diseñar e implementar un sistema domótico asistencial basado en la plataforma FPGA Zybo Z7, capaz de supervisar variables ambientales y detectar presencia para ejecutar acciones automatizadas sobre ventanas, ventilación e iluminación.

## Objetivos específicos
1. Integrar sensores digitales de lluvia/humedad y presencia PIR.
2. Adquirir temperatura y humedad ambiental mediante DHT11.
3. Diseñar en Vivado la arquitectura de procesamiento Zynq y los periféricos AXI requeridos.
4. Desarrollar en C bare-metal la aplicación de control en Vitis.
5. Generar señales PWM para dos servomotores.
6. Implementar control de ventilación con histéresis térmica.
7. Activar iluminación asistencial durante un intervalo programado ante detección de movimiento.
8. Validar la integración de sensores y actuadores en el montaje final.
