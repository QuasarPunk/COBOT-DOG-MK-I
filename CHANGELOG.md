# Changelog

Todos los cambios relevantes de COBOT-DOG MK-I se registrarán aquí. El formato se inspira en *Keep a Changelog*.

## [v1.1] — Integración energética y miniaturización

Fecha: 29 de noviembre de 2026.

Estado: propuesta técnica pendiente de validación experimental de la configuración unificada.

### Agregado

- Arduino Nano clásico basado en ATmega328P con lógica de 5 V como alternativa al Arduino UNO.
- Diseño de alimentación externa unificada mediante una única fuente regulada de 5 V / 3 A.
- Distribución eléctrica en paralelo con ramificaciones independientes y masa común.
- Reducción del espacio requerido por el microcontrolador.
- Eliminación de la dependencia del cable USB durante el funcionamiento de la configuración Nano.
- Documentación del capacitor principal de 1000 µF / 16 V y del capacitor secundario opcional de 470 µF / 16 V.
- Guía de conexiones para Arduino Nano, guía de alimentación eléctrica, comparativa UNO / Nano y protocolo de pruebas.
- Diagrama funcional en Mermaid que diferencia alimentación, comunicación y masa común.
- Instrucciones de montaje, seguridad eléctrica, programación y diagnóstico para la configuración unificada.
- Registro de pruebas con celdas vacías: no se han inventado mediciones ni resultados.

### Cambiado

- README principal con una tabla comparativa de las dos configuraciones disponibles, materiales actualizados, conexiones Nano y enlaces relativos nuevos.
- `docs/conexiones.md` queda identificado como referencia exclusiva de la Configuración A con Arduino UNO.
- `docs/montaje.md` incorpora el procedimiento de montaje y verificación de la Configuración B.
- `docs/troubleshooting.md` incorpora diagnóstico eléctrico específico de la Configuración B.
- `docs/funcionamiento.md` y `docs/calibracion.md` incorporan las indicaciones de compatibilidad y programación para Nano.
- Lista de materiales actualizada sin modificar los archivos, fotografías, modelos STL ni documentos originales.
- Los planos originales continúan identificados con la configuración UNO; no se presentan como planos de la variante Nano.

### Compatibilidad del firmware

- Se conserva `firmware/COBOT_DOG/COBOT_DOG.ino` sin modificaciones funcionales.
- Se mantienen A4/A5 para I2C, D4/D5 para el HC-SR04, dirección `0x40`, canales 0–3, bibliotecas, frecuencia PWM de 50 Hz y algoritmos de movimiento y detección de obstáculos.
- La compatibilidad se ha revisado documentalmente; no se ha duplicado el firmware.

### Verificaciones

- Revisión documental de pines, parámetros y topologías: realizada.
- Compilación para Arduino UNO y Arduino Nano: **no verificada**; Arduino CLI no estaba disponible en el entorno de preparación.
- Validación física de la configuración unificada: **pendiente**.
- Se distingue explícitamente revisión documental, compilación y validación física.

### Notas

- La suficiencia de la fuente de 3 A depende del consumo real de los cuatro SG90 bajo carga; no se afirma que esté demostrada.
- Si las pruebas revelan caídas de tensión, sobrecarga o reinicios, debe considerarse una fuente regulada de 5 V / 5 A.
- La licencia del repositorio permanece pendiente de definición.

## 1.0 — MK-I

- Primera generación del robot cuadrúpedo educativo.
- Prototipo documentado para la muestra de fin de año de robótica inicial.
- Estado: revisión documental; pendiente de compilación verificada y ensayo físico.

### Revisión documental de noviembre de 2026

- Estructura profesional del repositorio: `firmware/`, `hardware/`, `docs/` y `assets/`.
- README principal con arquitectura, materiales, cableado, seguridad, uso y roadmap.
- Documentación técnica: conexiones, impresión 3D, montaje, calibración, firmware, diagnóstico y Desafío Quasar.
- `CONTRIBUTING.md` y `.gitignore`.
- Índice de materiales originales en `docs/manual/INDICE.md`.
- Reubicación de todos los materiales originales sin modificar su contenido binario.
- Reubicación del README original a `docs/manual/README_original.md` como referencia histórica.
- Reubicación del paquete histórico ZIP a `docs/manual/COBOT-DOG_historico.zip`.
- El firmware conservado en `firmware/COBOT_DOG/COBOT_DOG.ino` no se modificó.
