#include "input.h"
#include "config.h"

static unsigned long lastDebounce[3] = {0, 0, 0};
static bool lastState[3] = {HIGH, HIGH, HIGH};

void inputInit() {
  pinMode(BTN_LEFT,   INPUT_PULLUP);
  pinMode(BTN_MIDDLE, INPUT_PULLUP);
  pinMode(BTN_RIGHT,  INPUT_PULLUP);
}

ButtonEvent inputPoll() {
  unsigned long now = millis();
  int pins[3] = {BTN_LEFT, BTN_MIDDLE, BTN_RIGHT};
  ButtonEvent events[3] = {
    ButtonEvent::LEFT_PRESS,
    ButtonEvent::MIDDLE_PRESS,
    ButtonEvent::RIGHT_PRESS,
  };

  for (int i = 0; i < 3; i++) {
    bool current = digitalRead(pins[i]);
    if (current == LOW && lastState[i] == HIGH
        && (now - lastDebounce[i]) > DEBOUNCE_MS) {
      lastDebounce[i] = now;
      lastState[i] = current;
      return events[i];
    }
    lastState[i] = current;
  }

  return ButtonEvent::NONE;
}
