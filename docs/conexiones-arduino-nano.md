# Conexiones para Arduino Nano — Configuración B

Esta guía describe la **Configuración B: alimentación unificada** de COBOT-DOG MK-I. Es una **propuesta técnica pendiente de validación experimental**: no se presenta como una configuración probada en hardware real.

La referencia de la Configuración A con Arduino UNO permanece en [conexiones.md](conexiones.md). Los planos y fotografías originales corresponden al UNO y no deben atribuirse a esta variante. Las tablas siguientes indican pines lógicos, **no posiciones físicas**.

## 1. Requisito previo del microcontrolador

Utilizar un **Arduino Nano clásico basado en ATmega328P con lógica de 5 V**. No asumir que todas las variantes o clones denominados «Nano» trabajan a 5 V: verificar la ficha de la placa antes de aplicar alimentación.

## 2. Fuente externa única

Fuente regulada de **5 V / 3 A** con masa común para todo el sistema.

| Fuente externa | Destino |
|---|---|
| +5 V | Pin `5V` del Arduino Nano |
| +5 V | Bornera `V+` del PCA9685 |
| GND | `GND` del Arduino Nano |
| GND | Bornera `GND` del PCA9685 |

Además, el pin `VCC` del PCA9685 y el pin `VCC` del HC-SR04 se alimentan desde la misma fuente regulada mediante ramas lógicas independientes. La corriente de los servomotores no debe atravesar el Nano ni una protoboard convencional. No conectar la fuente al pin `VIN` del Nano.

La distribución en paralelo, el diagrama funcional y las precauciones completas están en [alimentacion-electrica.md](alimentacion-electrica.md).

## 3. Arduino Nano y PCA9685

| Arduino Nano | PCA9685 | Función |
|---|---|---|
| A4 | SDA | Datos I2C |
| A5 | SCL | Reloj I2C |
| 5V | VCC | Alimentación de la lógica del controlador |
| GND | GND | Masa común |
| GND | OE (si se utiliza) | Habilitación de salidas, activa en nivel bajo |

| Parámetro del bus | Valor |
|---|---|
| Dirección I2C predeterminada | `0x40` |
| Frecuencia PWM de servomotores | 50 Hz |
| Canales utilizados | 0, 1, 2, 3 |

`VCC` alimenta la lógica interna del PCA9685; `V+` alimenta los servomotores. En esta configuración ambos reciben energía de una misma fuente regulada, pero mediante ramas de alimentación independientes. No confundir ambas funciones aunque compartan el origen de 5 V.

## 4. Arduino Nano y HC-SR04

| Arduino Nano | HC-SR04 | Función |
|---|---|---|
| 5V | VCC | Alimentación del sensor |
| D4 | TRIG | Disparo ultrasónico |
| D5 | ECHO | Retorno ultrasónico |
| GND | GND | Masa común |

Las conexiones del sensor ultrasónico permanecen iguales respecto de la configuración original: el firmware declara `trigPin = 4` y `echoPin = 5`. El Nano clásico de lógica 5 V no requiere divisor de tensión en `ECHO`.

## 5. PCA9685 y servomotores

| Canal PCA9685 | Servomotor | Identificador del firmware |
|---:|---|---|
| 0 | Pata delantera izquierda | FL |
| 1 | Pata delantera derecha | FR |
| 2 | Pata trasera izquierda | BL |
| 3 | Pata trasera derecha | BR |

La izquierda y la derecha se definen mirando el robot desde delante.

| Conexión del servo | Destino |
|---|---|
| Marrón | GND |
| Rojo | Alimentación `V+` de la rama de potencia |
| Naranja | Salida PWM del PCA9685 |

Los colores son habituales en los SG90, pero **deben verificarse** con la serigrafía del módulo, el conector real y la ficha del fabricante antes de alimentar.

## 6. Capacitores de estabilización

| Capacitor | Polaridad y conexión | Estado |
|---|---|---|
| Electrolítico de 1000 µF / 16 V | Positivo a `V+` del PCA9685; negativo a `GND` del PCA9685 | Principal; en paralelo y cerca de la entrada de alimentación de los servos |
| Electrolítico de 470 µF / 16 V | Positivo a `5V` del Arduino Nano; negativo a `GND` del Arduino Nano | Opcional; cerca del Nano |

Los capacitores amortiguan perturbaciones transitorias, pero no sustituyen una fuente con capacidad de corriente suficiente. Respetar la polaridad.

## 7. Programación y comprobación

Antes de conectar el USB al Nano:

1. Desconectar la fuente externa.
2. Aislar la alimentación externa del Nano y la rama de potencia de los servos para evitar retroalimentaciones o alimentar accidentalmente los motores desde el USB.
3. Seleccionar en Arduino IDE: **Placa: Arduino Nano**, **Procesador: ATmega328P** y el puerto correspondiente al dispositivo conectado.
4. Si la carga falla en una placa antigua o clonada, probar **ATmega328P (Old Bootloader)**.
5. Cargar el firmware conservado sin modificarlo y verificar con `SOLO_CALIBRAR = true`.

La compatibilidad del firmware y los pasos del IDE se detallan en [comparativa-uno-nano.md](comparativa-uno-nano.md) y [funcionamiento.md](funcionamiento.md). El procedimiento de montaje está en [montaje.md](montaje.md) y el registro de pruebas en [protocolo-pruebas.md](protocolo-pruebas.md).

## 8. Comprobaciones antes de alimentar

- [ ] Placa Nano clásica ATmega328P de 5 V confirmada.
- [ ] Cableado realizado con la fuente desconectada.
- [ ] `+5 V` conectado a `5V` del Nano y a `V+` / `VCC` del PCA9685 mediante ramas independientes.
- [ ] `VIN` del Nano sin conectar a la fuente externa.
- [ ] Continuidad de `GND` entre fuente, Nano, PCA9685, sensor y servos.
- [ ] `A4 → SDA` y `A5 → SCL` verificados por serigrafía.
- [ ] `OE` a `GND` si el módulo utiliza esa entrada.
- [ ] `D4 → TRIG` y `D5 → ECHO` verificados.
- [ ] Polaridad de ambos capacitores verificada.
- [ ] Colores y serigrafía de los tres cables de cada servo verificados.
- [ ] Corriente de los servos sin atravesar el Nano ni una protoboard.
- [ ] USB desconectado durante el montaje y aislamiento de las ramas externas para programar.
