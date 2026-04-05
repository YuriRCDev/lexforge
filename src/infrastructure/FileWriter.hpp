#pragma once

#include "domain/IOutputWriter.hpp"

#include <cstdio>
#include <string>

namespace infrastructure
{

/**
 * Writes each entry as a newline-terminated line to a file on disk. Uses a
 * 1 MB userspace buffer via setvbuf to minimise system call overhead, which
 * is significant at the volume of entries typical wordlists require. The file
 * is opened in the constructor and closed on destruction.
 */
class FileWriter : public domain::IOutputWriter
{
public:
    explicit FileWriter(const std::string& path);
    ~FileWriter() override;

    FileWriter(const FileWriter&)            = delete;
    FileWriter& operator=(const FileWriter&) = delete;
    FileWriter(FileWriter&&)                 = delete;
    FileWriter& operator=(FileWriter&&)      = delete;

    void writeLine(std::string_view line) override;
    void flush() override;

private:
    std::FILE* mFile = nullptr;
};

} // namespace infrastructure
