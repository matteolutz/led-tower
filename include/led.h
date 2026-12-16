#ifndef LED_H
#define LED_H

#include <Adafruit_NeoPixel.h>

struct LedStripSegment
{
    /// The index of the first LED in the segment,
    /// relative to the start of the strip.
    uint16_t startIndex;

    /// The brightness multiplier for the start of
    /// this segment. In the range [0.0, 1.0]
    float brightnessStart = 1.0;

    /// The brightness multiplier for the end of
    /// this segment. In the range [0.0, 1.0]
    float brightnessEnd = 1.0;
};

class LedStrip
{
public:
    template <size_t SegmentCount>
    LedStrip(uint16_t numPixels, int16_t pin, neoPixelType type, const LedStripSegment (&segments)[SegmentCount], int16_t stripOffset = 0)
        : m_Strip(numPixels, pin, type), m_Segments(segments), m_SegmentCount(SegmentCount), m_StripOffset(stripOffset)
    {
    }

    inline bool begin()
    {
        if (m_Strip.begin())
        {
            m_Strip.clear();
            m_Strip.setBrightness(255);
            m_Strip.show();
            return true;
        }

        return false;
    }

    void update();

private:
    uint32_t pixelColor(uint16_t led, float segmentMult);

private:
    Adafruit_NeoPixel m_Strip;

    const LedStripSegment *m_Segments;
    size_t m_SegmentCount;

    /// The offset of the first LED in the strip, relative to
    /// the other strips.
    int16_t m_StripOffset;
};

#endif // LED_H