# COBOT-DOG MK-I | QuasarPunk

Robot cuadrúpedo educativo con Arduino UNO, cuatro servomotores y percepción ultrasónica. Proyecto para la muestra de fin de año de robótica inicial. Versión 1.0 — prototipo pendiente de validación física.

## Objetivos

Construir un robot que adopte una postura inicial, ensaye una marcha alternada, detecte obstáculos y ejecute una animación de saludo. Aprender impresión 3D, PWM, I²C, sensores, funciones, condicionales y distribución de energía. Aunque lo llamamos cobot como nombre educativo, no es un robot colaborativo industrial certificado.

## Materiales

| Cantidad | Componente | Función |
|---|---|---|
| 1 | Arduino UNO | Control y decisiones |
| 1 | PCA9685 16 canales | Señales PWM |
| 4 | SG90 | Actuadores de las patas |
| 1 | HC-SR04 | Medición de distancia |
| 1 | Fuente DC regulada 5 V / 3 A | Potencia de servos |
| 1 | Chasis y 4 patas impresas en 3D | Estructura |
| 1 | USB | Alimentación lógica y programación |
| Varios | Cables y tornillos | Montaje |
| 1 | Capacitor 1000 µF / 10 V (opcional) | Amortiguar transitorios |

## Arquitectura

HC-SR04 → Arduino UNO → I²C → PCA9685 → cuatro SG90.
El Arduino recibe energía por USB; la fuente externa alimenta V+ del PCA9685. Todas las masas (GND) se comparten; los positivos de ambas fuentes permanecen separados.

## Cableado

| Origen | Destino |
|---|---|
| UNO 5V | PCA9685 VCC |
| UNO GND | PCA9685 GND |
| UNO A4 | PCA9685 SDA |
| UNO A5 | PCA9685 SCL |
| PCA9685 OE | GND (salidas habilitadas) |
| Fuente +5 V | Bornera PCA9685 V+ |
| Fuente negativo | Bornera PCA9685 GND |
| UNO 5V | HC-SR04 VCC |
| UNO GND | HC-SR04 GND |
| UNO D4 | HC-SR04 TRIG |
| UNO D5 | HC-SR04 ECHO |

| Canal | Pata (vista del robot) |
|---|---|
| 0 | Delantera izquierda (DI) |
| 1 | Delantera derecha (DD) |
| 2 | Trasera izquierda (TI) |
| 3 | Trasera derecha (TD) |

En cada canal: marrón → GND, rojo → V+, naranja → PWM (verificar colores y serigrafía). Capacitor opcional: positivo a V+, negativo a GND. No unir V+ con VCC ni alimentar el UNO desde la fuente externa a la vez que por USB. Usar cables adecuados para la corriente total y una fuente cerrada. La fuente de 3 A puede resultar insuficiente si los servos se bloquean; detener la prueba si hay calentamiento, zumbido persistente o caídas de tensión.

## Instalación y calibración

1. Abrir Arduino IDE e instalar `Adafruit PWM Servo Driver Library` y sus dependencias (`Adafruit BusIO`) desde el gestor de bibliotecas.
2. Abrir `firmware/COBOT_DOG/COBOT_DOG.ino`, seleccionar Arduino Uno y el puerto correcto.
3. Con todo apagado, comprobar polaridad, continuidad de GND y ausencia de cortocircuitos. Dejar las patas desacopladas inicialmente.
4. Conectar USB y encender la fuente de motores. Cargar el programa con `SOLO_CALIBRAR = true`. Los servos se centran nominalmente en 90° (1500 µs).
5. Apagar la alimentación antes de montar las patas en posición neutra. Probar primero un servo a la vez, luego los cuatro con el robot sostenido. Ajustar `centro[]` y `sentido[]` (1 o -1) según la orientación real. El código limita los ángulos efectivos a 60–120°; reducir ese intervalo si existe interferencia mecánica.
6. Cambiar `SOLO_CALIBRAR` a `false` y cargar de nuevo. Abrir monitor serie a 9600 baudios. Probar frente a una superficie a distancia conocida.

## Comportamiento

- Inicio: postura neutra.
- Distancia válida y libre: alternar dos poses diagonales cada 200 ms.
- Obstáculo a menos de 20 cm: detenerse y saludar tres veces con las patas delanteras.
- Mientras permanezca el obstáculo: esperar sin repetir el saludo. Reanudar a partir de 25 cm (histéresis).
- Sin eco: detenerse por precaución. Esto también puede ocurrir en espacios abiertos sin reflectores; probar en una pista delimitada.

Un servo por pata ofrece un grado de libertad. La marcha original es experimental y puede producir balanceo o deslizamiento en vez de avance; depende de la geometría, orientación, fricción y reparto de masa. No se garantiza estabilidad ni marcha real sin pruebas. El saludo usa delays y no mide distancias durante la animación.

## Conceptos clave

- **PWM:** pulsos de control de posición; 50 Hz equivale a un periodo de 20 ms. El ancho de pulso, no la potencia del pin, indica la posición.
- **I²C:** comunicación por SDA y SCL; dirección habitual 0x40.
- **Ultrasonido:** distancia en cm = duración del eco en µs × 0,0343 / 2; se divide por dos por el viaje de ida y vuelta.
- **Histéresis:** umbrales distintos de parada y arranque para evitar oscilaciones.
- **GND común:** referencia eléctrica compartida para señales correctas.

## Pruebas para la muestra

- [ ] Verificar fuente, polaridad y masas.
- [ ] Centrar y probar cada servo sin carga.
- [ ] Comprobar postura y marcha sobre superficie plana.
- [ ] Medir distancias conocidas y verificar parada, saludo y reanudación.
- [ ] Registrar comportamiento sin eco y con obstáculo persistente.
- [ ] Verificar temperatura, estabilidad de tensión y funcionamiento sostenido.

## Desafío Quasar

Modificar el umbral de detección, el tiempo de cada paso o la cantidad de saludos. Registrar qué cambia y por qué. Como ampliaciones: buzzer, marcha de reversa, batería protegida y máquina de estados sin `delay()`.

## Recursos

- [Adafruit: cableado PCA9685](https://learn.adafruit.com/16-channel-pwm-servo-driver/hooking-it-up)
- [Adafruit: biblioteca Arduino](https://learn.adafruit.com/16-channel-pwm-servo-driver/using-the-adafruit-library)
- [Cirkit Designer](https://www.cirkitdesigner.com/arduino-simulator): diseño visual de circuitos.

## Repositorio y créditos

```text
COBOT-DOG/
├── README.md
├── firmware/COBOT_DOG/COBOT_DOG.ino
├── hardware/ (futuro: modelos STL y atribución)
└── docs/ (futuro: planos, fotos y pruebas)
```

Proyecto educativo QuasarPunk. Código adaptado del ejemplo proporcionado por el docente. Pendiente identificar el autor y la licencia del diseño 3D y del código original antes de redistribuirlos. No se incluyen STL ni se declara una licencia sin comprobar los derechos. Firmware revisado conceptualmente, no compilado ni ensayado en hardware.
