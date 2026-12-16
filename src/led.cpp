#include "led.h"
#include "config.h"

void LedStrip::update()
{
    for (size_t s = 0; s < m_SegmentCount; ++s)
    {
        uint16_t startIndex = m_Segments[s].startIndex;
        uint16_t endIndex = (s + 1 < m_SegmentCount) ? m_Segments[s + 1].startIndex : m_Strip.numPixels();

        for (uint16_t i = startIndex; i < endIndex; ++i)
        {
            float t = (float)(i - startIndex) / (float)(endIndex - startIndex);
            float segmentMult = m_Segments[s].brightnessStart + t * (m_Segments[s].brightnessEnd - m_Segments[s].brightnessStart);

            uint32_t pColor = pixelColor(i, segmentMult);
            m_Strip.setPixelColor(i, pColor);
        }
    }

    // TODO: maybe not do this here, but rather have a
    // separate .show() method
    m_Strip.show();
}

static float bump(float x, float center, float width)
{
    float d = x - center;
    d -= floor(d + 0.5); // wrap around, so there's no jump between beats
    d /= width;
    return exp(-d * d);
}

static float pulse(float x)
{
    x = fmod(x, 1.0f);

    float p = cfg.bump1Height * bump(x, cfg.bump1X, 0.06) + cfg.bump2Height * bump(x, cfg.bump2X, 0.10);
    return min(p, 1.0f);
}

uint32_t LedStrip::pixelColor(uint16_t led, float segmentMult)
{
    int16_t absOffset = led + m_StripOffset;

    float speed = ((float)cfg.speed / 100.0f) * 0.002f;
    float offsetMult = ((float)cfg.pixelOffset / 100.0f) * 0.05f;

    float mult = pulse(millis() * speed + (float)absOffset * offsetMult);

    mult *= segmentMult;

    uint32_t color = cfg.color;
    uint8_t r = (color >> 16) & 0xFF;
    uint8_t g = (color >> 8) & 0xFF;
    uint8_t b = color & 0xFF;

    r = static_cast<uint8_t>((float)r * mult);
    g = static_cast<uint8_t>((float)g * mult);
    b = static_cast<uint8_t>((float)b * mult);

    return (r << 16) | (g << 8) | b;
}
