#include "comandos.h"

#include "motores.h"
#include "servos.h"

void pararTudo(const char *motivo) {
  pararServos();
  pararRodas();
  Serial.printf("[SEGURANCA] Parada geral: %s\n", motivo);
}

void processarComando(const String &cmd) {
  Serial.printf("[COMANDO] %s\n", cmd.c_str());

  if (cmd == "garra_direita") {
    definirVelocidadeServo(COTOVELO, 0);
    definirVelocidadeServo(BASE, 10);
  } else if (cmd == "garra_esquerda") {
    definirVelocidadeServo(COTOVELO, 0);
    definirVelocidadeServo(BASE, -10);
  } else if (cmd == "garra_cima") {
    definirVelocidadeServo(BASE, 0);
    definirVelocidadeServo(COTOVELO, -10);
  } else if (cmd == "garra_baixo") {
    definirVelocidadeServo(BASE, 0);
    definirVelocidadeServo(COTOVELO, 10);
  } else if (cmd == "garra_parada") {
    definirVelocidadeServo(BASE, 0);
    definirVelocidadeServo(COTOVELO, 0);
  } else if (cmd == "esteira_frente") {
    aplicarRodas(MovimentoRodas::Frente);
  } else if (cmd == "esteira_re") {
    aplicarRodas(MovimentoRodas::Tras);
  } else if (cmd == "esteira_direita") {
    aplicarRodas(MovimentoRodas::Direita);
  } else if (cmd == "esteira_esquerda") {
    aplicarRodas(MovimentoRodas::Esquerda);
  } else if (cmd == "esteira_parada") {
    pararRodas();
  } else if (cmd == "abrir_garra") {
    definirAlvoServo(GARRA, 420);
  } else if (cmd == "fechar_garra") {
    definirAlvoServo(GARRA, 300);
  } else if (cmd == "garra_neutra") {
    Serial.println("[GARRA] Manter posicao");
  } else if (cmd == "cotovelo_subir") {
    definirVelocidadeServo(COTOVELO, 3);
  } else if (cmd == "cotovelo_descer") {
    definirVelocidadeServo(COTOVELO, -3);
  } else if (cmd == "cotovelo_parar") {
    definirVelocidadeServo(COTOVELO, 0);
  } else if (cmd == "pulso_direita") {
    definirVelocidadeServo(PULSO, 3);
  } else if (cmd == "pulso_esquerda") {
    definirVelocidadeServo(PULSO, -3);
  } else if (cmd == "pulso_parar") {
    definirVelocidadeServo(PULSO, 0);
  } else if (cmd == "articulacao_direita") {
    definirVelocidadeServo(ARTICULACAO, 3);
  } else if (cmd == "articulacao_esquerda") {
    definirVelocidadeServo(ARTICULACAO, -3);
  } else if (cmd == "articulacao_parar") {
    definirVelocidadeServo(ARTICULACAO, 0);
  } else if (cmd == "parar_tudo") {
    pararTudo("Comando do aplicativo");
  } else {
    Serial.println("[AVISO] Comando desconhecido");
  }
}

bool haMovimentoAtivo() {
  return rodasEmMovimento() || servosEmMovimento();
}
