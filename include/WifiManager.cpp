#include "WifiManager.h"

void WifiManager::begin() {
  preferences.begin("wifi", false);
}

bool WifiManager::attemptConnection(String& SSID, String& PASSWORD) {

  WiFi.mode(WIFI_AP_STA);

  WiFi.begin(SSID, PASSWORD);

  unsigned long startAttemptTime = millis();

  while(WiFi.status() != WL_CONNECTED && millis() - startAttemptTime < 10000) {
    delay(500);
    Serial.print(".");
  }

  return WiFi.status() == WL_CONNECTED;
}

bool WifiManager::connectToSavedWifi() {
  if (!credentialsExist()) return false;

  WiFi.mode(WIFI_STA);
  WiFi.begin(savedSSID.c_str(), savedPASS.c_str());
  unsigned long startAttemptTime = millis();

  while(WiFi.status() != WL_CONNECTED && millis() - startAttemptTime < 10000) {
    delay(500);
    Serial.print(".");
  }

  return WiFi.status() == WL_CONNECTED;
}

void WifiManager::changeToSTA() {
  WiFi.mode(WIFI_STA);
}

bool WifiManager::checkConnection() {
  return WiFi.status() == WL_CONNECTED;
}

void WifiManager::saveCredentials(const String& SSID, const String& PASSWORD) {
  preferences.putString("ssid", SSID);
  preferences.putString("pass", PASSWORD);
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