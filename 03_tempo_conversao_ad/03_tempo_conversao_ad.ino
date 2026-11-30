// Mede o tempo de conversão do A/D (sem delay)
// Adaptado do código apresentado no slide da disciplina

unsigned long tempo_inicio;
unsigned long tempo_fim;
unsigned long valor;

unsigned long tempo_anterior = 0;
const unsigned long intervalo = 500000;   // 500000 us = 500 ms

void setup() {
  Serial.begin(19200);
}

void loop() {
  if (micros() - tempo_anterior >= intervalo) {
    tempo_anterior += intervalo;

    tempo_inicio = micros();
    valor = analogRead(0);
    tempo_fim = micros();

    Serial.print("Valor = ");
    Serial.print(valor);
    Serial.print(" -- Tempo leitura = ");
    Serial.print(tempo_fim - tempo_inicio);
    Serial.println(" us");
  }
}
