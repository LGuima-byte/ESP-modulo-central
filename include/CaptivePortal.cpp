#include "CaptivePortal.h"

void CaptivePortal::begin(const char* apName, const char* apPassword) {
  WiFi.softAP(apName, apPassword);
  dnsServer.start(53, "*", WiFi.softAPIP());
  server.begin();
}

void CaptivePortal::credentialsInput() {
  server.on("/", [this]() { credentialsPage(); });

  // cuando los datos se guarden en la direccion "/save" se activa la funcion callback que esta definida como un lambda
  server.on("/save", HTTP_POST, [this]() { savePageCredentials(); });
  server.onNotFound([this]() { credentialsPage(); });
}

void CaptivePortal::UUIDInput() {
  server.on("/", [this]() { UUIDPage(); });
  server.on("/save", HTTP_POST, [this]() { savePageUUID(); });
  server.onNotFound([this]() { UUIDPage(); });
}

void CaptivePortal::loop() {
  dnsServer.processNextRequest();
  server.handleClient();
}

void CaptivePortal::end() {
  WiFi.softAPdisconnect();
}

void CaptivePortal::credentialsPage() {
  String html = R"rawliteral(
  <!DOCTYPE html>
  <html>
  <head>
  <meta charset="UTF-8">
  <title>Configurar WiFi</title>
  <style>
    body { font-family: Arial; font-size: 3rem; text-align: center; }
    input { font-size: 2rem; padding: 10px; margin: 20px; height: 60px; width: 20vh; border-radius: 40px; }
    button { font-size: 2.5rem; padding: 10px 20px; margin: 20px; height: 6vh; width: 14vh; border-radius: 40px; }
  </style>
  </head>
  <body>
  <h2>Configurar WiFi</h2>
  <form action="/save" method="POST">
    <input type="text" name="ssid" placeholder="  SSID" required><br>
    <input type="password" name="password" placeholder="  Contraseña" required><br>
    <button type="submit">Guardar</button>
  </form>
  </body>
  </html>
  )rawliteral";
  server.send(200, "text/html", html);
}

void CaptivePortal::UUIDPage() {
  String html = R"rawliteral(
  <!DOCTYPE html>
  <html>
  <head>
  <meta charset="UTF-8">
  <title>Ingresar usuario</title>
  <style>
    body { font-family: Arial; font-size: 3rem; text-align: center; }
    input { font-size: 2rem; padding: 10px; margin: 20px; height: 60px; width: 20vh; border-radius: 40px; }
    button { font-size: 2.5rem; padding: 10px 20px; margin: 20px; height: 6vh; width: 14vh; border-radius: 40px; }
  </style>
  </head>
  <body>
  <h2>Ingresar usuario</h2>
  <form action="/save" method="POST">
    <input type="text" name="uuid" placeholder="  UUID de usuario" required><br>
    <button type="submit">Guardar</button>
  </form>
  </body>
  </html>
  )rawliteral";
  server.send(200, "text/html", html);
}

void CaptivePortal::savePageCredentials() {
  SSID = server.arg("ssid").c_str();
  PASSWORD = server.arg("password").c_str();

  Serial.println(SSID);
  Serial.println(PASSWORD);

  server.send(200, "text/html", "<h2>Datos guardados</h2>");
}

void CaptivePortal::savePageUUID() {
  UUID = server.arg("uuid").c_str();

  Serial.println(UUID);

  server.send(200, "text/html", "<h2>Datos guardados</h2>");
}