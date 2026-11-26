# Montaje mecánico

El orden se basa en la guía original *COBOT: learn robotics through 3d printing* y en el manual técnico incluido.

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
4. **Realizar el cableado.** Seguir [conexiones.md](conexiones.md) con el USB y la fuente desconectados. Dejar las patas desacopladas de los ejes.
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

## Precauciones

- No apretar en exceso los tornillos de 2 mm.
- No aplicar pegamento sobre los engranajes ni sobre el eje del servo.
- No manipular el servo con la mano mientras está energizado.
- Apagar primero la fuente de motores y después el USB.
- Supervisar las pruebas con estudiantes.

## Resultado esperado

El robot debe quedar con las cuatro patas en posición neutra, el sensor despejado hacia delante y el cableado sin tensiones que arrastren el chasis. Si el patrón de marcha produce balanceo o deslizamiento, registrarlo como observación experimental; el repositorio no garantiza avance estable.
