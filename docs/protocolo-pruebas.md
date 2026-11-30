# Protocolo de pruebas de la Configuración B

Este protocolo permite registrar la validación de la **Configuración B: Arduino Nano clásico con alimentación unificada de 5 V / 3 A**. Las celdas de resultado se entregan vacías: **no se han inventado mediciones ni resultados**.

La revisión documental, la compilación y la validación física son actividades distintas y se registran por separado.

## 1. Revisión documental

| Comprobación | Estado | Observación |
|---|---|---|
| Modelo de Nano confirmado: clásico ATmega328P, lógica 5 V | Pendiente |  |
| Pines A4/A5 para I2C verificados en la documentación | Revisado | Sin prueba física |
| Pines D4/D5 del HC-SR04 verificados en la documentación | Revisado | Sin prueba física |
| Dirección `0x40` y PWM de 50 Hz verificados en el firmware | Revisado | Sin prueba física |
| Distribución en paralelo y masa común documentadas | Revisado | Sin prueba física |
| Pin `VIN` excluido de la alimentación externa | Revisado | Sin prueba física |
| Aislamiento de ramas externas antes de programar por USB | Revisado | Sin prueba física |
| Planos del UNO no atribuidos a la variante Nano | Revisado | Sin prueba física |

## 2. Compilación del firmware

El firmware conservado no se modifica para esta comprobación.

| Placa objetivo | Entorno | Resultado | Observación |
|---|---|---|---|
| Arduino Uno | Arduino CLI o Arduino IDE | Pendiente | Arduino CLI no estaba disponible en el entorno de preparación de esta documentación |
| Arduino Nano, ATmega328P | Arduino CLI o Arduino IDE | Pendiente | Arduino CLI no estaba disponible en el entorno de preparación de esta documentación |
| Arduino Nano, ATmega328P (Old Bootloader) | Arduino CLI o Arduino IDE | Pendiente | Solo si falla la carga con el bootloader habitual |

> No se afirma que la compilación haya sido verificada. El resultado debe completarse con el entorno real y registrarse antes de ensayar en hardware.

## 3. Precondiciones de la prueba física

- [ ] Cableado realizado con la fuente desconectada.
- [ ] Fuente regulada de 5 V / 3 A identificada y polaridad confirmada.
- [ ] `+5 V` dirigido al pin `5V` del Nano, a `V+` y `VCC` del PCA9685 y a `VCC` del HC-SR04 mediante ramas independientes.
- [ ] Sin conexión de la fuente externa al pin `VIN` del Nano.
- [ ] Continuidad verificada entre todas las masas.
- [ ] Corriente de los servos sin circular por el Nano ni por una protoboard convencional.
- [ ] Capacitor de 1000 µF / 16 V instalado con polaridad correcta cerca de `V+`.
- [ ] Capacitor opcional de 470 µF / 16 V, si se instala, con polaridad correcta cerca del Nano.
- [ ] Servos desacoplados de las patas para la primera alimentación.
- [ ] Robot suspendido antes de probar la marcha.
- [ ] USB desconectado y ramas externas aisladas durante la programación.
- [ ] Monitor serie disponible a 9600 baudios.

## 4. Mediciones y funcionamiento

Registrar valores reales. No completar con estimaciones.

| Prueba | Punto de medición u observación | Resultado | Observación |
|---|---|---|---|
| Tensión de la fuente sin carga | Salida de la fuente, entre `+5 V` y `GND` |  |  |
| Tensión en el pin `5V` del Nano | Nano `5V` frente a `GND`, sin carga y bajo carga |  |  |
| Tensión `VCC` del PCA9685 | `VCC` frente a `GND`, sin carga y bajo carga |  |  |
| Tensión `V+` en reposo | Bornera `V+` frente a `GND` |  |  |
| Tensión `V+` durante el movimiento de los servos | Bornera `V+` frente a `GND`, con los cuatro servos en movimiento |  |  |
| Servo canal 0 — delantera izquierda | Movimiento individual, amplitudes pequeñas |  |  |
| Servo canal 1 — delantera derecha | Movimiento individual, amplitudes pequeñas |  |  |
| Servo canal 2 — trasera izquierda | Movimiento individual, amplitudes pequeñas |  |  |
| Servo canal 3 — trasera derecha | Movimiento individual, amplitudes pequeñas |  |  |
| Cuatro servos simultáneos | Posturas de `caminar()` con el robot suspendido |  |  |
| HC-SR04, lectura 1 | Distancia mostrada en el monitor serie |  |  |
| HC-SR04, lectura 2 | Distancia mostrada en el monitor serie |  |  |
| HC-SR04, lectura 3 | Distancia mostrada en el monitor serie |  |  |
| Parada por obstáculo | Comportamiento por debajo de 20 cm |  |  |
| Saludo único | Número de repeticiones observadas |  |  |
| Reanudación | Comportamiento a partir de 25 cm |  |  |
| Reinicios del Arduino Nano | Número de reinicios durante la sesión |  |  |
| Estabilidad de la locomoción | Marcha suspendida y sobre superficie plana |  |  |
| Temperatura de la fuente | Tacto/observación segura y registro de Protección térmica si aplica |  |  |
| Comportamiento de la fuente | Zumbido, olor, cortes o cambios de tensión observados |  |  |
| Resultado general de las pruebas | Aprobado / no aprobado / inconcluso, con justificación |  |  |

Si aparecen caídas de tensión, sobrecarga o reinicios, debe considerarse una fuente regulada de 5 V / 5 A. La suficiencia de 3 A depende del consumo real de los cuatro SG90 bajo carga y no se da por demostrada.

Detener la prueba de inmediato ante zumbido persistente del servo, calentamiento anormal, capacitor caliente, olor a quemado o reinicios repetidos.

## 5. Cierre de la sesión

| Dato | Registro |
|---|---|
| Fecha |  |
| Equipo responsable |  |
| Revisión documental completada |  |
| Compilación completada |  |
| Prueba física completada |  |
| Firmware modificado | No, salvo autorización explícita |
| Cambios propuestos |  |
| Estado final de la Configuración B |  |

Este registro permite separar claramente lo revisado en papel, lo compilado y lo efectivamente ensayado. La validación física sigue pendiente hasta que esta ficha se complete con datos reales.
