# Desafío Quasar

Ejercicios progresivos para aprender modificando COBOT-DOG MK-I. **Todas las actividades de esta página son propuestas: no están implementadas en el firmware conservado.**

La dinámica es siempre la misma:

1. Cambiar **una sola** variable o función.
2. Predecir qué ocurrirá antes de cargar el sketch.
3. Probar con el robot suspendido.
4. Registrar observaciones y diferencias.
5. Volver al valor original si aparece un comportamiento inseguro.

## Nivel 1 — Observar

| Ejercicio | Consigna |
|---|---|
| Leer el monitor serie | Identificar las lecturas de distancia y el momento del saludo |
| Medir umbrales | Acercar un objeto y anotar a qué distancia se detiene |
| Dibujar el ciclo | Representar percepción, decisión y acción con flechas |

## Nivel 2 — Modificar parámetros

| Ejercicio | Parámetro | Pregunta guía |
|---|---|---|
| Cambiar el umbral | `distanciaObstaculo` | ¿A qué distancia se detiene ahora? |
| Ajustar la reanudación | `distanciaLibre` | ¿Qué ocurre si se acerca demasiado al primer umbral? |
| Variar la marcha | `delay()` en `caminar()` | ¿Cómo cambia el ritmo? |
| Contar saludos | Bucle en `jugar()` | ¿Cuántas repeticiones realiza? |
| Reducir amplitudes | Poses en `caminar()` | ¿Disminuyen los roces? |

## Nivel 3 — Comprender el código

| Ejercicio | Consigna |
|---|---|
| Centro y sentido | Explicar la diferencia entre `centro[i]` y `sentido[i]` |
| Ángulo versus cuenta | Explicar por qué `map()` convierte 0–180° en 110–490 cuentas |
| Histéresis | Explicar por qué hay dos distancias distintas |
| Bloqueo | Explicar para qué sirve `bloqueado` |
| Wire y PCA9685 | Explicar por qué no se usa `Servo.h` |

## Nivel 4 — Ampliaciones propuestas

- Buzzer y efectos sonoros para avisar de un obstáculo.
- Marcha en reversa.
- Cambios de dirección mediante giros diferenciales.
- Control inalámbrico.
- Alimentación portátil con protección y supervisión.
- Patas con más de un grado de libertad.
- Sustituir `delay()` por una máquina de estados no bloqueante.

Estas ampliaciones requieren autorización antes de modificar el firmware principal.

## Nivel 5 — Investigación

1. Comparar el patrón de marcha actual con el código original de Luca Dilo incluido en la guía de montaje.
2. Investigar por qué un servo SG90 se mueve con pulsos de 50 Hz.
3. Medir consumo de la fuente en reposo y durante el movimiento, si se cuenta con instrumentación.
4. Proponer una ficha de ensayo reproducible para futuras versiones.

## Registro de desafío

| Nombre | Fecha | Cambio realizado | Predicción | Observación | Conclusión |
|---|---|---|---|---|---|
|  |  |  |  |  |  |
