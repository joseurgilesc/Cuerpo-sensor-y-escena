# 12. Operación y mantenimiento

<a id="111-guia-rapida-de-montaje"></a>

## 12.1. Guía rápida de montaje

1. Ubica la cámara en su soporte, apuntando al área de actuación.
2. Coloca los sensores en sus posiciones y conéctalos a Arduino.
3. Conecta cámara y Arduino al computador.
4. Conecta proyector e interfaz de audio.
5. Abre los programas en orden (ver [12.3](#123-encendido-seguro-del-sistema)).

<a id="112-lista-de-verificacion-antes-de-una-sesion"></a>

## 12.2. Lista de verificación antes de una sesión

- [ ] Cámara conectada y reconocida.
- [ ] Leonardo con firmware V3: IR D2, LDR D3, Touch D4, TRIG D5, ECHO D7 y MIC D0, según [sección 6B](06b-leonardo-multisensor.md).
- [ ] Cableado y alimentación revisados con el USB desconectado; no hay teclas activas en reposo.
- [ ] Área de actuación despejada y bien iluminada.
- [ ] Calibración cargada (o recalibrar si cambió el espacio).
- [ ] Sketch (p5.js + Tone.js) abierto y con audio activo.
- [ ] Proyector e interfaz de audio funcionando.

<a id="113-encendido-seguro-del-sistema"></a>

## 12.3. Encendido seguro del sistema

Enciende los dispositivos en este orden:

1. Computador.
2. Cámara (con su fuente, si aplica).
3. Arduino.
4. Proyector y sistema de audio.
5. Programas de software (captura → sketch con visuales y sonido).

<a id="114-calibracion-previa-al-uso"></a>

## 12.4. Calibración previa al uso

- Verifica que los límites del espacio siguen siendo válidos.
- Si se movió la cámara o cambió la luz, **recalibra**.
- Comprueba IR y LDR con iluminación escénica, Touch al tocar/soltar, ultrasónico a 1,5 m sin obstáculos fijos y micrófono ante un aplauso normal.
- Confirma todas las teclas en un editor de texto y luego en la escena. Prueba simultáneamente y ajusta la sensibilidad de los módulos. Activa el audio desde la página web.

<a id="115-apagado-seguro"></a>

## 12.5. Apagado seguro

1. Cierra los programas de software.
2. Apaga el sistema de audio y el proyector.
3. Desconecta Arduino y cámara.
4. Apaga el computador.

!!! warning "Apagar en orden"
    Cerrar el software **antes** de desconectar el hardware evita corromper archivos y deja el sistema listo para la siguiente sesión.

<a id="116-desmontaje-y-almacenamiento"></a>

## 12.6. Desmontaje y almacenamiento

- Desconecta todos los cables y guárdalos sin dobleces.
- Guarda sensores y componentes en contenedores identificados.
- Protege la cámara del polvo y los golpes.
- Almacena todo en un lugar seco y seguro.

<a id="117-mantenimiento-preventivo"></a>

## 12.7. Mantenimiento preventivo

| Tarea | Frecuencia |
| --- | --- |
| Limpiar lente y sensores | Semanal |
| Revisar cables y conexiones | Antes de cada sesión |
| Verificar firmware y software | Mensual |
| Respaldo de presets y proyectos | Mensual |
| Limpieza de polvo de los equipos | Mensual |

<a id="118-recuperacion-ante-fallos"></a>

## 12.8. Recuperación ante fallos

| Fallo | Acción |
| --- | --- |
| La cámara no responde | Revisar permisos de cámara, reiniciar el navegador |
| Arduino no se comunica | Verificar USB de datos, placa, puerto y firmware |
| Leonardo envía teclas involuntarias | Alejar obstáculos, comprobar DO y GND, desactivar temporalmente micrófono con usarMicrofono=false o desconectar USB |
| Micrófono no capta aplausos | Verificar D0, LED de detección y umbral; ejecutar diagnóstico digital |
| Flecha abajo queda activa | Retirar objetos a menos de 150 cm o reorientar HC-SR04 |
| Audio con cortes | Subir buffer, revisar interfaz |
| Visuales congelados | Reiniciar aplicación de visuales |
| Fallo general en escena | Usar preset de respaldo o respaldo simple |

Mantén siempre un **plan B**: un preset simple que funcione aunque falle parte del sistema.

<a id="119-copias-de-seguridad-y-restauracion"></a>

## 12.9. Copias de seguridad y restauración

- Respalda el repositorio (código, presets, proyectos) en Git.
- Exporta copias de los presets y sketches de sonido (Tone.js).
- Guarda las configuraciones de calibración.
- Documenta el procedimiento de restauración.

<a id="1110-recomendaciones-para-futuras-cohortes"></a>

## 12.10. Recomendaciones para futuras cohortes

- Documentar cada ajuste en el [registro de errores](11-pruebas.md#1110-registro-de-errores-y-correcciones).
- Mantener un **sketch base** (p5.js + Tone.js) y presets visuales como punto de partida.
- Formar a un responsable del montaje por grupo.
- Revisar esta documentación al inicio de cada período.
