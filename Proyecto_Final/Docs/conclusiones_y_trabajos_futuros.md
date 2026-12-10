# Conclusiones

1. Se implementó e integró un sistema domótico asistencial sobre Zybo Z7, combinando el procesamiento ARM del Zynq con periféricos conectados mediante AXI.
2. La arquitectura desarrollada en Vivado proporcionó interfaces para adquisición de señales y control de actuadores mediante AXI GPIO y AXI Timer.
3. El firmware en C coordinó la detección de lluvia, presencia y temperatura con las acciones de ventanas, iluminación y ventilación.
4. La generación PWM mediante temporizadores AXI permitió controlar los dos servomotores de las ventanas.
5. La estrategia de histéresis térmica, con umbrales de 23 °C y 21 °C, estableció condiciones diferenciadas para encender y apagar el ventilador.
6. La comunicación con el DHT11 permitió aplicar técnicas de temporización, lectura de señales digitales y validación mediante checksum.
7. Según lo reportado por el equipo y las demostraciones enlazadas en el README original, la integración final alcanzó el funcionamiento esperado.

## Trabajos futuros
- Incorporar una interfaz gráfica para visualizar variables y estados.
- Añadir conectividad inalámbrica para supervisión remota.
- Registrar mediciones y eventos para análisis histórico.
- Implementar diagnósticos ante desconexión o lecturas inválidas.
- Añadir pruebas automatizadas y una matriz de resultados medidos.
- Publicar los proyectos fuente de Vivado/Vitis, restricciones y archivos de configuración para reproducir el entorno completo.
