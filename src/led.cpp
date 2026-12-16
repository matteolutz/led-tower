#include "led.h"

void LedStrip::update(uint32_t color)
{
    for (size_t s = 0; s < m_SegmentCount; ++s)
    {
        uint16_t startIndex = m_Segments[s].startIndex;
        uint16_t endIndex = (s + 1 < m_SegmentCount) ? m_Segments[s + 1].startIndex : m_Strip.numPixels();

        for (uint16_t i = startIndex; i < endIndex; ++i)
        {
            float segmentMult = map(
                (float)i,
                (float)startIndex, (float)(endIndex - 1),
                m_Segments[s].brightnessStart, m_Segments[s].brightnessEnd);

            uint32_t value = ledValue(i, segmentMult, color);
            m_Strip.setPixelColor(i, value);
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

    float p = bump(x, 0.15, 0.06) + 0.4 * bump(x, 0.45, 0.10);
    return min(p, 1.0f);
}

uint32_t LedStrip::ledValue(uint16_t led, float segmentMult, uint32_t color)
{
    int16_t absOffset = led + m_StripOffset;

    float mult = pulse(millis() / 1000.0f + (float)absOffset * 0.05f);

    mult *= segmentMult;

    uint8_t r = (color >> 16) & 0xFF;
    uint8_t g = (color >> 8) & 0xFF;
    uint8_t b = color & 0xFF;

    r = static_cast<uint8_t>((float)r * mult);
    g = static_cast<uint8_t>((float)g * mult);
    b = static_cast<uint8_t>((float)b * mult);

    return (r << 16) | (g << 8) | b;
}
