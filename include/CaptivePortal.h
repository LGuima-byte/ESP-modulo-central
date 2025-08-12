#ifndef CAPTIVE_PORTAL_H
#define CAPTIVE_PORTAL_H

#include <WiFi.h>
#include <WebServer.h>
#include <DNSServer.h>

class CaptivePortal {
public:
  void begin(const char* apName = "ESP32_AP", const char* apPassword = "");
  void loop();

private:
  DNSServer dnsServer;
  WebServer server{80};
  void callbackRoot();
  void callbackNotFound();
};

#endif