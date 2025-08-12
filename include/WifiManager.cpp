#include "WifiManager.h"

void WifiManager::begin() {
  preferences.begin("wifi", false);
}

bool WifiManager::connectToSavedWifi() {
  if (!credentialsExist()) return false;

  WiFi.begin(savedSSID.c_str(), savedPASS.c_str());
  unsigned long startAttemptTime = millis();

  while(WiFi.status() != WL_CONNECTED && millis() - startAttemptTime < 10000) {
    delay(500);
    Serial.print(".");
  }

  return WiFi.status() == WL_CONNECTED;
}

void WifiManager::saveCredentials(const String& ssid, const String& password) {
  preferences.putString("ssid", ssid);
  preferences.putString("pass", password);
}

void WifiManager::clearCredentials() {
  preferences.remove("ssid");
  preferences.remove("pass");
}

bool WifiManager::credentialsExist() {
  savedSSID = preferences.getString("ssid", "");
  savedPASS = preferences.getString("pass", "");
  return savedSSID.length() > 0;
}