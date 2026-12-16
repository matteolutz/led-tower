#include <Arduino.h>

#include <server.h>
#include <DNSServer.h>

#include "html_templates.h"

#include "config.h"

#include "led.h"

Config cfg;

DNSServer dns;
WebServer server(HTTP_PORT);

IPAddress apIp(192, 168, 4, 1);
IPAddress netmask(255, 255, 255, 0);

void redirect(const char *to)
{
  server.sendHeader("Location", to, true);
  server.send(302, "text/plain", "");
}

void handleRootPost()
{
  if (server.hasArg("color"))
  {
    String colorStr = server.arg("color");
    if (colorStr.length() == 7 && colorStr[0] == '#')
    {
      uint32_t colorValue = strtoul(colorStr.c_str() + 1, nullptr, 16);
      cfg.color = colorValue;
      storeConfig(cfg);
    }
  }

  if (server.hasArg("speed"))
  {
    String speedStr = server.arg("speed");
    int speedValue = constrain(speedStr.toInt(), 0, 100);

    cfg.speed = static_cast<uint8_t>(speedValue);
    storeConfig(cfg);
  }

  redirect("/");
}

void handleRoot()
{
  auto client = server.client();
  auto stream = esptemplate::HttpStream(client);

  stream.sendHeader("Cache-Control", "no-cache, no-store, must-revalidate");
  stream.sendHeader("Pragma", "no-cache");
  stream.sendHeader("Expires", "-1");

  render_INDEX_HTML(stream, cfg.color, cfg.speed);
}

void setup()
{
  Serial.begin(115200);
  while (!Serial)
  {
    ;
  }

  loadConfig(cfg);

  WiFi.mode(WIFI_AP);
  WiFi.softAPConfig(apIp, apIp, netmask);
  WiFi.softAP(WIFI_AP_SSID, WIFI_AP_PASSWORD);

  dns.setErrorReplyCode(DNSReplyCode::NonExistentDomain);
  dns.start(DNS_PORT, "*", apIp);

  server.on("/", HTTP_GET, handleRoot);
  server.on("/", HTTP_POST, handleRootPost);

  server.on("/hotspot-detect.html", HTTP_GET, handleRoot);
  server.on("/generate_204", HTTP_GET, handleRoot);
  server.on("/ncsi.txt", HTTP_GET, handleRoot);

  server.begin();

  Serial.println("HTTP server started at http://tower.local/");
}

void loop()
{
  dns.processNextRequest();
  server.handleClient();
}