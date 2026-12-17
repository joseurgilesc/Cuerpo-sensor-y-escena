#include <Keyboard.h>
// Cinco pulsadores/contactos normalmente abiertos entre D2-D6 y GND.
const byte pines[] = {2, 3, 4, 5, 6};
const uint8_t teclas[] = {KEY_RIGHT_ARROW, KEY_LEFT_ARROW, KEY_UP_ARROW, KEY_DOWN_ARROW, ' '};
bool anterior[5] = {false};
void setup() {
  for (byte i = 0; i < 5; i++) pinMode(pines[i], INPUT_PULLUP);
  delay(3000);
  Keyboard.begin();
}
void loop() {
  for (byte i = 0; i < 5; i++) {
    bool estado = digitalRead(pines[i]) == LOW;
    if (estado != anterior[i]) {
      if (estado) Keyboard.press(teclas[i]);
      else Keyboard.release(teclas[i]);
      anterior[i] = estado;
    }
  }
  delay(20);
}
