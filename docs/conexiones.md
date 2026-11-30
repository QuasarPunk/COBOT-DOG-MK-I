# Conexiones eléctricas — Configuración A (Arduino UNO)

Esta guía describe la **Configuración A: diseño original con Arduino UNO**, según el **firmware conservado**, el manual técnico incluido y la guía de montaje original. No es un esquema eléctrico nuevo: las tablas se construyeron con documentación ya disponible y deben verificarse físicamente antes de alimentar el robot.

> La Configuración B con Arduino Nano y alimentación unificada tiene su propia guía en [conexiones-arduino-nano.md](conexiones-arduino-nano.md). Los planos y fotografías originales de esta guía corresponden al UNO y no deben atribuirse a la variante Nano.

## 1. Principios generales

- Cablear con **USB y fuente externa desconectados**.
- Identificar los pines por la **serigrafía de la placa**, no por la posición en una foto.
- Todas las masas (`GND`) deben estar unidas.
- Los positivos de las dos fuentes permanecen separados.
- El bus I2C usa `SDA` y `SCL`; el HC-SR04 usa pines digitales independientes.
- Usar una fuente cerrada y aislada de la red eléctrica.

Estos principios corresponden a la Configuración A. En la Configuración B, los positivos comparten el origen de una única fuente regulada mediante ramas independientes; consulta [alimentacion-electrica.md](alimentacion-electrica.md).

## 2. Arduino UNO y PCA9685 (I2C)

| Arduino UNO | PCA9685 | Función |
|---|---|---|
| 5 V | VCC | Alimentación de la lógica del módulo |
| GND | GND | Referencia común |
| A4 | SDA | Datos I2C |
| A5 | SCL | Reloj I2C |
| GND | OE | Habilitación de salidas, activo en nivel bajo |

- Dirección I2C usada por el firmware: `0x40`, con los puentes de dirección sin modificar.
- `A4` y `A5` corresponden al Arduino UNO clásico.
- `OE` a `GND` habilita las salidas PWM.
- `Wire.h` está incluido en el entorno Arduino; la biblioteca Adafruit realiza la inicialización del bus.

### ¿Qué es I2C?

I2C es un protocolo de comunicación serial con dos señales: una de datos (`SDA`) y una de reloj (`SCL`). Varios dispositivos pueden compartir el bus; cada uno responde a una dirección. Aquí el Arduino es el controlador y el PCA9685 responde en `0x40`.

## 3. VCC y V+: dos alimentaciones distintas

| Terminal | Uso | Proviene de |
|---|---|---|
| VCC | Lógica del PCA9685 | Arduino UNO 5 V |
| V+ | Potencia de los servomotores | Fuente externa 5 V / 3 A |
| GND | Referencia común | Arduino y fuente externa |

**En la Configuración A, no unir V+ con VCC ni con el pin 5 V del Arduino mientras se alimenta por USB.** El PCA9685 no amplifica la corriente de VCC hacia V+: son dominios distintos que solo comparten masa. En la Configuración B ambos reciben 5 V de una fuente única por ramas separadas; ver [conexiones-arduino-nano.md](conexiones-arduino-nano.md).

## 4. Sensor HC-SR04

| HC-SR04 | Arduino UNO |
|---|---|
| VCC | 5 V |
| TRIG | D4 |
| ECHO | D5 |
| GND | GND |

- El firmware declara `trigPin = 4` y `echoPin = 5`.
- El Arduino UNO usa lógica de 5 V, por lo que no se requiere divisor de tensión en `ECHO`.
- La alimentación del sensor es de baja corriente; puede compartirse con la lógica mediante una distribución adecuada.
- No obstruyan los transductores del sensor al montarlo en el chasis.

## 5. Servomotores SG90

| Canal PCA9685 | Pata | Identificador del firmware |
|---:|---|---|
| 0 | Delantera izquierda | FL |
| 1 | Delantera derecha | FR |
| 2 | Trasera izquierda | BL |
| 3 | Trasera derecha | BR |

Izquierda y derecha se definen mirando el robot desde delante.

En cada canal:

| Conexión del servo | Destino |
|---|---|
| Marrón | GND |
| Rojo | V+ de la fuente externa |
| Naranja | Salida PWM del PCA9685 |

Los colores son habituales en SG90, pero **deben verificarse** con la serigrafía o la ficha del fabricante: `GND`, `V+` y `PWM`/`S`.

## 6. Capacitor electrolítico

Según el manual técnico:

- Valor: **1000 µF**, **10–16 V**.
- Instalación: **en paralelo** con la entrada de potencia del PCA9685.
- Positivo (`+`): `V+`.
- Negativo (`−`): `GND`.
- Ubicación: lo más cerca posible de la bornera de alimentación.
- Puede usarse el orificio del módulo si existe y está correctamente identificado, o una regleta adecuada.

```text
Fuente +5 V ──────┬──── V+ (PCA9685)
                  │
                 (+)
               1000 µF
                 (−)
                  │
Fuente GND ───────┴──── GND (PCA9685)
```

La franja con signos menos marca el negativo. En un capacitor nuevo, la pata más larga suele ser el positivo, pero esa señal debe confirmarse antes de conectarlo.

El capacitor atenúa transitorios breves. **No corrige** una fuente insuficiente, cables delgados, servos bloqueados ni una calibración incorrecta. Nunca va en serie ni entre pines de señal.

## 7. Correspondencia con el firmware

| Elemento | Valor del firmware | Verificación |
|---|---|---|
| Dirección PCA9685 | `0x40` | Puentes de dirección sin modificar |
| Frecuencia PWM | 50 Hz | `pca.setPWMFreq(50)` |
| Cuentas PWM | 110–490 | `SERVO_MIN` y `SERVO_MAX` |
| TRIG | D4 | `trigPin = 4` |
| ECHO | D5 | `echoPin = 5` |
| Umbral de obstáculo | 20 cm | `distanciaObstaculo` |
| Umbral de reanudación | 25 cm | `distanciaLibre` |
| Canales de servo | 0, 1, 2, 3 | `moverPatas(fl, fr, bl, br)` |

## 8. Prevención de errores

Antes de aplicar alimentación:

- [ ] Comprobar polaridad del capacitor y de la fuente con un multímetro.
- [ ] Verificar continuidad entre todos los GND.
- [ ] Confirmar que VCC y V+ no están unidos.
- [ ] Comprobar que `OE` esté conectado a GND.
- [ ] Revisar que TRIG y ECHO no estén intercambiados.
- [ ] Verificar que los conectores de servo respeten GND / V+ / PWM.
- [ ] Confirmar que las patas están desacopladas de los ejes durante la primera prueba.
- [ ] Usar conductores de sección suficiente para la corriente de cuatro servos.

Si aparece zumbido persistente, calentamiento, reinicios o caída de tensión, apaga inmediatamente y revisa la alimentación y posibles bloqueos mecánicos.

## 9. Documentación relacionada

- [Conexiones para Arduino Nano](conexiones-arduino-nano.md): tablas exactas de la Configuración B.
- [Alimentación eléctrica](alimentacion-electrica.md): distribución en paralelo, capacitores y seguridad.
- [Comparativa UNO / Nano](comparativa-uno-nano.md): diferencias entre configuraciones y compatibilidad del firmware.
- [Protocolo de pruebas](protocolo-pruebas.md): registro pendiente de validación física.
