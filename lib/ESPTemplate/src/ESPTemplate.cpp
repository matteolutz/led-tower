#include "ESPTemplate.h"

namespace esptemplate
{
    // void render(Print &writer, const char *templat, String (*resolver)(String placeholder))
    // {
    //     const char *placeholder_start = nullptr;

    //     while (pgm_read_byte(templat))
    //     {
    //         if (pgm_read_byte(templat) == '{' && pgm_read_byte(templat + 1) == '{')
    //         {
    //             templat += 2;
    //             placeholder_start = templat;
    //             continue;
    //         }

    //         if (placeholder_start && pgm_read_byte(templat) == '}' && pgm_read_byte(templat + 1) == '}')
    //         {
    //             char placeholder[templat - placeholder_start + 1];
    //             strncpy_P(placeholder, placeholder_start, templat - placeholder_start);
    //             placeholder[templat - placeholder_start] = '\0';
    //             String placeholderStr(placeholder);

    //             String replacement = resolver(placeholder);

    //             writer.print(replacement);
    //             placeholder_start = nullptr;
    //             templat += 2;
    //             continue;
    //         }

    //         if (!placeholder_start)
    //         {
    //             writer.write(pgm_read_byte(templat));
    //         }

    //         ++templat;
    //     }

    //     writer.flush();
    // }

    void ESPTemplate::render(Print &writer, const char *templat, TemplateToken *tokens, size_t tokenCount, TemplateValue *values, size_t valueCount)
    {
        char buffer[64]; // buffer for outputting literals

        for (size_t i = 0; i < tokenCount; ++i)
        {
            TemplateToken token;
            memcpy_P(&token, &tokens[i], sizeof(TemplateToken));

            switch (token.type)
            {
            case TokenType::Literal:
                size_t offset = token.literal.offset;
                size_t remaining = token.literal.length;
                while (remaining > 0)
                {
                    size_t chunkSize = min(remaining, sizeof(buffer));
                    memcpy_P(buffer, templat + offset, chunkSize);
                    writer.write(buffer, chunkSize);
                    offset += chunkSize;
                    remaining -= chunkSize;
                }
                break;
            case TokenType::Placeholder:
                if (token.placeholderIdx < valueCount)
                {
                    ESPTemplate::renderTokenValue(writer, values[token.placeholderIdx]);
                }
                break;
            }
        }

        writer.flush();
    }

    void ESPTemplate::renderTokenValue(Print &writer, const TemplateValue &value)
    {
        switch (value.type)
        {
        case TemplateValue::Type::String:
            writer.print(value.stringValue);
            break;
        case TemplateValue::Type::Integer:
            writer.print(value.intValue);
            break;
        case TemplateValue::Type::Float:
            writer.print(value.floatValue);
            break;
        case TemplateValue::Type::Boolean:
            writer.print(value.boolValue ? "true" : "false");
            break;
        }
    }
}