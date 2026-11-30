# COBOT-DOG MK-I

**Robot cuadrúpedo educativo con Arduino UNO o Arduino Nano, control PWM y percepción ultrasónica — Proyecto QuasarPunk**

![COBOT-DOG MK-I](<assets/images/COBOT Cuadrúpedo con Arduino.png>)

![Estado](https://img.shields.io/badge/estado-propuesta_v1.1-blue)
![Validación física](https://img.shields.io/badge/validaci%C3%B3n_f%C3%ADsica-pendiente-orange)
![Compilación](https://img.shields.io/badge/compilaci%C3%B3n-no_verificada-lightgrey)
![Licencia](https://img.shields.io/badge/licencia-pendiente-lightgrey)
![Plataforma](https://img.shields.io/badge/plataforma-UNO_%2F_Nano-00979C)

> COBOT-DOG MK-I es una plataforma de aprendizaje: integra diseño mecánico, electrónica, programación y control en un robot de cuatro patas. La v1.1 incorpora una propuesta de alimentación unificada con Arduino Nano **pendiente de validación experimental**. No se afirma que la marcha, la detección, la estabilidad ni la nueva distribución eléctrica hayan sido comprobadas sobre hardware real.

---

## Índice

- [Descripción general](#descripción-general)
- [Configuraciones disponibles](#configuraciones-disponibles)
- [Estado actual del desarrollo](#estado-actual-del-desarrollo)
- [Objetivos educativos](#objetivos-educativos)
- [Características principales](#características-principales)
- [Arquitectura del sistema](#arquitectura-del-sistema)
- [Materiales](#materiales-bill-of-materials)
- [Conexiones eléctricas](#conexiones-eléctricas)
- [Alimentación y seguridad](#alimentación-y-seguridad)
- [Impresión 3D y montaje](#impresión-3d-y-montaje)
- [Firmware e instalación](#firmware-e-instalación)
- [Compatibilidad UNO / Nano](#compatibilidad-uno--nano)
- [Calibración](#calibración)
- [Funcionamiento del algoritmo](#funcionamiento-del-algoritmo)
- [Conceptos clave](#conceptos-clave)
- [Instrucciones de uso](#instrucciones-de-uso)
- [Estructura del repositorio](#estructura-del-repositorio)
- [Documentación complementaria](#documentación-complementaria)
- [Protocolo de pruebas](#protocolo-de-pruebas)
- [Problemas conocidos y limitaciones](#problemas-conocidos-y-limitaciones)
- [Desafío Quasar](#desafío-quasar)
- [Roadmap](#roadmap-de-futuras-versiones)
- [Créditos y licencias](#créditos-y-licencias)

---

## Descripción general

COBOT-DOG MK-I pertenece al ecosistema tecnológico **QuasarPunk**, una iniciativa orientada a la robótica, la electrónica experimental, la programación, la cultura maker y la democratización del conocimiento tecnológico.

El robot fue concebido para una muestra educativa de fin de año y para enseñar robótica inicial mediante un ciclo completo y comprensible:

1. **Percepción:** el sensor HC-SR04 estima la distancia a un objeto frente al robot.
2. **Decisión:** Arduino UNO compara esa lectura con umbrales programados.
3. **Acción:** el controlador PCA9685 genera señales PWM que posicionan cuatro servomotores SG90.

El nombre *cobot* se usa aquí como identificador educativo. **No se trata de un robot colaborativo industrial certificado** ni de un dispositivo de seguridad.

## Configuraciones disponibles

La v1.1 documenta dos formas de construir el mismo robot. La configuración original se conserva íntegramente como alternativa válida; la configuración unificada es una propuesta técnica, no un resultado validado.

| Aspecto | Configuración A — Diseño original | Configuración B — Alimentación unificada |
|---|---|---|
| Microcontrolador | Arduino UNO R3 | Arduino Nano clásico, ATmega328P, lógica de 5 V |
| Alimentación | USB para la lógica; fuente externa de 5 V / 3 A para servos | Una única fuente regulada de 5 V / 3 A para todos los componentes |
| Distribución | Dos sistemas con masa común y positivos separados | Ramificaciones independientes en paralelo |
| Consumo de los servos | No atraviesa el UNO | No atraviesa el Nano ni una protoboard convencional |
| Capacitores | 1000 µF / 16 V en `V+`–`GND` | 1000 µF / 16 V en `V+`–`GND`; 470 µF / 16 V opcional cerca del Nano |
| Espacio de la electrónica | Mayor | Reducido |
| Cable USB en funcionamiento | Necesario para la lógica | No necesario después de programar |
| Firmware | `COBOT_DOG.ino` original | Mismo sketch, sin cambios funcionales previstos |
| Estado | Alternativa original documentada | Propuesta pendiente de validación experimental |

La configuración B facilita futuras versiones con alimentación portátil y permite enseñar distribución eléctrica en paralelo. Los planos, fotografías y documentos originales siguen correspondiendo a la configuración A.

## Estado actual del desarrollo

| Aspecto | Estado | Evidencia disponible |
|---|---|---|
| Diseño mecánico | Documentado | STL y archivos 3MF del kit original |
| Configuración A (UNO) | Conservada íntegramente | [Conexiones UNO](docs/conexiones.md) y materiales originales |
| Configuración B (Nano) | Propuesta documental | [Conectores Nano](docs/conexiones-arduino-nano.md) y [alimentación](docs/alimentacion-electrica.md) |
| Firmware | Conservado sin cambios funcionales | `firmware/COBOT_DOG/COBOT_DOG.ino` |
| Compatibilidad UNO / Nano | Revisada documentalmente | Pines, dirección I2C, PWM, bibliotecas y algoritmos conservados |
| Documentación técnica | Revisada y ampliada | Manual técnico, guías de v1.1 y documentos de este repositorio |
| Compilación del firmware | **No verificada** | No se disponía de Arduino CLI ni del toolchain en el entorno de trabajo |
| Validación en hardware | **Pendiente** | No hay registros experimentales de marcha, distancia, estabilidad ni alimentación unificada |
| Licencia del repositorio | **Pendiente** | No se encontró un archivo `LICENSE` confirmado |

El valor inicial de `SOLO_CALIBRAR` en el firmware es `true`: al cargarlo, el robot permanece detenido a la espera de calibración.

## Objetivos educativos

- Comprender la diferencia entre **sensor** y **actuador**.
- Introducir el protocolo **I2C** mediante el bus SDA/SCL.
- Interpretar señales **PWM** y su relación con la posición de un servo.
- Aprender a separar la **alimentación lógica** de la **alimentación de potencia**.
- Aplicar el ciclo **percepción → decisión → acción**.
- Practicar funciones, condicionales, constantes y calibración.

## Características principales

- Cuatro patas con **un grado de libertad por pata**.
- Control PWM de 16 canales mediante PCA9685; se usan los canales 0 a 3.
- Sensor ultrasónico frontal HC-SR04 con detección de eco perdido.
- Patrón de marcha diagonal alternado, **experimental**.
- Animación de saludo con las patas delanteras al detectar un obstáculo.
- Histéresis: parada por debajo de 20 cm y reanudación a partir de 25 cm.
- Estructura impresa en 3D: chasis, tapa y un diseño de pata repetido cuatro veces.

## Arquitectura del sistema

### Configuración A — Arduino UNO con dos sistemas de alimentación

```mermaid
flowchart LR
    S[HC-SR04] -->|TRIG D4 / ECHO D5| A[Arduino UNO]
    A -->|I2C: SDA A4 / SCL A5| P[PCA9685]
    P -->|PWM canal 0| F[Servo delantero izq.]
    P -->|PWM canal 1| R[Servo delantero der.]
    P -->|PWM canal 2| B[Servo trasero izq.]
    P -->|PWM canal 3| T[Servo trasero der.]
    U[USB] -->|5 V lógica| A
    E[Fuente 5 V / 3 A] -->|V+ y GND| P
    A ---|GND común| E
```

El Arduino no genera directamente los pulsos de los servos: envía órdenes al PCA9685 por I2C. El PCA9685 se encarga de mantener las señales PWM.

### Configuración B — Arduino Nano con fuente única

El Nano conserva el mismo esquema percepción → decisión → acción y las mismas señales I2C y PWM. La diferencia está en la alimentación: una sola fuente regulada de 5 V / 3 A se reparte en ramas independientes hacia el Nano, el PCA9685 y el sensor, mientras que la rama de potencia alimenta los servos sin atravesar el microcontrolador. El diagrama funcional, con alimentación, comunicación y masa común diferenciadas, está en [alimentacion-electrica.md](docs/alimentacion-electrica.md#diagrama-funcional).

## Materiales (Bill of Materials)

| Cantidad | Componente | Función | Uso | Estado en el repositorio |
|---:|---|---|---|---|
| 1 | Arduino UNO R3 | Procesamiento, lectura del sensor y decisión | Configuración A | Documentado |
| 1 | Arduino Nano clásico ATmega328P de 5 V | Procesamiento, lectura del sensor y decisión | Configuración B | Propuesto; pendiente de validación |
| 1 | PCA9685 de 16 canales | Generación de PWM para los servos | A y B | Documentado |
| 4 | Servomotor SG90 | Actuadores de las patas | A y B | Documentado |
| 1 | Sensor HC-SR04 | Medición ultrasónica de distancia | A y B | Documentado |
| 1 | Fuente regulada de 5 V CC / 3 A | Servos en A; toda la electrónica en B | A y B | Documentada; suficiencia en B pendiente de medir |
| 1 | Capacitor electrolítico de 1000 µF / 16 V | Amortiguación de transitorios en `V+`–`GND` | A y B | Recomendado en el manual |
| 1 | Capacitor electrolítico de 470 µF / 16 V | Amortiguación cerca del Nano, entre `5V` y `GND` | Solo B, opcional | Propuesto |
| 1 + 4 | Chasis, tapa y patas impresas en 3D | Estructura mecánica | A y B | STL disponibles |
| 1 | Cable USB | Programación; alimentación lógica solo en A | A y B | Documentado |
| Varios | Regleta o ramificaciones y conductores de sección adecuada | Distribución paralela sin atravesar el Nano | Especialmente B | Propuesto |
| Varios | Cables, tornillos de 2 mm y conectores | Montaje | A y B | Documentado |

## Conexiones eléctricas

### Configuración A — Arduino UNO

Resumen; la referencia completa está en [conexiones.md](docs/conexiones.md).

| Arduino UNO | Destino | Señal |
|---|---|---|
| 5 V | PCA9685 VCC | Alimentación lógica |
| GND | PCA9685 GND | Masa común |
| A4 | PCA9685 SDA | Datos I2C |
| A5 | PCA9685 SCL | Reloj I2C |
| GND | PCA9685 OE | Habilita salidas (activo en nivel bajo) |
| D4 | HC-SR04 TRIG | Disparo ultrasónico |
| D5 | HC-SR04 ECHO | Retorno ultrasónico |
| 5 V | HC-SR04 VCC | Alimentación lógica del sensor |
| GND | HC-SR04 GND | Masa común |

| Fuente externa | PCA9685 | Servos |
|---|---|---|
| +5 V | V+ | Rojo |
| 0 V / GND | GND | Marrón |
| — | Canales 0–3 | Naranja / señal PWM |

> En la Configuración A, **VCC es la lógica del módulo y V+ es la potencia de los servos**: los positivos no se unen y solo se comparte `GND`. Verifica siempre la serigrafía de tu placa y el color de los cables del fabricante.

### Configuración B — Arduino Nano

Fuente regulada única de 5 V / 3 A, distribuida en ramas independientes:

| Fuente externa | Destino |
|---|---|
| +5 V | Pin `5V` del Arduino Nano |
| +5 V | Bornera `V+` del PCA9685 |
| GND | `GND` del Arduino Nano |
| GND | Bornera `GND` del PCA9685 |

Además, la rama lógica de 5 V alimenta `VCC` del PCA9685 y `VCC` del HC-SR04.

| Arduino Nano | PCA9685 |
|---|---|
| A4 | SDA |
| A5 | SCL |
| 5V | VCC |
| GND | GND |
| GND | OE (si se utiliza) |

| Arduino Nano | HC-SR04 |
|---|---|
| 5V | VCC |
| D4 | TRIG |
| D5 | ECHO |
| GND | GND |

| Canal PCA9685 | Servomotor |
|---:|---|
| 0 | Pata delantera izquierda |
| 1 | Pata delantera derecha |
| 2 | Pata trasera izquierda |
| 3 | Pata trasera derecha |

Dirección I2C: `0x40`. Frecuencia PWM: 50 Hz. Cada servo usa marrón a `GND`, rojo a `V+` y naranja a la señal PWM, sujeto a verificación de serigrafía y conectores reales. No conectar la fuente al pin `VIN` del Nano. La corriente de los servos no debe atravesar el Nano ni una protoboard convencional. Tablas completas y diagrama funcional en [conexiones-arduino-nano.md](docs/conexiones-arduino-nano.md) y [alimentacion-electrica.md](docs/alimentacion-electrica.md).

## Alimentación y seguridad

**Configuración A:** Arduino se alimenta por USB y entrega 5 V a la lógica del PCA9685 y del HC-SR04; la fuente externa alimenta exclusivamente `V+` del PCA9685. Apaga primero la alimentación de motores y después el USB.

**Configuración B:** una única fuente regulada de 5 V / 3 A alimenta todos los componentes mediante ramificaciones independientes. Utilizar el pin `5V` del Nano, **nunca `VIN`**. No hacer circular la corriente de los servos por el Nano ni por una protoboard convencional. Antes de programar por USB, aislar la alimentación externa del Nano y la rama de potencia de los servos para evitar retroalimentaciones o alimentar accidentalmente los motores desde el USB.

Normas comunes y específicas de la v1.1:

- El capacitor principal de 1000 µF / 16 V se instala **en paralelo** entre `V+` y `GND`, positivo a `V+` y negativo a `GND`, lo más cerca posible de la bornera. El capacitor opcional de 470 µF / 16 V se conecta entre `5V` y `GND` del Nano.
- Los capacitores amortiguan perturbaciones transitorias, pero no sustituyen una fuente con suficiente capacidad de corriente.
- Utilizar exclusivamente una fuente de 5 V regulados en la configuración B; respetar la polaridad electrolítica y mantener una masa común entre todos los componentes.
- Utilizar cables adecuados para la corriente de los servomotores; realizar todas las conexiones con la alimentación desconectada.
- No asumir que todas las variantes de Nano trabajan a 5 V: verificar que sea un Nano clásico ATmega328P.
- La fuente de 3 A es un punto de partida, no una garantía: su suficiencia depende del consumo real de los cuatro SG90 bajo carga. Si aparecen caídas de tensión, sobrecarga o reinicios, considerar una fuente regulada de 5 V / 5 A.
- No forces el eje de un servo energizado. Detén la prueba ante zumbido persistente, calentamiento o caídas de tensión.
- El robot no es autónomo: las configuraciones documentadas mantienen cables de alimentación o programación.

## Impresión 3D y montaje

| Archivo | Copias | Función identificada |
|---|---:|---|
| [main_body.stl](hardware/stl/main_body.stl) | 1 | Chasis principal |
| [cover.stl](hardware/stl/cover.stl) | 1 | Tapa / cubierta |
| [leg.stl](hardware/stl/leg.stl) | 4 | Pata; el 3MF del kit incluye cuatro instancias |

- [cobot_kit.3mf](hardware/models/cobot_kit.3mf): proyecto con chasis, tapa y cuatro patas.
- [Cobot_Pata01-Propio.3mf](hardware/models/Cobot_Pata01-Propio.3mf): pata propia con configuración de corte guardada.

La guía [impresión 3D](docs/impresion-3d.md) distingue los parámetros realmente guardados en los 3MF de las sugerencias no validadas. El orden de ensamblaje está en [montaje.md](docs/montaje.md), que incluye la verificación específica de la Configuración B. Las piezas impresas y los planos originales no cambian entre configuraciones.

## Firmware e instalación

1. Instala Arduino IDE.
2. Instala **Adafruit PWM Servo Driver Library** y su dependencia **Adafruit BusIO** desde el gestor de bibliotecas.
3. Abre `firmware/COBOT_DOG/COBOT_DOG.ino`. La carpeta y el archivo `.ino` comparten nombre, como exige Arduino IDE.
4. Para la Configuración A, selecciona **Arduino Uno**. Para la B, selecciona **Arduino Nano**, procesador **ATmega328P** y el puerto correspondiente; si falla la carga en una placa antigua o clonada, prueba **ATmega328P (Old Bootloader)**.
5. En la Configuración B, desconecta la fuente externa y aísla la rama del Nano y la rama de potencia de los servos antes de conectar el USB.
6. Verifica el cableado con todo apagado y carga el sketch con `SOLO_CALIBRAR = true`.
7. Solo después de calibrar, cambia el valor a `false` y vuelve a cargar.

El firmware original se conserva sin modificaciones funcionales y no se duplica para la variante Nano. Los detalles están en [funcionamiento.md](docs/funcionamiento.md) y en [comparativa-uno-nano.md](docs/comparativa-uno-nano.md).

## Compatibilidad UNO / Nano

El sketch conservado utiliza los mismos recursos en ambas placas: `A4`/`A5` para I2C, `D4`/`D5` para el HC-SR04, dirección `0x40`, canales 0–3, PWM a 50 Hz, bibliotecas Adafruit y los algoritmos de marcha y detección de obstáculos. En principio no es necesario modificar el código.

Esta compatibilidad se ha revisado documentalmente. La compilación para UNO y Nano y la operación física en Nano están pendientes de verificación; Arduino CLI no estaba disponible en el entorno de preparación de esta revisión.

## Calibración

Con las patas desacopladas de los ejes:

1. Alimenta el sistema y confirma que los cuatro ejes adoptan su posición central nominal.
2. Apaga, monta las patas en posición neutra y suspende el robot.
3. Prueba un servo por vez con amplitudes pequeñas.
4. Ajusta `centro[i]` si una pata no queda centrada.
5. Cambia `sentido[i]` a `-1` si una pata gira en dirección contraria.
6. Reduce la amplitud si aparecen roces o bloqueos.
7. Cambia `SOLO_CALIBRAR` a `false` y repite la prueba suspendido antes de colocarlo en el suelo.

Procedimiento completo y verificación I2C en [calibracion.md](docs/calibracion.md).

## Funcionamiento del algoritmo

| Situación | Acción implementada |
|---|---|
| `SOLO_CALIBRAR = true` | El bucle principal no mueve los servos |
| Sin eco (`distancia == 0`) | Postura neutra y espera de 300 ms |
| Obstáculo a menos de 20 cm | Detención y saludo una sola vez |
| Obstáculo entre 20 y 25 cm tras saludar | Detención sin repetir el saludo |
| Distancia igual o mayor a 25 cm | Reanudación de la marcha |

La marcha alterna dos poses diagonales. Cada pata tiene un solo grado de libertad, por lo que el patrón puede generar balanceo o deslizamiento en lugar de avance. Depende de geometría, orientación, fricción y reparto de masa. Durante `caminar()` y `jugar()` se usan `delay()`, por lo que **no se mide distancia mientras se ejecutan esas animaciones**.

```mermaid
stateDiagram-v2
    [*] --> Inicio
    Inicio --> Espera: SOLO_CALIBRAR true
    Espera --> Medir: SOLO_CALIBRAR false
    Medir --> SinEco: distancia cero
    SinEco --> Medir
    Medir --> Saludar: menor a 20 cm
    Saludar --> Bloqueado
    Bloqueado --> Medir: igual o mayor a 25 cm
    Bloqueado --> Bloqueado: entre 20 y 25 cm
    Medir --> Caminar: igual o mayor a 25 cm
    Caminar --> Medir
```

## Conceptos clave

| Concepto | Explicación accesible |
|---|---|
| Sensor y actuador | El sensor entrega información al sistema; el actuador transforma una orden en movimiento. Aquí el HC-SR04 es sensor y los SG90 son actuadores. |
| Sistema embebido | Computadora pequeña dedicada a una tarea concreta. El Arduino UNO ejecuta un programa permanente que lee, decide y actúa. |
| I2C | Bus de dos señales, `SDA` y `SCL`, que permite al Arduino hablar con el PCA9685 usando una dirección, en este caso `0x40`. |
| PWM | Modulación por ancho de pulso. El servo no responde a un nivel de tensión continuo, sino al ancho de un pulso repetido unas 50 veces por segundo. |
| Servomotor | Motor con engranajes y electrónica interna que mantiene una posición angular según el pulso recibido. |
| Alimentación eléctrica | La lógica y la potencia cumplen funciones distintas. Separarlas evita que los picos de corriente de los servos reinicien el Arduino. |
| Ultrasonido | El sensor emite un pulso sonoro y mide el tiempo hasta el eco. La distancia se estima como `tiempo × 0,0343 / 2`. |
| Grado de libertad | Cada eje independiente que puede moverse. Cada pata de este robot tiene uno. |
| Locomoción robótica | Forma de desplazarse coordinando apoyos y movimientos. El patrón diagonal es una aproximación experimental. |
| Ciclo percepción-decisión-acción | El robot mide, compara con umbrales y mueve los servos en consecuencia. |
| Programación modular | Dividir el programa en funciones pequeñas, como `leerDistancia()` o `caminar()`, para facilitar la comprensión y las pruebas. |
| Condicionales y funciones | Los condicionales eligen acciones según la distancia; las funciones agrupan operaciones reutilizables. |
| Calibración y experimentación | Ajustar los parámetros al hardware real y registrar qué cambia después de cada modificación. |

## Instrucciones de uso

1. Coloca una superficie reflectante delante del sensor, dentro de su alcance.
2. En la Configuración A, enciende primero la lógica y después la fuente de servos; en la B, programa con las ramas externas aisladas, desconecta el USB y restablece la fuente única.
3. Abre el monitor serie a 9600 baudios para observar las lecturas.
4. Comprueba el centrado sin carga y luego con el robot suspendido.
5. Apoya el robot sobre una superficie plana, lejos de bordes.
6. Acércale un objeto y observa parada, saludo y reanudación a 25 cm.
7. Finaliza apagando primero la potencia de motores en la Configuración A; en la B, desconecta la fuente única antes de manipular el cableado.
8. Registra resultados en [protocolo-pruebas.md](docs/protocolo-pruebas.md) y las incidencias en [troubleshooting.md](docs/troubleshooting.md).

## Estructura del repositorio

```text
COBOT-DOG-MK-I/
├── README.md
├── CHANGELOG.md
├── CONTRIBUTING.md
├── .gitignore
├── firmware/
│   └── COBOT_DOG/
│       └── COBOT_DOG.ino
├── hardware/
│   ├── stl/
│   │   ├── cover.stl
│   │   ├── leg.stl
│   │   └── main_body.stl
│   └── models/
│       ├── cobot_kit.3mf
│       └── Cobot_Pata01-Propio.3mf
├── docs/
│   ├── conexiones.md
│   ├── conexiones-arduino-nano.md
│   ├── alimentacion-electrica.md
│   ├── comparativa-uno-nano.md
│   ├── protocolo-pruebas.md
│   ├── montaje.md
│   ├── impresion-3d.md
│   ├── calibracion.md
│   ├── funcionamiento.md
│   ├── troubleshooting.md
│   ├── desafio-quasar.md
│   └── manual/
└── assets/
    └── images/
```

## Documentación complementaria

- [Conexiones eléctricas — UNO](docs/conexiones.md)
- [Conexiones para Arduino Nano](docs/conexiones-arduino-nano.md)
- [Alimentación eléctrica y diagrama funcional](docs/alimentacion-electrica.md)
- [Comparativa UNO / Nano](docs/comparativa-uno-nano.md)
- [Impresión 3D](docs/impresion-3d.md)
- [Montaje y verificación](docs/montaje.md)
- [Calibración y diagnóstico](docs/calibracion.md)
- [Firmware y programación](docs/funcionamiento.md)
- [Solución de problemas](docs/troubleshooting.md)
- [Protocolo de pruebas](docs/protocolo-pruebas.md)
- [Desafío Quasar](docs/desafio-quasar.md)
- [Índice de materiales originales](docs/manual/INDICE.md)
- [Manual técnico original (PDF)](<docs/manual/COBOT-DOG_Manual_tecnico%20PDF.pdf>)
- [Guía de montaje original (PDF)](<docs/manual/COBOT_%20learn%20robotics%20through%203d%20printing.pdf>)
- [README original](docs/manual/README_original.md)

## Protocolo de pruebas

La validación de la Configuración B debe registrarse con celdas vacías hasta disponer de datos reales: tensión sin carga, tensión durante el movimiento de los servos, funcionamiento individual y simultáneo, lecturas del HC-SR04, posibles reinicios del Nano, estabilidad de la locomoción, temperatura y comportamiento de la fuente, y resultado general.

Se distinguen tres niveles: **revisión documental**, **compilación** y **validación física**. La ficha completa está en [protocolo-pruebas.md](docs/protocolo-pruebas.md). Ninguno de esos niveles se presenta como completado en esta v1.1.

## Problemas conocidos y limitaciones

- No hay evidencia de compilación ni de pruebas físicas; el estado es documental, incluida la configuración B.
- El firmware conservado en `docs/manual/COBOT-DOG_historico.zip` es una variante anterior e **incompatible en detalle** con el actual: usa ángulos absolutos, `writeMicroseconds()` y un límite de 60–120°.
- El README original afirmaba un límite efectivo de 60–120°, pero el firmware actual limita el ángulo a 0–180° y lo convierte a cuentas PWM 110–490. La documentación actual sigue al código conservado.
- El anexo de código del manual técnico está marcado como «1/2» y no incluye la segunda parte; el sketch completo está en `firmware/`.
- Cada pata tiene un solo grado de libertad. No se garantiza avance estable.
- El sensor frontal no detecta desniveles ni obstáculos laterales.
- `delay()` bloquea la medición durante las animaciones.
- La Configuración A depende de USB y de una fuente externa. La B elimina el USB durante el funcionamiento, pero sigue conectada a una fuente externa; no existe autonomía portátil.
- La suficiencia de la fuente de 5 V / 3 A en la Configuración B depende del consumo real de los cuatro SG90 bajo carga y no ha sido medida.
- No se asume que todas las variantes de Nano tengan lógica de 5 V; la propuesta exige un Nano clásico ATmega328P.
- No existe un plano físico propio para la variante Nano: los planos y fotografías disponibles corresponden a la Configuración A.
- La compatibilidad del firmware con Nano se ha verificado solo documentalmente; no hay registro de compilación ni de carga.
- No se encontró una licencia confirmada para el repositorio. Los metadatos del 3MF original declaran `BY-NC-ND` y deben revisarse antes de redistribuir.

## Desafío Quasar

Ejercicios propuestos, **no funcionalidades implementadas**:

1. Cambiar el umbral de obstáculo y registrar cuándo se detiene el robot.
2. Modificar la duración de cada fase de la marcha.
3. Cambiar el número de saludos.
4. Agregar un buzzer y documentar el patrón sonoro.
5. Implementar reversa y giros.
6. Sustituir `delay()` por una máquina de estados no bloqueante.
7. Diseñar patas con más grados de libertad.

Detalles en [desafio-quasar.md](docs/desafio-quasar.md).

## Roadmap de futuras versiones

| Propuesta | Estado |
|---|---|
| Buzzer y efectos sonoros | Propuesta |
| Nuevos comportamientos interactivos | Propuesta |
| Locomoción en reversa | Propuesta |
| Cambios de dirección | Propuesta |
| Control inalámbrico | Propuesta |
| Alimentación portátil protegida | Propuesta |
| Patas con mayores grados de libertad | Propuesta |
| Validación eléctrica de la Configuración B | Pendiente prioritaria |
| Registro experimental y validación física | Pendiente prioritaria |

## Créditos y licencias

- **Ecosistema:** QuasarPunk.
- **Manual técnico:** Viedma Digital, revisión 1.0, 25 de noviembre de 2026, según el propio documento.
- **Diseño y guía originales:** los metadatos de `cobot_kit.3mf` identifican a LucaDilo como diseñador, con licencia declarada `BY-NC-ND`. La guía incluida atribuye el código original a Luca Dilo, 03/07/2024.
- **Firmware adaptado:** el README original indica que el código fue adaptado de un ejemplo proporcionado por el docente; no se dispone de una atribución más precisa.
- **Licencia del repositorio:** pendiente de definir. No se asigna ninguna licencia sin confirmación. Antes de publicar, revisa las condiciones de redistribución de los archivos 3D y de terceros.
