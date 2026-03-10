#ifndef API_CLIENT_H
#define API_CLIENT_H

#include <Arduino.h>

#define MAX_ALERTS 10
#define MAX_TITLE_LEN 80
#define MAX_BODY_LEN 120
#define MAX_TIME_LEN 20

struct AlertData {
  char id[40];
  char category[20];
  char title[MAX_TITLE_LEN];
  char body[MAX_BODY_LEN];
  char timeAgo[MAX_TIME_LEN];
  bool isEmergency;
};

struct StatusData {
  int weatherTemp;
  char weatherIcon[12];
  char timeStr[6];
  char dateStr[40];
  char lastCheckinTime[6];
  bool hasCheckedInToday;
  char nextAppointmentTitle[60];
  char nextAppointmentDate[20];
  int unreadCount;
  AlertData alerts[MAX_ALERTS];
  int alertCount;
};

bool apiInit();
bool apiFetchStatus(StatusData& out);
bool apiSendCheckin(char* checkedInAt, size_t len);
bool apiAckAlert(const char* alertId);
int getCurrentHour();

#endif
