#include <Arduino.h>
#include <WiFi.h>
#include <time.h>
#include "config.h"
#include "dose_scheduler.h"
#include "hardware_io.h"

HardwareIO hw;
DoseScheduler scheduler;

bool timeSynced = false;
unsigned long fallbackStartMs = 0;
int lastResetDay = -1;

#if __has_include("secrets.h")
  #include "secrets.h"
#else
  constexpr const char* WIFI_SSID = "";
  constexpr const char* WIFI_PASS = "";
#endif

void syncTimeWithFallback() {
    if (strlen(WIFI_SSID) == 0) {
        Serial.println("[B-PLANI] Wi-Fi tanimli degil, offline saat sayaci aktif.");
        return;
    }

    WiFi.mode(WIFI_STA);
    WiFi.begin(WIFI_SSID, WIFI_PASS);

    unsigned long start = millis();
    while (WiFi.status() != WL_CONNECTED && millis() - start < 8000UL) {
        delay(250);
    }

    if (WiFi.status() == WL_CONNECTED) {
        configTime(GMT_OFFSET_SEC, DAYLIGHT_OFFSET_SEC, NTP_SERVER_1, NTP_SERVER_2);
        struct tm timeinfo;
        if (getLocalTime(&timeinfo, 5000)) {
            timeSynced = true;
            Serial.printf("[NTP] Saat senkronize: %02d:%02d\n", timeinfo.tm_hour, timeinfo.tm_min);
            return;
        }
    }

    Serial.println("[B-PLANI] NTP alinamadi, millis() tabanli yedek zamanlamaya gecildi.");
}

void getCurrentClock(uint8_t& hour, uint8_t& minute, int& dayKey) {
    struct tm timeinfo;
    if (timeSynced && getLocalTime(&timeinfo, 50)) {
        hour = static_cast<uint8_t>(timeinfo.tm_hour);
        minute = static_cast<uint8_t>(timeinfo.tm_min);
        dayKey = timeinfo.tm_yday;
        return;
    }

    unsigned long elapsedMin = (millis() - fallbackStartMs) / 60000UL;
    hour = static_cast<uint8_t>((elapsedMin / 60UL) % 24UL);
    minute = static_cast<uint8_t>(elapsedMin % 60UL);
    dayKey = static_cast<int>(elapsedMin / 1440UL);
}

void setup() {
    Serial.begin(115200);
    fallbackStartMs = millis();
    hw.begin();

    scheduler.addSlot(1, 8, 0);
    scheduler.addSlot(2, 14, 0);
    scheduler.addSlot(3, 20, 0);
    scheduler.addSlot(4, 22, 30);

    syncTimeWithFallback();
    Serial.println("[SISTEM] Akilli Ilac Hatirlatici hazir.");
}

void loop() {
    unsigned long nowMs = millis();
    uint8_t hour = 0, minute = 0;
    int dayKey = 0;

    getCurrentClock(hour, minute, dayKey);

    if (lastResetDay != -1 && dayKey != lastResetDay) {
        scheduler.resetDailyFlags();
    }
    lastResetDay = dayKey;

    int activeSlot = scheduler.findDueOrActiveSlot(hour, minute, nowMs);
    bool alarmActive = (activeSlot >= 0);

    hw.setAlarmState(alarmActive, nowMs);

    if (alarmActive && (hw.isConfirmPressed() || hw.isCompartmentOpened())) {
        scheduler.confirmSlot(activeSlot);
        hw.setAlarmState(false, nowMs);
        hw.pulseConfirmedLed();
        delay(300);
    }

    delay(LOOP_TICK_MS);
}
