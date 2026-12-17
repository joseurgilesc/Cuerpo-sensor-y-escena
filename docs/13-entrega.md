# 13. Entrega y transferencia

<a id="121-codigo-fuente"></a>

## 13.1. Código fuente

El código se entrega en el repositorio, organizado por tipo:

- Firmware de Arduino.
- Aplicaciones de visuales (p5.js).
- Programas puente de comunicación.
- Implementación avanzada Orbbec + openFrameworks documentada en el repositorio [Danza-Interactiva-Orbecc](https://github.com/joseurgilesc/Danza-Interactiva-Orbecc).

**Archivos disponibles de Arduino:**

- [Leonardo multisensor V3](descargas/arduino-leonardo/leonardo_multisensor/leonardo_multisensor.ino)
- [Diagnóstico digital V3](descargas/arduino-leonardo/diagnostico_digital/diagnostico_digital.ino) y [diagnóstico HC-SR04](descargas/arduino-leonardo/diagnostico_hcsr04/diagnostico_hcsr04.ino)
- [Cinco contactos iniciales](descargas/arduino-leonardo/leonardo_cinco_contactos/leonardo_cinco_contactos.ino)
- [Prueba PIR (histórica, descartada)](descargas/arduino-leonardo/pir_prueba/pir_prueba.ino)
- [UNO/Nano Serial](descargas/arduino-leonardo/uno_nano_serial/uno_nano_serial.ino) y [puente Python](descargas/arduino-leonardo/arduino_teclado.py)

**Laboratorio interactivo de sensores:** [práctica 6B](06b-leonardo-multisensor.md), con cinco ilustraciones y modo de prueba USB.

**Ejemplos audiovisuales:** [captura corporal web](04-captura-corporal.md) y [escenas controladas con teclado](05-makey-makey.md).

<a id="122-diagramas-electronicos"></a>

## 13.2. Diagramas electrónicos

Diagramas de conexión y pinout de cada interfaz física.

- [Mapa oficial Arduino Leonardo](https://docs.arduino.cc/resources/pinouts/A000057-full-pinout.pdf).
- [Montaje, conexiones y alimentación de los cinco sensores](06b-leonardo-multisensor.md).
- [Esquema de cuatro teclas para el UNO](assets/arduino-4-teclas.svg) y [mapa UNO](assets/arduino-uno-mapa.svg).

<a id="123-diagramas-de-arquitectura"></a>

## 13.3. Diagramas de arquitectura

Diagramas del flujo de datos y de las conexiones generales (ver [sección 2](02-arquitectura.md)).

<a id="124-presets-y-archivos-de-ejemplo"></a>

## 13.4. Presets y archivos de ejemplo

- Presets y sketches de sonido (Tone.js).
- Presets visuales.
- Ejemplos integrados cuerpo–imagen–sonido.

Consulta los ejemplos web de [secciones 4 y 5](05-makey-makey.md) y el [prototipo avanzado Orbbec](04b-orbbec-openframeworks.md). Los presets independientes adicionales no se han inventariado en este repositorio.

<a id="125-registro-de-versiones"></a>

## 13.5. Registro de versiones



| Versión | Fecha | Cambios |
| --- | --- | --- |
| 0.1 | 09/2026 | Estructura inicial de la documentación. |
| 0.2 | 10/2026 | Captura corporal web, Makey Makey y prototipos interactivos. |
| 0.3 | 11/2026 | Integración avanzada Orbbec + openFrameworks, depth real, silueta y escenas 3D. |
| 0.4 | 12/2026 | Interfaz Leonardo V3 y diagnóstico: cinco sensores, micrófono D0 por interrupción, ultrasónico estable a 1,5 m, documentación y enlaces actualizados. |

<a id="126-manual-rapido-para-docentes"></a>

## 13.6. Manual rápido para docentes

Un documento breve que permita a un docente, sin perfil técnico:

1. Montar el sistema.
2. Encenderlo y calibrarlo.
3. Lanzar cada prototipo.
4. Apagarlo y guardarlo.

Guías disponibles: [operación y mantenimiento (12)](12-operacion.md), [Leonardo V3 (6B)](06b-leonardo-multisensor.md) y [ejemplos interactivos (5)](05-makey-makey.md).

<a id="127-informes-mensuales"></a>

## 13.7. Informes mensuales

Registro mensual del avance técnico, alineado con el cronograma (ver [1. Presentación](01-presentacion.md#correspondencia-con-el-cronograma)).

<!-- TODO: enlazar o adjuntar los informes mensuales -->

<a id="128-evidencias-fotograficas-y-audiovisuales"></a>

## 13.8. Evidencias fotográficas y audiovisuales

- Fotografías del montaje.
- Videos de funcionamiento de cada prototipo.
- Registro de las presentaciones.

<!-- TODO: enlazar las evidencias cuando se publiquen -->

<a id="129-inventario-final-de-archivos"></a>

## 13.9. Inventario final de archivos

| Archivo / carpeta verificada | Propósito |
| --- | --- |
| `docs/` | Documentación técnica |
| `docs/descargas/arduino-leonardo/` | Seis sketches .ino y puente Python |
| `docs/examples/` | 18 recursos web: 17 ejemplos audiovisuales y el laboratorio interactivo de sensores Leonardo V3 |
| `docs/assets/` | Diagramas, logotipos, fotografías y capturas |
| `mkdocs.yml` | Configuración y navegación del sitio |
| `.github/workflows/` | Publicación automática |
| [Danza-Interactiva-Orbecc](https://github.com/joseurgilesc/Danza-Interactiva-Orbecc) | Repositorio separado: desarrollo Orbbec + openFrameworks |

<a id="1210-acta-de-entrega-y-validacion-final"></a>

## 13.10. Acta de entrega y validación final

La entrega se considera completa cuando:

- [ ] Todo el código está en el repositorio y funciona.
- [ ] Los diagramas y presets están entregados.
- [ ] La documentación cubre instalación, operación y mantenimiento.
- [ ] El equipo docente puede montar y operar el sistema con el manual.
- [ ] Se firmó el acta de entrega y validación final.

**Pendientes de cierre:** adjuntar informes mensuales, evidencias físicas del montaje Leonardo V3 y acta firmada cuando estén disponibles. La publicación del firmware no sustituye la aceptación física y documental del proyecto.
