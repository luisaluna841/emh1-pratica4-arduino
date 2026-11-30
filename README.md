# EMH1 - Prática 4: Arduino

Sketches para Arduino Uno.

| Sketch | O que faz |
|---|---|
| `01_leds_servo` | Sequência de LEDs (pinos 5, 6 e 7) e varredura do servo (pino 4) |
| `02_serial_eco` | Recebe e devolve dados pela serial, sem `delay` |
| `03_tempo_conversao_ad` | Mede o tempo de conversão do A/D (código do slide da disciplina) |
| `04_aquisicao_sinal` | Amostra A0 a 100 Hz e envia a tensão ao computador |
| `05_mao_robotica_eog` | Aciona gestos da mão robótica conforme o sinal de EOG em A0 |
| `06_mao_robotica_eog_vertical` | Gestos da mão robótica com EOG vertical: olhar pra cima (Paz), olhar pra baixo (Homem-Aranha) e piscar (Joinha) |

Os sketches 02 a 06 usam a serial a 19200 bps.

**Atenção:** a entrada A0 aceita somente de 0 a 5 V.
