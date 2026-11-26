# Firmware

Firmware para as placas responsáveis pelo movimento do robô e pela captura de imagens. O movimento e a câmera usam placas ESP32 separadas e devem ser gravados individualmente.

## Estrutura

```text
firmware/
├── movement/
│   ├── movement.ino
│   ├── config.h
│   ├── comunicacao.cpp / comunicacao.h
│   ├── comandos.cpp / comandos.h
│   ├── motores.cpp / motores.h
│   └── servos.cpp / servos.h
├── camera/
│   ├── camera.ino
│   ├── board_config.h
│   ├── camera_pins.h
│   ├── app_httpd.cpp
│   ├── camera_index.h
│   └── partitions.csv
├── LICENSE
└── README.md
```

## Requisitos

- Arduino IDE 2.x.
- Pacote **ESP32 by Espressif Systems** instalado pelo Gerenciador de Placas.
- Biblioteca **WiFiManager**, de tzapu.
- Para `movement/`: **WebSockets**, de Markus Sattler/Links2004; **ArduinoJson 7**; e **Adafruit PWM Servo Driver Library**.
- Para `camera/`: `esp_camera` já acompanha o pacote ESP32.

## Placa de movimento

O sketch `movement/movement.ino` controla os motores e cinco servos. Os módulos `.cpp` e `.h` da mesma pasta fazem parte do sketch; mantenha-os juntos.

### Gravar

1. Abra `firmware/movement/movement.ino` no Arduino IDE.
2. Selecione a placa ESP32 correspondente à placa de movimento e a porta serial correta.
3. Clique em **Carregar** e abra o Monitor Serial em **115200 baud**.
4. Na primeira inicialização, conecte-se à rede `MOBO-CONTROLE`, senha `Mobo2026`. No portal, escolha a rede Wi-Fi local de 2,4 GHz. O Serial exibirá o IP da placa.

Para reconfigurar a rede salva, envie `w` pelo Monitor Serial. A placa reinicia e abre novamente o portal `MOBO-CONTROLE`.

### Comunicação e segurança

A placa recebe mensagens JSON por WebSocket na porta `81`. O formato é `{"command":"nome_do_comando"}`. O endereço é mostrado no Monitor Serial; o nome mDNS, quando disponível, é `mobo-controle.local`.

Se não receber comandos por 400 ms, a placa para os motores e os servos. O intervalo de atualização dos servos é 20 ms.

`MODO_SIMULACAO` começa como `true` em `movement/config.h`, então os atuadores não são acionados. Só altere para `false` depois de conferir a alimentação e as conexões elétricas. O mapeamento configurado é:

- Driver MX1508: `IN1=25`, `IN2=26`, `IN3=27`, `IN4=14`.
- PCA9685: `SDA=21`, `SCL=22`, endereço `0x40`, servos nos canais `0–4`.

## Câmera

O sketch `camera/camera.ino` é destinado à ESP32-CAM AI Thinker. A configuração da placa fica em `camera/board_config.h`; deixe somente `CAMERA_MODEL_AI_THINKER` habilitado. A placa precisa estar com PSRAM ativa e usar uma partição com pelo menos 3 MB para o aplicativo.

### Gravar e configurar

1. Abra `firmware/camera/camera.ino` no Arduino IDE.
2. Selecione **AI Thinker ESP32-CAM**, habilite a PSRAM e escolha uma partição de aplicativo com pelo menos 3 MB.
3. Selecione a porta serial da ESP32-CAM e clique em **Carregar**. Se o adaptador exigir modo de gravação, use o procedimento indicado para ele; em algumas placas é necessário manter GPIO 0 ligado ao GND durante a gravação e reiniciar a placa.
4. Abra o Monitor Serial em **115200 baud** e reinicie a câmera.
5. Se não houver uma rede salva ou a conexão falhar, conecte-se a `MOBO-SETUP`, senha `MoboCam2026`, e abra `http://192.168.4.1`. Escolha a rede Wi-Fi local de 2,4 GHz.
6. Depois da conexão, anote o IP informado no Serial.

O ponto de acesso `MOBO-SETUP` é usado para a configuração inicial e normalmente desaparece quando a câmera entra na rede escolhida. Para apagar a rede salva, descomente temporariamente `wm.resetSettings()` no sketch, grave e reinicie uma vez; depois comente a linha novamente e grave o firmware normal.

### Endereços da câmera

- Captura JPEG: `http://<IP>/capture` na porta `80`.
- Vídeo MJPEG: `http://<IP>:81/stream`.
- Página de controle da câmera: `http://<IP>`.

O endereço IP é mais confiável que mDNS; se a mensagem `[MDNS] Falha ao iniciar descoberta` aparecer, ainda é possível acessar a câmera pelo IP.

## Licença

Este projeto está sob a licença MIT. Consulte o arquivo `LICENSE` para mais informações.
