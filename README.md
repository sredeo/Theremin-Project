
# Ultrasonic Theremin

An advanced, contactless musical instrument built with Arduino. This project goes beyond basic distance sensing by implementing **musical quantization**, **state-driven scale switching**, and **digital signal filtering**.

## Key Engineering Features

* **Musical Quantization (Scale Snapping):** Uses Look-up Tables (LUTs) to map continuous distance data into discrete musical notes (C-Major, C-Minor, and Pentatonic scales).
* **State Machine Logic:** A robust system-state controller allows real-time toggling between musical scales via a hardware interrupt/button.
* **Signal Processing:** Implements a **Moving Average Filter** to mitigate ultrasonic sensor jitter, ensuring stable frequency output.
* **Software Debouncing:** Custom timing logic handles mechanical switch noise for reliable state transitions.

---

## Hardware Architecture

* **Microcontroller:** Arduino Uno R3 (ATmega328P)
* **Input 1:** HC-SR04 Ultrasonic Sensor (Distance Tracking)
* **Input 2:** Tactile Push Button (Scale Selection)
* **Output 1:** Passive Buzzer (PWM-driven Frequency Generation)
* **Output 2:** LCD1602 Display (Real-time Telemetry)
* **Support:** 10k Potentiometer (Contrast Control)

---

![theremin](https://github.com/user-attachments/assets/13096d83-ae08-4bb8-840e-73da0beb01d9)


## Technical Deep Dive

### 1. Data Quantization
Instead of raw frequency mapping, which results in a "siren" effect, this firmware snaps distance values to specific indices of a frequency array. This allows the user to play actual melodies within a defined musical key.

### 2. Signal Smoothing Formula
To ensure the "music" doesn't crackle, the system maintains a rolling buffer of the last 10 readings. 
$$Distance_{smooth} = \frac{\sum_{i=0}^{n-1} Reading_i}{n}$$


---

## 💻 Folder Structure

```text
.
├── Theremin_Controller.ino   # Main Firmware (C++)
└── README.md                  # Project Documentation
