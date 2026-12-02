# Simon Says – Arduino Memory Game

## Overview

An Arduino Uno project for playing Simon Says by April Tao and Matthias Kriman Ferrari for COMP 120. Simon Says is a memory game where a player must remember a sequence of sounds/lights and repeat them using the buttons.

[Simulation and diagram available on Tinkercad](https://www.tinkercad.com/things/ghYEF92IW6a-simon-says-real?sharecode=zjzLb3cPQN5TniulVLvnRaZwyIWn3DA_frfLQ2J1Tvk)

## Game Instructions

- The green LED (left) and red LED (right) will light up in a randomized sequence.
- The length of the sequence is the same as the current level
  - The game starts at 1
- The player is then expected to repeat the same sequence using the left and right buttons
  - The player wins a round when they repeat the exact displayed sequence
    - The next round will have the same sequence with one more thing to remember at the end.
- If a player enters an incorrect press for the sequence, the game will restart from a single item in the sequence.
- If a player does not press the next correct part of the sequence within 3 seconds, the game will end.
- The player wins the game upon reaching the 20th level
  - After that, the game will restart from the first level

## Hardware

![Circuit diagram of project](https://github.com/apriltaoyvr/comp-120/blob/main/project2/diagram.png)

| Name               | Quantity | Component        |
| ------------------ | -------- | ---------------- |
| U2                 | 1        | Arduino Uno R3   |
| 1                  | 1        | Breadboard Small |
| SBUT_L, SBUT_RIGHT | 2        | Pushbutton       |
| PIEZO1             | 1        | Piezo            |
| R1, R2, R3, R4     | 4        | 1 kΩ Resistor    |
| D1                 | 1        | Green LED        |
| D2                 | 1        | Red LED          |

### Power

Pull-down arrangement.

- **5V pin** (red wire) connects to left **+ rail** of the breadboard
- **GND** (black wire) connects to the left **−rail**

## Outputs

| Component    | Arduino pin (wire color) |
| ------------ | ------------------------ |
| Green LED    | **Pin 13** (white)       |
| Red LED      | **Pin 11** (white)       |
| Piezo buzzer | **Pin 6** (purple)       |

## Inputs

| Component         | Arduino pin (wire color) |
| ----------------- | ------------------------ |
| Left push button  | **Pin 2** (blue)         |
| Right push button | **Pin 4** (blue)         |

