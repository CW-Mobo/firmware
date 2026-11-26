#include "comunicacao.h"

#include <Arduino.h>
#include <ArduinoJson.h>
#include <ESPmDNS.h>
#include <WiFi.h>
#include <WiFiManager.h>
#include <WebSocketsServer.h>
#include <string.h>

#include "comandos.h"
#include "config.h"

namespace {
WiFiManager wifiManager;
WebSocketsServer ws(WS_PORT);

int clienteAtivo = -1;
unsigned long ultimoComando = 0;
unsigned long ultimaTentativaWiFi = 0;
bool wifiPronto = false;
bool wifiEstavaDesconectado = false;

void eventoWebSocket(uint8_t num, WStype_t type, uint8_t *payload, size_t length) {
  if (type == WStype_CONNECTED) {
    if (clienteAtivo != -1 && clienteAtivo != num) {
      ws.disconnect(num);
      return;
    }

    clienteAtivo = num;
    ultimoComando = millis();
    Serial.printf("[CONEXAO] Mobile conectado! Cliente %u\n", num);
    ws.sendTXT(num, "{\"type\":\"connected\"}");
  } else if (type == WStype_DISCONNECTED) {
    if (clienteAtivo == num) {
      clienteAtivo = -1;
      pararTudo("Mobile desconectado");
    }
    Serial.printf("[CONEXAO] Mobile desconectado: %u\n", num);
  } else if (type == WStype_TEXT && clienteAtivo == num) {
    JsonDocument doc;
    if (deserializeJson(doc, payload, length)) {
      Serial.println("[ERRO] JSON invalido");
      return;
    }

    const char *cmd = doc["command"] | "";
    if (strlen(cmd) == 0) return;
    ultimoComando = millis();
    if (strcmp(cmd, "heartbeat") != 0) processarComando(String(cmd));
  }
}

void configurarWiFi() {
  Serial.println("\n==============================");
  Serial.println(" MOBO - WIFI MANAGER");
  Serial.println("==============================");

  WiFi.mode(WIFI_STA);
  WiFi.setSleep(false);
  wifiManager.setConnectTimeout(15);
  wifiManager.setConfigPortalTimeout(0);

  Serial.println("[WIFI] Iniciando WiFiManager...");
  if (!wifiManager.autoConnect(AP_NAME, AP_PASSWORD)) {
    Serial.println("[ERRO] Falha no Wi-Fi; reiniciando");
    delay(2000);
    ESP.restart();
    return;
  }

  wifiPronto = true;
  Serial.println("[WIFI] Conectado!");
  Serial.print("[WIFI] Rede: ");
  Serial.println(WiFi.SSID());
  Serial.print("[WIFI] IP: ");
  Serial.println(WiFi.localIP());
  Serial.print("[WIFI] Sinal: ");
  Serial.println(WiFi.RSSI());
}
}

void iniciarComunicacao() {
  configurarWiFi();
  if (!wifiPronto) return;

  if (MDNS.begin("mobo-controle")) {
    MDNS.addService("mobo-ws", "tcp", WS_PORT);
    Serial.println("[MDNS] mobo-controle.local / _mobo-ws._tcp");
  } else {
    Serial.println("[AVISO] mDNS nao iniciou; WebSocket continua disponivel");
  }

  ws.begin();
  ws.onEvent(eventoWebSocket);
  Serial.printf("[WS] ws://%s:%u\n", WiFi.localIP().toString().c_str(), WS_PORT);
  Serial.println("[DICA] Envie 'w' no Serial para trocar a rede");
}

void verificarSerial() {
  while (Serial.available()) {
    const char c = static_cast<char>(Serial.read());
    if (c == 'w' || c == 'W') {
      Serial.println("[WIFI] Solicitada reconfiguracao");
      pararTudo("Reconfiguracao Wi-Fi");
      wifiManager.resetSettings();
      delay(1000);
      ESP.restart();
      return;
    }
  }
}

bool comunicacaoPronta() {
  return wifiPronto;
}

void atualizarComunicacao() {
  if (WiFi.status() != WL_CONNECTED) {
    if (clienteAtivo != -1) {
      ws.disconnect(static_cast<uint8_t>(clienteAtivo));
      clienteAtivo = -1;
    }
    if (!wifiEstavaDesconectado) {
      pararTudo("Wi-Fi perdido");
      wifiEstavaDesconectado = true;
    }
    if (millis() - ultimaTentativaWiFi >= 5000) {
      ultimaTentativaWiFi = millis();
      Serial.println("[WIFI] Tentando reconectar...");
      WiFi.reconnect();
    }
    delay(50);
    return;
  }

  if (wifiEstavaDesconectado) {
    wifiEstavaDesconectado = false;
    Serial.print("[WIFI] Reconectado: ");
    Serial.println(WiFi.localIP());
  }

  ws.loop();
  const unsigned long agora = millis();
  if (clienteAtivo != -1 && agora - ultimoComando > TEMPO_SEM_COMANDO_MS && haMovimentoAtivo()) {
    pararTudo("Timeout de comandos");
  }
}
