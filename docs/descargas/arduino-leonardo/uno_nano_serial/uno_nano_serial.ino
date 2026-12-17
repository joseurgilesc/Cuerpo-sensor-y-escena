// Arduino UNO R3 o Nano clasico: cinco contactos digitales activos en LOW.
const byte pines[] = {2, 3, 4, 5, 6};
void setup() {
  Serial.begin(115200);
  for (byte i = 0; i < 5; i++) pinMode(pines[i], INPUT_PULLUP);
}
void loop() {
  for (byte i = 0; i < 5; i++) {
    Serial.print(digitalRead(pines[i]) == LOW ? 1 : 0);
    if (i < 4) Serial.print(',');
  }
  Serial.println();
  delay(20);
}
