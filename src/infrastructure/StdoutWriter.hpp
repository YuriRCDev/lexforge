#pragma once

#include "domain/IOutputWriter.hpp"

namespace infrastructure
{

/**
 * Writes each entry as a newline-terminated line to standard output. Useful
 * for piping generation output directly into downstream tools without touching
 * the filesystem. Applies the same 1 MB buffer strategy as FileWriter to keep
 * throughput consistent regardless of the destination.
 */
class StdoutWriter : public domain::IOutputWriter
{
public:
    StdoutWriter();

    void writeLine(std::string_view line) override;
    void flush() override;
};

} // namespace infrastructure
