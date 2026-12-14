#pragma once
#include <Arduino.h>

namespace esptemplate
{
    enum class TokenType : uint8_t
    {
        Literal,
        Placeholder
    };

    struct TemplateToken
    {
        TokenType type;

        union
        {
            struct
            {
                uint16_t offset;
                uint16_t length;
            } literal;

            uint16_t placeholderIdx;
        };
    };

    struct TemplateValue
    {
        enum class Type : uint8_t
        {
            String,
            Integer,
            Float,
            Boolean
        } type;

        union
        {
            const char *stringValue;
            int intValue;
            float floatValue;
            bool boolValue;
        };
    };

    class ESPTemplate
    {
    public:
        static void render(Print &writer, const char *templat, TemplateToken *tokens, size_t tokenCount, TemplateValue *values, size_t valueCount);

    private:
        static void renderTokenValue(Print &writer, const TemplateValue &value);
    };
}