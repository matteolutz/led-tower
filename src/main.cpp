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

void renderPage(esptemplate::StreamCallback page)
{
  auto client = server.client();
  auto stream = esptemplate::HttpStream(client);
  render_PAGE_HTML(stream, page);
}

void handleRoot()
{
  renderPage(stream_INDEX_HTML(cfg.name, cfg.age));
}

void handleEdit()
{
  renderPage(stream_EDIT_HTML(cfg.name, cfg.age));
}

void handleEditPost()
{
  // get the name and age from the POST request
  if (server.hasArg("name") && server.hasArg("age"))
  {
    strncpy(cfg.name, server.arg("name").c_str(), sizeof(cfg.name));
    cfg.age = server.arg("age").toInt();
    storeConfig(cfg);
  }

  redirect("/");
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
  dns.start(DNS_PORT, "tower.local", apIp);

  server.on("/", handleRoot);
  server.on("/edit", HTTP_GET, handleEdit);
  server.on("/edit", HTTP_POST, handleEditPost);
  server.begin();

  Serial.println("HTTP server started at http://tower.local/");
}

void loop()
{
  dns.processNextRequest();
  server.handleClient();
}