#include <Arduino.h>
#include <WiFi.h>
#include <WebServer.h>
#include <DNSServer.h>

// domain name system (dns)
const byte DNS_PORT = 53;
DNSServer dnsServer;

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

const char* ssid = "ESP32-AP";
const char* password = "12345678"; // Mínimo 8 caracteres

void setup() {
  Serial.begin(115200);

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

  server.begin();
  Serial.println("Servidor web iniciado");

}

void loop() {
  dnsServer.processNextRequest();
  server.handleClient();
}


// las funciones se definen al final