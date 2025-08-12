#include "CaptivePortal.h"

void CaptivePortal::begin(const char* apName, const char* apPassword) {
  WiFi.softAP(apName, apPassword);
  dnsServer.start(53, "*", WiFi.softAPIP());

  server.on("/", [this]() { callbackRoot(); });
  server.onNotFound([this]() { callbackRoot(); });
  server.begin();
}

void CaptivePortal::loop() {
  dnsServer.processNextRequest();
  server.handleClient();
}

void CaptivePortal::callbackRoot() {
  String html = R"rawliteral(
  <!DOCTYPE html>
  <html>
  <head>
  <meta charset="UTF-8">
  <title>Configurar WiFi</title>
  <style>
    body { font-family: Arial; text-align: center; }
    input { padding: 10px; margin: 5px; width: 200px; }
    button { padding: 10px 20px; }
  </style>
  </head>
  <body>
  <h2>Configurar WiFi</h2>
  <form action="/save" method="POST">
    <input type="text" name="ssid" placeholder="SSID" required><br>
    <input type="password" name="password" placeholder="Contraseña" required><br>
    <button type="submit">Guardar</button>
  </form>
  </body>
  </html>
  )rawliteral";

  server.send(200, "text/html", html);
}

void CaptivePortal::callbackNotFound() {
  server.sendHeader("Location", String("http://") + WiFi.softAPIP().toString(), true);
  server.send(302, "text/plain", "");
}