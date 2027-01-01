#pragma once
#include <Arduino.h>
#include "config.h"
class HardwareIO{public:void begin(){pinMode(PIN_BUZZER,OUTPUT);pinMode(PIN_LED_ALARM,OUTPUT);pinMode(PIN_LED_OK,OUTPUT);pinMode(PIN_BTN_CONFIRM,INPUT_PULLUP);pinMode(PIN_IR_SENSOR,INPUT);}void setAlarmState(bool active,unsigned long nowMs){bool p=active&&(((nowMs/500UL)%2UL)==0UL);digitalWrite(PIN_BUZZER,p);digitalWrite(PIN_LED_ALARM,p);}void pulseConfirmedLed(){digitalWrite(PIN_LED_OK,HIGH);delay(400);digitalWrite(PIN_LED_OK,LOW);}bool isConfirmPressed(){return digitalRead(PIN_BTN_CONFIRM)==LOW;}bool isCompartmentOpened(){return digitalRead(PIN_IR_SENSOR)==LOW;}};
