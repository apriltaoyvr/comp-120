# Simon Says – Arduino Memory Game

An Arduino Uno project for playing Simon Says by April Tao and Matthias Kriman Ferrari for COMP 120. Simon Says is a memory game where a player must remember a sequence of sounds/lights and repeat them using the buttons.

[Simulation and diagram available on Tinkercad](https://www.tinkercad.com/things/ghYEF92IW6a-simon-says-real?sharecode=zjzLb3cPQN5TniulVLvnRaZwyIWn3DA_frfLQ2J1Tvk)

https://github.com/user-attachments/assets/f668b072-26d3-417b-9b6b-85ece760ba60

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

## Program Design

### Game Logic

#### State

- `game_seq[]`: holds the game's random sequence to memorize
- `player_seq[]`: holds the player's button presses, which are compared to `game_seq[]` to determine if the player is correct
- `level`: the current level of the game, starting at 1 and increasing to `MAX_LEVEL` (20)
  - Also represents the number of steps in the current sequence
- `presses`: the number of button presses the player has made in the current round
  - Passed by reference to `player_turn()` to be modified as the player presses buttons
  - Passed to `print_sequences()` as the length of the player's sequence to print
- `round_won`: a boolean indicating whether the player won the current round
  - Set by `player_turn()` and used by `finish_round()` to determine whether to increment the level or end the game

#### Functions

- `extend_sequence(game_seq, level)`: adds a new random step to the sequence
  - Each step is stored as the **button's pin number**, so input from `read_button()` can be compared directly with the game sequence. 
  - `extend_sequence()` only writes the newest step
  - Earlier steps persist because `game_seq[]` in `loop()` is `static`
- `show_sequence(game_seq, level)`: plays the sequence of lights and sounds for the player to memorize
- `signal_player_turn()`: flashes both LEDs and plays two high notes to signal the player to start their turn
- `player_turn(player_seq, game_seq, level, presses)`: waits for the player to press buttons, fills `player_seq` with their presses, and compares it to `game_seq`
  - Returns true if the player successfully repeated the sequence, false if they made a mistake or timed out
- `finish_round(level, round_won)`: handles the end of the round, updating the level and printing the result to the serial monitor

### Convenience

- `button_to_led(int button)`: returns the corresponding LED pin for a given button pin
- `read_button()`: returns the pin number of the button pressed or 0 if no button is pressed
 - Used in `player_turn()` to read the player's button presses and to manage the player turn loop

### Input handling

Used in `player_turn()` to read the player's button presses.

- `press_feedback(int button, int frequency, int delay)`: plays a note and flashes the corresponding LED for the button pressed
- `anti_debounce()`: waits 50 ms, waits for release, then waits another 50 ms
  - Prevents one physical press from being counted multiple times

### Sound

- Globals constants for different notes used in the game (e.g. `NOTE_C4`, `NOTE_D4`, etc.)
  - `TWINKLE[]` contains the sequence of notes for *Twinkle, Twinkle Little Star* 
- `play_note(int frequency, int duration_ms)`: plays a note of the given frequency for the given duration with an additional 30 ms delay
- play_intro_tune(): plays the first 8 notes of *Twinkle, Twinkle Little Star*
  - plays at the start of the game and after the game (level 20) is won 
- player_win_tune(): a 4 note sequence to indicate the player has won the round
- play_lose_tune(): a 4 note sequence to indicate the player has lost the game
- `show_sequence()`: Plays a note of *Twinkle, Twinkle Little Star* for each step in the sequence
  - Pitch follows the step's **position**, not its side. 
- `player_turn()`: correct presses replay the same melody and a wrong press gives a 200 Hz buzz
- `signal_player_turn()`:  both LEDs flash with two high notes

