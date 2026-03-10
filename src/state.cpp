#include "state.h"
#include "config.h"
#include "display.h"
#include "screens/home_screen.h"
#include "screens/alert_screen.h"
#include "screens/emergency_screen.h"
#include "screens/checkin_screen.h"

static void switchState(AppContext& ctx, AppState newState) {
  ctx.state = newState;
  ctx.stateEnteredAt = millis();
  ctx.needsRedraw = true;
}

static unsigned long getPollInterval(const AppContext& ctx) {
  int hour = getCurrentHour();
  if (hour >= 22 || hour < 7) return POLL_NIGHT_MS;
  if (ctx.status.alertCount > 0) return POLL_ALERT_MS;
  return POLL_NORMAL_MS;
}

void stateInit(AppContext& ctx) {
  ctx.state = AppState::HOME;
  ctx.lastPoll = 0;
  ctx.needsRedraw = true;
}

void stateUpdate(AppContext& ctx, ButtonEvent event) {
  unsigned long now = millis();

  // Polling
  if (now - ctx.lastPoll >= getPollInterval(ctx) || ctx.lastPoll == 0) {
    int oldAlertCount = ctx.status.alertCount;
    if (apiFetchStatus(ctx.status)) {
      ctx.lastPoll = now;

      // Notfälle haben HÖCHSTE PRIORITÄT
      for (int i = 0; i < ctx.status.alertCount; i++) {
        if (ctx.status.alerts[i].isEmergency) {
          ctx.currentAlertIndex = i;
          switchState(ctx, AppState::EMERGENCY);
          return;
        }
      }

      // Neue Alerts
      if (ctx.status.alertCount > oldAlertCount && ctx.state == AppState::HOME) {
        ctx.currentAlertIndex = 0;
        switchState(ctx, AppState::ALERT_VIEW);
        return;
      }

      ctx.needsRedraw = true;
    }
  }

  // Auto-Rückkehr
  if (ctx.state == AppState::CHECKIN_CONFIRM
      && (now - ctx.stateEnteredAt) >= CHECKIN_CONFIRM_MS) {
    switchState(ctx, AppState::HOME);
  }

  if ((ctx.state == AppState::ALERT_VIEW || ctx.state == AppState::EMERGENCY)
      && (now - ctx.stateEnteredAt) >= HOME_TIMEOUT_MS) {
    switchState(ctx, AppState::HOME);
  }

  // Button-Events
  if (event == ButtonEvent::NONE) {
    if (ctx.needsRedraw) {
      ctx.needsRedraw = false;
      switch (ctx.state) {
        case AppState::HOME:
          drawHomeScreen(ctx.status);
          break;
        case AppState::ALERT_VIEW:
          drawAlertScreen(ctx.status.alerts[ctx.currentAlertIndex],
                         ctx.currentAlertIndex, ctx.status.alertCount);
          break;
        case AppState::EMERGENCY:
          drawEmergencyScreen(ctx.status.alerts[ctx.currentAlertIndex]);
          break;
        case AppState::CHECKIN_CONFIRM:
          break;
      }
    }
    return;
  }

  // LED Feedback
  digitalWrite(LED_PIN, LOW);
  delay(100);
  digitalWrite(LED_PIN, HIGH);

  switch (ctx.state) {
    case AppState::HOME:
      if (event == ButtonEvent::MIDDLE_PRESS) {
        char timeStr[6];
        if (apiSendCheckin(timeStr, sizeof(timeStr))) {
          drawCheckinScreen(timeStr);
          // Bestaetigungston (ledcWriteTone statt tone fuer ESP32-S3)
          ledcSetup(0, 1000, 8);
          ledcAttachPin(BUZZER_PIN, 0);
          ledcWriteTone(0, 1000);
          delay(200);
          ledcWriteTone(0, 0);
          ledcDetachPin(BUZZER_PIN);
          switchState(ctx, AppState::CHECKIN_CONFIRM);
          ctx.lastPoll = 0;
        } else {
          // Fehlerton bei Check-in Fehler
          ledcSetup(0, 400, 8);
          ledcAttachPin(BUZZER_PIN, 0);
          ledcWriteTone(0, 400);
          delay(300);
          ledcWriteTone(0, 0);
          ledcDetachPin(BUZZER_PIN);
        }
      }
      if (event == ButtonEvent::RIGHT_PRESS && ctx.status.alertCount > 0) {
        ctx.currentAlertIndex = 0;
        switchState(ctx, AppState::ALERT_VIEW);
      }
      break;

    case AppState::ALERT_VIEW:
      if (event == ButtonEvent::MIDDLE_PRESS) {
        apiAckAlert(ctx.status.alerts[ctx.currentAlertIndex].id);
        if (ctx.currentAlertIndex < ctx.status.alertCount - 1) {
          ctx.currentAlertIndex++;
        } else {
          switchState(ctx, AppState::HOME);
          break;
        }
        ctx.needsRedraw = true;
      }
      if (event == ButtonEvent::RIGHT_PRESS) {
        if (ctx.currentAlertIndex < ctx.status.alertCount - 1) {
          ctx.currentAlertIndex++;
          ctx.needsRedraw = true;
        }
      }
      if (event == ButtonEvent::LEFT_PRESS) {
        if (ctx.currentAlertIndex > 0) {
          ctx.currentAlertIndex--;
          ctx.needsRedraw = true;
        } else {
          switchState(ctx, AppState::HOME);
        }
      }
      break;

    case AppState::EMERGENCY:
      if (event == ButtonEvent::MIDDLE_PRESS) {
        apiAckAlert(ctx.status.alerts[ctx.currentAlertIndex].id);
        switchState(ctx, AppState::HOME);
      }
      break;

    case AppState::CHECKIN_CONFIRM:
      switchState(ctx, AppState::HOME);
      break;
  }
}
