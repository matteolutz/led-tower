#include <Arduino.h>

#if defined(ESP8266)
#include <ESP8266WiFi.h>
#include <ESP8266WebServer.h>

using WebServer = ESP8266WebServer;

#elif defined(ESP32)
#include <WiFi.h>
#include <WebServer.h>
#endif

#include <DNSServer.h>

#include "html_templates.h"

#include "config.h"

DNSServer dns;
WebServer server(HTTP_PORT);

IPAddress apIp(192, 168, 4, 1);
IPAddress netmask(255, 255, 255, 0);

void handleRoot()
{
  auto client = server.client();
  auto stream = esptemplate::HttpStream(client);
  render_INDEX_HTML(stream, "Hello World!", 42);
}

void setup()
{
  Serial.begin(115200);
  while (!Serial)
  {
    ;
  }

  WiFi.mode(WIFI_AP);
  WiFi.softAPConfig(apIp, apIp, netmask);
  WiFi.softAP(WIFI_AP_SSID, WIFI_AP_PASSWORD);

  dns.setErrorReplyCode(DNSReplyCode::NonExistentDomain);
  dns.start(DNS_PORT, "tower.local", apIp);

  server.on("/", handleRoot);
  server.begin();

  Serial.println("HTTP server started at http://tower.local/");
}

void loop()
{
  dns.processNextRequest();
  server.handleClient();
}