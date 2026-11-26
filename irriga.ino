// =================================
// Projeto IrrigaAI
// Irrigacao automatica por tempo
// Arduino Uno - Sem sensor
// =================================

const int RELE = 5;

// Tempos em milissegundos
const unsigned long TEMPO_IRRIGACAO = 3000;   // bomba ligada
const unsigned long TEMPO_ESPERA    = 30000;  // bomba desligada entre ciclos

// Muitos modulos de rele funcionam em LOW
const bool RELE_ATIVO_LOW = true;

bool bombaLigada = false;
unsigned long tempoAnterior = 0;

void controlarBomba(bool ligar) {
  bombaLigada = ligar;

  if (RELE_ATIVO_LOW) {
    digitalWrite(RELE, ligar ? LOW : HIGH);
  } else {
    digitalWrite(RELE, ligar ? HIGH : LOW);
  }
}

void setup() {
  Serial.begin(9600);

  // Define o nivel "desligado" ANTES de virar saida,
  // evitando um pulso no rele ao ligar o Arduino
  digitalWrite(RELE, RELE_ATIVO_LOW ? HIGH : LOW);
  pinMode(RELE, OUTPUT);

  controlarBomba(false);
  tempoAnterior = millis();

  Serial.println(F("IrrigaAI iniciado!"));
  Serial.println(F("Sistema automatico por tempo."));
}

void loop() {
  unsigned long tempoAtual = millis();

  if (!bombaLigada && tempoAtual - tempoAnterior >= TEMPO_ESPERA) {
    // Hora de irrigar
    controlarBomba(true);
    tempoAnterior = tempoAtual;
    Serial.println(F("Irrigacao iniciada!"));

  } else if (bombaLigada && tempoAtual - tempoAnterior >= TEMPO_IRRIGACAO) {
    // Terminou a irrigacao
    controlarBomba(false);
    tempoAnterior = tempoAtual;
    Serial.println(F("Irrigacao finalizada!"));
    Serial.println(F("Aguardando proximo ciclo..."));
  }
}