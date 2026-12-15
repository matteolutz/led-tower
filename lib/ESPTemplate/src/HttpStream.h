#pragma once

#include <Arduino.h>

#if defined(ESP8266) || defined(ESP32)
#include <Client.h>
#endif

namespace esptemplate
{
    class HttpStream : public Print
    {
    public:
        HttpStream(Stream &client, void (*closeCb)(Stream &), int statusCode = 200, const char *contentType = "text/html")
            : m_Client(client), statusCode(statusCode), contentType(contentType), closeCb(closeCb)
        {
            sendHeaders();
        }

#if defined(ESP8266) || defined(ESP32)
        HttpStream(Client &client, int statusCode = 200, const char *contentType = "text/html")
            : HttpStream(client, [](Stream &client)
                         { reinterpret_cast<Client &>(client).stop(); }, statusCode, contentType)
        {
        }
#endif

        ~HttpStream()
        {
            m_Client.flush();
            if (closeCb)
            {
                (*closeCb)(m_Client);
            }
        }

        size_t write(uint8_t b) override
        {
            return m_Client.write(b);
        }

        size_t write(const uint8_t *buffer, size_t size) override
        {
            return m_Client.write(buffer, size);
        }

    private:
        Stream &m_Client;

        int statusCode;
        const char *contentType;

        void (*closeCb)(Stream &);

        void sendHeader(const char *name, const char *value)
        {
            m_Client.write(name);
            m_Client.write(": ");
            m_Client.write(value);
            m_Client.write("\r\n");
        }

        void sendHeaders()
        {
            m_Client.write("HTTP/1.1 ");
            m_Client.write(String(statusCode).c_str());
            m_Client.write(" \r\n");
            sendHeader("Content-Type", contentType);
            sendHeader("Connection", "close");
            m_Client.write("\r\n");
        }
    };
}