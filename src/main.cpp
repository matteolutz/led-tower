#include <Arduino.h>

#include <ESPTemplate.h>
#include "html_templates.h"

void setup()
{
  Serial.begin(115200);
  while (!Serial)
  {
    ;
  }

  Serial.println("hello");

  render_INDEX_HTML(Serial, "Hello, World!", 42);
}

void loop()
{
  // put your main code here, to run repeatedly:
}