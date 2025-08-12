#include <Arduino.h>
#include <WiFi.h>
#include <WebServer.h>
#include <DNSServer.h>
#include <Preferences.h>

Preferences preferences;
DNSServer dnsServer;

// domain name system (dns)
const byte DNS_PORT = 53;

WebServer server(80);

const char index_html[] = R"rawliteral(
<!DOCTYPE html>
<html>
  <head>
    <title>Mi ESP32 SoftAP</title>
  </head>
  <body>
    <h1>Hola desde ESP32</h1>
    <p>Esta es mi pagina servida en modo AP.</p>
    <form>
      <button >
    </form>
  </body>
</html>
)rawliteral";

void callbackRoot() {
  server.send(200, "text/html", index_html);
}

void guardarCredenciales(const char* ssid, const char* password = "") {
  preferences.begin("wifi", false);  // namespace "wifi", modo lectura-escritura
  preferences.putString("ssid", ssid);
  preferences.putString("password", password);
  preferences.end();
}

void leerCredenciales() {
  preferences.begin("wifi", true); // en el espacio wifi solo leer
  String ssid = preferences.getString("ssid", "");
  String password = preferences.getString("password", "");
  Serial.println(ssid);
  Serial.println(password);
}

const char* ssid = "ESP32-AP";
const char* password = "12345678"; // Mínimo 8 caracteres

void setup() {
  Serial.begin(115200);
  leerCredenciales();

  guardarCredenciales("fibertel");

  WiFi.softAP(ssid, password);

  IPAddress apIP = WiFi.softAPIP();
  Serial.println(apIP);
  
  dnsServer.start(DNS_PORT, "*", WiFi.softAPIP());
  
  // define una ruta y una callback de que hacer cuando se accede a ella
  server.on("/", callbackRoot);

  // si accedo a una url no definida en el server.on, me tira aca
  server.onNotFound([]() {
    server.sendHeader("Location", String("http://") + WiFi.softAPIP().toString(), true);
    server.send(302, "text/plain", "");
  });

  // inicia servidor con pagina
  server.begin();
  Serial.println("Servidor web iniciado");

  leerCredenciales();
}

void loop() {
  dnsServer.processNextRequest();
  server.handleClient();
}

// las funciones se definen al final