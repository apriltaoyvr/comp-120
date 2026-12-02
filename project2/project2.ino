// Global variables
// Pins
const int L_LED_PIN = 13;
const int R_LED_PIN = 11;
const int L_BUTTON_PIN = 2;
const int R_BUTTON_PIN = 4;
const int SPEAKER_PIN = 6;

// Level
const int MAX_LEVEL = 20;
int game_sequence[MAX_LEVEL];
int player_sequence[MAX_LEVEL];
int level = 1;

// Speaker
const int NOTE_G4 = 392;  
const int NOTE_C4 = 262;  
const int NOTE_C5 = 523;  // Left
const int NOTE_D5 = 587;  
const int NOTE_E5 = 659;  
const int NOTE_F5 = 698;
const int NOTE_G5 = 784;  // Player Turn
const int NOTE_A5 = 880;
const int NOTE_C6 = 1047; // Right
const int NOTE_E6 = 1319; 

const int TWINKLE[] = {
  NOTE_C5, NOTE_C5, NOTE_G5, NOTE_G5, NOTE_A5, NOTE_A5, NOTE_G5,
  NOTE_F5, NOTE_F5, NOTE_E5, NOTE_E5, NOTE_D5, NOTE_D5, NOTE_C5,
  NOTE_G5, NOTE_G5, NOTE_F5, NOTE_F5, NOTE_E5, NOTE_E5, NOTE_D5,
  NOTE_G5, NOTE_G5, NOTE_F5, NOTE_F5, NOTE_E5, NOTE_E5, NOTE_D5,
  NOTE_C5, NOTE_C5, NOTE_G5, NOTE_G5, NOTE_A5, NOTE_A5, NOTE_G5,
  NOTE_F5, NOTE_F5, NOTE_E5, NOTE_E5, NOTE_D5, NOTE_D5, NOTE_C5
};

const int TWINKLE_LENGTH = sizeof(TWINKLE) / sizeof(TWINKLE[0]);
int melody_pos = 0;

void play_note(int frequency, int duration_ms) {
  tone(SPEAKER_PIN, frequency, duration_ms);
  delay(duration_ms + 30);  
}

void play_intro_tune() {
  for (int i = 0; i < 14; i++) {
    int duration = (i % 7 == 6) ? 500 : 250;
    play_note(TWINKLE[i], duration);
  }
}

void player_win_tune() {
  play_note(NOTE_C5, 150);
  play_note(NOTE_E5, 150);
  play_note(NOTE_G5, 150);
  play_note(NOTE_C6, 400); 
}

void play_lose_tune() {
  play_note(NOTE_G5, 200);
  play_note(NOTE_E5, 200);
  play_note(NOTE_C5, 200);
  play_note(NOTE_G4, 200);
  play_note(NOTE_C4, 600);  
}

void play_turn_cue() {
  play_note(NOTE_C6, 100);
  play_note(NOTE_E6, 140);
}

// Game sequence logic
void generate_sequence(int sequence[], int length) {
  int buttons[2] = { L_BUTTON_PIN, R_BUTTON_PIN };
  sequence[length - 1] = buttons[random(2)];
}

void show_sequence(int sequence[], int length) {
  for (int i = 0; i < length; i++) {
    int led = (sequence[i] == L_BUTTON_PIN) ? L_LED_PIN : R_LED_PIN;
    // int note = (sequence[i] == L_BUTTON_PIN) ? NOTE_C5 : NOTE_C6;
    digitalWrite(led, HIGH);
    // play_note(note, 150);
    tone(SPEAKER_PIN, TWINKLE[i], 250);
    delay(250);
    digitalWrite(led, LOW);
    delay(150);
  }
}

// Player logic
void player_turn(int sequence[], int length) {
  int turn = 0;

  while (turn < length) {
    if (digitalRead(L_BUTTON_PIN) == HIGH) {
      sequence[turn] = L_BUTTON_PIN;
      // play_note(NOTE_C5, 150);
      tone(SPEAKER_PIN, TWINKLE[turn], 200);
      turn++;

      // Safeguard
      delay(50);
      while (digitalRead(L_BUTTON_PIN) == HIGH) {}
      delay(50);
    } else if (digitalRead(R_BUTTON_PIN) == HIGH) {
      sequence[turn] = R_BUTTON_PIN;
      // play_note(NOTE_C6, 150);
      tone(SPEAKER_PIN, TWINKLE[turn], 200);
      turn++;

      // Safeguard
      delay(50);
      while (digitalRead(R_BUTTON_PIN) == HIGH) {}
      delay(50);
    }
  }
}

bool compare_seqs(int correct[], int player[], int length) {
  for (int i = 0; i < length; ++i) {
    if (correct[i] != player[i]) return false;
  }

  return true;
}

// Game result logic
void generate_string(char str[], int seq[], int length) {
  str[length] = '\0';

  for (int i = 0; i < length; ++i) {
    str[i] = (seq[i] == L_BUTTON_PIN) ? 'L' : 'R';
  }
}

void print_sequences(int player_sequence[], int game_sequence[], int length) {
  char game_string[MAX_LEVEL + 1];
  char player_string[MAX_LEVEL + 1];

  generate_string(game_string, game_sequence, length);
  generate_string(player_string, player_sequence, length);

  Serial.print("LED sequence: ");
  Serial.println(game_string);

  Serial.print("Player sequence: ");
  Serial.println(player_string);
}

void setup() {
  pinMode(L_LED_PIN, OUTPUT);
  pinMode(R_LED_PIN, OUTPUT);
  pinMode(L_BUTTON_PIN, INPUT);
  pinMode(R_BUTTON_PIN, INPUT);
  pinMode(SPEAKER_PIN, OUTPUT);

  Serial.begin(9600);
  randomSeed(analogRead(A0));

  Serial.println("Game starting...");
  play_intro_tune();
  delay(1000);
}

void loop() {
  generate_sequence(game_sequence, level);

  Serial.print("Level ");
  Serial.println(level);

  show_sequence(game_sequence, level);
  delay(1500);

  play_turn_cue();
  player_turn(player_sequence, level);
  delay(1500);

  bool player_won = compare_seqs(player_sequence, game_sequence, level);

  print_sequences(player_sequence, game_sequence, level);

  if (player_won && level < MAX_LEVEL) {
    level++;
    player_win_tune();
    Serial.print("Correct! Moving onto Level ");
    Serial.println(level);
  } else {
    play_lose_tune();
    Serial.println(player_won ? "You win! Max level reached. Restarting." : "Wrong! Game Over!");
    level = 1;
  }
  delay(2000);
}