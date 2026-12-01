
#include <Servo.h>

// Definindo os pinos dos componentes
const int TRIG = 2; // Trig do sensor
const int ECHO = 3; // echo do sensor 
const int INFRAVERMELHO = 4;
const int BUZZER = 6;
const int PINO_SERVO = 9;

// Distancia de percepção do sensor
const int DISTANCIA_LIMITE = 20;
const unsigned long TEMPO_SAIDA = 300;

// Criando o servo motor
Servo porta;

bool pessoaPresente = false;
unsigned long ultimaDeteccao = 0;

void setup() {
  pinMode(TRIG, OUTPUT);
  pinMode(ECHO, INPUT);
  pinMode(BUZZER, OUTPUT);
  pinMode(INFRAVERMELHO, INPUT);

  porta.attach(PINO_SERVO);
  porta.write(0);
}

void loop() {
  
bool deteccaoUltrassonico = temPessoa();
bool deteccaoInfravermelho = digitalRead(INFRAVERMELHO) == LOW;

  // O ultrassonico identifica a primeira aproximacao
  if (deteccaoUltrassonico) {

    if (!pessoaPresente) {
      pessoaPresente = true;
      porta.write(90);
      tocarSom();
    }

    ultimaDeteccao = millis();
  }

  // O infravermelho confirma que a pessoa continua presente
  if (pessoaPresente && deteccaoInfravermelho) {
    ultimaDeteccao = millis();
  }

  // Fecha somente quando os dois sensores deixam de detectar
  if (pessoaPresente &&
      !deteccaoUltrassonico &&
      !deteccaoInfravermelho &&
      millis() - ultimaDeteccao > TEMPO_SAIDA) {

    pessoaPresente = false;
    porta.write(0);
  }

  delay(60);
}

bool temPessoa() {
  digitalWrite(TRIG, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG, LOW);

  long duracao = pulseIn(ECHO, HIGH, 30000);

  if (duracao == 0) {
    return false;
  }

  int distancia = duracao * 0.0343 / 2;
  return distancia <= DISTANCIA_LIMITE;
}

void tocarSom() {
  tone(BUZZER, 988);
  delay(300);
  tone(BUZZER, 784);
  delay(500);
  noTone(BUZZER);
}
