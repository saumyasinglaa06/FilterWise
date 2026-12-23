#include <WiFi.h>
#include <PubSubClient.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <DHT.h>
#include "dust.h"  // dust zones, mist, fan (must come after PubSubClient.h)
#include "report.h"

// ==================== Wi-Fi ====================
const char* WIFI_SSID = "Wokwi-GUEST";
const char* WIFI_PASSWORD = "";

// ==================== MQTT =====================
const char* MQTT_SERVER = "broker.hivemq.com";
const int MQTT_PORT = 1883;
const char* MQTT_TOPIC = "filterwise/team-change-me";

WiFiClient espClient;
PubSubClient mqtt(espClient);

// ==================== Pressure sensor =========
const int PRESSURE_PIN = 34;

// ==================== DHT22 ====================
#define DHTPIN 15
#define DHTTYPE DHT22
DHT dht(DHTPIN, DHTTYPE);

// ==================== OLED =====================
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1
#define OLED_ADDRESS 0x3C

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

// ==================== LEDs =====================
const int GREEN_LED = 25;
const int YELLOW_LED = 26;
const int RED_LED = 27;

// ==================== Timing ===================
unsigned long lastPublish = 0;
const unsigned long PUBLISH_INTERVAL = 2000;

// ==================== Readings =================
float pressure = 0.0;
float temperature = NAN;
float humidity = NAN;
String status = "NORMAL";

// ==================== Wi-Fi connection =========
void connectWiFi() {
  if (WiFi.status() == WL_CONNECTED) return;

  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD, 6);
  Serial.print("Connecting to Wi-Fi");

  while (WiFi.status() != WL_CONNECTED) {
    delay(250);
    Serial.print(".");
  }

  Serial.println("\nWi-Fi connected!");
  Serial.print("IP address: ");
  Serial.println(WiFi.localIP());
}

// ==================== MQTT connection ==========
void reconnectMQTT() {
  while (!mqtt.connected()) {
    Serial.print("Connecting to MQTT...");

    String clientId = "FilterWise-";
    clientId += String((uint32_t)ESP.getEfuseMac(), HEX);

    if (mqtt.connect(clientId.c_str())) {
      Serial.println("connected!");
    } else {
      Serial.print("failed, state = ");
      Serial.println(mqtt.state());
      delay(2000);
    }
  }
}

// ==================== Filter status =============
String getStatus(float p) {
  // Illustrative demo thresholds, not calibrated
  // industrial safety or maintenance limits.
  if (p < 50 || p > 500) return "SENSOR FAULT";
  if (p >= 350) return "CRITICAL";
  if (p >= 250) return "WARNING";
  return "NORMAL";
}

// ==================== LED indicators =============
void updateLEDs() {
  digitalWrite(GREEN_LED, LOW);
  digitalWrite(YELLOW_LED, LOW);
  digitalWrite(RED_LED, LOW);

  if (status == "NORMAL") {
    digitalWrite(GREEN_LED, HIGH);
  } else if (status == "WARNING") {
    digitalWrite(YELLOW_LED, HIGH);
  } else {
    digitalWrite(RED_LED, HIGH);
  }
}

// ==================== OLED display ===============
void updateOLED() {
  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);
  display.setTextSize(1);
  display.setCursor(0, 0);
  display.println("FILTERWISE MONITOR");
  display.println("---------------------");

  display.print("Pressure: ");
  display.print(pressure, 1);
  display.println(" Pa");

  display.print("Temp: ");
  if (isnan(temperature)) {
    display.println("Sensor error");
  } else {
    display.print(temperature, 1);
    display.println(" C");
  }

  display.print("Humidity: ");
  if (isnan(humidity)) {
    display.println("Sensor error");
  } else {
    display.print(humidity, 1);
    display.println(" %");
  }

  display.println();
  display.print("Status: ");
  display.println(status);
  display.display();
}

// ==================== Read sensors ===============
void readSensors() {
  int rawPressure = analogRead(PRESSURE_PIN);

  // Simulation mapping: ADC 0-4095 -> 50-500 Pa.
  // Replace with a calibrated conversion for a real sensor.
  pressure = 50.0 + (rawPressure / 4095.0) * 450.0;

  temperature = dht.readTemperature();
  humidity = dht.readHumidity();
  status = getStatus(pressure);

  updateLEDs();
  updateOLED();

  Serial.println("\n--- FilterWise readings ---");
  Serial.print("Pressure: ");
  Serial.print(pressure, 1);
  Serial.println(" Pa");
  Serial.print("Temperature: ");
  Serial.print(temperature);
  Serial.println(" C");
  Serial.print("Humidity: ");
  Serial.print(humidity);
  Serial.println(" %");
  Serial.print("Status: ");
  Serial.println(status);
}

// ==================== MQTT publishing =============
void publishReadings() {
  char payload[220];

  // Use JSON null for unavailable DHT22 readings.
  char tempValue[20];
  char humidityValue[20];

  if (isnan(temperature)) {
    snprintf(tempValue, sizeof(tempValue), "null");
  } else {
    snprintf(tempValue, sizeof(tempValue), "%.1f", temperature);
  }

  if (isnan(humidity)) {
    snprintf(humidityValue, sizeof(humidityValue), "null");
  } else {
    snprintf(humidityValue, sizeof(humidityValue), "%.1f", humidity);
  }

  snprintf(payload, sizeof(payload),
    "{\"pressure_pa\":%.1f,\"temperature\":%s,"
    "\"humidity\":%s,\"status\":\"%s\"}",
    pressure, tempValue, humidityValue, status.c_str());

  if (mqtt.publish(MQTT_TOPIC, payload)) {
    Serial.print("MQTT published: ");
    Serial.println(payload);
  } else {
    Serial.println("MQTT publish failed!");
  }
}

// ==================== Setup =======================
void setup() {
  Serial.begin(115200);

  pinMode(GREEN_LED, OUTPUT);
  pinMode(YELLOW_LED, OUTPUT);
  pinMode(RED_LED, OUTPUT);
  dustSetup();

  analogReadResolution(12);

  Wire.begin(21, 22);
  dht.begin();

  if (!display.begin(SSD1306_SWITCHCAPVCC, OLED_ADDRESS)) {
    Serial.println("OLED initialization failed!");
  } else {
    display.clearDisplay();
    display.setTextColor(SSD1306_WHITE);
    display.setTextSize(1);
    display.setCursor(0, 0);
    display.println("FilterWise starting...");
    display.display();
  }

  connectWiFi();

  mqtt.setServer(MQTT_SERVER, MQTT_PORT);
  mqtt.setBufferSize(256);

  reconnectMQTT();

  Serial.println("FilterWise monitor ready!");
}

// ==================== Main loop ===================
void loop() {
  if (WiFi.status() != WL_CONNECTED) connectWiFi();
  if (!mqtt.connected()) reconnectMQTT();

  mqtt.loop();
  dustLoop(mqtt, MQTT_TOPIC);

  if (millis() - lastPublish >= PUBLISH_INTERVAL) {
    lastPublish = millis();
    readSensors();
    publishReadings();
    reportLoop(pressure, temperature, status);
  }
}
