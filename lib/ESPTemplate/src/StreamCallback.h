#pragma once

#include <Arduino.h>

namespace esptemplate
{

    class StreamCallback
    {
    private:
        const void *m_Context = nullptr;
        void (*m_Invoke)(const void *, Print &) = nullptr;

    public:
        StreamCallback() = default;

        template <typename Func>
        StreamCallback(const Func &func) noexcept
            : m_Context(static_cast<const void *>(&func)),
              m_Invoke([](const void *ctx, Print &writer)
                       { (*static_cast<const Func *>(ctx))(writer); }) {}

        void operator()(Print &writer) const
        {
            if (m_Invoke)
                m_Invoke(m_Context, writer);
        }
    };

}