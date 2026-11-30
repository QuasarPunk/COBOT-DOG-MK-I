# Comparativa Arduino UNO y Arduino Nano

Esta comparativa se refiere exclusivamente a las dos configuraciones documentadas de COBOT-DOG MK-I. La Configuración A con Arduino UNO se conserva íntegramente como alternativa válida. La Configuración B con Arduino Nano es una propuesta técnica **pendiente de validación experimental**.

## 1. Comparación general

| Aspecto | Configuración A — Arduino UNO | Configuración B — Arduino Nano |
|---|---|---|
| Microcontrolador | Arduino UNO R3 | Arduino Nano clásico, ATmega328P, lógica de 5 V |
| Alimentación de la lógica | USB | Misma fuente regulada externa, rama independiente |
| Alimentación de los servos | Fuente externa de 5 V / 3 A | Misma fuente regulada externa, rama independiente |
| Número de fuentes | Dos sistemas con masa común | Una única fuente de 5 V / 3 A |
| Pin de entrada de 5 V del controlador | USB; `5V` se usa como salida lógica | Pin `5V` como entrada de la rama lógica |
| Espacio ocupado | Mayor | Menor, adecuado para miniaturización |
| Uso de USB durante el funcionamiento | Necesario para la lógica | No necesario después de programar |
| Capacitor principal | 1000 µF / 16 V en `V+`–`GND` | 1000 µF / 16 V en `V+`–`GND` |
| Capacitor secundario | No previsto | 470 µF / 16 V opcional en `5V`–`GND` del Nano |
| Distribución | Positivos separados; sola masa común | Ramas independientes en paralelo desde una fuente única |
| Firmware | `COBOT_DOG.ino` conservado | Mismo firmware, sin cambios funcionales previstos |
| Documentación y planos | Guía y planos originales del UNO | Guía nueva; no se reetiquetan los planos del UNO |
| Estado | Original documentado | Propuesta técnica no validada físicamente |

La elección entre ambas configuraciones no cambia el algoritmo: cambia la forma de alimentar y distribuir la energía, así como el tamaño del microcontrolador.

## 2. Compatibilidad del firmware

El firmware conservado en [`firmware/COBOT_DOG/COBOT_DOG.ino`](../firmware/COBOT_DOG/COBOT_DOG.ino) usa recursos disponibles tanto en el UNO como en el Nano clásico ATmega328P.

| Elemento | Valor conservado | UNO | Nano clásico ATmega328P |
|---|---|---|---|
| Comunicación I2C | `Wire.h` | A4 / A5 | A4 / A5 |
| Dirección del PCA9685 | `0x40` | Igual | Igual |
| Frecuencia PWM | 50 Hz | Igual | Igual |
| TRIG del HC-SR04 | D4 | Igual | Igual |
| ECHO del HC-SR04 | D5 | Igual | Igual |
| Canales de servo | 0, 1, 2, 3 | Igual | Igual |
| Biblioteca PWM | Adafruit PWM Servo Driver | Igual | Igual |
| Dependencia I2C | Adafruit BusIO | Igual | Igual |
| Algoritmo de marcha y obstáculos | Sin cambios | Igual | Igual |

En principio **no es necesario modificar el código**. No se duplica el firmware ni se altera su comportamiento sin autorización. La compatibilidad se ha revisado documentalmente a partir de los pines y parámetros del sketch; **la compilación y el funcionamiento físico en Nano requieren verificación**.

## 3. Configuración en Arduino IDE

Para cargar el firmware en la Configuración B:

1. Instalar Arduino IDE y las bibliotecas indicadas en [funcionamiento.md](funcionamiento.md).
2. Abrir `firmware/COBOT_DOG/COBOT_DOG.ino`.
3. Seleccionar **Placa: Arduino Nano**.
4. Seleccionar **Procesador: ATmega328P**.
5. Seleccionar el **Puerto** correspondiente al dispositivo conectado.
6. Si la carga falla en placas antiguas o clonadas, probar **ATmega328P (Old Bootloader)**.
7. Desconectar la alimentación externa del Nano y la rama de potencia de los servos antes de conectar el USB para programar.
8. Cargar el sketch con `SOLO_CALIBRAR = true` y comprobar el centrado antes de habilitar la marcha.

Para la Configuración A se mantiene la selección **Arduino Uno** y el procedimiento original de alimentación por USB.

## 4. Decisiones de integración

- No asumir que todas las variantes de Arduino Nano trabajan a 5 V: confirmar el modelo antes de cablear.
- No alimentar el Nano de la Configuración B por `VIN`; usar exclusivamente el pin `5V`.
- No dirigir la corriente de los servos por el Nano ni por una protoboard convencional.
- Mantener masa común entre todos los componentes.
- Verificar la serigrafía y los conectores reales antes de aplicar tensión.

Las tablas eléctricas exactas están en [conexiones-arduino-nano.md](conexiones-arduino-nano.md) y la distribución de energía en [alimentacion-electrica.md](alimentacion-electrica.md).
