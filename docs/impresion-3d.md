# Impresión 3D

## Archivos disponibles

| Archivo | Copias necesarias | Función identificada | Evidencia |
|---|---:|---|---|
| [main_body.stl](../hardware/stl/main_body.stl) | 1 | Chasis principal | Nombre del archivo y proyecto 3MF asociado |
| [cover.stl](../hardware/stl/cover.stl) | 1 | Tapa o cubierta | Nombre del archivo y proyecto 3MF asociado |
| [leg.stl](../hardware/stl/leg.stl) | 4 | Pata | El 3MF del kit contiene cuatro instancias de `leg.stl` |
| [cobot_kit.3mf](../hardware/models/cobot_kit.3mf) | — | Proyecto de impresión del kit | Metadatos internos |
| [Cobot_Pata01-Propio.3mf](../hardware/models/Cobot_Pata01-Propio.3mf) | — | Variante propia de una pata | Metadatos internos, creado el 2026-11-07 |

Los STL son binarios y tienen cabecera `MW 1.0 523448 US`, coherente con el identificador de modelo `523448` presente en los metadatos del 3MF original.

## Información verificable de los 3MF

`cobot_kit.3mf` declara:

- Título: `COBOT: Four servo legs and distance sensor robot`.
- Diseñador: `LucaDilo`.
- Licencia declarada: `BY-NC-ND`.
- Fecha de creación: 2025-01-27.
- Aplicación: BambuStudio 01.10.01.50.
- Piezas: `main_body.stl`, `cover.stl` y cuatro copias de `leg.stl`.

`Cobot_Pata01-Propio.3mf` declara:

- Título: `Cobot_Pata01-Propio`.
- Fecha de creación y modificación: 2026-11-07.
- Aplicación: PrusaSlicer 2.9.4.
- Material: PLA.
- Diámetro de boquilla: 0,4 mm.
- Altura de capa: 0,18 mm.
- Relleno: 15 % en patrón gyroid.
- Perímetros: 3.
- Primera capa: 0,25 mm.
- Temperatura de boquilla configurada: 200 °C.

Estos son **parámetros guardados en el archivo**, no resultados validados en una impresora concreta. La temperatura de cama aparece sin valor útil en la configuración; debe ajustarse según el material y la impresora.

## Recomendaciones como sugerencias, no como valores validados

- Verificar que la pata no roce el chasis antes de fijarla al servo.
- Revisar rebabas y orificios de tornillería antes del montaje.
- Mantener la orientación de impresión del proyecto 3MF original si se quiere conservar la resistencia prevista.
- Empezar con una sola pata y comprobar el ajuste del eje del servo antes de imprimir las cuatro.
- Registrar material, boquilla, capa, relleno y resultado de cada impresión.

## Condiciones de redistribución

La licencia `BY-NC-ND` declarada en los metadatos del 3MF original puede limitar la redistribución de versiones modificadas. Conserva la atribución a LucaDilo y revisa las condiciones antes de publicar los archivos o derivados. La licencia del repositorio sigue pendiente.
