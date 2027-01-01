// Automated conveyor belt with entry and exit sensors (CodeAlpha Task 3)
// Board: Arduino Uno. Not yet tested on hardware.

const byte PIN_ENTRY = 2;    // E18-D80NK, LOW when a box is detected
const byte PIN_EXIT  = 3;    // E18-D80NK, LOW when a box is detected
const byte PIN_RESET = 4;    // push button to GND
const byte PIN_ESTOP = 5;    // normally closed contact to GND: LOW = healthy
const byte PIN_MOTOR = 9;    // MOSFET module gate
const byte PIN_GREEN = 10;
const byte PIN_RED   = 11;

const unsigned long JAM_TIMEOUT_MS = 9000;  // 1.5 x the 6 s travel time
const unsigned long DEBOUNCE_MS    = 30;

enum State { IDLE, RUN, HOLD, FAULT };
State state = IDLE;
unsigned long runStarted = 0;

struct Input {
  byte pin;
  bool stable;
  bool lastRaw;
  unsigned long changedAt;
};
Input entrySensor = {PIN_ENTRY, false, false, 0};
Input exitSensor  = {PIN_EXIT,  false, false, 0};
Input resetButton = {PIN_RESET, false, false, 0};

// Returns true while the input has been LOW for at least DEBOUNCE_MS.
bool isActive(Input &in) {
  bool raw = digitalRead(in.pin) == LOW;
  if (raw != in.lastRaw) {
    in.lastRaw = raw;
    in.changedAt = millis();
  }
  if (millis() - in.changedAt >= DEBOUNCE_MS) in.stable = raw;
  return in.stable;
}

void setup() {
  pinMode(PIN_ENTRY, INPUT_PULLUP);
  pinMode(PIN_EXIT,  INPUT_PULLUP);
  pinMode(PIN_RESET, INPUT_PULLUP);
  pinMode(PIN_ESTOP, INPUT_PULLUP);
  pinMode(PIN_MOTOR, OUTPUT);
  pinMode(PIN_GREEN, OUTPUT);
  pinMode(PIN_RED,   OUTPUT);
  digitalWrite(PIN_MOTOR, LOW);
}

void loop() {
  bool boxAtEntry = isActive(entrySensor);
  bool boxAtExit  = isActive(exitSensor);
  bool reset      = isActive(resetButton);
  bool estopOpen  = digitalRead(PIN_ESTOP) == HIGH;  // pressed or broken wire

  if (estopOpen) state = FAULT;

  switch (state) {
    case IDLE:
      if (boxAtEntry) {
        runStarted = millis();
        state = RUN;
      }
      break;
    case RUN:
      if (boxAtExit) state = HOLD;
      else if (millis() - runStarted > JAM_TIMEOUT_MS) state = FAULT;
      break;
    case HOLD:
      if (!boxAtExit) state = IDLE;
      break;
    case FAULT:
      if (!estopOpen && reset) state = IDLE;
      break;
  }

  digitalWrite(PIN_MOTOR, state == RUN ? HIGH : LOW);
  digitalWrite(PIN_GREEN, state == IDLE ? HIGH : LOW);
  digitalWrite(PIN_RED,   state == FAULT ? HIGH : LOW);
}
