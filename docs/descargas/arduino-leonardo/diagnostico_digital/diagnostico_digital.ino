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
