// ============================================================
// Global variables
// ============================================================

// Pins
const int L_LED_PIN = 13;
const int R_LED_PIN = 11;
const int L_BUTTON_PIN = 2;
const int R_BUTTON_PIN = 4;
const int SPEAKER_PIN = 6;

// Level
const int MAX_LEVEL = 20;

// Speaker
const int NOTE_G4 = 392;
const int NOTE_C4 = 262;
const int NOTE_C5 = 523;
const int NOTE_D5 = 587;
const int NOTE_E5 = 659;
const int NOTE_F5 = 698;
const int NOTE_G5 = 784;
const int NOTE_A5 = 880;
const int NOTE_C6 = 1047;
const int NOTE_E6 = 1319;

const int TWINKLE[] = {
  NOTE_C5, NOTE_C5, NOTE_G5, NOTE_G5, NOTE_A5, NOTE_A5, NOTE_G5,
  NOTE_F5, NOTE_F5, NOTE_E5, NOTE_E5, NOTE_D5, NOTE_D5, NOTE_C5,
  NOTE_G5, NOTE_G5, NOTE_F5, NOTE_F5, NOTE_E5, NOTE_E5, NOTE_D5,
  NOTE_G5, NOTE_G5, NOTE_F5, NOTE_F5, NOTE_E5, NOTE_E5, NOTE_D5,
  NOTE_C5, NOTE_C5, NOTE_G5, NOTE_G5, NOTE_A5, NOTE_A5, NOTE_G5,
  NOTE_F5, NOTE_F5, NOTE_E5, NOTE_E5, NOTE_D5, NOTE_D5, NOTE_C5
};

// ============================================================
// Functions
// ============================================================

// Speaker logic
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

// Convenience functions
int button_to_led(int button) {
  return (button == L_BUTTON_PIN) ? L_LED_PIN : R_LED_PIN;
}

int read_button() {
  if (digitalRead(L_BUTTON_PIN) == HIGH) return L_BUTTON_PIN;
  if (digitalRead(R_BUTTON_PIN) == HIGH) return R_BUTTON_PIN;
  return 0;
}

// Game sequence logic
void generate_sequence(int sequence[], int length) {
  static const int buttons[2] = { L_BUTTON_PIN, R_BUTTON_PIN };
  sequence[length - 1] = buttons[random(2)];
}

void show_sequence(int sequence[], int length) {
  for (int i = 0; i < length; i++) {
    int led = button_to_led(sequence[i]);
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
bool player_turn(int player_seq[], const int game_seq[], int length, int &inputs) {
  inputs = 0;
  unsigned long step_start = millis();

  while (inputs < length) {
    if (millis() - step_start >= 3000) {
      Serial.println("Timed out!");
      return false;
    }

    int pressed = read_button();
    if (pressed == 0) continue;

    player_seq[inputs] = pressed;

    int led = button_to_led(pressed);
    digitalWrite(led, HIGH);

    if (pressed != game_seq[inputs]) {
      inputs++;
      play_note(200, 400);
      while (digitalRead(pressed) == HIGH) {}  // Safeguard
      delay(50);

      digitalWrite(led, LOW);
      return false;
    }

    tone(SPEAKER_PIN, TWINKLE[inputs], 200);
    digitalWrite(led, LOW);

    inputs++;
    delay(50);
    while (digitalRead(pressed) == HIGH) {}
    delay(50);

    step_start = millis();
  }

  return true;
}

// Game result logic
void generate_string(char str[], const int seq[], int length) {
  str[length + 1] = '\0';

  for (int i = 0; i < length; ++i) {
    str[i] = (seq[i] == L_BUTTON_PIN) ? 'L' : 'R';
  }
}

void print_sequences(const int player_seq[], const int game_seq[], int game_len, int player_len) {
  char game_string[MAX_LEVEL + 1];
  char player_string[MAX_LEVEL + 1];

  generate_string(game_string, game_seq, game_len);
  generate_string(player_string, player_seq, player_len);

  Serial.print("LED sequence: ");
  Serial.println(game_string);
  Serial.print("Player sequence: ");
  Serial.println(player_string);
}

void finish_round(bool is_won, int &level) {
  if (is_won && level < MAX_LEVEL) {
    player_win_tune();
    level++;
    Serial.print("Correct! Moving onto Level ");
    Serial.println(level);
  } else {
    if (is_won) {
      play_intro_tune();
      Serial.println("You win! Max level reached. Restarting.");
    } else {
      play_lose_tune();
      Serial.println("Game Over!");
      delay(300);
    }
    level = 1;
  }
}

// ============================================================
// Main stuff
// ============================================================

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
  static int game_seq[MAX_LEVEL];
  static int player_seq[MAX_LEVEL];
  static int level = 1;

  // Start of turn
  generate_sequence(game_seq, level);

  Serial.print("Level ");
  Serial.println(level);
  delay(800);

  show_sequence(game_seq, level);
  delay(500);
  play_turn_cue();

  // Player turn
  int inputs;
  bool is_won = player_turn(player_seq, game_seq, level, inputs);
  delay(1000);

  print_sequences(player_seq, game_seq, level, inputs);

  finish_round(is_won, level);

  delay(1000);
  delay(1000);
}