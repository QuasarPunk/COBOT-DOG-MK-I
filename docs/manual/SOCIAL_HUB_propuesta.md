# **SOCIAL HUB**

## **Sistema inteligente de gestión y automatización de redes sociales**

**Documento de proyecto — Versión 1.0**  
**Fecha de inicio:** 17 de noviembre de 2026  
**Estado:** Diseño y planificación  
**Enfoque:** Software libre, automatización, inteligencia artificial y autohospedaje.

---

# **1\. Resumen ejecutivo**

Social Hub es un proyecto destinado al desarrollo de un sistema centralizado e inteligente para gestionar, producir y distribuir contenido en múltiples plataformas de redes sociales.

Su propósito es reducir significativamente el tiempo y el esfuerzo necesarios para administrar la comunicación digital de diferentes iniciativas, proyectos y organizaciones.

El sistema permitirá que el usuario proporcione material en bruto —fotografías, videos, audios, enlaces, documentos o instrucciones— y que una infraestructura de automatización, apoyada en agentes de inteligencia artificial, se encargue de procesarlo y convertirlo en publicaciones adaptadas a las distintas plataformas.

Entre sus capacidades proyectadas se encuentran:

* Recepción centralizada de contenido.  
* Identificación automática del proyecto al que pertenece cada material.  
* Generación de textos, títulos, descripciones y hashtags.  
* Adaptación de publicaciones a diferentes redes sociales.  
* Procesamiento de imágenes y videos.  
* Generación automatizada de Reels, Shorts y otros formatos audiovisuales.  
* Programación y publicación de contenido.  
* Gestión de múltiples cuentas y perfiles editoriales.  
* Seguimiento de publicaciones y estadísticas.

El proyecto priorizará herramientas gratuitas, de código abierto y autohospedables, buscando reducir la dependencia de servicios comerciales y conservar el control sobre los datos, los procesos y la infraestructura.

# **2\. Fundamentación y necesidad**

La administración de redes sociales representa una carga de trabajo considerable cuando se desarrollan simultáneamente varias iniciativas.

Cada proyecto necesita producir contenido, redactar publicaciones, adaptar materiales a diferentes formatos, mantener una frecuencia de comunicación y gestionar distintas plataformas.

En este contexto, las tareas administrativas y repetitivas pueden consumir un tiempo que debería destinarse a las actividades centrales de cada iniciativa.

Social Hub surge como respuesta a esta necesidad.

La propuesta no consiste simplemente en utilizar un programador de publicaciones, sino en desarrollar una infraestructura que automatice progresivamente el ciclo completo de producción y distribución de contenido.

La incorporación de agentes de inteligencia artificial permitirá pasar de una administración manual a un modelo de comunicación asistida, donde el usuario conserva la dirección editorial y delega buena parte del trabajo operativo.

# **3\. Objetivos**

## **3.1. Objetivo general**

Desarrollar un sistema modular, inteligente y autohospedable que permita centralizar y automatizar la producción, administración y publicación de contenido en múltiples redes sociales y proyectos.

## **3.2. Objetivos específicos**

1. Centralizar la recepción de materiales y solicitudes de publicación.  
2. Automatizar la clasificación y organización de contenidos.  
3. Implementar agentes de IA con instrucciones editoriales específicas para cada proyecto.  
4. Generar publicaciones adaptadas a las características de cada plataforma.  
5. Automatizar la producción de videos cortos a partir de material audiovisual extenso.  
6. Integrar herramientas de programación y publicación mediante APIs oficiales.  
7. Incorporar un sistema de aprobación y supervisión humana.  
8. Facilitar la incorporación de nuevos proyectos, cuentas y plataformas.  
9. Registrar las actividades, los resultados y los errores del sistema.  
10. Minimizar los costos operativos y la dependencia de proveedores externos.

# **4\. Proyectos destinatarios**

La arquitectura deberá permitir administrar múltiples identidades editoriales desde una misma infraestructura.

Como primeros usuarios del sistema se contemplan:

### **4.1. Ecoaldea Lamat**

Identidad editorial: agroecología, permacultura, bioconstrucción, comunidad, educación ambiental, soberanía alimentaria y actividades territoriales.

Tipos de contenido:

* Registro de actividades y talleres.  
* Material del programa de radio y streaming: Radio Lamat.  
* Fotografías y videos de proyectos.  
* Material educativo y divulgativo.  
* Convocatorias y eventos.  
* Entrevistas y colaboraciones.  
* Difusión institucional.

### **4.2. QuasarPunk**

Identidad editorial: robótica, electrónica, programación, automatización, tecnología, educación y cultura maker.

Tipos de contenido:

* Tutoriales.  
* Experimentos y demostraciones.  
* Proyectos de robótica.  
* Videos educativos.  
* Reels y Shorts tecnológicos.  
* Difusión de cursos y recursos.

Cada proyecto tendrá su propia configuración editorial, identidad visual, tono de comunicación, cuentas vinculadas y criterios de publicación.

La arquitectura deberá permitir incorporar nuevas iniciativas sin reconstruir el sistema.

# **5\. Arquitectura general**

Social Hub se organizará en módulos independientes conectados mediante flujos de automatización.

La arquitectura conceptual será:

**Recepción de contenido → Clasificación → Agente de IA → Producción multimedia → Revisión → Programación → Publicación → Seguimiento.**

## **5.1. Recepción de contenidos**

Será el punto de entrada del sistema.

Se contemplan tres mecanismos complementarios:

* Bot de Telegram: permitirá enviar archivos, enlaces e instrucciones desde un teléfono o computadora.  
* Carpeta compartida: permitirá incorporar archivos directamente mediante un directorio vigilado.  
* Interfaz web: permitirá administrar contenidos, consultar publicaciones y controlar los procesos.

Cada material recibido deberá almacenarse, identificarse y registrarse antes de iniciar su procesamiento.

## **5.2. Motor de automatización**

Será el componente encargado de coordinar los diferentes procesos.

Herramienta propuesta: **n8n Community Edition**.

Responsabilidades:

* Recibir eventos y archivos.  
* Ejecutar flujos de trabajo.  
* Conectar servicios y APIs.  
* Coordinar agentes de IA.  
* Administrar condiciones y decisiones.  
* Controlar errores y reintentos.  
* Enviar notificaciones.  
* Registrar el estado de cada proceso.

n8n será el centro de coordinación, no necesariamente el lugar donde se ejecuten todos los procesos de inteligencia artificial o procesamiento audiovisual.

## **5.3. Agentes de inteligencia artificial**

Se desarrollará un agente principal denominado Social Manager.

Su función será interpretar las instrucciones del usuario, identificar el proyecto correspondiente y coordinar las herramientas necesarias.

Se contemplan agentes o perfiles especializados:

**Agente editorial:** redacta publicaciones, títulos, descripciones y hashtags.

**Agente multimedia:** analiza fotografías, videos y audios, y propone materiales derivados.

**Agente de distribución:** adapta los contenidos a cada plataforma y prepara su publicación.

**Agente de control:** verifica que los contenidos respeten las instrucciones editoriales y los criterios establecidos.

Cada proyecto contará con un perfil de instrucciones independiente.

Se estudiará la utilización de OpenCode durante el desarrollo y la integración de agentes mediante herramientas y protocolos como MCP.

## **5.4. Gestión de publicaciones**

Herramienta propuesta: **Postiz**.

Será el componente encargado de centralizar las cuentas, administrar publicaciones y programar su distribución.

Funciones esperadas:

* Administración de múltiples cuentas.  
* Calendario editorial.  
* Publicaciones programadas.  
* Gestión de contenidos multimedia.  
* Integración con APIs.  
* Consulta del estado de las publicaciones.

Se evaluará su edición autohospedada y su compatibilidad con las plataformas requeridas.

## **5.5. Procesamiento audiovisual**

Este módulo tendrá especial importancia para Radio Lamat y QuasarPunk.

Se investigarán e integrarán las siguientes herramientas:

**Whisper:** transcripción automática de audios y videos.

**Chopify / AutoClip:** detección de fragmentos interesantes y generación de clips cortos. Se realizará una evaluación comparativa antes de seleccionar una solución definitiva.

**FFmpeg:** edición, conversión, recorte, redimensionamiento y procesamiento de archivos audiovisuales.

El objetivo es desarrollar una fábrica automatizada de contenido audiovisual capaz de transformar entrevistas, programas, tutoriales y videos extensos en materiales breves.

El procesamiento deberá contemplar:

* Selección de fragmentos relevantes.  
* Detección de tiempos de inicio y finalización.  
* Encuadre vertical.  
* Seguimiento del hablante cuando corresponda.  
* Subtítulos automáticos.  
* Incorporación de identidad visual.  
* Normalización de audio.  
* Exportación en formatos compatibles.

La selección editorial deberá priorizar la conservación del contexto y el sentido original de las intervenciones.

## **5.6. Modelos de inteligencia artificial**

Se priorizará el uso de modelos locales cuando sea técnica y económicamente conveniente.

Herramienta propuesta: **Ollama**.

Permitirá ejecutar modelos de lenguaje localmente y reducir la dependencia de servicios externos.

Se contempla una arquitectura híbrida que permita utilizar modelos remotos cuando las capacidades requeridas superen los recursos disponibles localmente.

La selección de modelos deberá considerar:

* Calidad de redacción en español.  
* Capacidad de análisis de contenidos.  
* Consumo de memoria y procesamiento.  
* Velocidad de respuesta.  
* Licencias y condiciones de uso.  
* Costos operativos.

# **6\. Plataformas de distribución**

Las primeras plataformas contempladas serán:

**Facebook:** publicación en páginas y administración de contenidos institucionales.

**Instagram:** publicaciones, carruseles, historias y reels, según las capacidades disponibles de la API.

**YouTube:** publicación de videos completos, Shorts y material audiovisual educativo.

La integración se realizará preferentemente mediante APIs oficiales.

Se deberán contemplar los requisitos de autorización, permisos, revisión de aplicaciones y tipos de cuenta de cada plataforma.

No se utilizarán mecanismos no oficiales de automatización de navegadores como solución principal para publicar contenido.

# **7\. Flujo de trabajo previsto**

El funcionamiento cotidiano del sistema deberá ser sencillo.

Ejemplo de utilización:

El usuario envía un video de una entrevista a través de Telegram y escribe:

"Ecoaldea Lamat. Entrevista sobre agroforestería. Prepará tres shorts, una publicación para Instagram y otra para Facebook. Quiero un tono divulgativo y cercano."

El sistema ejecutará las siguientes operaciones:

1. Recibe el archivo y las instrucciones.  
2. Identifica el proyecto Ecoaldea Lamat.  
3. Consulta su perfil editorial.  
4. Transcribe el video mediante Whisper.  
5. Analiza la transcripción mediante un modelo de IA.  
6. Selecciona fragmentos relevantes.  
7. Genera los videos cortos.  
8. Incorpora subtítulos e identidad visual.  
9. Redacta las publicaciones.  
10. Adapta los textos a cada plataforma.  
11. Presenta los resultados para revisión.  
12. Una vez aprobados, programa o publica los contenidos.  
13. Registra los resultados y notifica al usuario.

El sistema deberá conservar los archivos originales y permitir recuperar los materiales producidos.

# **8\. Gestión editorial y supervisión**

La automatización no deberá implicar la pérdida del control editorial.

Se implementarán diferentes niveles de autonomía:

**Modo supervisado:** el sistema prepara los contenidos, pero requiere aprobación humana antes de publicar.

**Modo semiautomático:** determinados contenidos previamente autorizados pueden publicarse automáticamente, mientras otros requieren revisión.

**Modo automático:** el sistema ejecuta las publicaciones siguiendo reglas editoriales y de programación previamente establecidas.

Se recomienda comenzar exclusivamente con el modo supervisado.

También deberán contemplarse:

* Protección de datos y credenciales.  
* Registro de publicaciones.  
* Identificación de errores.  
* Prevención de publicaciones duplicadas.  
* Control de derechos de autor.  
* Revisión de datos y afirmaciones generadas por IA.  
* Respeto por la privacidad de entrevistados y participantes.

# **9\. Tecnologías propuestas**

La siguiente tabla representa la selección inicial de tecnologías. No constituye todavía una decisión definitiva de implementación.

| Componente | Herramienta propuesta | Función |
| ----- | ----- | ----- |
| Automatización | n8n | Coordinar procesos |
| Publicaciones | Postiz | Administrar redes |
| Entrada de datos | Telegram Bot API | Recibir instrucciones y archivos |
| Agentes | OpenCode / MCP | Desarrollo y coordinación inteligente |
| Modelos locales | Ollama | Ejecutar IA |
| Transcripción | Whisper | Procesar audio |
| Clips automáticos | Chopify / AutoClip | Crear videos cortos |
| Multimedia | FFmpeg | Procesar videos y audios |
| Almacenamiento | Sistema de archivos / base de datos | Organizar contenidos |
| Interfaz | Aplicación web propia (futura) | Administrar el sistema |

Se verificará la vigencia, compatibilidad, licencia, mantenimiento y disponibilidad de cada proyecto antes de incorporarlo definitivamente.

# **10\. Infraestructura y alojamiento**

Se evaluarán tres modalidades:

**Desarrollo local:** instalación inicial en la computadora personal. Facilita las pruebas y el desarrollo con OpenCode.

**Servidor propio:** permite mantener los servicios disponibles permanentemente y conservar el control de la infraestructura.

**Servidor VPS:** alternativa para mantener los servicios activos las 24 horas sin depender de la computadora personal.

Se contempla una arquitectura híbrida en la que la automatización y la administración de publicaciones funcionen en un servidor, mientras que el procesamiento audiovisual intensivo pueda ejecutarse en una computadora local.

# **11\. Plan de implementación**

El proyecto se desarrollará de forma incremental.

### **Fase 0\. Investigación y preparación**

* Evaluar herramientas y licencias.  
* Comprobar compatibilidad de Postiz con las redes requeridas.  
* Identificar requisitos de las APIs.  
* Definir arquitectura y almacenamiento.  
* Preparar entorno de desarrollo.

**Resultado esperado:** arquitectura técnica definida.

### **Fase 1\. Central de publicaciones**

* Instalar Postiz.  
* Configurar las primeras cuentas.  
* Probar publicaciones en Facebook.  
* Probar publicaciones en Instagram.  
* Probar publicación de videos en YouTube.  
* Implementar calendario editorial.

**Resultado esperado:** administración centralizada de redes.

### **Fase 2\. Automatización de entrada**

* Instalar n8n.  
* Crear bot de Telegram.  
* Implementar recepción de archivos.  
* Crear sistema de clasificación.  
* Registrar contenidos y estados.

**Resultado esperado:** recepción centralizada de materiales.

### **Fase 3\. Agente editorial**

* Configurar Social Manager.  
* Crear perfiles editoriales.  
* Integrar un modelo de lenguaje.  
* Generar publicaciones automáticamente.  
* Adaptar textos a cada plataforma.

**Resultado esperado:** generación asistida de publicaciones.

### **Fase 4\. Fábrica audiovisual**

* Integrar Whisper.  
* Evaluar Chopify y AutoClip.  
* Integrar FFmpeg.  
* Implementar generación de shorts y reels.  
* Incorporar plantillas visuales.  
* Automatizar subtítulos y exportación.

**Resultado esperado:** producción automatizada de contenido audiovisual.

### **Fase 5\. Distribución inteligente**

* Integrar n8n con Postiz.  
* Implementar aprobación de publicaciones.  
* Programar contenidos.  
* Incorporar reglas de publicación automática.  
* Gestionar errores y notificaciones.

**Resultado esperado:** distribución automatizada y supervisada.

### **Fase 6\. Optimización y expansión**

* Incorporar estadísticas.  
* Evaluar resultados de publicaciones.  
* Mejorar criterios editoriales.  
* Incorporar nuevas plataformas.  
* Agregar nuevos proyectos.  
* Desarrollar una interfaz propia si resulta conveniente.

**Resultado esperado:** Social Hub como infraestructura estable y ampliable.

# **12\. Criterios de éxito**

Se considerará que el proyecto alcanza sus objetivos cuando:

1. Sea posible administrar las redes de los tres proyectos desde una misma infraestructura.  
2. El usuario pueda enviar material e instrucciones desde un único punto de entrada.  
3. El sistema identifique correctamente el proyecto y su identidad editorial.  
4. Genere publicaciones adaptadas a las distintas plataformas.  
5. Pueda producir videos cortos a partir de material audiovisual extenso.  
6. Permita aprobar y programar publicaciones.  
7. Registre correctamente los procesos y sus resultados.  
8. Reduzca significativamente el tiempo dedicado a tareas repetitivas de comunicación.  
9. Pueda incorporar nuevos proyectos sin modificar sustancialmente su arquitectura.

# **13\. Filosofía del proyecto**

Social Hub se desarrollará bajo los siguientes principios:

**Autonomía tecnológica:** priorizar herramientas que permitan controlar la infraestructura y los datos.

**Modularidad:** evitar dependencias innecesarias y facilitar el reemplazo de componentes.

**Software libre:** favorecer soluciones abiertas, auditables y autohospedables.

**Automatización responsable:** utilizar IA para reducir tareas repetitivas, sin delegar ciegamente decisiones editoriales.

**Escalabilidad:** desarrollar una arquitectura que pueda crecer junto con los proyectos.

**Economía de recursos:** minimizar costos de infraestructura y servicios externos.

**Centralidad humana:** la tecnología debe liberar tiempo y capacidades humanas, no convertirse en una nueva carga administrativa.

# **14\. Registro de progreso y bitácora técnica**

Esta sección deberá actualizarse durante el desarrollo del proyecto.

Cada avance importante deberá documentarse indicando fecha, componente, tarea realizada, resultado y observaciones.

### **Estado inicial**

| Componente | Estado | Observaciones |
| ----- | ----- | ----- |
| Arquitectura general | Planificado | Definida conceptualmente |
| Postiz | Pendiente | Evaluar instalación y APIs |
| n8n | Pendiente | Motor de automatización |
| Telegram Bot | Pendiente | Puerta de entrada |
| Agente Social Manager | Pendiente | Diseñar instrucciones |
| Ollama | Pendiente | Evaluar modelos locales |
| Whisper | Pendiente | Pruebas de transcripción |
| Chopify / AutoClip | Pendiente | Evaluación comparativa |
| FFmpeg | Pendiente | Integración audiovisual |
| Facebook | Pendiente | Configurar API |
| Instagram | Pendiente | Configurar API |
| YouTube | Pendiente | Configurar API |
| Interfaz propia | Futuro | Evaluar necesidad |

### **Registro de avances**

| Fecha | Componente | Actividad | Resultado |
| ----- | ----- | ----- | ----- |
| 17/11/2026 | Proyecto | Elaboración del documento fundacional | Primera versión |

### **Registro de decisiones técnicas**

En esta sección se documentarán las decisiones que modifiquen la arquitectura, las herramientas seleccionadas, los motivos de elección y las alternativas descartadas.

### **Registro de problemas**

Se documentarán errores, incompatibilidades, limitaciones de APIs, dificultades de instalación y soluciones aplicadas.

---

# **15\. Próximos pasos**

Las primeras actividades concretas serán:

1. Revisar los requisitos de instalación y las licencias de Postiz y n8n.  
2. Definir el entorno de desarrollo inicial.  
3. Instalar y probar Postiz.  
4. Comprobar la conexión de una cuenta de prueba.  
5. Instalar n8n y establecer su comunicación con Postiz.  
6. Diseñar el primer flujo de recepción y publicación.  
7. Incorporar progresivamente las funciones de IA y generación audiovisual.

**Primera meta operativa:** conseguir que un contenido enviado desde Telegram pueda convertirse en una publicación redactada y preparada para su aprobación y distribución desde Social Hub.

---

**FIN DEL DOCUMENTO — SOCIAL HUB v1.0**

*Documento vivo: esta propuesta deberá actualizarse conforme se tomen decisiones técnicas y se implementen nuevas funcionalidades. Las herramientas mencionadas constituyen una selección preliminar, no una dependencia tecnológica irrevocable.*

