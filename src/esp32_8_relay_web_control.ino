/*
  ESP32 8-Relay Web Control
  --------------------------------
  A simple web-based relay controller for ESP32.

  Features:
  - Controls 8 relays
  - Local web interface
  - Active LOW or Active HIGH relay support
  - Relay state feedback

  Author: GitHub Portfolio Project
  License: MIT
*/

#include <WiFi.h>
#include <WebServer.h>

// Replace these with your Wi-Fi credentials
const char* ssid = "YOUR_WIFI_NAME";
const char* password = "YOUR_WIFI_PASSWORD";

// Web server on port 80
WebServer server(80);

// Relay configuration
const int RELAY_COUNT = 8;
const int relayPins[RELAY_COUNT] = {2, 4, 5, 18, 19, 21, 22, 23};

// Most relay modules are active LOW.
// If your relay module is active HIGH, set this to false.
const bool RELAY_ACTIVE_LOW = true;

bool relayState[RELAY_COUNT] = {false, false, false, false, false, false, false, false};

int relayOnLevel() {
  return RELAY_ACTIVE_LOW ? LOW : HIGH;
}

int relayOffLevel() {
  return RELAY_ACTIVE_LOW ? HIGH : LOW;
}

void applyRelayState(int relayIndex) {
  digitalWrite(relayPins[relayIndex], relayState[relayIndex] ? relayOnLevel() : relayOffLevel());
}

String relayButton(int relayIndex) {
  String stateText = relayState[relayIndex] ? "ON" : "OFF";
  String buttonClass = relayState[relayIndex] ? "on" : "off";
  String action = relayState[relayIndex] ? "off" : "on";

  String html = "";
  html += "<div class='card'>";
  html += "<h2>Relay " + String(relayIndex + 1) + "</h2>";
  html += "<p>Status: <span class='" + buttonClass + "'>" + stateText + "</span></p>";
  html += "<a class='btn " + buttonClass + "' href='/relay?ch=" + String(relayIndex) + "&state=" + action + "'>";
  html += "Turn " + String(action == "on" ? "ON" : "OFF");
  html += "</a>";
  html += "</div>";

  return html;
}

String buildPage() {
  String html = "";
  html += "<!DOCTYPE html>";
  html += "<html lang='en'>";
  html += "<head>";
  html += "<meta charset='UTF-8'>";
  html += "<meta name='viewport' content='width=device-width, initial-scale=1.0'>";
  html += "<title>ESP32 8-Relay Control</title>";
  html += "<style>";
  html += "body{font-family:Arial,sans-serif;background:#f4f6f8;margin:0;padding:20px;color:#222;}";
  html += ".container{max-width:1000px;margin:auto;}";
  html += "h1{text-align:center;margin-bottom:10px;}";
  html += ".subtitle{text-align:center;color:#666;margin-bottom:30px;}";
  html += ".grid{display:grid;grid-template-columns:repeat(auto-fit,minmax(220px,1fr));gap:18px;}";
  html += ".card{background:#fff;border-radius:14px;padding:20px;text-align:center;box-shadow:0 4px 14px rgba(0,0,0,0.08);}";
  html += ".card h2{margin-top:0;}";
  html += ".on{color:#0a8f3c;font-weight:bold;}";
  html += ".off{color:#c62828;font-weight:bold;}";
  html += ".btn{display:inline-block;margin-top:10px;padding:12px 18px;border-radius:8px;text-decoration:none;color:#fff;}";
  html += ".btn.on{background:#c62828;color:#fff;}";
  html += ".btn.off{background:#0a8f3c;color:#fff;}";
  html += ".footer{text-align:center;color:#777;margin-top:30px;font-size:14px;}";
  html += "</style>";
  html += "</head>";
  html += "<body>";
  html += "<div class='container'>";
  html += "<h1>ESP32 8-Relay Web Control</h1>";
  html += "<p class='subtitle'>Local web interface for controlling 8 relays</p>";
  html += "<div class='grid'>";

  for (int i = 0; i < RELAY_COUNT; i++) {
    html += relayButton(i);
  }

  html += "</div>";
  html += "<div class='footer'>ESP32 Relay Controller</div>";
  html += "</div>";
  html += "</body>";
  html += "</html>";

  return html;
}

void handleRoot() {
  server.send(200, "text/html", buildPage());
}

void handleRelay() {
  if (!server.hasArg("ch") || !server.hasArg("state")) {
    server.send(400, "text/plain", "Missing parameters");
    return;
  }

  int relayIndex = server.arg("ch").toInt();
  String state = server.arg("state");

  if (relayIndex < 0 || relayIndex >= RELAY_COUNT) {
    server.send(400, "text/plain", "Invalid relay channel");
    return;
  }

  if (state == "on") {
    relayState[relayIndex] = true;
  } else if (state == "off") {
    relayState[relayIndex] = false;
  } else {
    server.send(400, "text/plain", "Invalid relay state");
    return;
  }

  applyRelayState(relayIndex);
  server.sendHeader("Location", "/");
  server.send(303);
}

void handleAllOn() {
  for (int i = 0; i < RELAY_COUNT; i++) {
    relayState[i] = true;
    applyRelayState(i);
  }

  server.sendHeader("Location", "/");
  server.send(303);
}

void handleAllOff() {
  for (int i = 0; i < RELAY_COUNT; i++) {
    relayState[i] = false;
    applyRelayState(i);
  }

  server.sendHeader("Location", "/");
  server.send(303);
}

void setupRelays() {
  for (int i = 0; i < RELAY_COUNT; i++) {
    pinMode(relayPins[i], OUTPUT);
    relayState[i] = false;
    applyRelayState(i);
  }
}

void connectToWiFi() {
  Serial.println();
  Serial.print("Connecting to Wi-Fi: ");
  Serial.println(ssid);

  WiFi.mode(WIFI_STA);
  WiFi.begin(ssid, password);

  int attempts = 0;

  while (WiFi.status() != WL_CONNECTED && attempts < 40) {
    delay(500);
    Serial.print(".");
    attempts++;
  }

  Serial.println();

  if (WiFi.status() == WL_CONNECTED) {
    Serial.println("Wi-Fi connected.");
    Serial.print("IP address: ");
    Serial.println(WiFi.localIP());
  } else {
    Serial.println("Wi-Fi connection failed.");
    Serial.println("Please check your SSID and password.");
  }
}

void setupServer() {
  server.on("/", handleRoot);
  server.on("/relay", handleRelay);
  server.on("/all-on", handleAllOn);
  server.on("/all-off", handleAllOff);
  server.begin();

  Serial.println("Web server started.");
}

void setup() {
  Serial.begin(115200);
  delay(1000);

  setupRelays();
  connectToWiFi();
  setupServer();
}

void loop() {
  server.handleClient();
}
