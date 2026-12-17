# 6B. Arduino Leonardo: teclado multisensor

> Práctica de aula: controlar imagen y sonido con las cuatro flechas y el espacio, usando cinco sensores distintos y un solo cable USB. No requiere Python, puente Serial ni cambios en los ejemplos web.

**Versión de referencia: V3 — diciembre de 2026.** La prueba de los cinco sensores conectados indicó una mejora en estabilidad y respuesta; queda por completar la prueba prolongada en escena.

## 6B.1. Elección de la placa

| Placa | Teclado USB nativo con Keyboard.h | Alternativa |
| --- | --- | --- |
| Leonardo (ATmega32U4) | Sí | Montaje de esta práctica |
| Micro / Pro Micro ATmega32U4 | Sí | Adaptar el mapa de pines |

Para Arduino UNO y su comunicación Serial, consulta la [sección 6](06-arduino.md). Esta práctica se centra exclusivamente en el Leonardo.

Consulta el [mapa oficial del Leonardo](https://docs.arduino.cc/resources/pinouts/A000057-full-pinout.pdf) y la [biblioteca Keyboard](https://docs.arduino.cc/language-reference/en/functions/usb/Keyboard/).

## 6B.2. Montaje de cinco sensores

| Sensor | Señal hacia Leonardo | Activación | Tecla |
| --- | --- | --- | --- |
| Infrarrojo de proximidad | OUT/DO → D2 | LOW | → Derecha |
| Módulo LDR de luz | DO → D3 | LOW | ← Izquierda |
| Touch capacitivo TTP223 | OUT → D4 | HIGH | ↑ Arriba |
| Ultrasónico HC-SR04 | TRIG → D5, ECHO → D7 | Distancia ≤ 150 cm | ↓ Abajo |
| Módulo micrófono (p. ej. KY-038) | DO → D0 | LOW | Espacio |

Conectar VCC de cada módulo compatible con 5 V al riel positivo de la protoboard y GND al riel común. Los terminales AO de los módulos LDR y micrófono no se utilizan. La LDR de dos terminales sin módulo necesita un divisor de tensión y otro código.

~~~text
Leonardo 5V  ── riel +5V ── VCC de los cinco módulos
Leonardo GND ── riel GND ── GND de los cinco módulos

D2 ← OUT/DO del módulo IR       → tecla derecha
D3 ← DO del módulo LDR          → tecla izquierda
D4 ← OUT del Touch              → tecla arriba
D5 → TRIG del HC-SR04
D7 ← ECHO del HC-SR04           → tecla abajo
D0 ← DO del micrófono           → espacio
~~~

!!! warning "Alimentación y montaje"
    Desconecta el USB antes de cambiar cables. Verifica la tensión y las etiquetas de cada módulo; no todos tienen la misma distribución de terminales o polaridad. No alimentes módulos desde pines digitales. Los sensores se alimentan en paralelo: su corriente total más el consumo de la placa ha de quedar por debajo de la capacidad real del puerto USB. El Leonardo original tiene protección USB de 500 mA, que no equivale a 500 mA disponibles exclusivamente para sensores. El HC-SR04 convencional consume aproximadamente 15 mA. Consulta las fichas de tus módulos. Si usas alimentación externa, mantén tierra común y no conectes en paralelo fuentes reguladas de 5 V.

D6 queda libre. D0 es RX de la UART `Serial1`, pero el Leonardo programa por USB nativo y usa `Serial` para el monitor USB. En este sketch no usamos `Serial1`. D0 y D7 admiten interrupciones externas en el Leonardo; no es necesario cambiar el cableado del ultrasonido. Consulta [attachInterrupt](https://docs.arduino.cc/language-reference/en/functions/external-interrupts/attachInterrupt/) y [Arduino Leonardo](https://docs.arduino.cc/hardware/leonardo/).

### 6B.2.1. Características y calibración de cada sensor

Los nombres de modelo de los módulos IR, LDR, Touch y micrófono se usan como referencias típicas cuando no se ha confirmado su referencia comercial exacta. La asignación de pines y las polaridades corresponden al comportamiento observado en nuestro montaje.

| Sensor | Qué detecta | Salida utilizada | Gesto y ajuste |
| --- | --- | --- | --- |
| Infrarrojo de proximidad (módulo emisor/receptor) | Reflexión de luz IR de un objeto | OUT/DO activa en LOW | Acercar una mano sin tocar; ajustar el potenciómetro para el alcance deseado. La distancia depende de material, ángulo e iluminación. |
| LDR (módulo de fotorresistencia con comparador) | Variación de iluminación; resistencia dependiente de luz | DO activa en LOW | Cubrir el sensor o cambiar la luz; ajustar el umbral del módulo bajo la iluminación real. AO permitiría lectura continua, pero aquí no se usa. |
| Touch capacitivo (tipo TTP223) | Cambio de capacitancia al acercar/tocar el electrodo | OUT activa en HIGH | Tocar para sostener ↑ y retirar el dedo para liberarla. Utilizar modo momentáneo, no conmutado. |
| HC-SR04 ultrasónico | Distancia física por tiempo de vuelo del eco | TRIG entrada de disparo y ECHO salida de pulso | Aproximar mano/cuerpo hasta 1,50 m; orientar a un espacio libre de paredes próximas. |
| Micrófono de umbral (tipo KY-038 o equivalente) | Picos de amplitud sonora, no palabras ni frecuencia | DO activa en LOW | Aplaudir o producir percusión; ajustar el potenciómetro hasta que el LED de detección responda al sonido deseado. AO queda libre. |

### 6B.2.2. Laboratorio visual e interactivo

Explora el funcionamiento de los cinco sensores con las ilustraciones de los módulos y sus controles. El simulador muestra el estado de la señal, la tecla virtual y la respuesta según el programa V3. En el modo **Probar teclado / Leonardo**, también puedes comprobar las teclas reales que llegan desde el dispositivo conectado por USB.

<a href="../examples/leonardo-sensores/" target="_blank" rel="noopener" class="md-button md-button--primary">Abrir laboratorio en pantalla completa</a>

<iframe src="../examples/leonardo-sensores/" title="Laboratorio interactivo de los cinco sensores del Arduino Leonardo" loading="lazy" style="width:100%;height:1070px;border:1px solid var(--md-default-fg-color--lighter);border-radius:12px;background:transparent;" allowfullscreen></iframe>

!!! note "Interpretación de las imágenes"
    Las imágenes son ilustraciones didácticas originales de módulos representativos, no fotografías del montaje físico del proyecto. Cada tarjeta incluye una referencia externa con fotografías. Los umbrales del IR y LDR utilizados para simular son orientativos; el rango de 150/160 cm y la separación de 200 ms del micrófono corresponden al código V3.

### 6B.2.3. Comportamiento de las teclas

- **IR, LDR y Touch:** la flecha permanece presionada mientras la entrada está activa, igual que un contacto del Makey Makey.
- **HC-SR04:** inicia ↓ tras dos mediciones consecutivas dentro de 2–150 cm; libera ↓ tras tres mediciones consecutivas a 160 cm o más, o sin eco válido. Entre 150 y 160 cm conserva el estado.
- **Micrófono:** un flanco descendente en D0 se registra mediante interrupción; se envía una pulsación breve de SPACE con separación mínima de 200 ms. No se mantiene SPACE pulsado. Si solo responde a golpes fuertes, revisa el umbral del módulo: el software no puede recuperar un pulso que DO nunca generó.

**Materiales:** 1 Leonardo, 1 cable USB de datos, 1 protoboard, cinco módulos compatibles con 5 V, cables Dupont; opcionalmente multímetro para comprobar VCC y GND. El módulo PIR probado anteriormente no forma parte del montaje definitivo.

## 6B.3. Instalación, pruebas individuales y calibración

1. En Arduino IDE selecciona **Herramientas → Placa → Arduino AVR Boards → Arduino Leonardo**, y el puerto correspondiente.
2. Carga un único sketch a la vez. Cada archivo INO debe abrirse desde una carpeta del mismo nombre.
3. Puedes comenzar con cinco contactos normalmente abiertos, uno entre cada D2–D6 y GND: [descargar código de cinco contactos (.ino)](descargas/arduino-leonardo/leonardo_cinco_contactos/leonardo_cinco_contactos.ino). Este código no es el apropiado para el Touch activo en HIGH ni el ultrasónico; es una primera prueba del teclado USB.
4. Abre un editor de texto, enfócalo y verifica flechas y espacio; desconecta el USB si se envían teclas inesperadas.
5. Después prueba los sensores por separado e integra todos con el sketch final.

**Sin teclado HID durante el diagnóstico:** [descargar diagnóstico digital (.ino)](descargas/arduino-leonardo/diagnostico_digital/diagnostico_digital.ino). Abre el Monitor serie a **115200 baudios**. Para IR, LDR y Touch aparecen cambios ACTIVO/LIBRE; para el micrófono, conectado a D0, se cuentan flancos detectados cada 100 ms, sin enviar SPACE. Regula los potenciómetros de IR, LDR y micrófono; verifica la polaridad real. El Touch debe usar modo momentáneo, no conmutado.

~~~cpp
// Diagnóstico digital V3 — Leonardo, sin emitir teclas HID.
// Conectar D4 al Touch antes de probar. Micrófono DO en D0.
const byte pines[] = {2, 3, 4};
const byte activo[] = {LOW, LOW, HIGH};
const char* nombres[] = {"IR", "LDR", "TOUCH"};
bool anterior[3];
const byte pinMic = 0;
volatile unsigned int pulsosMic = 0;
unsigned long ultimaLectura = 0;

void capturarMic() {
  if (pulsosMic < 65535U) pulsosMic++;
}

void setup() {
  Serial.begin(115200);
  for (byte i = 0; i < 3; i++) {
    pinMode(pines[i], activo[i] == LOW ? INPUT_PULLUP : INPUT);
    anterior[i] = digitalRead(pines[i]) == activo[i];
  }
  pinMode(pinMic, INPUT_PULLUP);
  attachInterrupt(digitalPinToInterrupt(pinMic), capturarMic, FALLING);
}

void loop() {
  for (byte i = 0; i < 3; i++) {
    bool estado = digitalRead(pines[i]) == activo[i];
    if (estado != anterior[i]) {
      if (Serial) {
        Serial.print(nombres[i]);
        Serial.print(" D");
        Serial.print(pines[i]);
        Serial.println(estado ? " ACTIVO" : " LIBRE");
      }
      anterior[i] = estado;
    }
  }

  if (millis() - ultimaLectura >= 100) {
    ultimaLectura = millis();
    noInterrupts();
    unsigned int n = pulsosMic;
    pulsosMic = 0;
    interrupts();
    if (Serial && n > 0) {
      Serial.print("MIC D0: flancos detectados = ");
      Serial.println(n);
    }
  }
}
~~~

### Prueba del ultrasónico HC-SR04

El módulo emite ultrasonido al recibir un pulso en TRIG. La duración de ECHO permite estimar la distancia en centímetros (microsegundos / 58). Rango nominal aproximado 2–400 cm; depende de la superficie, ángulo y entorno. [Ficha técnica HC-SR04](https://cdn.sparkfun.com/datasheets/Sensors/Proximity/HCSR04.pdf).

[Descargar diagnóstico HC-SR04 (.ino)](descargas/arduino-leonardo/diagnostico_hcsr04/diagnostico_hcsr04.ino). Conecta TRIG a D5 y ECHO a D7; abre el Monitor serie a **9600 baudios**. Acerca y aleja la mano. En la prueba realizada se midieron alrededor de 4 cm con la mano y 167 cm al retirarla; si aparece «Sin respuesta del sensor», comprueba alimentación, conexiones y módulo. Un eco perdido no equivale a distancia cero.

~~~cpp
const byte trig = 5, echo = 7;
void setup() {
  Serial.begin(9600);
  pinMode(trig, OUTPUT);
  pinMode(echo, INPUT);
  digitalWrite(trig, LOW);
}
void loop() {
  digitalWrite(trig, LOW);
  delayMicroseconds(2);
  digitalWrite(trig, HIGH);
  delayMicroseconds(10);
  digitalWrite(trig, LOW);
  unsigned long duracion = pulseIn(echo, HIGH, 30000UL);
  if (!duracion) Serial.println("Sin respuesta del sensor");
  else {
    Serial.print("Distancia: ");
    Serial.print(duracion / 58.0);
    Serial.println(" cm");
  }
  delay(100);
}
~~~

## 6B.4. Código completo V3: Leonardo multisensor

[Descargar leonardo_multisensor.ino](descargas/arduino-leonardo/leonardo_multisensor/leonardo_multisensor.ino) (programa completo de referencia; abrir desde una carpeta con el mismo nombre).

- Ultrasonido y micrófono usan interrupciones: no se espera de forma bloqueante a que termine el eco.
- Dos mediciones cercanas y tres lejanas confirman los cambios de estado del ultrasónico; el ciclo es de 70 ms.
- El micrófono registra flancos cortos, con una separación mínima de 200 ms entre pulsaciones.
- Para probar sin micrófono, cambia `usarMicrofono = false`. Para visualizar las distancias y los eventos de espacio en el monitor USB (115200), cambia `diagnostico = true`; mantén el diagnóstico desactivado durante escena.

~~~cpp
#include <Keyboard.h>

// Cuerpo, sensor y escena — Leonardo multisensor V3 (diciembre 2026).
// D0: MIC DO, D2: IR, D3: LDR DO, D4: Touch, D5: TRIG, D7: ECHO.
// D6 queda libre. D0 no se usa con Serial1 en este sketch.

const byte pines[] = {2, 3, 4};
const uint8_t teclas[] = {KEY_RIGHT_ARROW, KEY_LEFT_ARROW, KEY_UP_ARROW};
const byte activo[] = {LOW, LOW, HIGH};
bool anterior[3] = {false, false, false};

// Micrófono: captura de flancos de bajada, pulso único de espacio.
const bool usarMicrofono = true;
const byte pinMicrofono = 0;
const unsigned long intervaloSonido = 200;
unsigned long ultimoSonido = 0;
volatile bool pulsoMicrofono = false;

// Ultrasónico: medición por interrupción y filtro de estabilidad.
const byte trig = 5;
const byte echo = 7;
const float distanciaActivacion = 150;
const float distanciaLiberacion = 160;
const unsigned long intervaloMedicion = 70;
const unsigned long esperaEco = 14000;
bool abajoPresionada = false;
byte cerca = 0;
byte lejos = 0;
unsigned long ultimaMedicion = 0;
unsigned long inicioMedicion = 0;
bool medicionPendiente = false;
volatile byte faseEco = 0;
volatile unsigned long inicioEco = 0;
volatile unsigned long duracionEco = 0;

const bool diagnostico = false;

void setup() {
  for (byte i = 0; i < 3; i++) {
    pinMode(pines[i], activo[i] == LOW ? INPUT_PULLUP : INPUT);
  }
  pinMode(pinMicrofono, INPUT_PULLUP);
  pinMode(trig, OUTPUT);
  pinMode(echo, INPUT);
  digitalWrite(trig, LOW);

  if (diagnostico) Serial.begin(115200);

  delay(3000);
  Keyboard.begin();

  if (usarMicrofono) {
    attachInterrupt(digitalPinToInterrupt(pinMicrofono), capturarSonido, FALLING);
  }
  attachInterrupt(digitalPinToInterrupt(echo), capturarEco, CHANGE);
}

void loop() {
  leerSensoresDigitales();
  leerMicrofono();
  leerUltrasonico();
}

void leerSensoresDigitales() {
  for (byte i = 0; i < 3; i++) {
    bool estado = digitalRead(pines[i]) == activo[i];
    if (estado != anterior[i]) {
      if (estado) Keyboard.press(teclas[i]);
      else Keyboard.release(teclas[i]);
      anterior[i] = estado;
    }
  }
}

void capturarSonido() {
  pulsoMicrofono = true;
}

void leerMicrofono() {
  if (!usarMicrofono) return;

  noInterrupts();
  bool sonido = pulsoMicrofono;
  pulsoMicrofono = false;
  interrupts();

  unsigned long ahora = millis();
  if (sonido && ahora - ultimoSonido >= intervaloSonido) {
    Keyboard.write(' ');
    ultimoSonido = ahora;
    if (diagnostico && Serial) Serial.println("MICROFONO: ESPACIO");
  }
}

void capturarEco() {
  unsigned long ahora = micros();

  if (digitalRead(echo) == HIGH) {
    if (faseEco == 1) {
      inicioEco = ahora;
      faseEco = 2;
    }
  } else {
    if (faseEco == 2) {
      duracionEco = ahora - inicioEco;
      faseEco = 3;
    }
  }
}

void leerUltrasonico() {
  if (medicionPendiente) {
    unsigned long duracion = 0;
    bool lista = false;
    bool agotado = micros() - inicioMedicion >= esperaEco;

    noInterrupts();
    if (faseEco == 3) {
      duracion = duracionEco;
      faseEco = 0;
      lista = true;
    } else if (agotado) {
      faseEco = 0;
    }
    interrupts();

    if (lista) {
      medicionPendiente = false;
      actualizarDistancia(duracion / 58.0);
    } else if (agotado) {
      medicionPendiente = false;
      actualizarDistancia(999);
    }
  }

  if (!medicionPendiente && millis() - ultimaMedicion >= intervaloMedicion) {
    ultimaMedicion = millis();

    if (digitalRead(echo) == HIGH) {
      actualizarDistancia(999);
      return;
    }

    noInterrupts();
    faseEco = 1;
    duracionEco = 0;
    interrupts();

    inicioMedicion = micros();
    medicionPendiente = true;

    digitalWrite(trig, LOW);
    delayMicroseconds(2);
    digitalWrite(trig, HIGH);
    delayMicroseconds(10);
    digitalWrite(trig, LOW);
  }
}

void actualizarDistancia(float distancia) {
  if (diagnostico && Serial) {
    Serial.print("Distancia: ");
    Serial.println(distancia);
  }

  if (distancia >= 2 && distancia <= distanciaActivacion) {
    if (cerca < 2) cerca++;
    lejos = 0;
  } else if (distancia >= distanciaLiberacion || distancia < 2) {
    if (lejos < 3) lejos++;
    cerca = 0;
  } else {
    cerca = 0;
    lejos = 0;
  }

  if (cerca >= 2 && !abajoPresionada) {
    Keyboard.press(KEY_DOWN_ARROW);
    abajoPresionada = true;
  }

  if (lejos >= 3 && abajoPresionada) {
    Keyboard.release(KEY_DOWN_ARROW);
    abajoPresionada = false;
  }
}
~~~

### Calibración de la distancia

| Activación (cm) | Liberación (cm) | esperaEco (µs) |
| --- | --- | --- |
| 30 | 35 | 6000 |
| 100 | 105 | 10000 |
| **150** | **160** | **14000** |
| 200 | 205 | 15000 |
| 300 | 305 | 22000 |

La diferencia entre los umbrales es la histéresis. Una pared a menos de 1,50 m puede mantener ↓ activa. El tiempo de espera de 14 ms en V3 limita el tiempo de recepción del eco, pero no bloquea las demás lecturas. Las confirmaciones sucesivas añaden una latencia de alrededor de uno a tres ciclos de medición; se debe comprobar si es adecuada para el gesto escénico. La tabla muestra ajustes opcionales, no todos verificados físicamente.

## 6B.5. Diagnóstico de activaciones involuntarias

| Síntoma | Acción |
| --- | --- |
| Touch invierte la flecha o la deja sostenida | Configurar D4 activo en HIGH y verificar que el módulo no está en modo toggle. Si D4 queda sin conectar, INPUT puede flotar: conecta el módulo o deshabilita la lectura durante la prueba. |
| PIR activa repetidamente espacio | No mantener espacio presionado; usar pulsación breve y rearmar después de reposo. En el montaje final fue descartado. |
| Espacio aparece sin micrófono | D0 usa INPUT_PULLUP porque la señal prevista es LOW. Si sigue ocurriendo, desconecta también el cable de señal suelto, verifica que D0 no esté conectado accidentalmente a GND u otro pin, y pon usarMicrofono=false mientras pruebas los demás sensores. Vuelve a cargar el sketch correcto y prueba en un editor de texto. |
| Un aplauso dispara varias veces | Ajustar sensibilidad e intervaloSonido. Confirmar la polaridad de DO mediante diagnóstico digital. |
| El micrófono solo responde a golpes fuertes | Comprueba con el diagnóstico si DO produce flancos ante un aplauso normal; ajusta el potenciómetro. No se puede recuperar un evento nunca detectado por el módulo. AO y calibración analógica son una ruta alternativa, no implementada en V3. |
| Ultrasónico no acciona | Probar exclusivamente el diagnóstico HC-SR04; comprobar TRIG D5 y ECHO D7. |
| Ultrasonido mantiene ↓ sin persona | Retirar pared/objetos dentro del rango, reducir el umbral o reorientar. |

El código inicial del PIR empleaba `Keyboard.press` y podía producir repetición de teclado. Se ensayó una versión de pulsación única por evento, con cuatro segundos consecutivos sin movimiento antes de rearmar: [descargar prueba PIR (.ino)](descargas/arduino-leonardo/pir_prueba/pir_prueba.ino). Se conserva como referencia, no forma parte del circuito final; si se retoma el PIR, respeta su tiempo de estabilización y verifica la polaridad.

## 6B.6. Integración audiovisual y prueba de la escena

- Abre [los ejemplos de Makey Makey](05-makey-makey.md). Usa los controles ←, →, ↑, ↓ y SPACE que admita cada ejercicio; algunos también usan W u otras teclas, que no están asignadas a estos cinco sensores.
- Da el foco a la página y activa el audio con un gesto si el navegador lo requiere.
- Prueba un sensor a la vez, luego todos: diferentes gestos se pueden combinar.
- La detección de distancia responde a objetos/presencia, no necesariamente movimiento. El contacto TTP223 no requiere cerrar un circuito corporal con EARTH como Makey Makey.

!!! note "Estado de las pruebas"
    En las pruebas de diciembre se verificaron individualmente el IR, LDR, Touch, micrófono y HC-SR04. Se integraron físicamente los cinco; la versión V2 mejoró el ultrasonido y V3, con el micrófono en D0, fue reportada como aparentemente funcional. No se dispone aún de una medición cuantitativa de latencia ni evidencia de una sesión prolongada con la V3. Antes de una presentación, prueba todos los sensores a la vez bajo las condiciones reales de luz, sonido y distancia.

### Evolución del prototipo

| Versión | Cambios y aprendizaje |
| --- | --- |
| V1 | Entradas digitales y teclado HID; Touch en HIGH, micrófono en D6 y eco mediante pulseIn; alcance ultrasónico ampliado inicialmente a 2 m. |
| V2 | Alcance reducido a 1,5 m, histéresis 150/160 cm, confirmación 2/3 lecturas e interrupción de ECHO en D7. |
| V3 | Micrófono trasladado de D6 a D0, captura FALLING por interrupción y pulsación única con intervalo de 200 ms. Se elimina el filtro de reposo de 50 ms que podía dificultar la detección. Se mantiene la lógica ultrasónica V2. |

**Práctica de cierre:** documenta el montaje, registra qué acciones activan las cinco teclas y presenta un video breve con una escena sonora y visual controlada corporalmente.

[Volver a Arduino e interfaces físicas](06-arduino.md) · [Comunicación hardware–software](07-comunicacion.md)
