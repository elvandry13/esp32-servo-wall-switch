/**
 * @file main.cpp
 * @author Elvandry Ghiffary (elvandry13@gmail.com)
 * @brief ESP32 Servo Wall Switch
 * @version 0.1
 * @date 2025-12-16
 * 
 * @copyright Copyright (c) 2025
 * 
 */
#include <WiFi.h>
#include <WiFiClientSecure.h>
#include <UniversalTelegramBot.h>
#include <ArduinoJson.h>
#include <Preferences.h>
#include <ESP32Servo.h>
#include "credentials.h"

// =========================
// SERVO & PREFERENCES
// =========================
Preferences prefs;
Servo servo;
const int SERVO_PIN = 2;

int angleOn  = 45;      // default
int angleOff = 120;     // default
String wifi_ssid, wifi_pass;
String lastState = "OFF";

// =========================
// TELEGRAM BOT
// =========================
WiFiClientSecure client;
UniversalTelegramBot bot(BOT_TOKEN, client);

unsigned long lastBotRun = 0;
const int BOT_INTERVAL = 1000;

// =========================
// FUNGSI SERVO
// =========================

// Gerakan smooth (untuk operasi ON/OFF)
void moveServo(int targetAngle) {
  servo.attach(SERVO_PIN);
  delay(30);

  int currentAngle = servo.read();
  if (currentAngle < 0 || currentAngle > 180) currentAngle = targetAngle;

  int step = currentAngle < targetAngle ? 1 : -1;

  for (int a = currentAngle; a != targetAngle; a += step) {
    servo.write(a);
    delay(8);
  }

  servo.write(targetAngle);
  delay(150);
  // servo.detach();
}

// Gerakan instan (untuk real-time calibration)
void moveServoInstant(int angle) {
  servo.attach(SERVO_PIN);
  delay(20);
  servo.write(angle);
  delay(120);
  // servo.detach();
}

// =========================
// PREFERENCES
// =========================
void savePreferences() {
  prefs.putInt("angleOn", angleOn);
  prefs.putInt("angleOff", angleOff);
  prefs.putString("ssid", WIFI_SSID);
  prefs.putString("pass", WIFI_PASS);
  prefs.putString("state", lastState);
}

void loadPreferences() {
  angleOn     = prefs.getInt("angleOn", angleOn);
  angleOff    = prefs.getInt("angleOff", angleOff);
  wifi_ssid   = prefs.getString("ssid", wifi_ssid);
  wifi_pass   = prefs.getString("pass", wifi_pass);
  lastState   = prefs.getString("state", "OFF");
}

// =========================
// SERIAL COMMAND PARSER
// =========================
void parseSerialCommand(String cmd) {
  cmd.trim();

  // ======== NORMAL SETTING ========
  if (cmd.startsWith("SET_ON")) {
    angleOn = cmd.substring(6).toInt();
    Serial.println("OK: angleOn = " + String(angleOn));
  }

  else if (cmd.startsWith("SET_OFF")) {
    angleOff = cmd.substring(7).toInt();
    Serial.println("OK: angleOff = " + String(angleOff));
  }

  else if (cmd.startsWith("SET_WIFI")) {
    wifi_ssid = cmd.substring(8);
    Serial.println("OK: WiFi SSID updated.");
  }

  else if (cmd.startsWith("SET_PASS")) {
    wifi_pass = cmd.substring(8);
    Serial.println("OK: WiFi password updated.");
  }

  // ======== REAL-TIME CALIBRATION ========
  else if (cmd.startsWith("TEST")) {
    int testA = constrain(cmd.substring(4).toInt(), 0, 180);
    moveServoInstant(testA);
    Serial.println("TEST: servo moved to " + String(testA));
  }

  // ======== SAVE CONFIG ========
  else if (cmd == "SAVE") {
    savePreferences();
    Serial.println("OK: All config saved! Restarting...");
    delay(2000);
    ESP.restart();
  }

  // ======== STATUS ========
  else if (cmd == "STATUS") {
    Serial.println("===== CURRENT CONFIG =====");
    Serial.println("angleOn  = " + String(angleOn));
    Serial.println("angleOff = " + String(angleOff));
    Serial.println("WiFi SSID: " + wifi_ssid);
    Serial.println("Last State: " + lastState);
    Serial.println("==========================");
  }

  else {
    Serial.println("UNKNOWN COMMAND");
  }
}

// =========================
// TELEGRAM HANDLER
// =========================
void handleTelegram(int n) {
  for (int i = 0; i < n; i++) {

    String chat_id = bot.messages[i].chat_id;
    String text    = bot.messages[i].text;

    if (ADMIN_CHAT_ID != "" && chat_id != ADMIN_CHAT_ID) {
      bot.sendMessage(chat_id, "Akses ditolak.", "");
      continue;
    }

    if (text == "/start") {
      bot.sendMessage(chat_id,
        "/on - Nyalakan lampu\n"
        "/off - Matikan lampu\n"
        "/status - Status lampu (ON/OFF)\n"
      , "");
    }

    else if (text == "/on") {
      moveServo(angleOn);
      lastState = "ON";
      prefs.putString("state", lastState);
      bot.sendMessage(chat_id, "Lampu NYALA", "");
    }

    else if (text == "/off") {
      moveServo(angleOff);
      lastState = "OFF";
      prefs.putString("state", lastState);
      bot.sendMessage(chat_id, "Lampu MATI", "");
    }

    else if (text == "/status") {
      bot.sendMessage(chat_id, "Lampu saat ini: *" + lastState + "*", "Markdown");
    }
  }
}

// =========================
// SETUP
// =========================
void setup() {
  Serial.begin(115200);

  // Preferences
  prefs.begin("settings", false);
  loadPreferences();

  // WiFi
  if (wifi_ssid.length() > 0) {
    WiFi.begin(wifi_ssid.c_str(), wifi_pass.c_str());
    Serial.print("Connecting WiFi");
    int retry = 0;
    
    while (WiFi.status() != WL_CONNECTED) {
      Serial.print(".");
      delay(500);
      retry++;

      if (retry == 20) ESP.restart();
    }
    Serial.println();
    Serial.println("WiFi Connected");
  }
  client.setInsecure();

  bot.sendMessage(ADMIN_CHAT_ID, "ESP32 Lamp Controller Online", "");
}

// =========================
// LOOP
// =========================
void loop() {

  // --- HANDLE SERIAL ---
  if (Serial.available()) {
    String cmd = Serial.readStringUntil('\n');
    parseSerialCommand(cmd);
  }

  // --- HANDLE TELEGRAM ---
  if (WiFi.status() == WL_CONNECTED) {
    if (millis() - lastBotRun > BOT_INTERVAL) {
      int num = bot.getUpdates(bot.last_message_received + 1);
      if (num) handleTelegram(num);
      lastBotRun = millis();
    }
  }
}
