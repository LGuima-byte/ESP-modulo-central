#ifndef CAPTIVE_PORTAL_H
#define CAPTIVE_PORTAL_H

#include <WiFi.h>
#include <WebServer.h>
#include <DNSServer.h>

class CaptivePortal {
public:
  void begin(const char* apName = "ESP", const char* apPassword = "");
  void credentialsInput();
  void UUIDInput();
  void loop();
  void end();
  String SSID = "";
  String PASSWORD = "";
  String UUID = "";

private:
  DNSServer dnsServer;
  WebServer server{80};
  void credentialsPage();
  void UUIDPage();
  void savePageUUID();
  void savePageCredentials();
};

#endif