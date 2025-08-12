#include <Arduino.h>
#include "WifiManager.h"
#include "WifiManager.cpp"
#include "CaptivePortal.h"
#include "CaptivePortal.cpp"

WifiManager wifiManager;
CaptivePortal captivePortal;

void setup() {
  Serial.begin(115200);

  wifiManager.begin();

  if (!wifiManager.connectToSavedWifi()) {
    Serial.println("No se pudo conectar a WiFi guardado, iniciando Captive Portal...");
    captivePortal.begin("ESP32_AP", "12345678");
  }
}

void loop() {
  captivePortal.loop();
}