#include <Servo.h>

// Cria os objetos para os 5 dedos
Servo polegar, indicador, medio, anelar, minimo;

// Pino analógico do sinal EOG (eletrodos acima e abaixo do olho)
const int eogPin = A0;

// Pinos digitais dos servomotores
const int pinServos[5] = {3, 5, 6, 9, 10};

// Mão aberta (mãos 1, 3, 4 e 5)
// Mãos 2, 6, 7 e 8: aqui use {20, 160, 160, 160, 160} e, nos for,
// troque ang por 180 - ang e 180 - ang por ang dentro dos write
const int servoRestAngles[] = {160, 20, 20, 20, 20};

// Ajuste pelo Monitor Serial
const int limiarcima = 600;     // olhar pra cima e piscar: sinal sobe
const int limiarbaixo = 400;    // olhar pra baixo: sinal desce
const int tempopiscada = 400;   // até 400 ms acima do limiarcima = piscada
const int tempoolhar = 800;     // 800 ms ou mais acima do limiarcima = olhou pra cima

void setup() {
  polegar.attach(pinServos[0]);
  indicador.attach(pinServos[1]);
  medio.attach(pinServos[2]);
  anelar.attach(pinServos[3]);
  minimo.attach(pinServos[4]);

  // Começa com a mão aberta
  polegar.write(servoRestAngles[0]);
  indicador.write(servoRestAngles[1]);
  medio.write(servoRestAngles[2]);
  anelar.write(servoRestAngles[3]);
  minimo.write(servoRestAngles[4]);

  pinMode(eogPin, INPUT);

  Serial.begin(19200);
}

void loop() {
  int eogValue = analogRead(eogPin);
  Serial.println(eogValue);

  if (eogValue >= limiarcima) {
    // O sinal subiu: pode ser olhar pra cima ou piscada.
    // Conta quanto tempo ele fica acima do limiar.
    unsigned long inicio = millis();
    while (analogRead(eogPin) >= limiarcima && millis() - inicio < tempoolhar) {
      delay(2);
    }
    unsigned long duracao = millis() - inicio;

    if (duracao >= tempoolhar) {
      // Olhou pra cima: Paz (fecha polegar, anelar e mínimo)
      for (int ang = 20; ang <= 160; ang++) {
        polegar.write(180 - ang);   // o polegar gira ao contrário
        anelar.write(ang);
        minimo.write(ang);
        delay(10);
      }
      delay(2000);   // segura o gesto

      // Volta para a mão aberta
      for (int ang = 160; ang >= 20; ang--) {
        polegar.write(180 - ang);
        anelar.write(ang);
        minimo.write(ang);
        delay(10);
      }

    } else if (duracao <= tempopiscada) {
      // Piscou: Joinha (fecha indicador, médio, anelar e mínimo)
      for (int ang = 20; ang <= 160; ang++) {
        indicador.write(ang);
        medio.write(ang);
        anelar.write(ang);
        minimo.write(ang);
        delay(10);
      }
      delay(2000);   // segura o gesto

      // Volta para a mão aberta
      for (int ang = 160; ang >= 20; ang--) {
        indicador.write(ang);
        medio.write(ang);
        anelar.write(ang);
        minimo.write(ang);
        delay(10);
      }
    }

    // Espera o sinal voltar ao repouso
    while (analogRead(eogPin) >= limiarcima) {
      delay(5);
    }
    delay(300);

  } else if (eogValue <= limiarbaixo) {
    // Olhou pra baixo: Homem-Aranha (fecha médio e anelar)
    for (int ang = 20; ang <= 160; ang++) {
      medio.write(ang);
      anelar.write(ang);
      delay(10);
    }
    delay(2000);   // segura o gesto

    // Volta para a mão aberta
    for (int ang = 160; ang >= 20; ang--) {
      medio.write(ang);
      anelar.write(ang);
      delay(10);
    }

    // Espera o sinal voltar ao repouso
    while (analogRead(eogPin) <= limiarbaixo) {
      delay(5);
    }
    delay(300);
  }

  delay(10);
}
