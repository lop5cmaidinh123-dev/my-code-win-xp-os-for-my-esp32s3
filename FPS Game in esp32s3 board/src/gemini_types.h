#pragma once

#include <Arduino.h>

enum GeminiEventType : uint8_t { GEMINI_CONNECTED, GEMINI_ANSWER, GEMINI_ERROR };

struct GeminiEvent {
  GeminiEventType type;
  String prompt;
  String text;
};

struct GeminiJob {
  bool connectOnly;
  String ssid;
  String wifiPass;
  String apiKey;
  String prompt;
  uint8_t historyCount;
  String userHistory[3];
  String modelHistory[3];
};
