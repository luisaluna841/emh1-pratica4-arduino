#include <Servo.h>

Servo servomotor;

// Declaração dos pinos
int ledVermelho = 5;   // LED vermelho no pino digital 5 (PD5)
int ledVerde = 6;      // LED verde no pino digital 6 (PD6)
int ledAmarelo = 7;    // LED amarelo no pino digital 7 (PD7)
int pinomotor = 4;     // servo motor no pino digital 4

void setup() {
  servomotor.attach(pinomotor);
  servomotor.write(0);

  // DDRD representa o pinMode: bit 1 = saída (OUTPUT)
  // B11100000 = pinos 7, 6 e 5 como saída
  DDRD |= B11100000;
  // PORTD representa o digitalWrite: bit 1 = HIGH (acende os 3 LEDs)
  PORTD |= B11100000;

  delay(3000);

  // PORTD representa o digitalWrite: bit 0 = LOW (apaga os 3 LEDs)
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
