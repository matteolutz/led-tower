#pragma once
#include <Arduino.h>

#include "HttpStream.h"
#include "StreamCallback.h"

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
        TemplateValue() {}

        enum class Type : uint8_t
        {
            String,
            Integer,
            UnsignedInteger,
            Float,
            Boolean,
            Stream
        } type;

        union
        {
            const char *stringValue;
            int32_t intValue;
            uint32_t uintValue;
            float floatValue;
            bool boolValue;
            StreamCallback streamCb;
        };

        static TemplateValue string(const char *value)
        {
            TemplateValue v;
            v.type = Type::String;
            v.stringValue = value;
            return v;
        }

        static TemplateValue integer(int32_t value)
        {
            TemplateValue v;
            v.type = Type::Integer;
            v.intValue = value;
            return v;
        }

        static TemplateValue unsignedInteger(uint32_t value)
        {
            TemplateValue v;
            v.type = Type::UnsignedInteger;
            v.uintValue = value;
            return v;
        }

        static TemplateValue floating(float value)
        {
            TemplateValue v;
            v.type = Type::Float;
            v.floatValue = value;
            return v;
        }

        static TemplateValue boolean(bool value)
        {
            TemplateValue v;
            v.type = Type::Boolean;
            v.boolValue = value;
            return v;
        }

        static TemplateValue stream(StreamCallback streamCb)
        {
            TemplateValue v;
            v.type = Type::Stream;
            v.streamCb = streamCb;
            return v;
        }
    };

    void render(Print &writer, const char *templat, const TemplateToken *tokens, size_t tokenCount, const TemplateValue *values, size_t valueCount);
    void renderTokenValue(Print &writer, const TemplateValue &value);
}