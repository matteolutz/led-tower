#include <Arduino.h>

#include "html_templates.h"

void setup()
{
  Serial.begin(115200);
  while (!Serial)
  {
    ;
  }

  render_INDEX_HTML(Serial, "Hello, World!", 42);
}

void loop()
{
}