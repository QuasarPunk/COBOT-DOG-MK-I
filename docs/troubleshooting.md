# Solución de problemas

La siguiente tabla resume las comprobaciones del manual técnico y amplía el diagnóstico sin suponer resultados experimentales.

| Síntoma | Causa posible | Comprobación o acción |
|---|---|---|
| No se mueve ningún servo | Falta de alimentación de potencia | Medir V+ en la bornera del PCA9685 |
| No se mueve ningún servo | OE activo | Confirmar OE conectado a GND |
| No se mueve ningún servo | Dirección I2C incorrecta | Verificar `0x40` con un escáner I2C |
| No se mueve ningún servo | Modo calibración activo | Revisar `SOLO_CALIBRAR` |
| Una pata gira al revés | Orientación del servo | Cambiar `sentido[i]` |
| Una pata no queda centrada | Desplazamiento mecánico | Ajustar `centro[i]` con las patas desacopladas |
| Vibración o movimientos erráticos | Tensión inestable | Medir fuente en reposo y bajo carga |
| Vibración o movimientos erráticos | Roce mecánico | Suspender el robot y revisar patas y chasis |
| Reinicios del Arduino | Consumo de los servos | Separar alimentación lógica y de potencia; revisar cables |
| Servo caliente o con zumbido fuerte | Bloqueo mecánico | Apagar de inmediato y revisar el eje |
| Distancia siempre 0 | Sin eco | Colocar una superficie reflectante delante del sensor |
| Distancia siempre 0 | Conexión incorrecta | Revisar TRIG en D4, ECHO en D5, VCC y GND |
| Distancia siempre 0 | Superficie absorbente | Probar con cartón o pared lisa y plana |
| El robot no avanza | Amplitud o fricción inadecuadas | Reducir amplitudes, revisar orientación y superficie |
| El robot saluda de forma repetida | Umbrales demasiado cercanos | Verificar histéresis: 20 cm y 25 cm |
| El saludo se repite al primer obstáculo | Estado `bloqueado` | Confirmar que no se reinicia el Arduino durante la prueba |

## Procedimiento de diagnóstico seguro

1. Apagar todo y revisar polaridad, masas y cortocircuitos.
2. Alimentar solo la lógica y verificar el monitor serie a 9600 baudios.
3. Conectar la fuente de servos con las patas desacopladas.
4. Comprobar el centrado con `SOLO_CALIBRAR = true`.
5. Probar un servo por vez con amplitudes pequeñas.
6. Suspender el robot antes de habilitar la marcha.
7. Verificar el sensor con distancias conocidas.
8. Registrar resultados antes de modificar el firmware.

## No confundir

- **Sin eco:** el sensor devuelve `0` y el robot se detiene por precaución.
- **Sensor averiado:** solo puede afirmarse tras descartar superficie, cableado, alimentación y parametrización.
- **Falta de avance:** no demuestra por sí sola un error de código; puede deberse a geometría, fricción, centro desplazado o reparto de masa.

## Ficha de verificación

| Prueba | Resultado | Observación |
|---|---|---|
| Polaridad y masa común |  |  |
| Tensión en reposo y bajo carga |  |  |
| Centrado de cuatro servos |  |  |
| Lectura del sensor |  |  |
| Marcha suspendido |  |  |
| Marcha sobre superficie plana |  |  |
| Parada por debajo de 20 cm |  |  |
| Saludo único |  |  |
| Reanudación a 25 cm |  |  |
| Temperatura y estabilidad |  |  |

Fecha: __________________  Equipo: __________________________
