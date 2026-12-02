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

Arduino Uno, 2 LEDS (Green, Red), 2 push buttons, and a Piezo speaker.

### Power

- **5V pin** (red wire) connects to left **+ rail** of the breadboard.
- **GND** (black wire) connects to the left **−rail**
- Two jumpers across the top carry the 5V and GND over to the right-hand power rails

## Outputs

| Component | Arduino pin (wire color)
|---|---|
| Green LED | **Pin 13** (orange) 
| Red LED | **Pin 12** (orange) 
| Piezo buzzer | **Pin 6** (purple)

## Inputs

| Component | Arduino pin (wire color) |
|---|---|
| Left push button | **Pin 2** (blue) 
| Right push button | **Pin 4** (blue)

Pull-down arrangement
