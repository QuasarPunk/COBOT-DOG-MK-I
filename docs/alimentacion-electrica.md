# Alimentación eléctrica

Esta guía describe la alimentación de las dos configuraciones documentadas de COBOT-DOG MK-I. Es una referencia de integración didáctica: **no es un esquema eléctrico certificado** ni sustituye la verificación con multímetro sobre el hardware real.

| Configuración | Microcontrolador | Alimentación | Estado documental |
|---|---|---|---|
| A — Diseño original | Arduino UNO | USB para la lógica; fuente externa de 5 V / 3 A para los servos | Alternativa original conservada |
| B — Alimentación unificada | Arduino Nano clásico de 5 V | Una única fuente regulada de 5 V / 3 A para todos los componentes | Propuesta técnica pendiente de validación experimental |

La configuración A mantiene sus planos y su documentación en [conexiones.md](conexiones.md). Los planos existentes corresponden al UNO y **no deben presentarse como planos de la variante Nano**.

## 1. Configuración A: dos sistemas, una sola referencia

- El Arduino UNO recibe 5 V por USB.
- La fuente externa regulada de 5 V alimenta `V+` del PCA9685.
- El pin `5V` del UNO alimenta `VCC` del PCA9685 y `VCC` del HC-SR04.
- Las masas de USB y de la fuente externa se unen para crear una referencia común.
- Los positivos de ambos sistemas permanecen separados.

En esta configuración, `VCC` y `V+` no se unen: son dominios distintos que solo comparten `GND`.

## 2. Configuración B: fuente única y ramas paralelas

La configuración B utiliza **una sola fuente externa regulada de 5 V / 3 A**. El hecho de que exista una única fuente no significa que toda la corriente deba circular por el mismo conductor ni por la placa del Arduino.

| Fuente externa | Destino | Rama |
|---|---|---|
| +5 V | Pin `5V` del Arduino Nano | Rama lógica del controlador |
| +5 V | Bornera `V+` del PCA9685 | Rama de potencia de los servos |
| +5 V | Pin `VCC` del PCA9685 | Rama lógica del controlador PWM |
| +5 V | `VCC` del HC-SR04 | Rama lógica del sensor |
| GND | `GND` del Arduino Nano | Masa común |
| GND | Bornera `GND` del PCA9685 | Masa común |
| GND | `GND` del HC-SR04 | Masa común |

La distribución debe realizarse mediante **ramificaciones independientes** desde la salida de la fuente o desde una regleta de distribución dimensionada para la corriente. La corriente de los servomotores **no debe atravesar el Arduino Nano ni una protoboard convencional**.

### Diagrama funcional

```mermaid
flowchart LR
    classDef power fill:#fff4e5,stroke:#b45309,stroke-width:2px
    classDef logic fill:#e0f2fe,stroke:#0369a1,stroke-width:2px
    classDef signal fill:#ede9fe,stroke:#6d28d9,stroke-width:2px,stroke-dasharray:5 5
    classDef ground fill:#f1f5f9,stroke:#475569,stroke-width:2px
    classDef actuator fill:#ecfdf5,stroke:#047857,stroke-width:2px

    F["Fuente externa regulada<br/>5 V / 3 A"]:::power
    D["Distribución en paralelo<br/>ramas independientes"]:::power
    N["Arduino Nano clásico<br/>ATmega328P · lógica 5 V"]:::logic
    P["PCA9685<br/>I2C 0x40 · PWM 50 Hz"]:::logic
    H["HC-SR04"]:::logic
    C1["1000 µF / 16 V<br/>V+ ↔ GND"]:::power
    C2["470 µF / 16 V opcional<br/>5 V Nano ↔ GND"]:::power
    G["Masa común · 0 V"]:::ground
    M["Rama de potencia de servos<br/>V+ / GND"]:::power
    S0["Canal 0<br/>Delantera izq."]:::actuator
    S1["Canal 1<br/>Delantera der."]:::actuator
    S2["Canal 2<br/>Trasera izq."]:::actuator
    S3["Canal 3<br/>Trasera der."]:::actuator

    F -->|+5 V| D
    D -->|rama 5 V del Nano| N
    D -->|VCC lógica| P
    D -->|V+ potencia| P
    D -->|5 V del sensor| H
    P -->|V+ / GND| M
    M -->|+5 V / GND| S0
    M -->|+5 V / GND| S1
    M -->|+5 V / GND| S2
    M -->|+5 V / GND| S3
    P -.->|PWM canal 0| S0
    P -.->|PWM canal 1| S1
    P -.->|PWM canal 2| S2
    P -.->|PWM canal 3| S3
    N -.->|I2C: A4 SDA / A5 SCL| P
    N -.->|TRIG D4| H
    H -.->|ECHO D5| N
    C1 ---|paralelo en V+ / GND| P
    C2 ---|paralelo en 5 V / GND| N
    F ---|GND| G
    G --- N
    G --- P
    G --- H
    G --- M
```

**Leyenda:** las líneas continuas etiquetadas con tensión son alimentación; las discontinuas son comunicación o señal; las líneas hacia `Masa común` son `GND`. El diagrama es funcional: no indica la posición física de los pines ni constituye un esquema certificado. Para las tablas exactas de pines, consulta [conexiones-arduino-nano.md](conexiones-arduino-nano.md).

## 3. VCC y V+: funciones distintas

| Terminal | Función | Configuración B |
|---|---|---|
| `VCC` | Alimenta la lógica interna del PCA9685 | Rama lógica de 5 V de la fuente única |
| `V+` | Alimenta los servomotores conectados a las salidas | Rama de potencia de 5 V de la fuente única |
| `GND` | Referencia común de lógica y potencia | Conectado a la masa de la fuente y de todos los módulos |

En la configuración B, `VCC` y `V+` reciben energía de la misma fuente regulada, pero **mediante ramas de alimentación adecuadas**. El objetivo es que los picos de corriente de los servos se atenúen en la rama de potencia y no perturben la lógica del Nano ni del PCA9685.

## 4. Capacitores de estabilización

| Capacitor | Configuración | Conexión exacta | Ubicación recomendada |
|---|---|---|---|
| Electrolítico de 1000 µF / 16 V | A y B | Positivo a `V+` del PCA9685; negativo a `GND` del PCA9685 | En paralelo, cerca de la entrada de alimentación de los servos |
| Electrolítico de 470 µF / 16 V | Solo B, opcional | Positivo a `5V` del Arduino Nano; negativo a `GND` del Arduino Nano | Cerca del Nano |

Los capacitores ayudan a amortiguar perturbaciones transitorias breves de la tensión. **No sustituyen una fuente con suficiente capacidad de corriente**, no corrigen cables delgados ni evitan reinicios causados por una distribución inadecuada. Nunca se colocan en serie ni entre pines de señal.

La suficiencia de la fuente de 3 A depende del consumo real de los cuatro SG90 bajo carga. Si las pruebas revelan caídas de tensión, sobrecarga o reinicios, debe considerarse una fuente regulada de 5 V / 5 A. No se afirma que esos síntomas estén presentes: deben medirse y registrarse primero.

## 5. Seguridad eléctrica

- Utilizar exclusivamente una fuente de **5 V regulados** para la configuración B.
- **No conectar la fuente de 5 V al pin `VIN` del Nano.** En la configuración B se usa el pin `5V`.
- No asumir que todas las variantes de Arduino Nano trabajan a 5 V; verificar que se trate de un Nano clásico basado en ATmega328P con lógica de 5 V.
- Respetar la polaridad de los capacitores electrolíticos: positivo a `+5 V`, negativo a `GND`.
- Mantener una masa común entre Nano, PCA9685, HC-SR04, fuente y servos.
- Utilizar conductores y conectores adecuados para la corriente de los servomotores.
- No hacer circular la corriente de potencia a través del Arduino ni de una protoboard convencional.
- Realizar todas las conexiones con la alimentación desconectada.
- Antes de programar por USB, **aislar la alimentación externa del Nano y la rama de potencia de los servos** para evitar retroalimentaciones o alimentar accidentalmente los motores desde el USB.
- En la configuración A, apagar primero la fuente de motores y después el USB; en la B, desconectar la fuente única antes de manipular el cableado.

No se dispone de mediciones físicas de esta propuesta. El protocolo para registrarlas está en [protocolo-pruebas.md](protocolo-pruebas.md).
