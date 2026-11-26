#ifndef MOBO_SERVOS_H
#define MOBO_SERVOS_H

#include <Arduino.h>

enum ServoId : uint8_t {
  BASE = 0,
  COTOVELO = 1,
  PULSO = 2,
  GARRA = 3,
  ARTICULACAO = 4,
};

struct ServoConfig {
  const char *nome;
  uint8_t canal;
  int minimo;
  int maximo;
  int atual;
  int velocidade;
  int alvo;
};

void iniciarServos();
void pararServos();
void definirVelocidadeServo(ServoId id, int velocidade);
void definirAlvoServo(ServoId id, int alvo);
void atualizarServos();
bool servosEmMovimento();

#endif
