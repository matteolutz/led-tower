#ifndef SERVER_H
#define SERVER_H

#if defined(ESP8266)
#include <ESP8266WiFi.h>
#include <ESP8266WebServer.h>

using WebServer = ESP8266WebServer;

#elif defined(ESP32)
#include <WiFi.h>
#include <WebServer.h>
#endif

#endif // SERVER_H