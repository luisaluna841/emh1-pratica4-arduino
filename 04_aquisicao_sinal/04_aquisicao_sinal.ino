const int pinoSinal = A0;
const unsigned long intervalo = 10000;   // 10000 us = 100 amostras/s
unsigned long tempo_anterior = 0;

int valor;
float tensao;

void setup() {
  Serial.begin(19200);
}

void loop() {
  if (micros() - tempo_anterior >= intervalo) {
    tempo_anterior += intervalo;

    valor = analogRead(pinoSinal);       // 0 a 1023
    tensao = valor * 5.0 / 1024.0;       // converte para volts

    Serial.println(tensao);              // envia ao computador
  }
}
