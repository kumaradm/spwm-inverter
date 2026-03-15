# Arduino SPWM Inverter

## 1. Project Overview

> This project is a prototype of a **Sinusoidal Pulse Width Modulation (SPWM)** inverter that converts a 15 V DC input into a 220 V AC output at 50 Hz. The system utilizes high-frequency switching to achieve low-distortion sinusoidal waveform to ensure motor efficiency and longevity in remote or solar-powered environments.

## 2. Key Features

* **Controller:** Arduino (Atmega328P).
* **Switching Frequency:** Using 16 kHz switching frequency for balanced efficiency and waveform quality.
* **Monitoring:** PZEM-017.
* **Current Handling:** Utilizes BTS7960 motor driver capable of handling up to 43A peak current.

## 3. System Architecture

![System Architecture](./docs/images/architecture.png)

## 4. Hardware Components

* **Controller:** Arduino Uno.
* **Driver & Switching:** BTS9760.
* **Passive:** Step-up Transformer, Inductors for filtering.

## 5. Testing & Debugging

* **Challenge:** Low power output.
* **Hypothesis:** Transformer current output not sufficient.
* **Solution:** Change the transformer hahaha.