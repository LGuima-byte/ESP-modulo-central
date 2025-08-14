#ifndef WIFI_MANAGER_H
#define WIFI_MANAGER_H

#include <WiFi.h>
#include <Preferences.h>

class WifiManager {
public:
  void begin();
  bool connectToSavedWifi();
  bool attemptConnection(String& SSID, String& PASSWORD);
  void changeToSTA();
  void saveCredentials(const String& SSID, const String& PASSWORD);
  void clearCredentials();
  bool credentialsExist();
  bool checkConnection();
  
private:
  Preferences preferences;
  String savedSSID;
  String savedPASS;
};

#endif