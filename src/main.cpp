#include <WiFi.h>
#include <WebServer.h>
#include <DHT.h>

#define DHTPIN 15
#define DHTTYPE DHT11
DHT dht(DHTPIN, DHTTYPE);

const char* ssid = "ESP32-S3-Sensor";
const char* password = "12345678";

WebServer server(80);

void handleRoot() {
  float h = dht.readHumidity();
  float t = dht.readTemperature();

String html = "<html><head>";
html += "<meta charset='UTF-8'>";
html += "<meta http-equiv='refresh' content='3'>";

html += "<style>body { font-family: sans-serif; text-align: center; }";
html += ".card { background: white; padding: 20px; border-radius: 10px; display: inline-block; margin-top: 50px; box-shadow: 0 4px 8px rgba(0,0,0,0.1); }</style>";
html += "</head>";

String bgColor = "#f4f4f4";
if (!isnan(t)) {
  if (t < 10) bgColor = "#a0d8ef";
  else if (t < 25) bgColor = "#b8f2c2";
  else bgColor = "#ffb3b3";
}

html += "<body style='background-color:" + bgColor + ";'>";

html += "<div class='card'><h1>🌍 PODATKI VREMENSKE POSTAJE</h1>";

if (isnan(h) || isnan(t)) {
  html += "<p style='color:red;'>Sensor Error!</p>";
} else {

  if (t < 10) html += "<p>❄️ Hladno</p>";
  else if (t < 25) html += "<p>🌤️ Prijetno</p>";
  else html += "<p>🔥 Vroče</p>";

  html += "<h2>🌡️ Temperatura: " + String(t) + " &deg;C</h2>";
  html += "<h2>💧 Vlažnost: " + String(h) + " %</h2>";
}


html += "</div></body></html>";

server.send(200, "text/html", html);
}

void setup() {
  Serial.begin(115200);
  dht.begin();

  Serial.println("\nStarting Access Point...");
  WiFi.softAP(ssid, password);

  Serial.print("Connect to Wi-Fi: ");
  Serial.println(ssid);
  Serial.print("Go to URL: http://");
  Serial.println(WiFi.softAPIP());

  server.on("/", handleRoot);
  server.begin();
}

void loop() {
  server.handleClient();

  
  static unsigned long lastUpdate = 0;
  if (millis() - lastUpdate > 2000) {
    lastUpdate = millis();
    float h = dht.readHumidity();
    float t = dht.readTemperature();
    Serial.printf("Temperatura: %.2fC | Vlaznost: %.2f%%\n", t, h);
  }
}
