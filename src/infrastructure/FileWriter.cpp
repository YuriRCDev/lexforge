#include "FileWriter.hpp"

#include <stdexcept>

namespace infrastructure
{

static constexpr size_t FILE_BUFFER_SIZE = 1 << 20; // 1 MB

FileWriter::FileWriter(const std::string& path)
{
    mFile = std::fopen(path.c_str(), "w");

    if (!mFile)
        throw std::runtime_error("FileWriter: could not open file for writing: " + path);

    std::setvbuf(mFile, nullptr, _IOFBF, FILE_BUFFER_SIZE);
}

FileWriter::~FileWriter()
{
    if (mFile)
        std::fclose(mFile);
}

void FileWriter::writeLine(std::string_view line)
{
    std::fwrite(line.data(), 1, line.size(), mFile);
    std::fputc('\n', mFile);
}

void FileWriter::flush()
{
    std::fflush(mFile);
}

} // namespace infrastructure
