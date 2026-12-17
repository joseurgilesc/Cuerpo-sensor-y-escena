# 11. Pruebas y validación

<a id="101-plan-general-de-pruebas"></a>

## 11.1. Plan general de pruebas

El sistema se valida de forma progresiva, de lo simple a lo complejo:

1. Conectividad.
2. Calibración.
3. Latencia.
4. Estabilidad.
5. Uso prolongado.
6. Aula y laboratorio.
7. Condiciones escénicas.

Cada prueba registra: **qué se probó, cómo, qué se observó y qué se corrigió**.

<a id="102-pruebas-de-conectividad"></a>

## 11.2. Pruebas de conectividad

Verificar que cada enlace de la cadena funciona:

- Cámara → aplicación de captura.
- Arduino UNO → computador (Serial) o Leonardo → computador (USB HID).
- Computador → visuales (OSC).
- Computador → Tone.js (Web Audio).

<a id="103-pruebas-de-calibracion"></a>

## 11.3. Pruebas de calibración

- El espacio escénico responde a los límites marcados.
- Los sensores cubren su rango completo sin saturación.
- Los valores normalizados llegan a 0 y a 1 en los extremos.

<a id="104-pruebas-de-latencia"></a>

## 11.4. Pruebas de latencia

- Mide el tiempo entre la acción y la respuesta perceptible.
- Objetivo: latencia **imperceptible** para el intérprete.
- Ajusta buffer de audio, resolución y frecuencia de envío.

<a id="105-pruebas-de-estabilidad"></a>

## 11.5. Pruebas de estabilidad

- El sistema funciona de forma continua sin caídas.
- No hay desconexiones ni congelamientos.
- El uso de CPU y memoria se mantiene estable.

<a id="106-pruebas-de-uso-prolongado"></a>

## 11.6. Pruebas de uso prolongado

- Sesión continua de larga duración (por ejemplo, 1–2 horas).
- Observa si aparecen degradaciones, calentamiento o pérdida de seguimiento.

<a id="107-pruebas-en-aula-y-laboratorio"></a>

## 11.7. Pruebas en aula y laboratorio

- El sistema se monta y opera siguiendo la documentación.
- Un usuario sin experiencia puede seguir los pasos.
- Los estudiantes logran completar los prototipos.

<a id="108-pruebas-en-condiciones-escenicas"></a>

## 11.8. Pruebas en condiciones escénicas

- Iluminación escénica real (que puede confundir la cámara).
- Ruido y condiciones del espacio de presentación.
- Montaje y desmontaje en tiempo limitado.

<a id="109-matriz-de-dispositivos-y-software"></a>

## 11.9. Matriz de dispositivos y software

| Dispositivo / Software | Resultado | Evidencia / notas |
| --- | --- | --- |
| Webcam + ml5.js | Aprobado | BodyPose/HandPose, móvil, visuales y audio probados. |
| Orbbec RGB-D | Aprobado | Color + depth alineado D2C; profundidad real usada en joints y silueta. |
| MediaPipe PoseLandmarker | Aprobado | 33 landmarks procesados en servidor TCP local. |
| openFrameworks | Aprobado | SceneEngine, UI, mappings, OSC, MIDI y escenas 2D/3D operativas. |
| DepthStore | Aprobado | Grid 96×54, EMA temporal, threshold ajustable y contorno ordenado. |
| Makey Makey | Aprobado | Múltiples ejemplos interactivos y uso con teclado/Makey Makey. |
| Arduino Leonardo multisensor V3 | Funcionalidad inicial reportada | Cinco sensores conectados; V2 estabilizó el ultrasonido y V3 trasladó el micrófono a D0. Prueba prolongada y latencia cuantitativa pendientes. |
| Arduino UNO / Nano clásico | Alternativa documentada | Puente Serial/Python; no se declara validación física de esta alternativa en la última prueba. |
| p5.js | Aprobado | Ejemplos generativos publicados. |
| Tone.js | Aprobado | Prototipos sonoros y audiovisuales funcionales. |

<a id="1010-registro-de-errores-y-correcciones"></a>

## 11.10. Registro de errores y correcciones

Mantén un **registro** con cada error: descripción, causa, corrección y fecha. Este registro alimenta las secciones de «Problemas frecuentes» de toda la documentación.

<a id="1011-criterios-de-aceptacion-del-sistema"></a>

## 11.11. Criterios de aceptación del sistema

El sistema se considera aceptado cuando:

- [ ] Todos los prototipos integrados funcionan de forma reproducible.
- [ ] La latencia es imperceptible.
- [ ] El sistema es estable en uso prolongado.
- [ ] Un usuario puede montarlo y operarlo con la documentación.
- [ ] El material de entrega está completo (ver [sección 13](13-entrega.md)).

<a id="1012-evidencias-de-funcionamiento"></a>

## 11.12. Evidencias de funcionamiento

- Videos cortos de cada prototipo.
- Capturas del estado calibrado.
- Registro de pruebas y resultados.
- Fotografías del montaje.

<!-- TODO: enlazar las evidencias cuando se publiquen -->


<a id="1013-registro-resumido-de-validacion-orbbec"></a>

## 11.13. Registro resumido de validación Orbbec

El repositorio de desarrollo documenta iteraciones verificables:

- **15/10/2026**: integración Orbbec + D2C + MediaPipe + 18 joints con Z real.
- **20/10/2026**: silueta real del cuerpo mediante depth y nuevas escenas.
- **24/10/2026**: threshold de silueta ajustable.
- **27/10/2026**: feedback visual del threshold.
- **30/10/2026**: contorno corporal ordenado por ángulo.
- **04/11/2026**: persistencia del threshold entre sesiones.
- **09/11/2026**: pulido visual y estabilización.

Repositorio: [Danza-Interactiva-Orbecc](https://github.com/joseurgilesc/Danza-Interactiva-Orbecc)

## 11.14. Registro de validación Arduino Leonardo (diciembre de 2026)

| Prueba | Observación reportada | Corrección o estado |
| --- | --- | --- |
| IR D2 | Responde a proximidad | Funcional con LOW |
| LDR D3 | Responde a variación de luz | Funcional con LOW |
| Touch D4 | Inicialmente estaba invertido | Se corrigió a HIGH; funcionamiento confirmado |
| PIR de movimiento | Repetía espacio | Se ensayó pulso único; descartado del montaje final |
| HC-SR04 D5/D7 | Medía aproximadamente 4–167 cm; inestabilidad al integrar todos | Se probó pulseIn, se ajustó a 1,5 m y V2 incorporó interrupción y filtro 2/3 lecturas |
| Micrófono D6 | Aplausos funcionaron inicialmente; pulsaciones involuntarias al desconectar y detección débil al integrar | V3 usa D0 con interrupción FALLING y 200 ms entre pulsaciones; mejora reportada |
| Cinco sensores juntos | V3 aparentemente funcional según la última prueba | Firmware V3 publicado; falta prueba prolongada y registro de latencia |

**Aceptación recomendada antes de una presentación:** comprobar individualmente las cuatro flechas y SPACE, activar varios sensores a la vez, asegurar que el micrófono no genera espacios en silencio, realizar una prueba de 15–30 minutos con luz y audio reales y, posteriormente, una sesión prolongada. Registrar evidencias y fallos; no marcar estos ensayos como realizados hasta efectuarlos.

Consulta [conexiones, diagnóstico y firmware V3](06b-leonardo-multisensor.md).
