# Calamansi Juiciness Tester (Acoustic-Based System)

This project is an Arduino-based **calamansi juiciness testing system** that evaluates fruit quality using **acoustic analysis**. The system uses a **solenoid actuator** to knock the fruit inside a **soundproof chamber**, and a microphone sensor captures the resulting sound to determine juiciness.

---

## Project Overview

The system works by:

- placing a calamansi inside a **soundproof chamber**  
- activating a **solenoid** to knock the fruit  
- capturing the sound response using a microphone  
- analyzing the **peak sound intensity (dB)**  
- displaying the result on an LCD  

This method provides a **non-destructive way** to assess fruit quality.

---

## Features

### 🔊 Acoustic-Based Detection
- Uses a microphone sensor (e.g., MAX9814)  
- Measures sound intensity in **decibels (dB)**  
- Captures the **maximum sound level** produced by the knock  

---

### 🔇 Soundproof Chamber
- Minimizes external noise interference  
- Ensures accurate and consistent readings  
- Improves reliability of acoustic measurement  

---

### ⚡ Solenoid Knocking Mechanism
- Uses a solenoid to strike the calamansi  
- Provides **consistent force** for each test  
- Ensures repeatable and reliable results  

---

### 📺 LCD Display Interface
- 20x4 I2C LCD  
- Displays:
  - instructions  
  - processing state  
  - final dB reading  

---

### 🔘 User Interaction
- Single button operation:
  - Start test  
  - Reset system  

---

### ⏱️ Timed Measurement
- Uses **Chrono library** for non-blocking timing  
- Ensures consistent duration for sound capture  

---

## System Workflow

### 1. Idle State
LCD displays instructions:
PLACE THE CALAMANSI
AND CLOSE THE LID
THEN PRESS THE BUTTON


---

### 2. Start Test
- User presses button  
- System enters processing mode  

---

### 3. Knocking Phase
- Solenoid activates to knock the fruit  
- Produces acoustic signal  

---

### 4. Sound Measurement
- Microphone records sound  
- System continuously samples data  
- Stores **maximum dB value**  

---

### 5. Result Display
- Solenoid turns OFF  
- LCD shows: READING: XX.XXXXX dB

---

### 6. Reset
- User presses button again  
- System returns to idle  

---

## Pin Configuration

| Component       | Arduino Pin |
|----------------|------------|
| Button         | 3          |
| Relay / Solenoid | 2        |
| Microphone     | A3         |
| LCD (I2C)      | SDA/SCL    |

---

## Hardware Components

- Arduino (Uno / Mega)  
- Microphone Sensor (MAX9814 or similar)  
- Solenoid Actuator  
- Relay Module (for solenoid control)  
- Soundproof Chamber  
- 20x4 LCD (I2C)  
- Push Button  
- Power Supply  

---

## Key Functions

### Sound Measurement
- Reads analog microphone signal  
- Converts to voltage  
- Computes decibel value:
dB = 20 * log10(voltage / calibrationFactor)

---

### Peak Detection
- Tracks highest sound value during test  
- Used as juiciness indicator  

---

### Voltage Calibration
- Uses internal bandgap reference  
- Ensures accurate analog readings  

---

## Notes

- Soundproofing is critical for accuracy  
- Solenoid must provide consistent impact force  
- Calibration factor may vary depending on microphone  
- Placement of microphone affects readings  

---

## Limitations

- No direct classification (Juicy / Not Juicy yet)  
- Sensitive to mechanical vibration  
- Requires calibration for different fruit sizes  
- No data logging or IoT features  

---

## Summary

This project demonstrates a **non-invasive acoustic fruit testing system** that combines:

- solenoid-based impact testing  
- sound signal analysis  
- embedded automation  
- real-time display  

It is suitable for:

- agricultural research  
- fruit grading systems  
- quality control automation  
- embedded system projects
