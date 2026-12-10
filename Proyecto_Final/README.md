# NEXA-DOMO FPGA
### Sistema domótico asistencial basado en Zybo Z7 (Zynq-7000)

Proyecto final de **Electrónica Digital II**. Integra supervisión ambiental y detección de presencia con automatización de ventanas, ventilación e iluminación asistencial.

> **Estado reportado por el equipo:** implementación integrada y funcionamiento satisfactorio en la plataforma Zybo Z7. Las evidencias audiovisuales originales se enlazan al final de este documento.

## Objetivo general
Diseñar e implementar un sistema domótico asistencial sobre la plataforma Zybo Z7, capaz de adquirir información de sensores ambientales y de presencia y ejecutar acciones automáticas sobre actuadores mediante el sistema de procesamiento Zynq y periféricos AXI.

## Objetivos específicos
- Integrar entradas digitales para detección de lluvia/humedad y presencia mediante PIR.
- Adquirir temperatura y humedad ambiental mediante un sensor DHT11.
- Construir en Vivado una arquitectura con Zynq Processing System, AXI GPIO, AXI Timer, AXI SmartConnect y lógica de reinicio.
- Desarrollar en C bare-metal la lógica de supervisión y control desde Vitis.
- Generar señales PWM para controlar dos servomotores asociados a las ventanas.
- Controlar un motoventilador según umbrales de temperatura con histéresis.
- Activar iluminación asistencial durante un intervalo definido tras detectar movimiento.
- Integrar y probar el funcionamiento conjunto del sistema.

## Funcionalidad implementada
| Subsistema | Entrada / condición | Acción descrita en el firmware |
|---|---|---|
| Protección ante lluvia | Sensor digital en `sensores_in[0]`, activo en bajo | Cierra ambos servomotores a 0° cuando detecta lluvia; los deja a 90° en condición seca. |
| Presencia | Sensor PIR en `sensores_in[1]`, activo en alto | Enciende los tres bits de iluminación (`actuadores_out[3:1]`) durante la retención programada de 5 s. |
| Climatización | DHT11 | Activa ventilador a partir de 23 °C y lo desactiva a 21 °C o menos. |
| Salida del ventilador | `actuadores_out[0]` | Señal de control activa en alto según `VENTILADOR_ACTIVO_BAJO = 0`. |
| Ventanas | Dos salidas PWM de temporizadores AXI | PWM nominal de 50 Hz; posiciones usadas por la lógica: 0° y 90°. |

## Arquitectura
La captura original del Block Design se conserva en [`media/diagrams/vivado_block_design.jpeg`](media/diagrams/vivado_block_design.jpeg).

![Block Design de Vivado](media/diagrams/vivado_block_design.jpeg)

El diagrama muestra el Zynq7 Processing System, dos AXI GPIO, dos AXI Timer, AXI SmartConnect, Processor System Reset y las interfaces externas `sensores_in`, `actuadores_out`, `dht11`, `servo1_pwm` y `servo2_pwm`.

## Estructura del repositorio
```text
NEXA-DOMO-FPGA/
├── README.md
├── docs/
│   ├── 01_project/
│   ├── 02_architecture/
│   ├── 03_implementation/
│   ├── 04_challenges/
│   ├── 05_validation/
│   └── 06_conclusions/
├── media/diagrams/
└── software/vitis/src/main.c
```

## Dificultades y retos de ingeniería
Durante el desarrollo fue necesario resolver retos de integración y temporización:
1. **Interconexión AXI:** configurar las conexiones entre el procesamiento Zynq y los periféricos AXI GPIO/AXI Timer.
2. **Protocolo DHT11:** implementar por software la secuencia de inicio, lectura de 40 bits, límites de espera y validación mediante checksum.
3. **PWM de servomotores:** configurar los temporizadores para producir señales periódicas y ajustar el ancho del pulso según el ángulo solicitado.
4. **Polaridad de sensores:** interpretar correctamente la entrada de lluvia activa en bajo y la señal PIR activa en alto.
5. **Control térmico:** usar dos umbrales separados (23 °C y 21 °C) para introducir histéresis y evitar conmutaciones repetitivas cerca de un solo umbral.
6. **Coordinación de acciones:** combinar lectura de entradas, retención temporal de iluminación, control de ventanas y adquisición periódica del DHT11 en el lazo principal.

## Resultados y validación
El equipo reporta que el sistema funcionó satisfactoriamente en el montaje final. Se conservan los enlaces de demostración compartidos en el README original:
- [Prueba 1 — iluminación asistencial mediante PIR](https://youtu.be/oDDmKsRD9P4)
- [Prueba 2 — cierre automático de ventanas ante humedad/lluvia](https://youtu.be/uiYF63_9yjw)
- [Prueba 3 — control térmico del ventilador y monitoreo UART](https://youtu.be/5fs3jQ5ap5o)
- [Video final — montaje de la casa](https://www.youtube.com/shorts/4IgGRIBaFkw)

## Conclusiones
1. Se integró una solución domótica asistencial sobre Zybo Z7, combinando el procesamiento ARM del Zynq con periféricos de la lógica programable.
2. La arquitectura AXI permitió comunicar la aplicación embebida con las interfaces de sensores y actuadores.
3. El firmware en C coordinó las funciones de detección de lluvia, presencia y temperatura con el control de ventanas, iluminación y ventilación.
4. La generación PWM mediante AXI Timer permitió controlar dos servomotores en las posiciones previstas por la aplicación.
5. La histéresis térmica implementada con umbrales de 23 °C y 21 °C estableció una banda de control para el ventilador.
6. El proyecto consolidó conocimientos de diseño digital, sistemas embebidos, comunicación AXI, temporización y programación bare-metal.

## Mejoras futuras
- Añadir una interfaz de supervisión local o remota.
- Registrar mediciones y eventos para análisis histórico.
- Incorporar diagnóstico ante desconexión o lectura inválida de sensores.
- Documentar y automatizar pruebas repetibles de cada subsistema.
- Publicar los proyectos fuente de Vivado y Vitis y los archivos de restricciones para facilitar la reproducción completa.

## Código fuente
El firmware disponible está en [`software/vitis/src/main.c`](software/vitis/src/main.c).

## Autores
- Jordy Andrey Samudio Garcia
- Andrés Felipe Vega Bermeo
- Juan Carlos Salcedo Cabra

---
**Nota sobre el contenido entregado:** el ZIP recibido contenía `main.c`, una imagen JPEG del Block Design y un README anterior. No incluía el proyecto fuente de Vivado, archivo XDC, plataforma/proyecto Vitis, archivos HDL, pruebas automatizadas ni reportes de laboratorio. Por eso esta reorganización documenta lo disponible y no inventa esos archivos.
