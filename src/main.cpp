#include <Arduino.h>

#include <server.h>
#include <DNSServer.h>

#include "html_templates.h"

#include "config.h"

#include "led.h"

DNSServer dns;
WebServer server(HTTP_PORT);

IPAddress apIp(192, 168, 4, 1);
IPAddress netmask(255, 255, 255, 0);

Config cfg;

LedStrip LED_STRIPS[] = {
    LedStrip(20, D2, NEO_GRB + NEO_KHZ800, (LedStripSegment[]){{.startIndex = 0, .brightnessStart = 1.0, .brightnessEnd = 1.0}}, 0),
};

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

  if (server.hasArg("offset"))
  {
    String offsetStr = server.arg("offset");
    int offsetValue = constrain(offsetStr.toInt(), -100, 100);

    cfg.pixelOffset = static_cast<int8_t>(offsetValue);
    storeConfig(cfg);
  }

  if (server.hasArg("bump1X"))
  {
    String bump1XStr = server.arg("bump1X");
    cfg.bump1X = constrain(bump1XStr.toFloat(), 0.0f, 1.0f);
    storeConfig(cfg);
  }

  if (server.hasArg("bump1Height"))
  {
    String bump1HeightStr = server.arg("bump1Height");
    cfg.bump1Height = constrain(bump1HeightStr.toFloat(), 0.0f, 1.0f);
    storeConfig(cfg);
  }

  if (server.hasArg("bump2X"))
  {
    String bump2XStr = server.arg("bump2X");
    cfg.bump2X = constrain(bump2XStr.toFloat(), 0.0f, 1.0f);
    storeConfig(cfg);
  }

  if (server.hasArg("bump2Height"))
  {
    String bump2HeightStr = server.arg("bump2Height");
    cfg.bump2Height = constrain(bump2HeightStr.toFloat(), 0.0f, 1.0f);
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

  render_INDEX_HTML(stream, cfg.color, cfg.speed, cfg.pixelOffset, cfg.bump1Height, cfg.bump2Height, cfg.bump1X, cfg.bump2X);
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

  for (auto &strip : LED_STRIPS)
  {
    strip.begin();
  }

  Serial.println("HTTP server started at http://tower.local/");
}

void loop()
{
  dns.processNextRequest();
  server.handleClient();

  for (auto &strip : LED_STRIPS)
  {
    strip.update();
  }
}