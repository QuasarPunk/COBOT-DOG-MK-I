# Firmware y programación

El firmware principal está en [`firmware/COBOT_DOG/COBOT_DOG.ino`](../firmware/COBOT_DOG/COBOT_DOG.ino). Se conserva sin modificaciones funcionales respecto del material original de la carpeta `github`.

## Bibliotecas necesarias

| Biblioteca | Uso | Origen |
|---|---|---|
| `Wire.h` | Comunicación I2C | Incluida en el entorno Arduino |
| `Adafruit_PWMServoDriver.h` | Control del PCA9685 | Adafruit PWM Servo Driver Library |
| `Adafruit BusIO` | Dependencia de la biblioteca anterior | Gestor de bibliotecas de Arduino IDE |

Instalación: **Arduino IDE → Herramientas → Administrar bibliotecas…**, buscar `Adafruit PWM Servo Driver Library` e instalar también `Adafruit BusIO` cuando se solicite.

## Compatibilidad con Arduino Nano clásico

El mismo sketch es compatible en principio con la Configuración B: se conservan `A4`/`A5` para I2C, `D4`/`D5` para el HC-SR04, la dirección `0x40`, los canales 0–3, las bibliotecas, la frecuencia de 50 Hz y los algoritmos de movimiento y detección de obstáculos. No es necesario duplicar el firmware ni modificar su comportamiento sin autorización.

| Elemento del sketch | Valor conservado |
|---|---|
| Instancia del PCA9685 | `Adafruit_PWMServoDriver pca(0x40)` |
| Pines del sensor | `trigPin = 4`, `echoPin = 5` |
| Frecuencia PWM | `pca.setPWMFreq(50)` |
| Canales | FL 0, FR 1, BL 2, BR 3 |
| Monitor serie | 9600 baudios |
| Estado inicial | `SOLO_CALIBRAR = true` |

La compatibilidad indicada es documental: la compilación y la operación física en Nano siguen pendientes de verificación.

### Configuración en Arduino IDE para Nano

1. Seleccionar **Placa: Arduino Nano**.
2. Seleccionar **Procesador: ATmega328P**.
3. Seleccionar el **Puerto** correspondiente al dispositivo conectado.
4. Si la carga falla en una placa antigua o clonada, probar **ATmega328P (Old Bootloader)**.
5. Aislar la alimentación externa del Nano y la rama de potencia de los servos antes de programar por USB.

La comparación completa está en [comparativa-uno-nano.md](comparativa-uno-nano.md) y las conexiones exactas en [conexiones-arduino-nano.md](conexiones-arduino-nano.md).

## Estructura del sketch

| Bloque | Elementos | Función |
|---|---|---|
| Configuración | `pca(0x40)`, `SOLO_CALIBRAR`, `SERVO_MIN/MAX`, pines y umbrales | Parámetros ajustables |
| Estado | `centro[]`, `sentido[]`, `bloqueado` | Calibración y control de la animación |
| Actuadores | `moverServo()`, `moverPatas()`, `posicionInicial()` | Convertir ángulos en PWM |
| Movimientos | `caminar()`, `jugar()` | Secuencias de poses |
| Sensor | `leerDistancia()` | Medición ultrasónica |
| Ciclo de vida | `setup()`, `loop()` | Inicialización y decisión |

## Parámetros configurables

| Parámetro | Valor | Significado |
|---|---:|---|
| `SOLO_CALIBRAR` | `true` | Si es `true`, el robot no camina ni saluda |
| `SERVO_MIN` | `110` | Cuenta PWM para 0° |
| `SERVO_MAX` | `490` | Cuenta PWM para 180° |
| `trigPin` | `4` | Pin de disparo del HC-SR04 |
| `echoPin` | `5` | Pin de eco del HC-SR04 |
| `distanciaObstaculo` | `20` | Distancia en cm que dispara la parada |
| `distanciaLibre` | `25` | Distancia en cm para reanudar la marcha |
| `centro[4]` | `{90, 90, 90, 90}` | Reposo individual de cada servo |
| `sentido[4]` | `{1, 1, 1, 1}` | Sentido de giro de cada servo |

## Funciones principales

### `moverServo(canal, angulo)`

1. Limita el ángulo entre 0° y 180°.
2. Lo convierte a una cuenta PWM con `map()`.
3. Envía la orden al PCA9685 con `pca.setPWM(canal, 0, pulso)`.

A 50 Hz, el PCA9685 produce un periodo aproximado de 20 ms. La posición del servo depende del ancho del pulso, no de la potencia entregada por el pin.

### `moverPatas(fl, fr, bl, br)`

Recibe **desplazamientos relativos** al centro. Para cada canal calcula:

```text
ángulo efectivo = centro[i] + sentido[i] * desplazamiento
```

Por eso `moverPatas(0, 0, 0, 0)` representa la postura neutra.

### `caminar()`

Alterna dos poses diagonales:

1. `(-20, +20, +20, -20)` durante 250 ms.
2. Neutro durante 150 ms.
3. `(+20, -20, -20, +20)` durante 250 ms.
4. Neutro durante 150 ms.

Es un patrón experimental. Con un solo grado de libertad por pata, puede producir balanceo o deslizamiento en vez de desplazamiento.

### `jugar()`

Repite tres veces:

1. Patas delanteras a `(-25, +25)`.
2. Patas delanteras a `(+25, -25)`.
3. 250 ms en cada pose.

Después vuelve a la postura neutra y espera 400 ms.

### `leerDistancia()`

- Envía un pulso de 10 µs en `TRIG`.
- Mide el pulso de retorno en `ECHO` con un tiempo máximo de 25 000 µs.
- Devuelve `0` si no hay eco.
- Calcula `duración × 0.0343 / 2`.

La división por dos se debe a que el sonido recorre la distancia dos veces: ida y vuelta.

### `setup()`

- Inicia el puerto serie a 9600 baudios.
- Configura TRIG como salida y ECHO como entrada.
- Inicializa el PCA9685 y fija 50 Hz.
- Coloca los servos en posición neutra.

### `loop()`

- Si `SOLO_CALIBRAR` es `true`, espera 300 ms y no actúa.
- Si no hay eco, adopta la postura neutra.
- Si la distancia es menor a 20 cm, se detiene y saluda una sola vez.
- Entre 20 y 25 cm permanece detenido sin repetir el saludo.
- A partir de 25 cm reanuda la marcha.

## Ciclo percepción-decisión-acción

| Etapa | Implementación |
|---|---|
| Percepción | `leerDistancia()` consulta el HC-SR04 |
| Decisión | Comparaciones con `distanciaObstaculo` y `distanciaLibre` |
| Acción | `caminar()`, `jugar()` o `posicionInicial()` |

## Modificaciones sencillas para estudiantes

Todas son propuestas de trabajo; el firmware conservado no las incluye.

### Cambiar el umbral de obstáculo

```cpp
const int distanciaObstaculo = 30;
const int distanciaLibre = 35;
```

Mantén siempre `distanciaLibre` mayor que `distanciaObstaculo` para conservar la histéresis.

### Hacer la marcha más lenta

```cpp
void caminar() {
  moverPatas(-20, 20, 20, -20);
  delay(400);
  posicionInicial();
  delay(200);
  moverPatas(20, -20, -20, 20);
  delay(400);
  posicionInicial();
  delay(200);
}
```

### Cambiar el número de saludos

```cpp
for (int i = 0; i < 5; i++) {
```

### Reducir la amplitud

```cpp
moverPatas(-10, 10, 10, -10);
```

Tras cualquier cambio, documenta el valor anterior, el nuevo y la observación obtenida.

## Limitaciones del diseño

- Los `delay()` bloquean el bucle: no se mide distancia durante `caminar()` ni `jugar()`.
- Saludar y caminar son secuencias abiertas, no respuestas continuas al sensor.
- No existe control de velocidad progresiva ni rampas de aceleración.
- No hay máquina de estados explícita; `bloqueado` es la única variable de estado.
- La compilación no fue verificada en el entorno de trabajo; cualquier cambio debe probarse antes de alimentar los servos con las patas montadas.
