#include <WiFi.h>
#include <WebServer.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

// ==========================================
// 1. CONFIGURAÇÕES DE WI-FI
// ==========================================
// ATENÇÃO: Preencha com os dados da sua rede antes de gravar na placa.
// Nunca suba sua senha real para repositórios públicos!
const char* SSID = "NOME_DO_SEU_WIFI";
const char* PASSWORD = "SENHA_DO_SEU_WIFI";

// ==========================================
// 2. CONFIGURAÇÃO DOS PINOS (BitDogLab)
// ==========================================
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_ADDR 0x3C

// I2C1 na BitDogLab: SDA = GP14, SCL = GP15
#define PIN_SDA 14
#define PIN_SCL 15

// Botões A e B da BitDogLab
#define BTN_A 5
#define BTN_B 6

// Saídas: Relé do Motor e LED da Casinha
#define PIN_RELE 16
#define PIN_LED_CASA 17

// Entrada analógica para tensão da torre (GP28 / ADC2)
#define PIN_ADC_TORRE 28

// Fator do divisor de tensão:
// Ex.: R1 = 10k e R2 = 10k -> fator = 2.0 (mede até ~6.6V)
const float FATOR_DIVISOR = 2.0;
const float LIMIAR_LED_V = 1.5;  // Tensão mínima (V) para acender o LED da casinha

// Se o seu relé ativar em nível BAIXO (LOW), mude para true
const bool RELE_ATIVO_EM_LOW = false;

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire1, -1);
WebServer server(80);

bool motorLigado = false;
bool ledAceso = false;
float tensaoAtual = 0.0;
String ipTexto = "Sem Wi-Fi";
unsigned long ultimoUpdate = 0;

// ==========================================
// 3. FUNÇÕES AUXILIARES
// ==========================================
void aplicarEstadoRele() {
  if (RELE_ATIVO_EM_LOW) {
    digitalWrite(PIN_RELE, motorLigado ? LOW : HIGH);
  } else {
    digitalWrite(PIN_RELE, motorLigado ? HIGH : LOW);
  }
}

float lerTensaoTorre() {
  // Pico W tem ADC de 12 bits por padrão (0 a 4095)
  analogReadResolution(12);
  long soma = 0;
  const int amostras = 16;
  for (int i = 0; i < amostras; i++) {
    soma += analogRead(PIN_ADC_TORRE);
    delayMicroseconds(200);
  }
  float media = (float)soma / amostras;
  float vPino = (media / 4095.0f) * 3.3f;
  return vPino * FATOR_DIVISOR;
}

void atualizarOLED() {
  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);

  display.setCursor(10, 0);
  display.println("PROJETO EOLICO");

  display.setCursor(0, 12);
  display.print("IP:");
  display.println(ipTexto);

  display.setCursor(0, 25);
  display.print("Tensao: ");
  display.print(tensaoAtual, 2);
  display.println(" V");

  display.setCursor(0, 38);
  display.print("Motor:  ");
  display.println(motorLigado ? "LIGADO" : "DESLIG.");

  display.setCursor(0, 50);
  display.print("LED:    ");
  display.println(ledAceso ? "ACESO" : "APAGADO");

  display.display();
}

// ==========================================
// 4. DASHBOARD WEB (HTML/CSS/JS)
// ==========================================
const char HTML_DASHBOARD[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html lang="pt-BR">
<head>
<meta charset="UTF-8">
<meta name="viewport" content="width=device-width, initial-scale=1.0">
<title>Dashboard Eólico - BitDogLab</title>
<style>
  body { font-family: Arial, sans-serif; background: #0f172a; color: #f8fafc; text-align: center; margin: 0; padding: 20px; }
  h1 { color: #38bdf8; font-size: 1.5rem; }
  .grid { display: flex; flex-wrap: wrap; justify-content: center; gap: 15px; margin-top: 20px; }
  .card { background: #1e293b; border-radius: 12px; padding: 20px; width: 220px; box-shadow: 0 4px 10px rgba(0,0,0,0.4); }
  .valor { font-size: 2rem; font-weight: bold; margin: 10px 0; color: #4ade80; }
  .btn { padding: 12px 24px; font-size: 1rem; border: none; border-radius: 8px; cursor: pointer; font-weight: bold; margin: 5px; }
  .btn-on { background: #22c55e; color: #fff; }
  .btn-off { background: #ef4444; color: #fff; }
</style>
</head>
<body>
  <h1>Monitoramento Eólico - BitDogLab</h1>
  <div class="grid">
    <div class="card">
      <div>Tensão Gerada</div>
      <div class="valor" id="tensao">0.00 V</div>
    </div>
    <div class="card">
      <div>Motor da Torre</div>
      <div class="valor" id="motor" style="color:#facc15">DESLIGADO</div>
    </div>
    <div class="card">
      <div>LED da Casinha</div>
      <div class="valor" id="led" style="color:#f87171">APAGADO</div>
    </div>
  </div>
  <div style="margin-top: 25px;">
    <button class="btn btn-on" onclick="enviarComando('on')">LIGAR MOTOR</button>
    <button class="btn btn-off" onclick="enviarComando('off')">DESLIGAR MOTOR</button>
  </div>
<script>
  function atualizarDados() {
    fetch('/status')
      .then(r => r.json())
      .then(d => {
        document.getElementById('tensao').innerText = d.tensao.toFixed(2) + ' V';
        let m = document.getElementById('motor');
        m.innerText = d.motor ? 'LIGADO' : 'DESLIGADO';
        m.style.color = d.motor ? '#4ade80' : '#f87171';
        let l = document.getElementById('led');
        l.innerText = d.led ? 'ACESO' : 'APAGADO';
        l.style.color = d.led ? '#facc15' : '#94a3b8';
      })
      .catch(e => console.log(e));
  }
  function enviarComando(cmd) {
    fetch('/motor/' + cmd).then(() => atualizarDados());
  }
  setInterval(atualizarDados, 1000);
  atualizarDados();
</script>
</body>
</html>
)rawliteral";

void configurarRotasWeb() {
  server.on("/", []() {
    server.send_P(200, "text/html", HTML_DASHBOARD);
  });

  server.on("/status", []() {
    String json = "{\"tensao\":" + String(tensaoAtual, 2) +
                  ",\"motor\":" + (motorLigado ? "true" : "false") +
                  ",\"led\":" + (ledAceso ? "true" : "false") + "}";
    server.send(200, "application/json", json);
  });

  server.on("/motor/on", []() {
    motorLigado = true;
    aplicarEstadoRele();
    atualizarOLED();
    server.send(200, "text/plain", "OK");
  });

  server.on("/motor/off", []() {
    motorLigado = false;
    aplicarEstadoRele();
    atualizarOLED();
    server.send(200, "text/plain", "OK");
  });
}

// ==========================================
// 5. SETUP E LOOP
// ==========================================
void setup() {
  Serial.begin(115200);

  pinMode(BTN_A, INPUT_PULLUP);
  pinMode(BTN_B, INPUT_PULLUP);
  pinMode(PIN_RELE, OUTPUT);
  pinMode(PIN_LED_CASA, OUTPUT);

  aplicarEstadoRele();
  digitalWrite(PIN_LED_CASA, LOW);

  // Inicializa I2C1 nos pinos da BitDogLab
  Wire1.setSDA(PIN_SDA);
  Wire1.setSCL(PIN_SCL);
  Wire1.begin();

  if (!display.begin(SSD1306_SWITCHCAPVCC, OLED_ADDR)) {
    Serial.println("Falha ao iniciar OLED SSD1306");
  }

  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(0, 20);
  display.println("Conectando Wi-Fi...");
  display.display();

  WiFi.begin(SSID, PASSWORD);
  int tentativas = 0;
  while (WiFi.status() != WL_CONNECTED && tentativas < 30) {
    delay(500);
    tentativas++;
  }

  if (WiFi.status() == WL_CONNECTED) {
    ipTexto = WiFi.localIP().toString();
    Serial.print("IP conectado: ");
    Serial.println(ipTexto);
    configurarRotasWeb();
    server.begin();
  } else {
    Serial.println("Falha na conexao Wi-Fi");
  }

  tensaoAtual = lerTensaoTorre();
  ledAceso = (tensaoAtual >= LIMIAR_LED_V);
  digitalWrite(PIN_LED_CASA, ledAceso ? HIGH : LOW);
  atualizarOLED();
}

void loop() {
  server.handleClient();

  // Botão A liga o motor
  if (digitalRead(BTN_A) == LOW) {
    motorLigado = true;
    aplicarEstadoRele();
    atualizarOLED();
    delay(200);
  }

  // Botão B desliga o motor
  if (digitalRead(BTN_B) == LOW) {
    motorLigado = false;
    aplicarEstadoRele();
    atualizarOLED();
    delay(200);
  }

  // Atualiza tensão, LED da casinha e OLED a cada 500 ms
  if (millis() - ultimoUpdate >= 500) {
    ultimoUpdate = millis();
    tensaoAtual = lerTensaoTorre();
    ledAceso = (tensaoAtual >= LIMIAR_LED_V);
    digitalWrite(PIN_LED_CASA, ledAceso ? HIGH : LOW);
    atualizarOLED();
  }
}