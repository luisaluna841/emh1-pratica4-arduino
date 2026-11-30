#include <Servo.h>

// Cria os objetos para os 5 dedos
Servo polegar, indicador, medio, anelar, minimo;

// Pino analógico do sinal EOG
const int eogPin = A0;

// Pinos digitais dos servomotores
const int pinServos[5] = {3, 5, 6, 9, 10};

// Mão aberta (mãos 1, 3, 4 e 5)
// Mãos 2, 6, 7 e 8: troque todo 20 por 160 e todo 160 por 20 no código
const int servoRestAngles[] = {160, 20, 20, 20, 20};

// Ajuste pelo Monitor Serial
const int valordolimiar = 600;        // um lado: sinal sobe
const int valordolimiarbaixo = 400;   // outro lado: sinal desce

void setup() {
  DDRB = DDRB | B11111100;
  polegar.attach(pinServos[0]);
  indicador.attach(pinServos[1]);
  medio.attach(pinServos[2]);
  anelar.attach(pinServos[3]);
  minimo.attach(pinServos[4]);

  pinMode(eogPin, INPUT);

  Serial.begin(19200);
}

void loop() {
  int eogValue = analogRead(eogPin);
  Serial.println(eogValue);

  if (eogValue >= valordolimiar) {
    // Olhou para um lado: Paz
    polegar.write(20);
    indicador.write(20);
    medio.write(20);
    anelar.write(160);
    minimo.write(160);
    delay(2000);   // segura o gesto

  } else if (eogValue <= valordolimiarbaixo) {
    // Olhou para o outro lado: Homem-Aranha
    polegar.write(160);
    indicador.write(20);
    medio.write(160);
    anelar.write(160);
    minimo.write(20);
    delay(2000);   // segura o gesto

  } else {
    // Olhou para o centro: mão aberta
    polegar.write(servoRestAngles[0]);
    indicador.write(servoRestAngles[1]);
    medio.write(servoRestAngles[2]);
    anelar.write(servoRestAngles[3]);
    minimo.write(servoRestAngles[4]);
  }

  delay(10);
}
