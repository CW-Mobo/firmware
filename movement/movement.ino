#include <Arduino.h>

#include "comunicacao.h"
#include "config.h"
#include "motores.h"
#include "servos.h"

void setup() {
  Serial.begin(115200);
  delay(500);

  Serial.println("\n=== MOBO - CONTROLE MOBILE ===");
  Serial.printf("[MODO] %s\n", MODO_SIMULACAO ? "SIMULACAO (sem atuadores)" : "HARDWARE REAL");

  iniciarMotores();
  iniciarServos();
  iniciarComunicacao();
}

void loop() {
  verificarSerial();
  if (!comunicacaoPronta()) return;

  atualizarComunicacao();
  atualizarServos();
}
