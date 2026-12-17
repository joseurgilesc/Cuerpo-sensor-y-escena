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
