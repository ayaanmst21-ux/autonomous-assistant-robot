# Autonomous Interactive Assistant Robot (R2-D2)

An ESP32/ESP8266-based assistant robot inspired by R2-D2. The robot moves autonomously using ultrasonic obstacle detection, plays randomized R2-D2-style sounds, and integrates the ChatGPT API for conversational AI through a serial interface.

## Demo

[Watch the demo on YouTube](https://youtube.com/shorts/Foq3Il2XC8Y?feature=share)

Demo of ChatGPT Integration:

https://github.com/user-attachments/assets/c0618418-b310-434c-a4ae-d92b7c571ba2

## How It Works

The project is split into two independent modules:

**Mobility module (Arduino Uno)** handles all physical movement and sound:
- Ultrasonic sensor detects obstacles within 10 cm and triggers an avoidance turn
- Two gear motors drive forward movement via an L293D H-bridge driver
- A speaker generates randomized R2-D2-style beeps using two-phase tone patterns
- An LED pulses at random intervals for personality

**AI interface module (ESP8266)** handles conversational AI:
- Connects to Wi-Fi and hits the OpenAI Chat Completions API (GPT-3.5-turbo)
- Accepts user prompts via the Arduino Serial Monitor
- Streams responses back over UART serial output
- Maintains multi-turn conversation context across messages

## Hardware

| Component | Purpose |
|---|---|
| Arduino Uno | Mobility and sound control |
| ESP8266 | Wi-Fi + ChatGPT API interface |
| L293D Motor Driver | Dual gear motor control |
| 2x Gear Motor | Drive wheels |
| Ultrasonic Sensor (HC-SR04) | Obstacle detection |
| Speaker | R2-D2 sound output |
| LED | Visual personality indicator |

## Wiring — Mobility (Arduino Uno)

| Arduino Pin | Component |
|---|---|
| Pin 12 | Speaker (power pin) |
| Pin 13 | LED positive |
| Pin 8 | Ultrasonic TRIG |
| Pin 9 | Ultrasonic ECHO |
| Pin 10 (enA), 2 (in1), 3 (in2) | Motor A (L293D) |
| Pin 11 (enB), 4 (in3), 5 (in4) | Motor B (L293D) |

## Getting Started

### Prerequisites
- Arduino IDE
- For the AI module: install these libraries via Library Manager:
  - `ESP8266WiFi`
  - `ArduinoJson`

### Configuration

Before flashing `ai_interface/chatgpt_interface.ino`, create a `config.h` file in the same folder:

```cpp
// config.h — DO NOT commit this file to version control
#define WIFI_SSID     "your_network_name"
#define WIFI_PASSWORD "your_password"
#define OPENAI_API_KEY "sk-your-api-key-here"
```

A `config.example.h` template is included in the repo. The actual `config.h` is listed in `.gitignore` so your credentials are never committed.

### Flashing

1. Flash `mobility/mobility.ino` to the Arduino Uno
2. Update `config.h` with your credentials
3. Flash `ai_interface/chatgpt_interface.ino` to the ESP8266
4. Open the Serial Monitor at 115200 baud and type a prompt

## Project Status

Working: obstacle avoidance, sound generation, ChatGPT conversation over serial.

Planned improvements:
- Merge both modules onto a single ESP32 with servo-based movement
- Add text-to-speech output via a speaker module instead of serial-only responses
- Implement a multi-rail LiPo power distribution board (3.3V logic + 5V motor rails)

## Tech Stack

C++, Arduino framework, ESP8266WiFi, ArduinoJson, OpenAI Chat Completions API, UART Serial, PWM motor control, L293D H-bridge

## Authors

Ayaan Salim, Shaheer Khan, Taha Hussain
