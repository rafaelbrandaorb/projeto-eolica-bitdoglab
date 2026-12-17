# 🌬️ Maquete de Energia Eólica Automatizada - BitDogLab (RP2040 / Pico W)

Maquete didática de geração de energia eólica com monitoramento de tensão, controle de acionamento via relé, indicação visual em LED, display OLED integrado e **Dashboard Web (IoT)** para acompanhamento em tempo real pelo celular ou notebook.

Projeto desenvolvido no âmbito do **Projeto H-TEC**, programado em **C/C++ (Arduino IDE)** utilizando a placa **BitDogLab**.

---

## ⚙️ Funcionalidades

- **Leitura de tensão da torre eólica** em tempo real via pino analógico (`GP28` / `ADC2`) com divisor de tensão resistivo (`R1` e `R2`).
- **Controle manual e remoto do motor** da torre através de módulo relé (`GP16`):
  - **Botão A (`GP5`)** da BitDogLab: liga o motor.
  - **Botão B (`GP6`)** da BitDogLab: desliga o motor.
  - **Dashboard Web**: botões remotos de *Ligar* e *Desligar* via Wi-Fi.
- **Indicador de carga (LED da casinha)** no `GP17`, que acende automaticamente quando a tensão medida atinge o limiar configurado.
- **Display OLED I2C (`128x64`)** exibindo:
  - Endereço **IP** da placa na rede Wi-Fi
  - **Tensão** gerada (`V`)
  - Status do **Motor** (`LIGADO` / `DESLIG.`)
  - Status do **LED** (`ACESO` / `APAGADO`)
- **Servidor Web embutido (porta 80)** com página responsiva que atualiza os dados automaticamente a cada 1 segundo.

---

## 🧩 Materiais Utilizados

- 1x Placa **BitDogLab** (Raspberry Pi Pico W / RP2040)
- 1x Módulo Relé 1 canal 5V (`SRD-05VDC-SL-C`)
- 1x Mini motor DC (gerador/acionamento da torre eólica)
- 1x Cabo USB 5V (alimentação do motor via relé)
- 1x LED comum + resistor limitador (`220 Ω` a `330 Ω`)
- 2x Resistores para o divisor de tensão (ex.: `R1 = 10 kΩ` e `R2 = 10 kΩ`)
- Protoboard, jumpers e materiais artesanais para a maquete

---

## 🔌 Pinagem (BitDogLab)

| Componente | Pino da BitDogLab | Função |
| :--- | :--- | :--- |
| Display OLED (SDA) | `GP14` | Comunicação I2C1 (Dados) |
| Display OLED (SCL) | `GP15` | Comunicação I2C1 (Clock) |
| Botão A | `GP5` | Ligar o motor |
| Botão B | `GP6` | Desligar o motor |
| Módulo Relé (`IN`) | `GP16` | Acionamento do motor |
| LED da Casinha | `GP17` | Indicador de geração |
| Divisor de Tensão | `GP28` (`ADC2`) | Leitura de tensão da torre |

> **⚠️ Atenção de Segurança:** Os pinos analógicos da Raspberry Pi Pico W / BitDogLab suportam no máximo **3,3 V**. Utilize sempre um divisor de tensão (`R1` e `R2`) na saída da torre e mantenha o **GND** comum entre a placa, o relé, o divisor e o cabo USB.

---

## 💻 Como Configurar e Executar (Arduino IDE)

1. Instale o suporte à placa **Raspberry Pi Pico / RP2040** (`arduino-pico` por Earle Philhower) no Arduino IDE.
2. Instale as bibliotecas:
   - `Adafruit GFX Library`
   - `Adafruit SSD1306`
3. Abra o arquivo `projeto_Htech_eolica.ino` e configure os dados da sua rede Wi-Fi:
   ```cpp
   const char* SSID = "NOME_DO_SEU_WIFI";
   const char* PASSWORD = "SENHA_DO_SEU_WIFI";
