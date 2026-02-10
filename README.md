# OTTO XL (ESP32C3 super mini)

ESP32C3 + DFPlayer + 2 servo MG996 360° + 2 servo MG996 180° + 2 OLED 1,4" + PCA9548A + mic + 3W speaker

## 1️⃣ Основные задачи на ESP32-C3

- ESP-NOW (joystic)
- Wi-Fi AP (192.168.4.1)
    - Web UI
- 4× Servo (PWM)
- PCA9548A → 2× OLED
- DFPlayer (UART)
- INMP441 (I2S)

## 2️⃣ Выбор пинов ESP32-C3 SuperMini

ESP32-C3 SuperMini имеет 15 GPIO:

- GPIO0–GPIO11 — обычные цифровые/ADC
- GPIO18, 19 — могут быть UART/I²C/SPI
- GPIO20,21 — ограниченные функции, лучше для I²C/SPI

| Function                  |  Pin   |                 Value                  |
| :------------------------ | :----: | :------------------------------------: |
| SERVO1                    | GPIO4  |                LEDC PWM                |
| SERVO2                    | GPIO5  |                LEDC PWM                |
| SERVO3                    | GPIO6  |                LEDC PWM                |
| SERVO4                    | GPIO7  |                LEDC PWM                |
| I²C SDA → PCA9548A        | GPIO8  |     Потом мультиплексор → OLED1/2      |
| I²C SCL → PCA9548A        | GPIO9  |                   ^                    |
| DFPlayer TX → RX DFPlayer | GPIO10 |     UART1, ESP32 TX → DFPlayer RX      |
| DFPlayer RX ← TX DFPlayer | GPIO11 |     UART1, ESP32 RX ← DFPlayer TX      |
| I²S WS (LRCLK) INMP441    | GPIO16 |                  I²S                   |
| I²S SD (DATA) INMP441     | GPIO17 |                  I²S                   |
| I²S SCK (BCLK) INMP441    | GPIO18 |                  I²S                   |
| GND                       |  GND   |                 общий                  |
| VC 3.3V                   |  3.3V  | питание для ESP и I²C (OLED через PCA) |
| VCC Servo                 |  5–6V  |    отдельное питание с общей землёй    |
| GND Servo                 |  GND   |         соединяем с ESP32 GND          |

## 🔹 I²C (PCA9548A → OLED)

- SDA — GPIO8
- SCL — GPIO9
- PCA9548A переключает каналы:
    - CH0 → OLED1
    - CH1 → OLED2

### OLED 4-pin:

- VCC → 3.3V (от PCA9548A или ESP32)
- GND → GND
- SCL → PCA9548A CHx SCL
- SDA → PCA9548A CHx SDA

## 🔹 I²S (INMP441)

- WS (LRCLK) → GPIO16
- SD (DATA) → GPIO17
- SCK (BCLK) → GPIO18

## Дополнительно:

- INMP441 питание: VCC → 3.3V, GND → GND
- Иногда нужен конденсатор 0.1 µF рядом с VCC

## 🔹 Серво (LEDC)

- 4 канала PWM, частота 50Hz, 16-bit
- Пины GPIO4–GPIO7
- Питание серв 5–6V, общая земля с ESP32

## 🔹 DFPlayer Mini

- UART1 выбран как GPIO10/TX, GPIO11/RX
- Питание DFPlayer: 5V
- GND общий
- Важно: RX DFPlayer → ESP TX, TX DFPlayer → ESP RX

## 🔹 Wi-Fi

- Используется встроенный модуль ESP32-C3
- Не требует внешних пинов
