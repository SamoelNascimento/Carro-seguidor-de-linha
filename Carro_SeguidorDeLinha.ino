#include <Servo.h>
const int PINO_SERVO = 8;

const int PINO_TRIG_TAMPA = 10;
const int PINO_ECHO_TAMPA = 9;

const int PINO_TRIG_NIVEL = 13;
const int PINO_ECHO_NIVEL = 12;

const int PINO_LED_R = 6;
const int PINO_LED_G = 5;
const int PINO_LED_B = 3;

// --- CALIBRACAO ---
const int DISTANCIA_ABRIR = 15; // cm para abrir
const int DISTANCIA_CHEIA = 8;  // cm para cheia
const int TEMPO_ABERTO = 4500;  // 4 segundos

Servo meuServo;

// --- FUNCAO DE MEDIR ---
long medirDistancia(int trigPin, int echoPin) {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  long duracao = pulseIn(echoPin, HIGH);
  long distancia = duracao / 58;
  return distancia;
}

// --- FUNCAO DE COR ---
void definirCor(int r, int g, int b) {
  // Se as cores ficarem erradas, avise que invertemos aqui
  analogWrite(PINO_LED_R, r);
  analogWrite(PINO_LED_G, g);
  analogWrite(PINO_LED_B, b);
}

// --- SETUP ---
void setup() {
  Serial.begin(9600);

  pinMode(PINO_TRIG_TAMPA, OUTPUT);
  pinMode(PINO_ECHO_TAMPA, INPUT);
  
  pinMode(PINO_TRIG_NIVEL, OUTPUT);
  pinMode(PINO_ECHO_NIVEL, INPUT);

  pinMode(PINO_LED_R, OUTPUT);
  pinMode(PINO_LED_G, OUTPUT);
  pinMode(PINO_LED_B, OUTPUT);

  meuServo.attach(PINO_SERVO);
  meuServo.write(135); // Comeca fechada (ajuste se precisar)
  
  // Pisca LED Azul no inicio
  definirCor(0, 0, 255); delay(500);
  definirCor(0, 0, 0);
}

// --- LOOP ---
void loop() {
  // 1. Le sensor da mao
  long distTampa = medirDistancia(PINO_TRIG_TAMPA, PINO_ECHO_TAMPA);
  delay(20); 

  // 2. Logica
  if (distTampa < DISTANCIA_ABRIR && distTampa > 0) {
    // --- ABRINDO ---
    definirCor(0, 255, 0); // Verde
    meuServo.write(45);    // Angulo aberta
    delay(TEMPO_ABERTO);
    
  } else {
    // --- FECHADA ---
    meuServo.write(135); // Angulo fechada
    
    // Le sensor do lixo
    long distNivel = medirDistancia(PINO_TRIG_NIVEL, PINO_ECHO_NIVEL);
    
    if (distNivel < DISTANCIA_CHEIA && distNivel > 0) {
      definirCor(255, 0, 0); // Vermelho (Cheia)
    } else {
      definirCor(0, 0, 255); // Azul (Vazia)
    }
  }
  delay(100);
}