# Simon Says – Arduino Memory Game

https://github.com/user-attachments/assets/f668b072-26d3-417b-9b6b-85ece760ba60

## Overview

An Arduino Uno project for playing Simon Says by April Tao and Matthias Kriman Ferrari for COMP 120. Simon Says is a memory game where a player must remember a sequence of sounds/lights and repeat them using the buttons.

[Simulation and diagram available on Tinkercad](https://www.tinkercad.com/things/ghYEF92IW6a-simon-says-real?sharecode=zjzLb3cPQN5TniulVLvnRaZwyIWn3DA_frfLQ2J1Tvk)

## How to Play

Memorize and repeat an a growing sequence of LED flashes. 

You win once you successfully complete all levels. The game ends when you make a mistake or take too long to respond.

The maximum level (20) is the longest length of sequence you can memorize. 

1. The green (left) and red (right) LEDs light up in a random sequence
   - The game starts at level 1, with a single flash/sound
   - It grows by one flash/sound each level, up to 20
2. Enter the same sequence using the left and right buttons, which correspond to the left (green) and red (right) LEDs. 
   - If you press the wrong button, the game ends and you lose
   - You have 3 seconds to make each press
3. You advance a level when you repeat the whole sequence correctly

## Example Sequences

| Level | Sequence to repeat          |
| ----- | --------------------------- |
| 1     | L (Green)                   |
| 2     | L (Green), R (Red)          |
| 3     | L (Green), R (Red), R (Red) |

### Demo

https://github.com/user-attachments/assets/48c12649-d487-44b0-8717-b69998bacd66

## Hardware

### Circuit

#### Tinkercad Diagram

![Circuit diagram of project](https://github.com/apriltaoyvr/comp-120/blob/main/project2/extra/circuit.png)

#### In-Person

<img width="2268" height="1625" alt="circuit-real" src="https://github.com/user-attachments/assets/8425d47a-5302-4f98-86b0-ae006b5ce462" />

### Components

| Name               | Quantity | Component        |
| ------------------ | -------- | ---------------- |
| U2                 | 1        | Arduino Uno R3   |
| 1                  | 1        | Breadboard Small |
| SBUT_L, SBUT_RIGHT | 2        | Pushbutton       |
| PIEZO1             | 1        | Piezo            |
| R1, R2, R3, R4     | 4        | 1 kΩ Resistor    |
| D1                 | 1        | Green LED        |
| D2                 | 1        | Red LED          |

### Schematic

![Schematic of project](https://github.com/apriltaoyvr/comp-120/blob/main/project2/extra/schematic.jpg)

### Outputs

| Component    | Arduino pin (wire color) |
| ------------ | ------------------------ |
| Green LED    | **Pin 13** (white)       |
| Red LED      | **Pin 11** (white)       |
| Piezo buzzer | **Pin 6** (purple)       |

### Inputs

| Component         | Arduino pin (wire color) |
| ----------------- | ------------------------ |
| Left push button  | **Pin 2** (blue)         |
| Right push button | **Pin 4** (blue)         |

### Power

Pull-down arrangement.

- **5V pin** (red wire) connects to left **+ rail** of the breadboard
- **GND** (black wire) connects to the left **−rail**
