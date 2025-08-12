#ifndef WIFI_MANAGER_H
#define WIFI_MANAGER_H

#include <WiFi.h>
#include <Preferences.h>

class WifiManager {
public:
  void begin();
  bool connectToSavedWifi();
  void saveCredentials(const String& ssid, const String& password);
  void clearCredentials();
  bool credentialsExist();

private:
  Preferences preferences;
  String savedSSID;
  String savedPASS;
};

#endif