#define WHITE_1 16
#define WHITE_2 NULL
#define GREEN_1 17
#define GREEN_2 19
#define YELLOW_1 5
#define YELLOW_2 1
#define BLUE_1 10
#define BLUE_2 6
#define BLACK_1 11
#define BLACK_2 12


#define WHITE_KEY KEY_1
#define GREEN_KEY KEY_2
#define YELLOW_KEY KEY_3
#define BLUE_KEY KEY_4
#define BLACK_KEY KEY_ENTER


#define DEBOUNCE_DELAY 50  // milliseconds
#define KEY_PRESSED LOW    // Changed to LOW since buttons pull to ground


// Button structure to hold all state
struct Button {
  uint16_t pin;
  uint16_t key;
  int curRead;
  int lastState;
  unsigned long lastDebounceTime;
  const char* name;
  bool holdKey;  // true for modifier keys, false for macros
};

Button white = { WHITE_1, WHITE_KEY, HIGH, HIGH, 0, "White", true };
Button green = { GREEN_1, GREEN_KEY, HIGH, HIGH, 0, "Green", true };
Button yellow = { YELLOW_1, YELLOW_KEY, HIGH, HIGH, 0, "Yellow", true };
Button blue = { BLUE_1, BLUE_KEY, HIGH, HIGH, 0, "Blue", true };
Button black = { BLACK_1, BLACK_KEY, HIGH, HIGH, 0, "Black", true };


void setup() {
  Serial.begin(9600);
  Keyboard.begin();

  // set all pin2 to write low
  pinMode(BLACK_2, OUTPUT);
  pinMode(GREEN_2, OUTPUT);
  pinMode(YELLOW_2, OUTPUT);
  pinMode(BLUE_2, OUTPUT);
  digitalWrite(BLACK_2, LOW);
  digitalWrite(GREEN_2, LOW);
  digitalWrite(YELLOW_2, LOW);
  digitalWrite(BLUE_2, LOW);

  // PULL PINS UP
  pinMode(WHITE_1, INPUT_PULLUP);
  pinMode(GREEN_1, INPUT_PULLUP);
  pinMode(YELLOW_1, INPUT_PULLUP);
  pinMode(BLUE_1, INPUT_PULLUP);
  pinMode(BLACK_1, INPUT_PULLUP);
  Serial.println("buttons initaliazed.");
}

void loop() {
  checkButton(white);
  checkButton(green);
  checkButton(yellow);
  checkButton(blue);
  checkButton(black);
}

void checkButton(Button& btn) {
  int reading = digitalRead(btn.pin);

  // If the reading changed, reset debounce timer
  if (reading != btn.curRead) {
    btn.lastDebounceTime = millis();
    btn.curRead = reading;
  }

  // If enough time has passed, accept the reading as stable
  if ((millis() - btn.lastDebounceTime) > DEBOUNCE_DELAY) {
    // If the stable state has changed
    if (btn.curRead != btn.lastState) {
      btn.lastState = btn.curRead;

      if (btn.curRead == KEY_PRESSED) {
        Serial.print(btn.name);
        Serial.print(" key: ");
        Serial.print(btn.key);
        Serial.println(" pressed");

        if (btn.holdKey) {
          Keyboard.press(btn.key);
          while (digitalRead(btn.pin) == KEY_PRESSED) { delay(10); }
          Keyboard.release(btn.key);
        } else {
          // TODO
        }
      } else {
        Serial.print(btn.name);
        Serial.println(" released");
      }
    }
  }
}
