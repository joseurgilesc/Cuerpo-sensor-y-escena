# Cuerpo, sensor y escena

*Metodologías generativas en tiempo real para artes escénicas y musicales.*

Este sitio reúne la **documentación técnica** del proyecto «Cuerpo, sensor y escena»: cómo funciona, se instala, se conecta, se calibra, se prueba y se mantiene el sistema interactivo que vincula el cuerpo del intérprete con imagen y sonido generados en tiempo real.

## Qué es este proyecto

«Cuerpo, sensor y escena» es un laboratorio de prototipado artístico que integra:

- **Captura corporal** mediante la cámara web y ml5.js.
- **Captura de profundidad 3D** mediante cámaras Orbbec y openFrameworks como ruta avanzada.
- **Interfaces físicas** construidas con Arduino UNO y Leonardo, Makey Makey y sensores (luz, proximidad, contacto, distancia y sonido).
- **Visuales generativos** programados en p5.js.
- **Sonido interactivo** generado con Tone.js, integrado en el mismo sketch que p5.js.

El resultado es un sistema que transforma gesto, movimiento y presencia física en **imagen y sonido expresivos**, pensado para el aula, el ensayo y la escena.

## Cómo está organizada esta documentación

La documentación se estructura en trece secciones principales y dos secciones complementarias que siguen el ciclo de vida del proyecto, desde su presentación hasta la entrega y transferencia:

| # | Sección | Qué responde |
| --- | --- | --- |
| 1 | Presentación del sistema | Qué es, para quién y qué componentes lo integran. |
| 2 | Arquitectura general | Cómo fluye el dato desde el cuerpo hasta la imagen y el sonido. |
| 3 | Preparación del entorno | Cómo instalar y configurar todo el software necesario. |
| 4 | Captura corporal: cámara web y ml5.js | Cómo funciona la captura con la cámara web y ml5.js. |
| 4B | Captura de profundidad: Orbbec + openFrameworks | Cómo instalar, verificar e integrar captura de profundidad 3D. |
| 5 | Makey Makey: escenas interactivas con teclado HID | Ejemplos audiovisuales controlados con teclado, Makey Makey o Leonardo. |
| 6 | Arduino UNO: interfaces físicas y Serial | Cómo construir y leer sensores mediante Serial. |
| 6B | Arduino Leonardo: teclado multisensor | Cómo montar cinco sensores y controlar las escenas mediante USB HID. |
| 7 | Comunicación entre hardware y software | Cómo viajan los datos mediante Serial, OSC y HID. |
| 8 | Visuales generativos | Cómo convertir datos en comportamiento visual. |
| 9 | Integración sonora | Cómo generar sonido con Tone.js desde el cuerpo y los sensores. |
| 10 | Prototipos integrados | Ejemplos completos que combinan los sistemas. |
| 11 | Pruebas y validación | Cómo verificar que el sistema funciona y es estable. |
| 12 | Operación y mantenimiento | Cómo montar, encender, apagar y conservar el sistema. |
| 13 | Entrega y transferencia | Qué se entrega y cómo se transfiere al equipo docente. |

**Práctica de hardware:** [Arduino Leonardo como teclado multisensor (6B)](06b-leonardo-multisensor.md): versión V3 de cinco sensores, conexiones, calibración, interrupciones, laboratorio visual interactivo y sketches descargables para controlar las escenas de Makey Makey.

## Relación con Google Classroom

Este sitio es la **fuente técnica** del proyecto. El proceso de aprendizaje se organiza en la clase de Google Classroom **«Cuerpo, sensor, escena»**, donde cada actividad enlaza a la página técnica necesaria para realizarla.

| Espacio | Función |
| --- | --- |
| **MkDocs** (este sitio) | Documentación técnica: instalación, conexión, calibración, pruebas y mantenimiento. |
| **Google Classroom** | Proceso de aprendizaje: contenidos, instrucciones, actividades, entregas, rúbricas y seguimiento. |

## Roles

- La **implementación y documentación técnica** está a cargo del ingeniero electrónico **Darío Urgilés**.
- El **diseño pedagógico** está a cargo del equipo docente —**Rita Rodriguez** (técnico docente) y **José Urgilés** (docente)—, con apoyo técnico del ingeniero en los ejercicios y prototipos.

## Repositorio

El código, los presets, los diagramas y los ejemplos se alojan en el repositorio:

- [github.com/joseurgilesc/Cuerpo-sensor-y-escena](https://github.com/joseurgilesc/Cuerpo-sensor-y-escena)

!!! info "Público y contextos de uso"
    El sistema está pensado para estudiantes y docentes de artes escénicas y musicales que trabajan con interacción en tiempo real, y se adapta a tres contextos: **aula** (laboratorio), **ensayo** y **escena**.
