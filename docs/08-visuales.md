# 8. Visuales generativos

<a id="71-introduccion-a-los-visuales-generativos"></a>

## 8.1. Introducción a los visuales generativos

Un visual generativo se produce con **reglas y datos**, no dibujándose manualmente. El programa describe un comportamiento (una regla) y los datos (del cuerpo o de los sensores) modifican los parámetros de esa regla en tiempo real.

<a id="72-recepcion-de-datos-en-p5js"></a>

## 8.2. Recepción de datos en p5.js

p5.js recibe datos OSC con una biblioteca de OSC sobre WebSocket.

<!-- TODO: indicar biblioteca exacta (p5.osc, osc.js) y fragmento de código -->

1. Establece la conexión OSC.
2. Registra un **handler** por dirección.
3. Actualiza las variables del sketch con cada mensaje.

<a id="73-transformacion-de-datos-en-parametros-visuales"></a>

## 8.3. Transformación de datos en parámetros visuales

El dato de entrada se asocia a un parámetro visual. La clave está en elegir **qué dato** controla **qué parámetro** para que la relación sea legible y expresiva.

| Dato | Parámetro visual típico |
| --- | --- |
| Posición X | Posición horizontal |
| Posición Y | Posición vertical / escala |
| Distancia estimada (Z) | Escala / transparencia |
| Nivel de luz | Color / brillo |
| Presión | Intensidad / deformación |

<a id="74-posicion-escala-y-rotacion"></a>

## 8.4. Posición, escala y rotación

- **Posición**: mapea coordenadas a la posición de la forma.
- **Escala**: mapea distancia o presión al tamaño.
- **Rotación**: mapea un ángulo (por ejemplo, la inclinación del brazo) a la rotación.

<a id="75-color-y-transparencia"></a>

## 8.5. Color y transparencia

- **Color**: mapea un dato a un matiz (hue) o a un valor de color.
- **Transparencia**: mapea la cercanía estimada a la opacidad (cerca = opaco, lejos = transparente).

<a id="76-particulas-y-sistemas-de-movimiento"></a>

## 8.6. Partículas y sistemas de movimiento

Un sistema de partículas define muchos elementos con velocidad y vida. Los datos modifican su **atracción**, **velocidad** o **dirección**, creando comportamientos complejos a partir de reglas simples.

<a id="77-deformacion-y-comportamiento-visual"></a>

## 8.7. Deformación y comportamiento visual

Los datos pueden **deformar** una forma o un campo (ruido, distorsión) para que el visual parezca responder físicamente al cuerpo.

<a id="78-mapeo-de-gestos-corporales"></a>

## 8.8. Mapeo de gestos corporales

- **Gesto alto/bajo** → escala o frecuencia.
- **Gesto lateral** → posición o panorámica.
- **Gesto circular** → rotación o recorrido.

<a id="79-mapeo-de-sensores-fisicos"></a>

## 8.9. Mapeo de sensores físicos

El [Leonardo multisensor V3](06b-leonardo-multisensor.md) entrega eventos discretos de teclado para los [ocho ejemplos de Makey Makey](05-makey-makey.md). Para modificar un parámetro continuamente (por ejemplo, brillo en función del nivel de luz), utiliza una lectura analógica y la ruta Serial, no la interfaz HID de cinco teclas.

- **Luz** → color o brillo.
- **Presión** → intensidad o deformación.
- **Distancia** → escala o transparencia.

<a id="710-presets-visuales"></a>

## 8.10. Presets visuales

Un preset guarda un estado visual completo (formas, colores, mapeos). Permite cambiar de escena con un solo mensaje y volver a un resultado conocido.

<!-- TODO: definir el formato de los presets (archivo JSON, etc.) -->

<a id="711-ejemplo-cuerpoimagen"></a>

## 8.11. Ejemplo cuerpo–imagen

La mano controla posición y escala de una forma; la distancia estimada controla su transparencia. Ver [prototipo cuerpo–imagen](10-prototipos.md#102-prototipo-cuerpoimagen).

<a id="712-ejemplo-sensorimagen"></a>

## 8.12. Ejemplo sensor–imagen

Un sensor de luz controla el color y un sensor de distancia la escala. Ver [prototipo sensor–imagen](10-prototipos.md#105-prototipo-sensorimagen).
