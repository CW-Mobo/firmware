#include "motores.h"

#include <Arduino.h>

#include "config.h"

namespace {
MovimentoRodas movimentoAtual = MovimentoRodas::Parada;

const char *nomeMovimento(MovimentoRodas movimento) {
  switch (movimento) {
    case MovimentoRodas::Frente: return "frente";
    case MovimentoRodas::Tras: return "tras";
    case MovimentoRodas::Esquerda: return "esquerda";
    case MovimentoRodas::Direita: return "direita";
    default: return "parada";
  }
}
}

void iniciarMotores() {
  if (MODO_SIMULACAO) return;

  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);
  pararMotores();
}

void pararMotores() {
  if (MODO_SIMULACAO) return;
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);
}

void pararRodas() {
  const bool estavaEmMovimento = movimentoAtual != MovimentoRodas::Parada;
  movimentoAtual = MovimentoRodas::Parada;
  pararMotores();
  if (estavaEmMovimento) Serial.println("[RODAS] Paradas");
}

void aplicarRodas(MovimentoRodas movimento) {
  if (movimento == movimentoAtual) return;
  movimentoAtual = movimento;

  bool in1 = false;
  bool in2 = false;
  bool in3 = false;
  bool in4 = false;

  switch (movimento) {
    case MovimentoRodas::Frente: in1 = true; in3 = true; break;
    case MovimentoRodas::Tras: in2 = true; in4 = true; break;
    case MovimentoRodas::Esquerda: in2 = true; in3 = true; break;
    case MovimentoRodas::Direita: in1 = true; in4 = true; break;
    default: break;
  }

  Serial.printf("[RODAS] %s | IN1=%d IN2=%d IN3=%d IN4=%d\n",
                nomeMovimento(movimento), in1, in2, in3, in4);

  if (MODO_SIMULACAO) return;
  pararMotores();
  digitalWrite(IN1, in1 ? HIGH : LOW);
  digitalWrite(IN2, in2 ? HIGH : LOW);
  digitalWrite(IN3, in3 ? HIGH : LOW);
  digitalWrite(IN4, in4 ? HIGH : LOW);
}

bool rodasEmMovimento() {
  return movimentoAtual != MovimentoRodas::Parada;
}
