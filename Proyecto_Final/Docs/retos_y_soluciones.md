# Retos técnicos y soluciones implementadas

Esta sección documenta retos técnicos que se desprenden de la arquitectura y del firmware entregados. Se presentan como aspectos abordados durante la implementación; no se atribuyen fallas específicas que no estén registradas en el material recibido.

## 1. Integración de periféricos AXI
**Reto:** conectar el procesador Zynq con GPIO y temporizadores de la lógica programable.  
**Enfoque implementado:** AXI SmartConnect, AXI GPIO, AXI Timer y acceso a registros desde C mediante las direcciones base de la plataforma.

## 2. Comunicación con DHT11
**Reto:** interpretar un protocolo digital cuyo significado depende de la duración de los pulsos.  
**Enfoque implementado:** rutina de lectura por software, medición de intervalos con temporizador, límites de espera y comprobación de checksum.

## 3. Control PWM de servomotores
**Reto:** generar una señal periódica y ajustar el ancho de pulso para ordenar posiciones angulares.  
**Enfoque implementado:** temporizadores AXI configurados para PWM nominal de 50 Hz y conversión de ángulo a ticks.

## 4. Polaridad de señales
**Reto:** interpretar entradas con niveles activos diferentes.  
**Enfoque implementado:** sensor de lluvia activo en bajo y sensor PIR activo en alto.

## 5. Control térmico estable
**Reto:** evitar conmutaciones repetidas del ventilador alrededor de un único umbral.  
**Enfoque implementado:** histéresis con encendido a 23 °C o más y apagado a 21 °C o menos.

## 6. Coordinación de subsistemas
**Reto:** coordinar detección de presencia, lógica de ventanas, lectura ambiental y actualización de salidas.  
**Enfoque implementado:** lazo principal y contadores para temporizar la retención de iluminación y la lectura periódica.

## Evidencia pendiente
Para documentar cuantitativamente el proceso conviene agregar bitácoras de depuración, mediciones, incidencias concretas y fotografías del montaje. El ZIP recibido no contenía esos registros.
