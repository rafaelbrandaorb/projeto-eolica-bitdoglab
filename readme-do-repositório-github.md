# Projeto Eólica Automatizada — BitDogLab (RP2040 / Pico W)

Maquete didática de energia eólica monitorada e controlada pela placa **BitDogLab**, programada em **C/C++ no Arduino IDE**, desenvolvida no contexto do **Projeto H-TEC**. O sistema integra geração de energia em escala reduzida, medição analógica com divisor de tensão, acionamento de motor via módulo relé, indicação visual local (LED da casinha e display OLED) e um **Dashboard Web IoT** acessível via Wi-Fi pelo celular ou notebook.

## Funcionalidades

* **Monitoramento de tensão em tempo real:** Leitura da tensão gerada pela torre eólica pelo pino `GP28` (`ADC2`) através de divisor de tensão resistivo (`R1` / `R2`).
* **Controle local e remoto do motor:** Acionamento do motor via módulo relé de 5 V (`GP16`) tanto pelos botões físicos **A (`GP5`)** e **B (`GP6`)** da BitDogLab quanto pelo Dashboard Web.
* **Sinalização da carga:** Controle do LED da casinha (`GP17`) baseado no limiar mínimo de tensão configurado (`LIMIAR_LED_V`).
* **Display OLED integrado (`128x64`):** Exibe endereço IP da rede Wi-Fi, tensão atual (V), estado do motor (`LIGADO`/`DESLIG.`) e estado do LED (`ACESO`/`APAGADO`).
* **Dashboard Web embarcado:** Servidor HTTP na porta 80 com atualização automática a cada 1 segundo via JSON (`/status`) e rotas de comando (`/motor/on` e `/motor/off`).

## Pinagem Utilizada

| Componente | Pino BitDogLab (Pico W) | Função |
| :--- | :--- | :--- |
| Botão A | `GP5` | Liga o motor da torre |
| Botão B | `GP6` | Desliga o motor da torre |
| Display OLED (SDA / SCL) | `GP14` / `GP15` (`I2C1`) | Exibição de IP, tensão e status |
| Módulo Relé (`IN`) | `GP16` | Acionamento do motor (cabo USB 5 V) |
| LED da Casinha | `GP17` | Indica carga ativa (com resistor 220 Ω–330 Ω) |
| Divisor de Tensão (Saída) | `GP28` (`ADC2`) | Leitura segura da tensão gerada |

## Bibliotecas e Ambiente

* **Arduino IDE** com o pacote **Raspberry Pi Pico / RP2040 (`arduino-pico`)**
* `Adafruit GFX Library`
* `Adafruit SSD1306`
* `WiFi`, `WebServer` e `Wire` (nativas do pacote `arduino-pico`)

## Como Executar

1. Edite as constantes `SSID` e `PASSWORD` no arquivo `projeto_Htech_eolica.ino` com os dados da sua rede Wi-Fi.
2. Caso o seu módulo relé acione em nível baixo, altere `RELE_ATIVO_EM_LOW` para `true`.
3. Se utilizar resistores diferentes de `10 kΩ / 10 kΩ`, ajuste `FATOR_DIVISOR` conforme a fórmula `(R1 + R2) / R2`.
4. Compile e carregue o código na BitDogLab em modo `BOOTSEL`.
5. Consulte o IP exibido no display OLED e acesse `http://<IP>` em qualquer dispositivo conectado à mesma rede Wi-Fi.

## Segurança Elétrica

* Nunca conecte a saída do gerador diretamente ao pino `GP28` sem o divisor de tensão (limite máximo de `3,3 V` no ADC do RP2040).
* Isole todas as emendas do cabo USB e mantenha o `GND` comum entre a BitDogLab, o módulo relé, o divisor resistivo e a fonte de 5 V.
* Não utilize lâmpadas residenciais AC (100–240 V) diretamente no circuito de baixa tensão da maquete.