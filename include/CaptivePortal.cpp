#include "CaptivePortal.h"

void CaptivePortal::begin(const char* apName, const char* apPassword) {
  WiFi.softAP(apName, apPassword);
  dnsServer.start(53, "*", WiFi.softAPIP());

  server.on("/", [this]() { callbackRoot(); });
  server.onNotFound([this]() { callbackNotFound(); });
  server.begin();
}

void CaptivePortal::loop() {
  dnsServer.processNextRequest();
  server.handleClient();
}

void CaptivePortal::callbackRoot() {
  server.send(200, "text/html", "<h1>Captive Portal</h1><p>Ingrese sus datos</p>");
}

void CaptivePortal::callbackNotFound() {
  server.sendHeader("Location", String("http://") + WiFi.softAPIP().toString(), true);
  server.send(302, "text/plain", "");
}