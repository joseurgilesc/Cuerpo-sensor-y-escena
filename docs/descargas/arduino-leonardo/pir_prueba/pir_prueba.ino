#include <Keyboard.h>
// Prueba alternativa descartada en el montaje final. PIR activo en HIGH, OUT a D6.
const byte pir = 6;
const unsigned long espera = 4000;
unsigned long ultimoMovimiento = 0;
bool habilitado = false;
void setup() {
  pinMode(pir, INPUT);
  delay(3000);
  Keyboard.begin();
  ultimoMovimiento = millis();
}
void loop() {
  unsigned long ahora = millis();
  if (digitalRead(pir) == HIGH) {
    ultimoMovimiento = ahora;
    if (habilitado) {
      Keyboard.write(' ');
      habilitado = false;
    }
  } else if (ahora - ultimoMovimiento >= espera) {
    habilitado = true;
  }
}
