// Sends one reading to your Vercel backend every 30 s. Include after dust.h.
#pragma once
#include <HTTPClient.h>
#include <WiFiClientSecure.h>
const char* INGEST_URL = "https://YOUR-PROJECT.vercel.app/api/ingest";
const char* INGEST_KEY = "change-this-key";

void reportLoop(float pressure, float temp, const String &status) {
  static unsigned long last = 0;
  if (millis() - last < 30000) return;
  last = millis();
  WiFiClientSecure net;
  net.setInsecure();  // demo only: skips the certificate check
  HTTPClient http;
  if (!http.begin(net, INGEST_URL)) return;
  http.addHeader("Content-Type", "application/json");
  http.addHeader("x-key", INGEST_KEY);
  String t = isnan(temp) ? String("null") : String(temp, 1);
  char body[220];
  snprintf(body, sizeof body, "{\"pressure_pa\":%.1f,\"temperature\":%s,\"status\":\"%s\",\"dust\":[%d,%d,%d],\"edge\":%d,\"wind\":%d,\"mist\":%s}",
           pressure, t.c_str(), status.c_str(), dustNow[0], dustNow[1], dustNow[2], edgeNow, windNow, mistNow ? "true" : "false");
  Serial.printf("Cloud save: %d\n", http.POST(body));
  http.end();
}
