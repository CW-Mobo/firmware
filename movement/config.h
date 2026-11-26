#ifndef MOBO_MOVEMENT_CONFIG_H
#define MOBO_MOVEMENT_CONFIG_H

#include <Arduino.h>

static const char AP_NAME[] = "MOBO-CONTROLE";
static const char AP_PASSWORD[] = "Mobo2026";

static const uint16_t WS_PORT = 81;
static const unsigned long TEMPO_SEM_COMANDO_MS = 400;
static const unsigned long INTERVALO_SERVO_MS = 20;

// Inicie em simulação; desligue apenas depois de conferir a montagem física.
static const bool MODO_SIMULACAO = true;

static const int SDA_PIN = 21;
static const int SCL_PIN = 22;
static const uint8_t PCA9685_ADDRESS = 0x40;

// Mapeamento do MX1508 enviado no firmware atualizado.
static const int IN1 = 25;
static const int IN2 = 26;
static const int IN3 = 27;
static const int IN4 = 14;

#endif
