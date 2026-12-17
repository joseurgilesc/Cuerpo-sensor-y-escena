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
