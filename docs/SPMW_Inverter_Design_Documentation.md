## 1. What is SPWM?

**PWM (Pulse Width Modulation)** is a technique used to control the on/off duration of a pulse, which known as **the duty cycle**. By varying the duty cycle, we can alter the average DC voltage delivered to the load.

![Pulse Width Modulation](./images/PWM.png)

**Firgure 1** Pulse Width Modulation

Supposed a pulse has a voltage range of **0 - 10V**:
- **100% duty cycle** results in average output of **10V**.
- **50% duty cycle** results in average output of **5V**.
- **25% duty cycle** results in average output of **2.5V**.

Since a sine voltage is an analog voltage that varies continuously over time, we can mimic this behavior by modulating the duty cycle in a sinusoidal pattern. This technique called SPWM (**Sinusoidal Pulse Width Modulation**), illustrated in **Figure 2**. 

![SWPM Waveform Generation](./images/SPWM.png)

**Figure 2** SPWM Waveform Generation

## 2. Building the SPWM Inverter

**System Specifications**
**Target Output Voltage**: 220V
**Rated Power**: 100W
**Frequency**: 50Hz
**Control/Power Stage**: Arduino Uno, BTS7960 Motor Driver, and Step-Up Transformer.

![BTS7960 Motor Driver Schematic](./images/BTS7960.png)

**Figure 3** BTS7960 Motor Driver Schematic

**Choosing Switching Frequency**
We choose **16 kHz** as the switching frequency for this system by considering trade-offs:
- **Acoustic Noise**: Theoritically, human hearing range is approximately **20 Hz to 20 kHz**. Frequencies below 15 kHz often produce audible, high-pitched "whine" in the transformer windings. Setting the switching frequency **16 kHz** or above ensures the inverter operates silently.
- **Hardware Constraints**:
    + **Arduino Uno**: Operating at 16 MHz, the microcontroller can technically generate PWM up to **65 kHz**, but its effective resolution drops significantly as frequency increases.
    + **BTS7960 Motor Driver**: The dataset specifies a maximum recommended PWM frequency of **25 kHz**.
- **Filter Efficiency vs. Component Size**: Higher switching frequencies allow for smaller filtering components. Low-frequency switching requires a huge inductor and capacitor to smooth the wave.
- **Thermal Management**: Every time a MOSFET switch from ON to OFF, it dissipates energy as a heat. A higher frequency increases the number transitions per second, leading to higher heat generation.
- **Duty Cycle Precision**: The smoothness of the sine wave is determined by the number of discrete steps available. The resolution is calculated as: **steps**: **fclk**/**2 . fsw**

**The role of the Arduino Uno**
In this system, the Arduino serves as the central control unit, performing critical functions such as:
- **Real-Time SPWM Generation**: The Arduino uses a pre-calculated **Sine Look-Up Table (LUT)** stored in its memory to determine the duty cycle of each pulse. It uses high-speed **Timer1 interrupts** to update the PWM instead of slow trigonometric calculations.
- **High-Precision Timing**: By configuring the **ATmega328P's internal timers** in **Phase and Frequency Mode (Mode 8)**, The Arduino generates a stable 16 kHz carrier frequency.
- **H-Bridge Polarity Management**: The Arduino manages the phase swapping logic required for AC power. By alternating which hafl-bridge is active every 10 ms, the Arduino transform the DC source into an AC swing across the transformer primary.

**The role of the BTS7960 Motor Driver**
The BTS7960 motor driver consists of two half-bridge drivers that form a Full H-Bridge. This configuration simplifies the SPWM generation process:
- **Eliminating DC Offset**: In a half-bridge system, the output oscillates between VCC and ground, requiring a DC offset adjustment to create a negative swing or a dual-polarity power supply. The H-bridge bypasses this by allowing the load to see the voltage from two directions, effectively creating a negative swing from a single DC source.
- **Differential Driving**: By using an H-Bridge, we generate the positive half of the sine wave by pulsing the high-side MOSFET on "Side A" while keeping the low-side MOSFET on "Side B" connected to the ground. For the negative half, we simply swap the roles: pulsing the high-side MOSFET on "Side B" while keeping the low-side MOSFET on "Side A" connected to the ground. This allows us to create a differential voltage that alternates from +VDC to -VDC resultingn in true AC swing.
- **Shoot-Through Protection**: BTS7960 motor driver has an integrated dead-time. This prevents short-circuit caused by swapping roles between positive and negative half cycles.

**Experimental Results**
The project successfully demonstrates the conversion of a DC source into a stable AC output, though it's not pure sine wave. You can view the live demonstration in the following video: [Project Demonstration](https://www.youtube.com/watch?v=CmcAtYDo6vo)

**Performance Analysis**
During testing based on the video above, the inverter was evaluated using a 24V DC to 220V AC configuration. The system achieved the following benchmarks:
- **Load Testing**: The inverter successfully powered a 6.5 W speaker.
- **Voltage Step-Up and Frequency**: The integration of the Arduino-driven H-brdige and the step-up transformer proved capable of reaching the target 220V AC threshold at 50 Hz required for standard consumer electronics.
In a separate test, the system successfully powered a laptop charger approximately 73 W. This demonstrates the inverter's ability to sustain continuous high-current draw at 24V while maintaining stable operation.

## 3. Evaluations

![Output Waveform](./images/Output_Waveform.png)

**Figure 4** Result's Waveform

**Figure 4** shows that the output waveform under load exhibits significant **clipping** transitioning from the intended **Pure Sine Wave** into what is technically referred to as a **Modified Square Wave**. This deviation is attributed to several factors:
- **Lack of Output Filtering**: Without a dedicated LC Low-Pass Filter at the output stage, the raw 16 kHz PWM switching pulses are directly coupled to the transformer. Under load, these pulses collapse into a rectangular profile as the transformer struggles to integrate the high-frequency energy.
- **Transformer Saturation**: The 3A-rated step-up transformer is being driven to its magnetic limit resulting in the core begins to saturate at the peaks of the sine wave, flattening the top of the curve.

## 4. Conclusion & Future Improvements

The project successfully achieved the goal of converting 24V DC into a 220V AC output at 50 Hz using SPWM. While the system is fully functional for driving a load, the observed waveform clipping indicates clear paths for future improvements.

**Planned Enhancements**
- **LC Filter Integration**: The most critical improvement is the addition of LPF with inductor around 2mH and capacitor around 2.2uF between BTS7960 and the transformer. This will smooth the curve, eliminating the **Modified Square Wave** and reducing acoustic noise in the transformer.
- **Active Cooling**: To reach **100W rated power** target safely, adding 12V cooling fan to the BTS7960 heatsink will prevent thermal throttling during high-current draw.