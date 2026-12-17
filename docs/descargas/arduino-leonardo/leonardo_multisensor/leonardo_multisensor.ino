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
