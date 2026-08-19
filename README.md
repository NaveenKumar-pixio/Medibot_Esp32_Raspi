# 🚀 MediBoT Eyes \u2014 UART Display Controller

## 📝 Overview
✨ **AI Generated** ✨

The **MediBoT Eyes** project is a lightweight, highly responsive ESP32 firmware dedicated entirely to rendering the facial expressions and vitals readout for the MediBoT medical assistant. 

Unlike the more complex Wi-Fi/RTOS versions, this specific subsystem communicates with the main Raspberry Pi intelligence hub via a direct, low-latency **UART (Serial)** connection. The Raspberry Pi sends simple text-based commands (such as `IDLE`, `THINKING`, `HAPPY`, `SURPRISED`, or `VITALS:...`), and this ESP32 instantly reacts by rendering fluid, animated eyes on an ST7789 TFT display. It handles pupil wandering, randomized blinking, and emotion-specific eye shapes, giving the robot a lifelike personality.

## 🛠️ Tech Stack
- **Type:** Healthcare Robotics / Display Subsystem
- **Microcontroller:** ESP32
- **Display:** ST7789 240x320 IPS TFT (Landscape Mode)
- **Communication:** Hardware UART (Serial2)
- **Libraries:** `Adafruit_GFX`, `Adafruit_ST7789`, `SPI`

## ⚙️ Setup & Usage
- **Hardware Wiring:**
  - **TFT Display (SPI):** CS \u2192 15, DC \u2192 2, RST \u2192 4, MOSI \u2192 23, SCLK \u2192 18
  - **UART to Raspberry Pi:** ESP32 RX \u2192 Pin 16, ESP32 TX \u2192 Pin 17 (Ensure common ground between Pi and ESP32).
- **Configuration & Flashing:**
  - Open `Medibot_Esp32_Raspi.ino` in the Arduino IDE.
  - Install the required Adafruit GFX and ST7789 libraries.
  - Compile and flash to the ESP32.
- **Operation:**
  1. Upon boot, the screen initializes to a black background and displays the default "IDLE" animated eyes (wandering pupils and random blinking).
  2. The ESP32 listens on `Serial2` (9600 baud) for incoming commands.
  3. Send `THINKING`, `HAPPY`, or `SURPRISED` over the serial line to change the facial expression.
  4. Send `VITALS:[Your Text Here]` to display a large, cyan "Vitals" readout screen. The screen will display the text for 7 seconds before automatically reverting to the IDLE animation.

---
<div align="center">
  <h3>Developed by <b>Pixio Innovation</b></h3>
  <p><i>Coded By Navii</i></p>
</div>
