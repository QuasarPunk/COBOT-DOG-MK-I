# Calibración y diagnóstico

La calibración ajusta la diferencia entre la posición teórica del código y la posición real del mecanismo. No modifica el algoritmo, solo sus parámetros iniciales.

> Realiza la calibración con las patas desacopladas o con el robot suspendido. Apaga la alimentación antes de montar o desmontar piezas.

## 1. Parámetros de calibración

| Parámetro | Valor inicial | Función |
|---|---|---|
| `SOLO_CALIBRAR` | `true` | Evita que el bucle ejecute marcha o saludo |
| `centro[4]` | `{90, 90, 90, 90}` | Ángulo nominal de reposo de cada servo |
| `sentido[4]` | `{1, 1, 1, 1}` | Sentido de giro de cada servo |
| `SERVO_MIN` | `110` | Cuenta PWM correspondiente a 0° |
| `SERVO_MAX` | `490` | Cuenta PWM correspondiente a 180° |

El firmware no limita el resultado a 60–120°. Limita el ángulo a 0–180° y luego lo convierte a cuentas PWM entre 110 y 490. Si aparece interferencia mecánica, reduce las amplitudes en `caminar()` y `jugar()` en lugar de forzar el eje.

## 2. Centrar los servomotores

1. Cablear según la configuración elegida: [conexiones.md](conexiones.md) para UNO o [conexiones-arduino-nano.md](conexiones-arduino-nano.md) para Nano, con las patas desacopladas.
2. Cargar el sketch con `SOLO_CALIBRAR = true`, aislando las ramas externas antes de conectar el USB en la Configuración B.
3. En la Configuración A, conectar USB y después la fuente de servos. En la B, programar por USB con las ramas externas aisladas, desconectar el USB y restablecer la fuente única.
4. Comprobar que los cuatro ejes adoptan una posición intermedia estable.
5. Apagar antes de acoplar las patas en posición neutra.
6. Suspender el robot y revisar visualmente cada pata.

Si una pata no queda centrada, aumenta o disminuye `centro[i]` en pequeños incrementos, por ejemplo de 2° o 5°.

## 3. Corregir la orientación y el sentido

| Síntoma | Ajuste |
|---|---|
| Una pata gira al revés | Cambiar `sentido[i]` de `1` a `-1` |
| La pata choca con el chasis | Reducir la amplitud de la pose |
| El eje queda desplazado al montar | Desacoplar, centrar de nuevo y volver a montar |
| El saludo levanta la pata equivocada | Revisar el orden FL, FR, BL, BR del cableado |

No inviertas la orientación física del servo a la fuerza: corrige el parámetro `sentido[i]`.

## 4. Ajustar los ángulos de movimiento

En `caminar()`, los valores son **desplazamientos relativos al centro**, no ángulos absolutos:

- Primera pose: `(-20, 20, 20, -20)`.
- Segunda pose: `(20, -20, -20, 20)`.

En `jugar()`, las patas delanteras se desplazan `±25°` mientras las traseras permanecen en el centro. Si hay roces, reduce esos valores gradualmente y vuelve a probar suspendido.

## 5. Verificar la comunicación I2C

El PCA9685 debe responder en la dirección `0x40`. Si no hay movimiento en ningún servo:

1. Revisar VCC, GND y OE del PCA9685.
2. Confirmar SDA en A4 y SCL en A5.
3. Medir la tensión de VCC: debe ser aproximadamente 5 V.
4. Usar un sketch escáner I2C disponible en el entorno Arduino y comprobar que aparece `0x40`.

El siguiente ejemplo es una herramienta de diagnóstico opcional; **no forma parte del firmware principal**:

```cpp
#include <Wire.h>

void setup() {
  Serial.begin(9600);
  Wire.begin();
  Serial.println("Escaneando bus I2C...");
  for (byte address = 1; address < 127; address++) {
    Wire.beginTransmission(address);
    if (Wire.endTransmission() == 0) {
      Serial.print("Dispositivo encontrado: 0x");
      if (address < 16) Serial.print("0");
      Serial.println(address, HEX);
    }
  }
}

void loop() {}
```

Si no aparece ningún dispositivo, revisa el cableado antes de cambiar bibliotecas o el firmware.

## 6. Comprobar el sensor ultrasónico

1. Coloca una superficie plana y reflectante delante del sensor.
2. Abre el monitor serie a 9600 baudios con `SOLO_CALIBRAR = false`.
3. Observa las lecturas impresas como `Distancia: n`.
4. Acerca y aleja la superficie en incrementos pequeños.
5. Verifica la parada por debajo de 20 cm y la reanudación a partir de 25 cm.

Una lectura de `0` significa que no hubo eco dentro del tiempo de espera. También puede ocurrir en espacios abiertos o con superficies que absorben el sonido; **no implica necesariamente una avería**.

## 7. Pruebas iniciales seguras

- [ ] Continuidad de GND y ausencia de cortocircuitos.
- [ ] Polaridad del capacitor y de la fuente.
- [ ] VCC separado de V+.
- [ ] Servos desacoplados durante la primera alimentación.
- [ ] Robot suspendido durante la primera calibración.
- [ ] Amplitud reducida antes de probar la marcha completa.
- [ ] Superficie reflectante dentro del alcance del sensor.
- [ ] Monitor serie abierto para observar las lecturas.

## 8. Registro sugerido

| Fecha | Servo | Centro usado | Sentido | Amplitud | Observación |
|---|---|---:|---:|---:|---|
|  | FL |  |  |  |  |
|  | FR |  |  |  |  |
|  | BL |  |  |  |  |
|  | BR |  |  |  |  |
