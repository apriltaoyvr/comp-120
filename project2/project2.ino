const int L_LED_PIN = 13;
const int R_LED_PIN = 11;
const int L_BUTTON_PIN = 2;
const int R_BUTTON_PIN = 4;
const int SPEAKER_PIN = 6;

const int MAX_LEVEL = 20;

void generate_sequence(int sequence[], int length) {
  int buttons[2] = { L_BUTTON_PIN, R_BUTTON_PIN };
  sequence[length - 1] = buttons[random(2)];
}

void show_sequence(int sequence[], int length) {
  for (int i = 0; i < length; i++) {
    int led = (sequence[i] == L_BUTTON_PIN) ? L_LED_PIN : R_LED_PIN;
    digitalWrite(led, HIGH);
    delay(250);
    digitalWrite(led, LOW);
    delay(150);
  }
}

void player_turn(int sequence[], int length) {
  bool left_pressed = digitalRead(L_BUTTON_PIN) == HIGH;
  bool right_pressed = digitalRead(R_BUTTON_PIN) == HIGH;
  bool button_pressed = left_pressed || right_pressed;

  int turn = 0;

  while (turn < length) {
    if (digitalRead(L_BUTTON_PIN) == HIGH) {
      sequence[turn++] = L_BUTTON_PIN;
      delay(50);
      while (digitalRead(L_BUTTON_PIN) == HIGH) {};  // Safeguard
    } else if (digitalRead(R_BUTTON_PIN) == HIGH) {
      sequence[turn++] = R_BUTTON_PIN;
      delay(50);
      while (digitalRead(R_BUTTON_PIN) == HIGH) {};  // Safeguard
    }
  }
}

bool compare_seqs(int correct[], int player[], int length) {
  for (int i = 0; i < length; ++i) {
    if (correct[i] != player[i]) return false;
  }

  return true;
}

void print_sequences(int player_sequence[], int game_sequence[], int length) {
  char game_string[length + 1];
  char player_string[length + 1];

  generate_string(game_string, game_sequence[], length);
  generate_string(player_string, player_sequence[], length);

  Serial.print("LED sequence: ");
  Serial.println(game_string);

  Serial.print("Player sequence: ");
  Serial.println(player_string);
}

void generate_string(char str[], int seq[], int length) {
  str[length] = '\0';

  for (int i = 0; i < length; ++i) {
    str[i] = (seq[i] == L_BUTTON_PIN) ? 'L' : 'R';
  }
}

void setup() {
  pinMode(L_LED_PIN, OUTPUT);
  pinMode(R_LED_PIN, OUTPUT);
  pinMode(L_BUTTON_PIN, INPUT);
  pinMode(R_BUTTON_PIN, INPUT);
  pinMode(SPEAKER_PIN, OUTPUT);

  Serial.begin(9600);
  randomSeed(analogRead(A0));

  int level = 1;
  Serial.println("Game starting...");
}

void loop() {
  int game_sequence[MAX_LEVEL];
  int player_sequence[MAX_LEVEL];
  bool player_won;

  generate_sequence(game_sequence, level);

  Serial.print("Level ");
  Serial.println(level);
  delay(800);

  show_sequence(game_sequence, level);
  player_turn(game_sequence, level);
  player_won = compare_seqs(player_sequence, game_sequence, level);

  print_sequences();

  if (player_won) {
    level++;
    System.print("Correct! Moving onto Level ");
    System.println(level);
  } else {
    level = 1;
    System.println("Wrong! Game Over!");
  }
}