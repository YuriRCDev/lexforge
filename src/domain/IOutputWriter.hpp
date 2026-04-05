#pragma once

#include <string_view>

namespace domain
{

/**
 * Abstract output sink consumed by every generator strategy. Concrete
 * implementations route entries to a file, stdout, or a compressed stream
 * without the generator needing to know which. Implementations are responsible
 * for buffering; callers should invoke flush() once generation completes.
 */
class IOutputWriter
{
public:
    virtual ~IOutputWriter() = default;

    virtual void writeLine(std::string_view line) = 0;
    virtual void flush() = 0;
};

} // namespace domain
