# [Title: SPWM Inverter - DC to AC Power Conversion]

## 1. Project Overview

Provide a high-level summary.

> This project implements a **Sinusoidal Pulse Width Modulation (SPWM)** technique to convert 12V DC to 220V AC (or your specific voltage). It uses an **Arduino** as the central controller to drive an H-Bridge circuit, which then feeds into a step-up transformer.

## 2. Key Features

* **Microcontroller:** Arduino (Atmega328P).
* **Logic:** Custom SPWM algorithm written in C++.
* **Protection:** Integrated heat sinks and fuse protection for MOSFETs.
* **Measurement:** Verified via Oscilloscope for Total Harmonic Distortion (THD) reduction.

## 3. System Architecture

Use a simple text-based flow chart or upload a block diagram image:
`DC Source -> Arduino (SPWM Logic) -> Gate Driver -> H-Bridge -> Transformer -> AC Load`

## 4. Hardware Components

List the "BOM" (Bill of Materials):

* **Controller:** Arduino Uno/Nano.
* **Switching:** MOSFETs (e.g., IRF540N).
* **Driver:** Optocouplers or IR2110 Gate Driver.
* **Passive:** Step-up Transformer, Inductors for filtering.

## 5. Circuit Design (The PCB Part)

Since you are working on the PCB design, add a placeholder here:

* *Designed in [KiCad/EasyEDA/Altium].*
* *Features: Isolated signal and power planes to minimize switching noise.*
* *(Upload an image of your Schematic and 3D PCB Render here).*

## 6. Testing & Debugging (Crucial for Formulatrix!)

This section proves your "Multiple Hypotheses" skill.

* **Challenge:** Initial output had high-frequency spikes.
* **Hypothesis:** Inductive kickback from the transformer or low switching frequency.
* **Solution:** Adjusted the PWM frequency to 16kHz and added a snubber circuit. Verified clean sine wave output using an **Oscilloscope**.

## 7. How to Use

1. Clone this repository.
2. Open the `.ino` file in Arduino IDE.
3. Upload to the board.
4. Connect the H-Bridge as per the schematic in `/docs`.

---

### Pro-Tips for your GitHub:

1. **The "Docs" Folder:** Create a folder named `docs` and put your PDF schematic and your PCB layout screenshots there.
2. **Code Comments:** Make sure your C++ code is heavily commented. Instead of just `analogWrite`, explain *why* you are using a specific register or timer.
3. **The "Issues" Tab:** Even if it's just you, you can use the "Issues" tab to track things you want to fix (e.g., "Issue #1: Improve efficiency at low loads"). This shows you understand **professional software workflows**.

**Would you like me to write a professional "Summary" paragraph for your CV th