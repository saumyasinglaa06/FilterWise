// FilterWise Control add-on (simulated dust, mist and fan)
#pragma once
#include <Arduino.h>
const int ZONE_PINS[3] = {35, 32, 33};         // crusher, conveyor, loading
const int EDGE_PIN = 36, WIND_PIN = 39;        // boundary dust (VP), wind direction (VN)
const int MIST_PIN = 4, FAN_PIN = 18, MANUAL_PIN = 19;

int dustNow[3] = {0, 0, 0}, edgeNow = 0, windNow = 0;
bool mistNow = false;

void dustSetup() {
  pinMode(MIST_PIN, OUTPUT);
  pinMode(FAN_PIN, OUTPUT);
  pinMode(MANUAL_PIN, INPUT_PULLUP);
}

void dustLoop(PubSubClient &client, const char *topic) {
  static unsigned long last = 0;
  static int high = 0;
  static bool mist = false;
  if (millis() - last < 1000) return;
  last = millis();
  int z[3], worst = 0;
  for (int i = 0; i < 3; i++) {
    z[i] = analogRead(ZONE_PINS[i]) * 100 / 4095;
    worst = max(worst, z[i]);
  }
  int edge = analogRead(EDGE_PIN) * 100 / 4095;
  int wind = analogRead(WIND_PIN) * 359 / 4095;
  bool manual = digitalRead(MANUAL_PIN) == LOW;  // switches mist off only
  high = worst >= 60 ? min(high + 1, 3) : 0;
  if (high == 3) mist = true;
  if (worst <= 40 || manual) mist = false;
  int fan = 40 + worst * 60 / 100;               // never below the 40% demo minimum
  digitalWrite(MIST_PIN, mist);
  analogWrite(FAN_PIN, fan * 255 / 100);         // LED brightness stands in for fan speed
  for (int i = 0; i < 3; i++) dustNow[i] = z[i];
  edgeNow = edge; windNow = wind; mistNow = mist;
  char msg[160];
  snprintf(msg, sizeof msg, "{\"dust\":[%d,%d,%d],\"edge\":%d,\"wind\":%d,\"fan\":%d,\"mist\":%s,\"manual\":%s}",
           z[0], z[1], z[2], edge, wind, fan, mist ? "true" : "false", manual ? "true" : "false");
  client.publish(topic, msg);
}
