#include <Arduino.h>
#include "esp_camera.h"
#include <WiFi.h>
#include <WiFiManager.h>
#include <ESPmDNS.h>

// Identidade da camera na rede
const char* CAMERA_HOSTNAME = "mobo-camera";
const uint16_t CAMERA_HTTP_PORT = 80;
const uint16_t CAMERA_STREAM_PORT = 81;

// ============================================
// CONFIGURACAO DA CAMERA
// ============================================
// CAMERA_MODEL_AI_THINKER deve estar habilitado
// exclusivamente no arquivo board_config.h
#include "board_config.h"

// ============================================
// CONFIGURACAO DO PORTAL WIFI
// ============================================
// Nome da rede de configuracao da ESP32
const char *apName = "MOBO-SETUP";

// Senha da rede de configuracao
// Minimo de 8 caracteres
const char *apPassword = "MoboCam2026";

// ============================================
// FUNCOES DO CAMERA WEBSERVER
// ============================================
void startCameraServer();
void setupLedFlash();

// ============================================
// SETUP
// ============================================
void setup() {
  Serial.begin(115200);
  Serial.setDebugOutput(true);
  Serial.println();

  Serial.println("==============================");
  Serial.println(" MOBO - ESP32-CAM");
  Serial.println("==============================");

  // ==========================================
  // INICIALIZACAO DA CAMERA
  // ==========================================
  camera_config_t config = {};

  config.ledc_channel = LEDC_CHANNEL_0;
  config.ledc_timer = LEDC_TIMER_0;

  config.pin_d0 = Y2_GPIO_NUM;
  config.pin_d1 = Y3_GPIO_NUM;
  config.pin_d2 = Y4_GPIO_NUM;
  config.pin_d3 = Y5_GPIO_NUM;
  config.pin_d4 = Y6_GPIO_NUM;
  config.pin_d5 = Y7_GPIO_NUM;
  config.pin_d6 = Y8_GPIO_NUM;
  config.pin_d7 = Y9_GPIO_NUM;

  config.pin_xclk = XCLK_GPIO_NUM;
  config.pin_pclk = PCLK_GPIO_NUM;
  config.pin_vsync = VSYNC_GPIO_NUM;
  config.pin_href = HREF_GPIO_NUM;

  config.pin_sccb_sda = SIOD_GPIO_NUM;
  config.pin_sccb_scl = SIOC_GPIO_NUM;

  config.pin_pwdn = PWDN_GPIO_NUM;
  config.pin_reset = RESET_GPIO_NUM;

  config.xclk_freq_hz = 20000000;

  config.frame_size = FRAMESIZE_UXGA;
  config.pixel_format = PIXFORMAT_JPEG;

  config.grab_mode = CAMERA_GRAB_WHEN_EMPTY;
  config.fb_location = CAMERA_FB_IN_PSRAM;
  config.jpeg_quality = 12;
  config.fb_count = 1;

  // ==========================================
  // CONFIGURACAO DA PSRAM
  // ==========================================
  if (psramFound()) {
    Serial.println("PSRAM detectada!");

    config.jpeg_quality = 10;
    config.fb_count = 2;
    config.grab_mode = CAMERA_GRAB_LATEST;

  } else {
    Serial.println("PSRAM nao detectada!");

    config.frame_size = FRAMESIZE_SVGA;
    config.fb_location = CAMERA_FB_IN_DRAM;
  }

  // ==========================================
  // INICIALIZAR SENSOR
  // ==========================================
  esp_err_t err = esp_camera_init(&config);
  if (err != ESP_OK) {
    Serial.printf("Camera init failed with error 0x%x\n", err);
    return;
  }

  sensor_t *s = esp_camera_sensor_get();

  if (s->id.PID == OV3660_PID) {
    s->set_vflip(s, 1);
    s->set_brightness(s, 1);
    s->set_saturation(s, -2);
  }

  // Resolucao inicial do streaming
  s->set_framesize(s, FRAMESIZE_VGA);

  #if defined(CAMERA_MODEL_M5STACK_WIDE) || defined(CAMERA_MODEL_M5STACK_ESP32CAM)
    s->set_vflip(s, 1);
    s->set_hmirror(s, 1);
  #endif

  #if defined(CAMERA_MODEL_ESP32S3_EYE)
    s->set_vflip(s, 1);
  #endif

  #if defined(LED_GPIO_NUM)
    setupLedFlash();
  #endif

  Serial.println("Camera inicializada!");

  // ==========================================
  // CONFIGURACAO DO WIFI MANAGER
  // ==========================================
  WiFi.mode(WIFI_STA);
  // O modem sleep precisa permanecer ativo quando Bluetooth e Wi-Fi coexistem.
  WiFi.setSleep(true);

  WiFiManager wm;

  // Tempo maximo para conectar ao Wi-Fi salvo
  wm.setConnectTimeout(15);

  // Mantem o portal aberto ate uma rede ser configurada
  wm.setConfigPortalTimeout(0);

  // NAO usar resetSettings() normalmente!
  // Descomente apenas para apagar a rede salva uma unica vez.
  // wm.resetSettings();
  Serial.println();
  Serial.println("Iniciando WiFiManager...");

  bool conectado = wm.autoConnect(apName, apPassword);

  if (!conectado) {
    Serial.println("Falha na configuracao Wi-Fi!");
    Serial.println("Reiniciando ESP32...");

    delay(3000);
    ESP.restart();
  }

  // ==========================================
  // WIFI CONECTADO
  // ==========================================
  Serial.println();
  Serial.println("==============================");
  Serial.println(" WIFI CONECTADO!");
  Serial.println("==============================");

  Serial.print("Rede: ");
  Serial.println(WiFi.SSID());

  Serial.print("IP: ");
  Serial.println(WiFi.localIP());

  Serial.print("Sinal: ");
  Serial.println(WiFi.RSSI());

  // ==========================================
  // INICIAR CAMERA WEBSERVER
  // ==========================================
  startCameraServer();
  Serial.printf("[IPV4] %s\n", WiFi.localIP().toString().c_str());
  Serial.println("[CAMERA] /capture na porta 80");
  Serial.println("[STREAM] /stream na porta 81");

  if (MDNS.begin(CAMERA_HOSTNAME)) {
    // Servico HTTP da camera
    MDNS.addService("http", "tcp", CAMERA_HTTP_PORT);
    MDNS.addServiceTxt("http", "tcp", "device", "mobo-camera");
    MDNS.addServiceTxt("http", "tcp", "role", "camera");
    MDNS.addServiceTxt("http", "tcp", "capture", "/capture");

    // Servico de streaming MJPEG
    MDNS.addService("mobo-stream", "tcp", CAMERA_STREAM_PORT);
    MDNS.addServiceTxt("mobo-stream", "tcp", "path", "/stream");

    Serial.println("[MDNS] Camera anunciada na rede");
    Serial.println("[MDNS] Nome: mobo-camera.local");
  } else {
    Serial.println("[MDNS] Falha ao iniciar descoberta");
  }

  // ============================================
  // INFORMACOES DE REDE E STREAMING
  // ============================================
  Serial.println();
  Serial.println("=== ENDERECOS DA CAMERA ===");

  Serial.printf(
    "[IPV4] %s\n",
    WiFi.localIP().toString().c_str()
  );

  Serial.printf(
    "[CAMERA] http://%s/capture\n",
    WiFi.localIP().toString().c_str()
  );

  Serial.printf(
    "[STREAM] http://%s:81/stream\n",
    WiFi.localIP().toString().c_str()
  );

  Serial.println("[MDNS] mobo-camera.local");

  Serial.println();
  Serial.println("==============================");
  Serial.println(" CAMERA PRONTA!");
  Serial.println("==============================");

  Serial.print("Acesse: http://");
  Serial.println(WiFi.localIP());

  Serial.print("Captura JPEG: http://");
  Serial.print(WiFi.localIP());
  Serial.println("/capture");

  Serial.println("==============================");
}

// ============================================
// LOOP
// ============================================
void loop() {
  // CameraWebServer executa em tarefas proprias
  delay(10000);
}
