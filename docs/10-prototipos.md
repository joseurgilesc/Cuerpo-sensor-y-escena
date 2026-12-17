# 10. Prototipos integrados

<a id="91-metodologia-de-prototipado"></a>

## 10.1. Metodología de prototipado

Cada prototipo se construye en ciclos cortos:

1. **Definir** la interacción (qué hace el intérprete, qué responde el sistema).
2. **Montar** el mínimo necesario (una entrada, una salida).
3. **Probar** y observar qué funciona y qué no.
4. **Ajustar** el mapeo hasta que la relación sea expresiva.

Un prototipo mínimo viable es preferible a un sistema completo y frágil.

<a id="92-prototipo-cuerpoimagen"></a>

## 10.2. Prototipo cuerpo–imagen

- **Entrada**: posición de una articulación (mano).
- **Salida**: una forma en pantalla.
- **Mapeo**: X→posición horizontal, Y→posición vertical, Z→escala.

Ver [ejemplo en la sección 8](08-visuales.md#811-ejemplo-cuerpoimagen).

<a id="93-prototipo-sensorsonido"></a>

## 10.3. Prototipo sensor–sonido

**Montaje disponible:** [Leonardo V3](06b-leonardo-multisensor.md) con micrófono (D0) para disparar SPACE por aplausos, y cuatro flechas asociadas a IR, LDR, Touch y ultrasonido. Se puede aplicar al crecimiento de partículas, a las fuentes de partículas o a otras escenas que acepten esas teclas.

- **Entrada**: un sensor (luz o distancia).
- **Salida**: un parámetro sonoro (filtro o volumen).
- **Mapeo**: valor del sensor → parámetro de Tone.js.

Ver [ejemplo en la sección 9](09-sonido.md#910-ejemplo-sensorsonido).

<a id="94-prototipo-cuerposonido"></a>

## 10.4. Prototipo cuerpo–sonido

- **Entrada**: altura y posición lateral de la mano.
- **Salida**: filtro y panorámica.
- **Mapeo**: altura→filtro, X→panorámica.

<a id="95-prototipo-sensorimagen"></a>

## 10.5. Prototipo sensor–imagen

- **Entrada**: luz y distancia.
- **Salida**: color y escala.
- **Mapeo**: luz→color, distancia→escala.

<a id="96-prototipo-cuerpoimagensonido"></a>

## 10.6. Prototipo cuerpo–imagen–sonido

Integra las dos salidas:

- **Entrada**: cuerpo (articulaciones) y sensores.
- **Salida**: imagen y sonido simultáneos.
- **Mapeo**: un mismo dato puede controlar un parámetro visual y uno sonoro a la vez.

Este es el prototipo central del proyecto y base del [Módulo 5] de Classroom.

<a id="97-mapeos-expresivos-para-danza"></a>

## 10.7. Mapeos expresivos para danza

Para danza, prioriza relaciones que el cuerpo entienda de forma natural:

- **Salto** → impulso visual (escala) y sonoro (intensidad).
- **Desplazamiento** → movimiento de cámara o panorámica.
- **Agacharse/levantarse** → filtro o brillo.
- **Silencio/quietud** → estado base o respiración del sistema.

<a id="98-configuracion-para-aula"></a>

## 10.8. Configuración para aula

- Espacio acotado y bien iluminado.
- Una sola estación de prueba con instrucciones claras.
- Presets guardados para reproducir la demo rápidamente.

<a id="99-configuracion-para-ensayo"></a>

## 10.9. Configuración para ensayo

- Área de actuación marcada y calibrada.
- Latencia baja para que la respuesta sea inmediata.
- Registro de los ajustes que se modifican en cada ensayo.

<a id="910-configuracion-para-escena"></a>

## 10.10. Configuración para escena

- Comprobación previa con la [lista de verificación](12-operacion.md#122-lista-de-verificacion-antes-de-una-sesion).
- Plan de contingencia ante fallos (ver [12.8](12-operacion.md#128-recuperacion-ante-fallos)).
- Iluminación y fondo que no interfieran con la detección de pose.

<a id="911-prototipos-avanzados-con-orbbec-openframeworks"></a>

## 10.11. Prototipos avanzados con Orbbec + openFrameworks

La ruta avanzada del proyecto ya dispone de una implementación funcional basada en profundidad real:

- 18 joints con X/Y/Z.
- silueta real desde depth.
- contorno corporal.
- mappings corporales.
- escenas 2D y volumétricas 3D.

Ejemplos implementados en el repositorio [Danza-Interactiva-Orbecc](https://github.com/joseurgilesc/Danza-Interactiva-Orbecc):

- BodySilhouetteScene.
- BodyContourPaintScene.
- SilhouetteDepthTunnelScene.
- VolumetricLatticeScene.
- VoxelFluidDisruptionScene.
- DepthKineticVortexScene.

Consulta el tutorial y la arquitectura real en [4B. Captura de profundidad: Orbbec + openFrameworks](04b-orbbec-openframeworks.md).

<a id="912-descarga-de-codigo-presets-y-ejemplos"></a>

## 10.12. Descarga de código, presets y ejemplos

Todo el material se aloja en el repositorio:

- [github.com/joseurgilesc/Cuerpo-sensor-y-escena](https://github.com/joseurgilesc/Cuerpo-sensor-y-escena)

- [Ejemplos web de captura corporal](04-captura-corporal.md).
- [Ocho escenas interactivas con teclado/Makey Makey/Leonardo](05-makey-makey.md).
- [Firmware Leonardo V3, diagnósticos y alternativa UNO/Nano](06b-leonardo-multisensor.md).
- [Prototipo Orbbec + openFrameworks](04b-orbbec-openframeworks.md) y su repositorio de desarrollo.
