#pragma once
#include <Arduino.h>

constexpr int PIN_BUZZER       = 25;
constexpr int PIN_LED_ALARM    = 26;
constexpr int PIN_LED_OK       = 27;
constexpr int PIN_BTN_CONFIRM  = 32;
constexpr int PIN_IR_SENSOR    = 33;
constexpr int PIN_SERVO_LID    = 18;

constexpr unsigned long ALARM_TIMEOUT_MS   = 15UL * 60UL * 1000UL;
constexpr unsigned long DEBOUNCE_MS        = 50UL;
constexpr unsigned long LOOP_TICK_MS       = 1000UL;

constexpr const char* NTP_SERVER_1       = "pool.ntp.org";
constexpr const char* NTP_SERVER_2       = "time.nist.gov";
constexpr long GMT_OFFSET_SEC            = 3 * 3600;
constexpr int DAYLIGHT_OFFSET_SEC        = 0;

