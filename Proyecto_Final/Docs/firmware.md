# Firmware bare-metal en C

Archivo fuente: [`../../software/vitis/src/main.c`](../../software/vitis/src/main.c).

## Organización funcional
1. Direcciones base tomadas de `xparameters.h`.
2. Parámetros de reloj, PWM, umbrales térmicos, ángulos y polaridades.
3. Acceso a registros mediante `Xil_In32` y `Xil_Out32`.
4. Control de servomotores con `angulo_a_ticks`, `servo_init` y `servo_set_angle`.
5. Rutina DHT11 con secuencia de inicio, lectura de 40 bits y comprobación de checksum.
6. Lazo principal que lee entradas, actualiza ventanas e iluminación, consulta el DHT11 y actualiza salidas.

## Parámetros definidos en el código
| Parámetro | Valor |
|---|---:|
| Reloj de PL | 50 MHz |
| Frecuencia PWM de servos | 50 Hz nominal |
| Retención de LEDs PIR | 100 ciclos de 50 ms = 5 s |
| Encendido del ventilador | Temperatura ≥ 23 °C |
| Apagado del ventilador | Temperatura ≤ 21 °C |
| Ventana abierta / cerrada | 90° / 0° |
| DHT11 | Lectura programada cada 40 iteraciones de 50 ms después de la primera lectura |

## Observación de temporización
`contador_dht_50ms` se inicializa en 40 y se incrementa antes de comparar con 40. Por ello, la primera lectura del DHT11 ocurre en la primera iteración después del retardo inicial de 1.5 s; las lecturas posteriores se programan cada 40 iteraciones. Esta observación describe el código entregado y debe tenerse presente al contrastarlo con el README anterior.
