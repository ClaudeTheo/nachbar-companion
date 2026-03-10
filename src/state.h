#ifndef STATE_H
#define STATE_H

#include "api_client.h"
#include "input.h"

enum class AppState {
  HOME,
  ALERT_VIEW,
  EMERGENCY,
  CHECKIN_CONFIRM,
};

struct AppContext {
  AppState state = AppState::HOME;
  StatusData status = {};
  int currentAlertIndex = 0;
  unsigned long lastPoll = 0;
  unsigned long stateEnteredAt = 0;
  bool needsRedraw = true;
};

void stateInit(AppContext& ctx);
void stateUpdate(AppContext& ctx, ButtonEvent event);

#endif
