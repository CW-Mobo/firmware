#ifndef MOBO_COMANDOS_H
#define MOBO_COMANDOS_H

#include <Arduino.h>

void pararTudo(const char *motivo);
void processarComando(const String &comando);
bool haMovimentoAtivo();

#endif
