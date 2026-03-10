#ifndef INPUT_H
#define INPUT_H

#include <Arduino.h>

enum class ButtonEvent {
  NONE,
  LEFT_PRESS,
  MIDDLE_PRESS,
  RIGHT_PRESS,
};

void inputInit();
ButtonEvent inputPoll();

#endif
