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
| Reinicios del Arduino | Consumo de los servos | Revisar ramas de alimentación, sección de cables y masa común; en A separar lógica y potencia |
| Servo caliente o con zumbido fuerte | Bloqueo mecánico | Apagar de inmediato y revisar el eje |
| Distancia siempre 0 | Sin eco | Colocar una superficie reflectante delante del sensor |
| Distancia siempre 0 | Conexión incorrecta | Revisar TRIG en D4, ECHO en D5, VCC y GND |
| Distancia siempre 0 | Superficie absorbente | Probar con cartón o pared lisa y plana |
| El robot no avanza | Amplitud o fricción inadecuadas | Reducir amplitudes, revisar orientación y superficie |
| El robot saluda de forma repetida | Umbrales demasiado cercanos | Verificar histéresis: 20 cm y 25 cm |
| El saludo se repite al primer obstáculo | Estado `bloqueado` | Confirmar que no se reinicia el Arduino durante la prueba |

## Procedimiento de diagnóstico seguro

1. Apagar todo y revisar polaridad, masas y cortocircuitos.
2. En la Configuración A, alimentar solo la lógica; en la B, energizar la fuente única con los servos desacoplados. Verificar el monitor serie a 9600 baudios.
3. Habilitar o comprobar la rama de servos con las patas desacopladas.
4. Comprobar el centrado con `SOLO_CALIBRAR = true`.
5. Probar un servo por vez con amplitudes pequeñas.
6. Suspender el robot antes de habilitar la marcha.
7. Verificar el sensor con distancias conocidas.
8. Registrar resultados antes de modificar el firmware.

## Diagnóstico eléctrico de la Configuración B (Arduino Nano)

Estas comprobaciones son específicas de la alimentación unificada con Arduino Nano. No presuponen resultados de prueba: los valores deben medirse y registrarse en [protocolo-pruebas.md](protocolo-pruebas.md).

| Síntoma | Causa posible | Comprobación o acción |
|---|---|---|
| El Nano no enciende | Rama de 5 V desconectada | Medir entre `5V` y `GND` del Nano con la fuente conectada |
| El Nano no enciende | Fuente conectada a `VIN` | Verificar que se use el pin `5V`; `VIN` debe permanecer sin conectar a la fuente externa |
| El Nano no enciende | Variante de Nano de 3,3 V o no ATmega328P | Confirmar modelo, lógica y posición de A4/A5 antes de insistir |
| Los servos no responden | Falta de potencia en la rama `V+` | Medir `V+` frente a `GND` en la bornera del PCA9685 |
| Los servos no responden | `VCC` del PCA9685 sin alimentación | Medir `VCC` frente a `GND` y revisar la rama lógica |
| Los servos no responden | Masa común incompleta | Verificar continuidad entre fuente, Nano, PCA9685, sensor y servos |
| El Nano se reinicia al mover los servos | Corriente de potencia circulando por el Nano o la protoboard | Derivar `V+` directamente desde la fuente o regleta; no usar el Nano como distribuidor |
| El Nano se reinicia al mover los servos | Fuente insuficiente o cables delgados | Medir tensión bajo carga y revisar sección de conductores; considerar fuente de 5 V / 5 A solo si las mediciones lo justifican |
| Caída de tensión bajo carga | Capacitor ausente, mal polarizado o lejano | Revisar el electrolítico de 1000 µF en `V+`–`GND` y su polaridad |
| El PCA9685 no aparece en `0x40` | SDA/SCL intercambiados o rama lógica incorrecta | Confirmar `A4 → SDA`, `A5 → SCL`, `VCC` y `GND` por serigrafía |
| El PCA9685 no aparece en `0x40` | `OE` activo | Conectar `OE` a `GND` si el módulo lo requiere |
| Lecturas del HC-SR04 erráticas | Alimentación o masa del sensor inconsistentes | Medir `VCC` del sensor y continuidad de `GND`; revisar `D4` y `D5` |
| Los motores se mueven al conectar USB | Ramas externas no aisladas durante la programación | Desconectar alimentación externa del Nano y rama de potencia antes de programar |
| Capacitor caliente o deformado | Polaridad invertida o tensión incorrecta | Desconectar la fuente de inmediato y no volver a usar el capacitor |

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
| Tensión `5V`, `VCC` y `V+` sin carga / bajo carga (B) |  |  |
| Servos individuales y simultáneos (B) |  |  |
| Reinicios del Nano (B) |  |  |
| Resultado general de la Configuración B |  |  |

Para la ficha completa, incluida la distinción entre revisión documental, compilación y validación física, usar [protocolo-pruebas.md](protocolo-pruebas.md).

Fecha: __________________  Equipo: __________________________
