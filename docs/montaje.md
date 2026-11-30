# Montaje mecánico

El orden se basa en la guía original *COBOT: learn robotics through 3d printing* y en el manual técnico incluido. El procedimiento general es válido para ambas configuraciones; el cableado depende de si se usa Arduino UNO (Configuración A) o Arduino Nano (Configuración B).

## Materiales mecánicos

- Chasis (`main_body.stl`).
- Tapa (`cover.stl`).
- Cuatro patas (`leg.stl`).
- Cuatro servomotores SG90.
- Sensor HC-SR04.
- Tornillos de 2 mm de diámetro, según la guía original, o los tornillos provistos con los servos.
- Pegamento o cinta para fijar el sensor, según la guía original.

## Orden de montaje

1. **Imprimir y revisar.** Comprobar chasis, tapa y cuatro patas. Retirar rebabas con cuidado y verificar que no haya roces.
2. **Fijar los servos al chasis.** La guía original indica usar los tornillos del servo u otros de 2 mm.
3. **Instalar el sensor HC-SR04.** Colocarlo delante del robot sin cubrir los transductores. La guía sugiere pegamento o cinta.
4. **Realizar el cableado.** Seguir [conexiones.md](conexiones.md) para la Configuración A o [conexiones-arduino-nano.md](conexiones-arduino-nano.md) para la B, con el USB y la fuente desconectados. Dejar las patas desacopladas de los ejes.
5. **Centrar los servos.** Cargar el firmware con `SOLO_CALIBRAR = true` y comprobar la posición central de los cuatro ejes.
6. **Montar las patas.** Apagar ambas alimentaciones antes de acoplar las patas en posición neutra. La guía original menciona tornillos de 2 mm para fijar el soporte del servo a cada pata.
7. **Suspender el robot.** Usar un soporte estable para las primeras pruebas.
8. **Calibrar.** Ajustar `centro[]`, `sentido[]` y la amplitud según [calibracion.md](calibracion.md).
9. **Probar en el suelo.** Solo después de verificar el movimiento suspendido, colocar el robot sobre una superficie plana.

## Posicionamiento de las patas

| Canal | Posición | Identificador |
|---:|---|---|
| 0 | Delantera izquierda | FL |
| 1 | Delantera derecha | FR |
| 2 | Trasera izquierda | BL |
| 3 | Trasera derecha | BR |

La izquierda y la derecha se definen desde la perspectiva del robot mirando hacia delante. Si una pata se mueve en sentido contrario al esperado, se corrige `sentido[i]` en el firmware; no se fuerza el eje mecánicamente.

## Montaje y verificación de la Configuración B (Arduino Nano)

La Configuración B es una **propuesta técnica pendiente de validación experimental**. No se dispone de un plano físico propio: la posición de los componentes debe decidirse usando la serigrafía de las placas y el espacio disponible en el chasis; no se reetiquetan los planos de la Configuración A.

1. **Confirmar la placa.** Verificar que se trata de un Arduino Nano clásico con ATmega328P y lógica de 5 V.
2. **Preparar la distribución.** Utilizar una fuente regulada de 5 V / 3 A y ramificaciones independientes hacia el Nano, `V+` y `VCC` del PCA9685 y `VCC` del HC-SR04. La corriente de los servos no debe circular por el Nano ni por una protoboard convencional.
3. **Instalar los capacitores.** Colocar el electrolítico de 1000 µF / 16 V entre `V+` y `GND` del PCA9685, cerca de la entrada de los servos. El capacitor opcional de 470 µF / 16 V va entre `5V` y `GND` del Nano. Comprobar la polaridad antes de alimentar.
4. **Verificar el cableado con todo apagado.** Confirmar masa común, `A4 → SDA`, `A5 → SCL`, `D4 → TRIG`, `D5 → ECHO`, `OE → GND` si se utiliza, y los tres cables de cada servo según serigrafía. No conectar la fuente al pin `VIN` del Nano.
5. **Programar con aislamiento.** Desconectar la fuente externa y aislar la rama del Nano y la rama de potencia de los servos antes de conectar el USB. En Arduino IDE seleccionar **Arduino Nano**, procesador **ATmega328P** y el puerto correcto; si falla la carga, probar **ATmega328P (Old Bootloader)**.
6. **Alimentar y medir.** Desconectar el USB, restablecer las ramas y registrar la tensión sin carga y durante el movimiento en [protocolo-pruebas.md](protocolo-pruebas.md). No completar el registro con valores estimados.
7. **Centrar y probar.** Cargar el firmware con `SOLO_CALIBRAR = true`, revisar los cuatro ejes sin patas acopladas, apagar para montarlas y suspender el robot antes de habilitar movimientos.
8. **Validar antes de apoyar el robot.** Comprobar servos individuales, cuatro servos simultáneos, lecturas del HC-SR04, ausencia de reinicios y estabilidad. Solo entonces colocar el robot en el suelo.

Consulta [alimentacion-electrica.md](alimentacion-electrica.md) para el diagrama funcional y las advertencias eléctricas completas.

## Precauciones

- No apretar en exceso los tornillos de 2 mm.
- No aplicar pegamento sobre los engranajes ni sobre el eje del servo.
- No manipular el servo con la mano mientras está energizado.
- En la Configuración A, apagar primero la fuente de motores y después el USB; en la B, desconectar la fuente única antes de manipular el cableado.
- Supervisar las pruebas con estudiantes.

## Resultado esperado

El robot debe quedar con las cuatro patas en posición neutra, el sensor despejado hacia delante y el cableado sin tensiones que arrastren el chasis. Si el patrón de marcha produce balanceo o deslizamiento, registrarlo como observación experimental; el repositorio no garantiza avance estable.
