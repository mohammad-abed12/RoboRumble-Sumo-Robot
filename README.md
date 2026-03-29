# 🤖 ESP32 Remote-Controlled Sumo Robot

![Project Header](https://github.com/[YOUR_USERNAME]/[YOUR_REPO_NAME]/blob/main/Media/image_0.png?raw=true)

<div align="center">
  <img src="https://img.shields.io/badge/Platform-ESP32-blue?style=for-the-badge&logo=espressif" alt="ESP32" />
  <img src="https://img.shields.io/badge/Language-C%2B%2B-00599C?style=for-the-badge&logo=c%2B%2B" alt="C++" />
  <img src="https://img.shields.io/badge/Control-Bluepad32-brightgreen?style=for-the-badge&logo=bluetooth" alt="Bluepad32" />
  <img src="https://img.shields.io/badge/Design-3D_Printed-orange?style=for-the-badge" alt="3D Printed" />
</div>

<br>

> **An agile, high-torque, Bluetooth-controlled Sumo Robot developed for the RoboRumble Hackathon. Featuring a custom 3D-printed modular chassis, an aggressive front wedge, and a 4-motor differential drive system powered by an ESP32.**

---

## 🚀 Project Overview & The Challenge

This repository contains the complete mechanical design files, media, and C++ firmware for my RoboRumble Sumo Robot. Developed by an Electrical Engineering student at King Saud University (KSU), the project demonstrates the practical integration of CAD, 3D printing, microcontroller programming, and wireless communication.

### 🏆 The Hackathon Challenge
The RoboRumble Hackathon was a highly competitive, fast-paced event. The initial qualification phase was judged strictly on the innovation, structural integrity, and tactical advantage of the 3D CAD design. Out of numerous submissions from universities across the Kingdom of Saudi Arabia, **only 30 teams were shortlisted** to advance to the physical build phase. 

Operating under an extremely tight timeframe, our team successfully transitioned from a 3D model to a fully functional, combat-ready prototype. This required rapid prototyping, efficient problem-solving, and flawless execution under high pressure.

Unlike autonomous bots, this machine is highly optimized for **Remote Control (RC)**. It leverages the robust `Bluepad32` library to connect standard Bluetooth gamepads directly to the ESP32, translating joystick movements into precise, zero-latency motor control.

---

## 🛠️ Hardware Architecture

The physical build prioritizes a low center of gravity and maximum pushing force to dominate the Dohyo.

* **Microcontroller:** ESP32 (Utilizing hardware PWM `ledc` for smooth speed control).
* **Wireless Control:** Standard Bluetooth Gamepad (PS4/Xbox compatible).
* **Drivetrain:** 4-Wheel Drive (4x DC Gear Motors) for maximum traction.
* **Motor Drivers:** [Specify your driver, e.g., 2x L298N or TB6612FNG].
* **Chassis:** Custom SLA/FDM 3D-printed body with an integrated angled wedge to lift opponents.

---

## 💻 Software & Control Logic

The firmware (`roborumple.ino`) is written in C++ and focuses on responsive handling and differential steering mathematics. 

### Key Firmware Features:
1. **Differential Drive Math:** Combines Y-axis (forward/backward) and X-axis (rotation) joystick inputs to calculate independent speeds for the left and right motor banks.
2. **Deadzone Filtering:** Implemented threshold logic (`DEADZONE = 100`, `DEADZONE_X = 50`) to prevent motor jitter when the joystick is idle.
3. **Hardware PWM:** Uses ESP32's `ledcSetup` and `ledcAttachPin` at 20kHz frequency for silent and highly proportional motor speed control (0-255).
4. **State Management:** Continuous tracking of gamepad connection states and previous motor speeds to optimize processing loop efficiency.

---

## 📂 Repository Structure

```text
├── 3D_Models/           # SolidWorks parts, assemblies, and .STL files for printing
├── Code/                # Main ESP32 firmware (roborumple.ino)
├── Media/               # Project photos, internal wiring, and testing videos
└── README.md            # Project documentation
