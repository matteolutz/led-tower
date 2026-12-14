#include <Arduino.h>

#include <ESPTemplate.h>
#include "html_templates.h"

String replaceIndex(String placeholder)
{
  if (placeholder == "BODY")
  {
    return "Hello, World!";
  }
  return "";
}

void setup()
{
  Serial.begin(115200);
  while (!Serial)
  {
    ;
  }

  Serial.println("hello");

  esptemplate::render(Serial, INDEX_HTML, replaceIndex);
}

void loop()
{
  // put your main code here, to run repeatedly:
}