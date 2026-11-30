#include <Servo.h>

Servo servomotor;

int ledVermelho = 5;
int ledVerde = 6;
int ledAmarelo = 7;
int pinomotor = 4;

void setup() {
  servomotor.attach(pinomotor);
  servomotor.write(0);

  DDRD |= B11100000;
  PORTD |= B11100000;

  delay(3000);

  PORTD &= ~B11100000;
}

void loop() {
  for (int i = 0; i < 3; i++) {
    digitalWrite(ledVerde, HIGH);
    delay(3000);
    digitalWrite(ledVerde, LOW);

    digitalWrite(ledAmarelo, HIGH);
    delay(3000);
    digitalWrite(ledAmarelo, LOW);

    digitalWrite(ledVermelho, HIGH);
    delay(3000);
    digitalWrite(ledVermelho, LOW);
  }

  for (int angulo = 0; angulo <= 180; angulo += 10) {
    servomotor.write(angulo);
    delay(200);
  }

  for (int angulo = 180; angulo >= 0; angulo -= 10) {
    servomotor.write(angulo);
    delay(200);
  }
}
