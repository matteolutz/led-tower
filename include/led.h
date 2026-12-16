#ifndef LED_H
#define LED_H

#include <Arduino.h>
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
    LedStrip(Adafruit_NeoPixel strip, const LedStripSegment (&segments)[SegmentCount], int16_t stripOffset = 0)
        : m_Strip(strip), m_Segments(segments), m_SegmentCount(SegmentCount), m_StripOffset(stripOffset)
    {
    }

    inline bool begin()
    {
        return m_Strip.begin();
    }

    void update(uint32_t color);

private:
    uint32_t ledValue(uint16_t led, float segmentMult, uint32_t color);

private:
    Adafruit_NeoPixel m_Strip;

    const LedStripSegment *m_Segments;
    size_t m_SegmentCount;

    /// The offset of the first LED in the strip, relative to
    /// the other strips.
    int16_t m_StripOffset;
};

static const LedStrip LED_STRIPS[] = {
    LedStrip(Adafruit_NeoPixel(30, 5, NEO_GRB + NEO_KHZ800), (LedStripSegment[]){{0}}, 0),
};

#endif // LED_H