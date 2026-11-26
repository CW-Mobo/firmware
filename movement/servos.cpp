#include "servos.h"

#include <Adafruit_PWMServoDriver.h>
#include <Wire.h>

#include "config.h"

namespace {
Adafruit_PWMServoDriver pwm(PCA9685_ADDRESS);
bool pcaEncontrado = false;
unsigned long ultimoServo = 0;

ServoConfig servos[5] = {
  {"BASE MG995",       0, 280, 420, 350, 0, 350},
  {"COTOVELO MG995",   1, 280, 420, 350, 0, 350},
  {"PULSO SG90",       2, 280, 420, 350, 0, 350},
  {"GARRA SG90",       3, 300, 420, 350, 0, 350},
  {"ARTICULACAO SG90", 4, 280, 420, 350, 0, 350},
};

void atualizarServo(ServoConfig &servo, int alvo) {
  alvo = constrain(alvo, servo.minimo, servo.maximo);
  if (alvo == servo.atual) return;

  const int delta = constrain(alvo - servo.atual, -2, 2);
  servo.atual += delta;

  Serial.printf("[SERVO] %s | Canal=%d | PWM=%d\n",
                servo.nome, servo.canal, servo.atual);
  if (!MODO_SIMULACAO && pcaEncontrado) {
    pwm.setPWM(servo.canal, 0, servo.atual);
  }
}
}

void iniciarServos() {
  Wire.begin(SDA_PIN, SCL_PIN);
  Wire.beginTransmission(PCA9685_ADDRESS);
  pcaEncontrado = (Wire.endTransmission() == 0);

  if (pcaEncontrado) Serial.println("[OK] PCA9685 encontrado em 0x40");
  else Serial.println("[ERRO] PCA9685 nao encontrado");

  if (!MODO_SIMULACAO && pcaEncontrado) {
    pwm.begin();
    pwm.setPWMFreq(60);
  }
}

void pararServos() {
  for (int i = 0; i < 5; i++) {
    servos[i].velocidade = 0;
    servos[i].alvo = servos[i].atual;
  }
}

void definirVelocidadeServo(ServoId id, int velocidade) {
  ServoConfig &servo = servos[static_cast<uint8_t>(id)];
  servo.velocidade = velocidade;
  if (velocidade == 0) servo.alvo = servo.atual;
}

void definirAlvoServo(ServoId id, int alvo) {
  ServoConfig &servo = servos[static_cast<uint8_t>(id)];
  servo.velocidade = 0;
  servo.alvo = constrain(alvo, servo.minimo, servo.maximo);
}

void atualizarServos() {
  const unsigned long agora = millis();
  if (agora - ultimoServo < INTERVALO_SERVO_MS) return;
  ultimoServo = agora;

  for (int i = 0; i < 5; i++) {
    if (servos[i].velocidade != 0) {
      atualizarServo(servos[i], servos[i].atual + servos[i].velocidade);
    } else if (servos[i].alvo != servos[i].atual) {
      atualizarServo(servos[i], servos[i].alvo);
    }
  }
}

bool servosEmMovimento() {
  for (int i = 0; i < 5; i++) {
    if (servos[i].velocidade != 0 || servos[i].alvo != servos[i].atual) return true;
  }
  return false;
}
