# Arduino SPWM Inverter

## 1. Project Overview

> This project is a prototype of a **Sinusoidal Pulse Width Modulation (SPWM)** inverter that converts a 24V DC input into a 220V AC 50 Hz output. The system utilizes Arduino Uno to generates high-frequency switching PWM signal at 16 kHz and feed it into BTS7960 Motor Driver, which then pulses a step-up transformer to create the AC swing.

## 2. Key Features

- **Control Logic:** SPWM generation via Arduino Uno Timer1 interrupts (Mode 8).
- **Switching Frequency:** Using 16 kHz switching frequency for balanced efficiency, waveform quality, and silent operation.
- **High Power Handling:** Utilizes BTS7960 motor driver capable of handling up to 43A peak current.

## 3. System Architecture

![System Architecture](./docs/images/architecture.png)

## 4. Hardware Components

- **Controller:** Arduino Uno.
- **Driver & Switching:** BTS9760.
- **Passive:** Step-up Transformer.

## 5. Performance Summary

The system was tested with multiple loads:
- **70W Laptop Charger:** Successfully maintained 220V throughput.
- **6.5W Speaker:** Verified 50 Hz frequency stability with clear inductive load response.

**Output waveform** shows that the inverter operates as a **Modified Square Wave** instead of **Pure Sine Wave** due to high-load clipping. Future iterations will include a LC Filter to achieve **Pure Sine Wave**.

## Documentation
For a deep dive into SPWM theory, inverter building, and detailed performance evaluation, please refer to the full documentation:
[Full Documentation](./docs/SPMW_Inverter_Design_Documentation.md)