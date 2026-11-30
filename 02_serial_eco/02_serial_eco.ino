// Comunicação serial a 19200 bps - recebe e envia dados (sem delay)

byte byteRead;

void setup() {
  Serial.begin(19200);
}

void loop() {
  if (Serial.available() > 0) {
    byteRead = Serial.read();
    Serial.write(byteRead);
  }
}
