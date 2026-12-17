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
