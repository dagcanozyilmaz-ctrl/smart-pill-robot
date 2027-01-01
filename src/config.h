#pragma once
#include <Arduino.h>
constexpr int PIN_BUZZER=25,PIN_LED_ALARM=26,PIN_LED_OK=27,PIN_BTN_CONFIRM=32,PIN_IR_SENSOR=33,PIN_SERVO_LID=18;
constexpr unsigned long ALARM_TIMEOUT_MS=900000UL,DEBOUNCE_MS=50UL,LOOP_TICK_MS=1000UL;
constexpr const char* NTP_SERVER_1="pool.ntp.org";
constexpr long GMT_OFFSET_SEC=10800;
