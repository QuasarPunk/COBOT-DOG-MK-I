# Contribuir a COBOT-DOG MK-I

Gracias por ayudar a mejorar este proyecto educativo. Las contribuciones deben ser comprensibles para estudiantes y verificables por docentes.

## Principios

- Español claro: término técnico seguido de explicación accesible cuando aporte.
- No inventar resultados experimentales, dimensiones, autores ni funcionalidades.
- Distinguir siempre entre revisión documental, compilación y validación en hardware real.
- Mantener la convención de Arduino IDE: el `.ino` principal se llama igual que su carpeta.
- No publicar credenciales, datos personales ni rutas absolutas del equipo local.

## Cambios permitidos

- Correcciones de redacción y enlaces relativos.
- Ampliación de la documentación técnica y pedagógica.
- Registro de pruebas reales, con fecha, hardware, resultados y observaciones.
- Propuestas de mejora del firmware en documentos separados.

## Cambios que requieren autorización previa

- Modificaciones funcionales del firmware original.
- Sustitución o eliminación de materiales originales.
- Cambio de licencia.
- Publicación remota o creación de commits sin solicitud explícita.

## Flujo sugerido

1. Abre un issue describiendo el problema o la mejora.
2. Relaciona el cambio con una sección concreta de la documentación o del firmware.
3. Usa ramas descriptivas, por ejemplo `docs/conexiones-hc-sr04`.
4. Verifica enlaces relativos y tablas Markdown antes de proponer el cambio.
5. Si modificas código, indica expresamente qué pruebas realizaste y cuáles no.

## Formato de los informes de prueba

| Campo | Contenido esperado |
|---|---|
| Fecha | Día de la prueba |
| Hardware | Placa, controlador, servos y fuente utilizados |
| Procedimiento | Pasos reproducibles |
| Resultado | Observación medible o conducta observada |
| Limitaciones | Lo que no pudo verificarse |

## Estilo de commit

Usa mensajes cortos en español con prefijo:

- `docs:` documentación.
- `fix:` corrección de enlaces o redacción.
- `test:` registro de pruebas.
- `hw:` materiales mecánicos o eléctricos.
