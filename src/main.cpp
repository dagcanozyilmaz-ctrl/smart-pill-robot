#include <Arduino.h>
#include <WiFi.h>
#include <time.h>
#include "config.h"
#include "dose_scheduler.h"
#include "hardware_io.h"
HardwareIO hw;DoseScheduler scheduler;unsigned long fallbackStartMs=0;int lastResetDay=-1;void getClock(uint8_t&h,uint8_t&m,int&d){unsigned long e=(millis()-fallbackStartMs)/60000UL;h=(e/60UL)%24UL;m=e%60UL;d=e/1440UL;}void setup(){Serial.begin(115200);fallbackStartMs=millis();hw.begin();scheduler.addSlot(1,8,0);scheduler.addSlot(2,14,0);scheduler.addSlot(3,20,0);scheduler.addSlot(4,22,30);Serial.println("[SISTEM] Hazir.");}void loop(){unsigned long nowMs=millis();uint8_t h,m;int d;getClock(h,m,d);if(lastResetDay!=-1&&d!=lastResetDay)scheduler.resetDailyFlags();lastResetDay=d;int active=scheduler.findDueOrActiveSlot(h,m,nowMs);hw.setAlarmState(active>=0,nowMs);if(active>=0&&(hw.isConfirmPressed()||hw.isCompartmentOpened())){scheduler.confirmSlot(active);hw.setAlarmState(false,nowMs);hw.pulseConfirmedLed();delay(300);}delay(LOOP_TICK_MS);}
