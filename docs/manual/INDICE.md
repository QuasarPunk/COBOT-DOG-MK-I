# Índice de materiales originales

Esta carpeta conserva los documentos y paquetes previos al trabajo de organización. Se mantienen como referencia histórica y no deben interpretarse como documentación vigente sin verificar.

| Archivo | Contenido | Relación con COBOT-DOG MK-I |
|---|---|---|
| [README_original.md](README_original.md) | README previo del proyecto | Vigente como antecedente; el README raíz lo reemplaza como entrada principal |
| [COBOT-DOG_Manual_tecnico PDF.pdf](<COBOT-DOG_Manual_tecnico%20PDF.pdf>) | Manual técnico, revisión 1.0, Viedma Digital, 25/11/2026 | Fuente principal de cableado, montaje y diagnóstico |
| [COBOT-DOG_Manual_tecnico PDF.docx](<COBOT-DOG_Manual_tecnico%20PDF.docx>) | Versión editable del manual técnico | Misma información que el PDF |
| [COBOT_%20learn%20robotics%20through%203d%20printing.pdf](<COBOT_%20learn%20robotics%20through%203d%20printing.pdf>) | Guía de montaje original de Luca Dilo | Fuente de orden de montaje, tornillería y código original con `Servo.h` |
| [COBOT-DOG_historico.zip](COBOT-DOG_historico.zip) | Paquete previo con README y firmware | El firmware incluye una variante anterior, no el sketch vigente |
| [COBOT Cuadrúpedo con Arduino.png](../../assets/images/COBOT%20Cuadrúpedo%20con%20Arduino.png) | Imagen del robot | Usada como imagen principal en el README |
| [Captura de pantalla 2026-11-18 115443.png](../../assets/images/Captura%20de%20pantalla%202026-11-18%20115443.png) | Captura incluida entre los materiales originales | Material complementario sin clasificación adicional |
| [SOCIAL_HUB_propuesta.md](SOCIAL_HUB_propuesta.md) | Propuesta de sistema de gestión de redes sociales | **No pertenece a COBOT-DOG**; estaba nombrado `Codigo_Cobot_Dog.md` |
| [Coop_11_24.pdf](Coop_11_24.pdf) | Tablero de indicadores de cooperativas de Río Negro | **No pertenece a COBOT-DOG**; se conserva sin uso documental |

## Inconsistencias registradas

- El README original indicaba un límite efectivo de 60–120°, pero el firmware vigente limita 0–180° y usa cuentas PWM 110–490.
- El firmware dentro del ZIP histórico es distinto del firmware vigente: usa ángulos absolutos, `writeMicroseconds()` y otra estructura de poses.
- El anexo de código del manual técnico dice «1/2» pero no incluye la segunda página; el sketch completo está en `firmware/COBOT_DOG/`.
- `SOCIAL_HUB_propuesta.md` y `Coop_11_24.pdf` parecen materiales ajenos al proyecto robot.
- No se encontró una licencia confirmada para el repositorio. El 3MF original declara `BY-NC-ND`.
