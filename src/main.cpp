#include <Arduino.h>
#include "WifiManager.h"
#include "WifiManager.cpp"
#include "CaptivePortal.h"
#include "CaptivePortal.cpp"

WifiManager wifiManager;
CaptivePortal captivePortal;

bool connectedAtLeastOnce = false;
bool succesfulConnection = false;
bool wifiSetupCompleted = false;

void setup() {
  Serial.begin(115200);

  wifiManager.begin();

  if (!wifiManager.connectToSavedWifi()) {
    Serial.println("No se pudo conectar a WiFi guardado, iniciando Captive Portal...");
    captivePortal.begin("ESP32_AP", "12345678");
    captivePortal.credentialsInput();
  } else {
    wifiSetupCompleted = true;
  }
}

void loop() {
  if(!wifiSetupCompleted){
    if(!wifiManager.checkConnection() && !connectedAtLeastOnce) {
      captivePortal.loop();
      if(captivePortal.SSID != "") {
        wifiManager.attemptConnection(captivePortal.SSID, captivePortal.PASSWORD);
      }
    } else if(wifiManager.checkConnection() && !connectedAtLeastOnce) {
      captivePortal.end();
      wifiManager.begin();
      connectedAtLeastOnce = true;
    } else if(wifiManager.checkConnection() && connectedAtLeastOnce) {
      wifiManager.changeToSTA();
      wifiManager.saveCredentials(captivePortal.SSID, captivePortal.PASSWORD);
      wifiSetupCompleted = false;
    }
  }

  // deberia hacer que se fije si tiene una uuid guardada, y revise, por ejemplo, enviando un dato un nodo de ese uuid, y si el usuario ve
  // el dato, responda con el mismo y este se almacene en otro nodo, ambos se comparen dentro del esp32, si no coinciden o no envia nada
  // vuelva a abrirse el ap con el formulario de UUID

  // firebase va a tener su condicion firebase.status() para verificar que este conectado, si se llega a perder la conexion a internet esta
  // se defaultea a false y se queda buscando conexion a internet

  // todos los llamados a ESPNOW ocurren fuera de la condicion de firebase

  // los esp32c3 mini van a guardar la data en sus preferences

  // el unico problema es si se va la luz y el internet no regresase.
}