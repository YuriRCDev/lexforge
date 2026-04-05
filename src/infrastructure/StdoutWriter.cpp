#include "StdoutWriter.hpp"

#include <cstdio>

namespace infrastructure
{

static constexpr size_t STDOUT_BUFFER_SIZE = 1 << 20; // 1 MB

StdoutWriter::StdoutWriter()
{
    std::setvbuf(stdout, nullptr, _IOFBF, STDOUT_BUFFER_SIZE);
}

void StdoutWriter::writeLine(std::string_view line)
{
    std::fwrite(line.data(), 1, line.size(), stdout);
    std::fputc('\n', stdout);
}

void StdoutWriter::flush()
{
    std::fflush(stdout);
}

} // namespace infrastructure
