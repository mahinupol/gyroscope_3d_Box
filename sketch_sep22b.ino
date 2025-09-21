#include <Wire.h>
#include <Adafruit_MPU6050.h>
#include <Adafruit_Sensor.h>
#include <WiFi.h>
#include <WebServer.h>

Adafruit_MPU6050 mpu;

// WiFi credentials
const char* ssid = "UIU-STUDENT";
const char* password = "12345678";

// Web server on port 80
WebServer server(80);

float angleX, angleY, angleZ;

void setup() {
  Serial.begin(115200);

  // Connect WiFi
  WiFi.begin(ssid, password);
  Serial.print("Connecting to WiFi");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\nWiFi connected!");
  Serial.print("ESP32 IP Address: ");
  Serial.println(WiFi.localIP());

  // Start MPU6050
  if (!mpu.begin()) {
    Serial.println("MPU6050 not found!");
    while (1);
  }

  // Setup server routes
  server.on("/", handleRoot);
  server.on("/data", handleData);
  server.begin();
}

void loop() {
  sensors_event_t a, g, temp;
  mpu.getEvent(&a, &g, &temp);

  // Calculate angles (simplified, from accelerometer)
  angleX = atan(a.acceleration.y / sqrt(pow(a.acceleration.x, 2) + pow(a.acceleration.z, 2))) * 180 / PI;
  angleY = atan(-1 * a.acceleration.x / sqrt(pow(a.acceleration.y, 2) + pow(a.acceleration.z, 2))) * 180 / PI;
  angleZ = g.gyro.z;  // angular velocity in rad/s (not integrated)

  server.handleClient();
}

void handleRoot() {
  String html = "<!DOCTYPE html><html><head><title>Rover Angle</title>";
  html += "<meta http-equiv='refresh' content='1'>";
  html += "<style>body{font-family:Arial;text-align:center;}h1{color:#0078D7;}</style></head><body>";
  html += "<h1>Rover Angle Monitor</h1>";
  html += "<p><b>Angle X:</b> " + String(angleX) + "°</p>";
  html += "<p><b>Angle Y:</b> " + String(angleY) + "°</p>";
  html += "<p><b>Gyro Z:</b> " + String(angleZ) + " rad/s</p>";
  html += "</body></html>";
  server.send(200, "text/html", html);
}

void handleData() {
  String json = "{\"X\":" + String(angleX) + ",\"Y\":" + String(angleY) + ",\"Z\":" + String(angleZ) + "}";
  server.send(200, "application/json", json);
}
