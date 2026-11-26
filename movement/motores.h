#ifndef MOBO_MOTORES_H
#define MOBO_MOTORES_H

enum class MovimentoRodas {
  Parada,
  Frente,
  Tras,
  Esquerda,
  Direita,
};

void iniciarMotores();
void pararMotores();
void pararRodas();
void aplicarRodas(MovimentoRodas movimento);
bool rodasEmMovimento();

#endif
