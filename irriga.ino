const int rele = 5;

long tempoLigado = 40000;
long tempoDesligado = 10000;

void setup() {
    pinMode(rele, OUTPUT);
}

void loop() {
    digitalWrite(rele, HIGH);
    delay(tempoDesligado);

    digitalWrite(rele, LOW);
    delay(tempoLigado);
}