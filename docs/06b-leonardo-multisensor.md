# 6B. Arduino Leonardo como teclado multisensor

> Práctica de aula: controlar imagen y sonido con las cuatro flechas y el espacio, usando cinco sensores distintos y un solo cable USB. No requiere Python, puente Serial ni cambios en los ejemplos web.

## 1. Elige la placa

| Placa | Teclado USB nativo con Keyboard.h | Alternativa |
| --- | --- | --- |
| Leonardo (ATmega32U4) | Sí | Montaje de esta práctica |
| Micro / Pro Micro ATmega32U4 | Sí | Adaptar el mapa de pines |
| UNO R3 / Nano V3 clásico (ATmega328P) | No | Serial + Python o Web Serial en una aplicación compatible |

Consulta el [mapa oficial del Leonardo](https://docs.arduino.cc/resources/pinouts/A000057-full-pinout.pdf) y la [biblioteca Keyboard](https://docs.arduino.cc/language-reference/en/functions/usb/Keyboard/).

## 2. Montaje de cinco sensores

| Sensor | Señal hacia Leonardo | Activación | Tecla |
| --- | --- | --- | --- |
| Infrarrojo de proximidad | OUT/DO → D2 | LOW | → Derecha |
| Módulo LDR de luz | DO → D3 | LOW | ← Izquierda |
| Touch capacitivo TTP223 | OUT → D4 | HIGH | ↑ Arriba |
| Ultrasónico HC-SR04 | TRIG → D5, ECHO → D7 | Distancia ≤ 200 cm | ↓ Abajo |
| Módulo micrófono (p. ej. KY-038) | DO → D6 | LOW | Espacio |

Conectar VCC de cada módulo compatible con 5 V al riel positivo de la protoboard y GND al riel común. Los terminales AO de los módulos LDR y micrófono no se utilizan. La LDR de dos terminales sin módulo necesita un divisor de tensión y otro código.

~~~text
Leonardo 5V  ── riel +5V ── VCC de los cinco módulos
Leonardo GND ── riel GND ── GND de los cinco módulos

D2 ← OUT/DO del módulo IR       → tecla derecha
D3 ← DO del módulo LDR          → tecla izquierda
D4 ← OUT del Touch              → tecla arriba
D5 → TRIG del HC-SR04
D7 ← ECHO del HC-SR04           → tecla abajo
D6 ← DO del micrófono           → espacio
~~~

!!! warning "Alimentación y montaje"
    Desconecta el USB antes de cambiar cables. Verifica la tensión y las etiquetas de cada módulo; no todos tienen la misma distribución de terminales o polaridad. No alimentes módulos desde pines digitales. Los sensores se alimentan en paralelo: su corriente total más el consumo de la placa ha de quedar por debajo de la capacidad real del puerto USB. El Leonardo original tiene protección USB de 500 mA, que no equivale a 500 mA disponibles exclusivamente para sensores. El HC-SR04 convencional consume aproximadamente 15 mA. Consulta las fichas de tus módulos. Si usas alimentación externa, mantén tierra común y no conectes en paralelo fuentes reguladas de 5 V.

## 3. Instalación y prueba inicial

1. En Arduino IDE selecciona **Herramientas → Placa → Arduino AVR Boards → Arduino Leonardo**, y el puerto correspondiente.
2. Carga un único sketch a la vez. Cada archivo INO debe abrirse desde una carpeta del mismo nombre.
3. Puedes comenzar con cinco contactos normalmente abiertos, uno entre cada D2–D6 y GND: [descargar código de cinco contactos (.ino)](descargas/arduino-leonardo/leonardo_cinco_contactos/leonardo_cinco_contactos.ino). Este código no es el apropiado para el Touch activo en HIGH ni el ultrasónico; es una primera prueba del teclado USB.
4. Abre un editor de texto, enfócalo y verifica flechas y espacio; desconecta el USB si se envían teclas inesperadas.
5. Después prueba los sensores por separado e integra todos con el sketch final.

**Sin teclado HID durante el diagnóstico:** [descargar diagnóstico digital (.ino)](descargas/arduino-leonardo/diagnostico_digital/diagnostico_digital.ino). Abre el Monitor serie a **115200 baudios** y toca, cubre o aproxima cada sensor: deben aparecer cambios ACTIVO/LIBRE. Regula los potenciómetros de IR, LDR y micrófono; verifica la polaridad real. El Touch debe usar modo momentáneo, no conmutado.

~~~cpp
// Leer estados sin convertirlos en teclas. En D4 conectar el touch antes de probar.
const byte pines[] = {2, 3, 4, 6};
const byte activo[] = {LOW, LOW, HIGH, LOW};
const char* nombres[] = {"IR", "LDR", "TOUCH", "MIC"};
bool anterior[4];
void setup() {
  Serial.begin(115200);
  for (byte i = 0; i < 4; i++) {
    pinMode(pines[i], activo[i] == LOW ? INPUT_PULLUP : INPUT);
    anterior[i] = digitalRead(pines[i]) == activo[i];
  }
}
void loop() {
  for (byte i = 0; i < 4; i++) {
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

## 4. Código completo: Leonardo multisensor

[Descargar leonardo_multisensor.ino](descargas/arduino-leonardo/leonardo_multisensor/leonardo_multisensor.ino) (programa completo, listo para abrir en Arduino IDE).

- IR, LDR y Touch mantienen la tecla mientras detectan el estímulo y la liberan al cesar.
- El ultrasónico activa ↓ entre 2 y 200 cm, y la libera a partir de 205 cm o si no recibe eco válido dentro del tiempo previsto.
- El micrófono emite una pulsación breve de espacio mediante Keyboard.write, con un mínimo de 200 ms entre disparos. La revisión incorpora reposo digital mínimo de 50 ms para rearmar el micrófono e INPUT_PULLUP en D6.
- Para probar sin micrófono, cambia `usarMicrofono = false` antes de cargar el programa.

~~~cpp
#include <Keyboard.h>

// Cuerpo, sensor y escena | Arduino Leonardo
// D2: IR, D3: LDR digital, D4: Touch, D5: TRIG, D6: microfono, D7: ECHO.
const byte pines[] = {2, 3, 4};
const uint8_t teclas[] = {KEY_RIGHT_ARROW, KEY_LEFT_ARROW, KEY_UP_ARROW};
const byte activo[] = {LOW, LOW, HIGH};
bool anterior[3] = {false, false, false};

// Si el microfono esta desconectado o dispara falsos espacios, poner false.
const bool usarMicrofono = true;
const byte pinMicrofono = 6;
const byte activoMicrofono = LOW;
const unsigned long intervaloSonido = 200;
const unsigned long reposoSonido = 50;
unsigned long ultimoSonido = 0, inicioReposo = 0;
bool enReposo = false, armado = false;

const byte trig = 5, echo = 7;
const float distanciaActivacion = 200, distanciaLiberacion = 205;
const unsigned long intervaloMedicion = 65;
const unsigned long esperaEco = 15000UL;
unsigned long ultimaMedicion = 0;
bool abajoPresionada = false;

void setup() {
  for (byte i = 0; i < 3; i++) {
    pinMode(pines[i], activo[i] == LOW ? INPUT_PULLUP : INPUT);
  }
  pinMode(pinMicrofono, INPUT_PULLUP);
  pinMode(trig, OUTPUT);
  pinMode(echo, INPUT);
  digitalWrite(trig, LOW);
  delay(3000);
  Keyboard.begin();
}

void loop() {
  for (byte i = 0; i < 3; i++) {
    bool estado = digitalRead(pines[i]) == activo[i];
    if (estado != anterior[i]) {
      if (estado) Keyboard.press(teclas[i]);
      else Keyboard.release(teclas[i]);
      anterior[i] = estado;
    }
  }
  leerMicrofono();
  medirUltrasonico();
}

void leerMicrofono() {
  if (!usarMicrofono) return;
  unsigned long ahora = millis();
  bool sonido = digitalRead(pinMicrofono) == activoMicrofono;
  if (!sonido) {
    if (!enReposo) {
      inicioReposo = ahora;
      enReposo = true;
    }
    if (ahora - inicioReposo >= reposoSonido) armado = true;
  } else {
    if (armado && ahora - ultimoSonido >= intervaloSonido) {
      Keyboard.write(' ');
      ultimoSonido = ahora;
    }
    armado = false;
    enReposo = false;
  }
}

void medirUltrasonico() {
  if (millis() - ultimaMedicion < intervaloMedicion) return;
  ultimaMedicion = millis();
  digitalWrite(trig, LOW);
  delayMicroseconds(2);
  digitalWrite(trig, HIGH);
  delayMicroseconds(10);
  digitalWrite(trig, LOW);

  unsigned long duracion = pulseIn(echo, HIGH, esperaEco);
  float distancia = duracion ? duracion / 58.0 : 999.0;
  if (!abajoPresionada && distancia >= 2 && distancia <= distanciaActivacion) {
    Keyboard.press(KEY_DOWN_ARROW);
    abajoPresionada = true;
  } else if (abajoPresionada && distancia >= distanciaLiberacion) {
    Keyboard.release(KEY_DOWN_ARROW);
    abajoPresionada = false;
  }
}
~~~

### Calibrar la distancia

| Activación (cm) | Liberación (cm) | esperaEco (µs) |
| --- | --- | --- |
| 30 | 35 | 6000 |
| 100 | 105 | 10000 |
| 150 | 155 | 12000 |
| 200 | 205 | 15000 |
| 300 | 305 | 22000 |

La diferencia entre las distancias de activación y liberación es una histéresis que evita cambios repetidos al borde del rango. Orienta el sensor hacia espacio libre: una pared dentro de 2 m mantiene activada la flecha. La medición cada 65 ms respeta la separación entre disparos; pulseIn puede bloquear hasta 15 ms y perder transitorios muy cortos del micrófono. Una futura versión mediante interrupciones puede mejorar la respuesta simultánea.

## 5. Diagnóstico de activaciones involuntarias

| Síntoma | Acción |
| --- | --- |
| Touch invierte la flecha o la deja sostenida | Configurar D4 activo en HIGH y verificar que el módulo no está en modo toggle. Si D4 queda sin conectar, INPUT puede flotar: conecta el módulo o deshabilita la lectura durante la prueba. |
| PIR activa repetidamente espacio | No mantener espacio presionado; usar pulsación breve y rearmar después de reposo. En el montaje final fue descartado. |
| Espacio aparece sin micrófono | D6 usa INPUT_PULLUP porque la señal prevista es LOW. Si sigue ocurriendo, desconecta también el cable de señal suelto, verifica que D6 no esté conectado accidentalmente a GND u otro pin, y pon usarMicrofono=false mientras pruebas los demás sensores. Vuelve a cargar el sketch correcto y prueba en un editor de texto. |
| Un aplauso dispara varias veces | Ajustar sensibilidad, intervaloSonido y reposoSonido. Confirmar la polaridad de DO mediante diagnóstico digital. |
| Ultrasónico no acciona | Probar exclusivamente el diagnóstico HC-SR04; comprobar TRIG D5 y ECHO D7. |
| Ultrasonido mantiene ↓ sin persona | Retirar pared/objetos dentro del rango, reducir el umbral o reorientar. |

El código inicial del PIR empleaba `Keyboard.press` y podía producir repetición de teclado. Se ensayó una versión de pulsación única por evento, con cuatro segundos consecutivos sin movimiento antes de rearmar: [descargar prueba PIR (.ino)](descargas/arduino-leonardo/pir_prueba/pir_prueba.ino). Se conserva como referencia, no forma parte del circuito final; si se retoma el PIR, respeta su tiempo de estabilización y verifica la polaridad.

## 6. Probar la escena

- Abre [los ejemplos de Makey Makey](05-makey-makey.md). Usa los controles ←, →, ↑, ↓ y SPACE que admita cada ejercicio; algunos también usan W u otras teclas, que no están asignadas a estos cinco sensores.
- Da el foco a la página y activa el audio con un gesto si el navegador lo requiere.
- Prueba un sensor a la vez, luego todos: diferentes gestos se pueden combinar.
- La detección de distancia responde a objetos/presencia, no necesariamente movimiento. El contacto TTP223 no requiere cerrar un circuito corporal con EARTH como Makey Makey.

!!! note "Estado de las pruebas"
    En el desarrollo se comprobaron el IR, LDR, Touch, detección de aplausos y medición ultrasónica (hasta 2 m configurados). Se informó de espacios no deseados incluso con el micrófono desconectado; el filtro, la opción de deshabilitación y la prueba conjunta son propuestas de verificación, no resultados físicos ya confirmados. Haz una prueba de todos los sensores con un único USB antes de usarlo en una presentación.

## 7. Alternativa para UNO R3 o Nano V3 clásico

Para las placas sin HID USB nativo, se conserva la solución sin modificar firmware: **Serial + puente Python**. El sketch de cinco entradas envía estados 0/1 en orden derecha, izquierda, arriba, abajo y espacio. Trabaja con contactos a GND activos en LOW; para módulos activos HIGH o analógicos debes adaptar la lectura.

- [Descargar sketch UNO/Nano (.ino)](descargas/arduino-leonardo/uno_nano_serial/uno_nano_serial.ino)
- [Descargar puente Python (.py)](descargas/arduino-leonardo/arduino_teclado.py)

~~~bash
py -m pip install pyserial pynput
py arduino_teclado.py COM3
~~~

Cambia COM3 por el puerto real y cierra el Monitor serie antes de ejecutar el puente. Ctrl+C lo detiene y libera las teclas. En macOS/Linux usa python3 y el nombre de puerto correspondiente; en Wayland puede requerirse otra solución. En un navegador compatible, Web Serial es otra ruta, pero requiere adaptar la aplicación web para interpretar los datos: no convierte UNO/Nano en teclados del sistema.

**Práctica:** documenta el montaje, registra qué acciones activan las cinco teclas, y presenta un video breve con una escena sonora/visual controlada corporalmente.

[Volver a Arduino e interfaces físicas](06-arduino.md) · [Comunicación hardware–software](07-comunicacion.md)
