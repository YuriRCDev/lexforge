# Lexforge

**High-performance wordlist generator for security auditing.**

Lexforge generates wordlists for use with password-cracking tools such as
Hashcat and John the Ripper. It supports sequential, permutation, and
mask-based generation; automatic file splitting; output filtering; and
per-position charsets compatible with the Hashcat mask syntax.

---

## Table of contents

- [Requirements](#requirements)
- [Building](#building)
- [Usage](#usage)
  - [Quick start](#quick-start)
  - [Interactive mode](#interactive-mode)
  - [All flags](#all-flags)
- [Features](#features)
  - [Charsets](#charsets)
  - [Generation modes](#generation-modes)
  - [Numeric range](#numeric-range)
  - [Output splitting](#output-splitting)
  - [Entry filters](#entry-filters)
  - [Per-position charsets](#per-position-charsets)
  - [Dry run](#dry-run)
  - [Progress bar](#progress-bar)
- [Architecture](#architecture)
- [Running the tests](#running-the-tests)
- [License](#license)

---

## Requirements

| Tool    | Minimum version |
|---------|----------------|
| CMake   | 3.20            |
| C++ compiler | GCC 9, Clang 10, or MSVC 2019 (C++17) |

No external libraries or frameworks are required. The project is a pure
C++17 CMake application with zero third-party dependencies.

---

## Building

```bash
git clone https://github.com/YuriRCDev/lexforge.git
cd lexforge
cmake -S . -B build
cmake --build build
```

The binary is produced at `build/lexforge` (Linux/macOS) or
`build/lexforge.exe` (Windows).

To build with tests enabled:

```bash
cmake -S . -B build -DLEXFORGE_BUILD_TESTS=ON
cmake --build build
cd build && ctest --output-on-failure
```

To open in Qt Creator, CLion, or VS Code: open `CMakeLists.txt` as a project.
The build system has no Qt dependency; the IDE is used purely as an editor.

---

## Usage

### Quick start

```bash
# All 8-digit numeric entries (00000000 to 99999999)
lexforge -m 8 -M 8 -t numeric -P 8 -o full.txt

# Specific numeric range with zero-padding
lexforge -s 0 -e 24999999 -P 8 -o numbers_00000000_24999999.txt

# Alphanumeric entries of length 6 to 8
lexforge -m 6 -M 8 -t alnum -o alnum.txt

# Hashcat-style mask pattern
lexforge -p "?u?l?l?d?d?s" -o patterns.txt

# Split a large range into 25-million-entry shards automatically
lexforge -s 0 -e 99999999 -P 8 --split-entries 25000000 -o dict.txt
# produces: dict_001.txt, dict_002.txt, dict_003.txt, dict_004.txt

# Estimate before running (no files written)
lexforge -m 8 -M 8 -t alnum --require-digit --require-upper --dry-run
```

### Interactive mode

Running Lexforge without arguments starts a guided prompt that walks through
every option step by step. Defaults are shown in brackets; press Enter to
accept them.

```bash
lexforge
```

### All flags

#### Entry length

| Flag | Long form | Description | Default |
|------|-----------|-------------|---------|
| `-m` | `--min` | Minimum entry length | 1 |
| `-M` | `--max` | Maximum entry length | 8 |

#### Character sets

| Flag | Long form | Description |
|------|-----------|-------------|
| `-t` | `--charset` | Preset charset: `numeric` `lower` `upper` `alpha` `alnum` `special` `full` `custom` |
| `-c` | `--chars` | Custom character string (sets charset to `custom`) |
| | `--cs1` .. `--cs4` | Per-position charsets for `?1`–`?4` in patterns |

#### Generation

| Flag | Long form | Description |
|------|-----------|-------------|
| `-p` | `--pattern` | Mask pattern (see [Per-position charsets](#per-position-charsets)) |
| `-s` | `--start` | Inclusive numeric range start |
| `-e` | `--end` | Inclusive numeric range end |

#### Output

| Flag | Long form | Description |
|------|-----------|-------------|
| `-o` | `--output` | Output file path (stdout if omitted) |
| `-P` | `--padding` | Zero-padding width for numeric entries |
| `-z` | `--compress` | Enable gzip output *(planned)* |
| | `--split-entries` | Split output: max entries per file |
| | `--split-mb` | Split output: max megabytes per file |

#### Filters

| Flag | Description |
|------|-------------|
| `--max-consecutive N` | Reject entries with any character repeated more than N times consecutively |
| `--require-digit` | Reject entries containing no digit |
| `--require-upper` | Reject entries containing no uppercase letter |
| `--require-lower` | Reject entries containing no lowercase letter |
| `--require-special` | Reject entries containing no special character |

#### Other

| Flag | Long form | Description |
|------|-----------|-------------|
| `-d` | `--dry-run` | Estimate entry count and file size without writing |
| `-h` | `--help` | Print usage |

---

## Features

### Charsets

| Name | Characters |
|------|-----------|
| `numeric` | `0–9` |
| `lower` | `a–z` |
| `upper` | `A–Z` |
| `alpha` | `a–z A–Z` |
| `alnum` | `0–9 a–z A–Z` |
| `special` | All printable non-alphanumeric ASCII |
| `full` | All printable ASCII (0x20–0x7E) |
| `custom` | User-supplied string via `-c` |

### Generation modes

**Sequential** iterates all strings of length `[minLength, maxLength]` over the
charset in lexicographic order. This is the default mode.

**Permutation** produces all arrangements of the charset without repetition.
Practical only for small charsets (N ≤ 10) due to factorial growth.

**Pattern** substitutes placeholder tokens in a mask string. Compatible with the
Hashcat mask syntax.

### Numeric range

Constrains sequential numeric generation to an explicit inclusive range without
generating unwanted entries. Only valid with `--charset numeric`.

```bash
lexforge -s 50000000 -e 74999999 -P 8 -o numbers_50000000_74999999.txt
```

### Output splitting

Splits output across multiple files automatically. Files are named by appending
a zero-padded shard index to the base filename.

```bash
# Split by entry count
lexforge -s 0 -e 99999999 -P 8 --split-entries 25000000 -o dict.txt
# -> dict_001.txt (0–24999999)
# -> dict_002.txt (25000000–49999999)
# -> dict_003.txt (50000000–74999999)
# -> dict_004.txt (75000000–99999999)

# Split by file size
lexforge -m 8 -M 8 -t alnum --split-mb 500 -o big.txt
# -> big_001.txt, big_002.txt, ... (each ~500 MB)
```

`--split-entries` and `--split-mb` are mutually exclusive.
Both require `--output` to be set.

### Entry filters

Filters are applied after generation and before writing.
Multiple filters can be combined; an entry must pass all active filters.

```bash
# Alphanumeric 8-char entries that contain at least one digit and one uppercase
lexforge -m 8 -M 8 -t alnum --require-digit --require-upper -o filtered.txt

# Reject runs of three or more identical characters
lexforge -m 6 -M 8 -t full --max-consecutive 2 -o no_runs.txt
```

Filters are listed in the `--dry-run` output as a reminder that the actual
entry count will be lower than the raw estimate.

### Per-position charsets

Define up to four named character sets that can be referenced in a pattern
mask as `?1` through `?4`. This allows different positions in the same entry
to draw from independent character sets.

```bash
# ?1 = special chars, ?u = uppercase, ?d = digit
lexforge -p "?1?u?l?l?d?d" --cs1 "!@#$" -o out.txt
# entries like: !Ab234, @Cx900, #Qz512 ...

# Two custom sets in the same mask
lexforge -p "?1?2?1?2" --cs1 "abc" --cs2 "123" -o out.txt
# entries like: a1a1, a1a2, a1b1 ...
```

### Dry run

Prints the estimated entry count and total disk size without writing anything.
Split shard count is included when splitting is configured. Active filters are
noted as a reminder that the real count will be lower.

```bash
lexforge -m 8 -M 8 -t alnum --require-digit --split-mb 500 --dry-run -o out.txt

  [dry-run] Estimated output
  ------------------------------------
  Entries   : 218340105584896
  Disk size : 1.95 PB
  Output    : out.txt
  Shards    : ~4095 files of 500.00 MB each
  Filters   : active (actual entry count will be lower)
```

### Progress bar

A live progress bar is rendered to stderr during numeric range generation.
It shows percentage, elapsed time, ETA, and throughput. The bar is silenced
automatically when stderr is redirected to a file, so piping stdout to another
tool works without interference.

```
  [################------------------------]  40.0%  00:12  ETA 00:18  18.3M/s
```

---

## Architecture

Lexforge follows a layered clean architecture with strict dependency direction:
Presentation → Application → Domain ← Infrastructure.

```
src/
├── main.cpp                          Entry point and composition root
├── domain/                           Pure interfaces and data structures
│   ├── DictConfig.hpp                Generation job descriptor (no behaviour)
│   ├── CharsetType.hpp               Charset enumeration
│   ├── GenerationMode.hpp            Generation mode enumeration
│   ├── IGeneratorStrategy.hpp        Strategy interface
│   └── IOutputWriter.hpp             Writer interface
├── application/                      Use cases and business rules
│   ├── DictConfigBuilder.hpp         Fluent builder for DictConfig
│   ├── ConfigValidator.hpp/.cpp      Cross-field semantic validation
│   ├── DryRunEstimator.hpp/.cpp      Entry count and size estimation
│   └── GeneratorService.hpp/.cpp     Orchestration facade with FilteringWriter
├── infrastructure/                   Concrete implementations
│   ├── CharsetResolver.hpp/.cpp      CharsetType -> string mapping
│   ├── EntryFilter.hpp/.cpp          Stateless filter predicate engine
│   ├── ProgressTracker.hpp/.cpp      TTY-aware stderr progress bar
│   ├── FileWriter.hpp/.cpp           Buffered file output
│   ├── StdoutWriter.hpp/.cpp         Buffered stdout output
│   ├── OutputSplitter.hpp/.cpp       File rotation decorator
│   ├── GeneratorStrategyFactory.hpp  Mode -> strategy instantiation
│   ├── OutputWriterFactory.hpp       Config -> writer instantiation
│   └── generators/
│       ├── SequentialGenerator       Lexicographic iteration + numeric range
│       ├── PermutationGenerator      std::next_permutation enumeration
│       └── PatternGenerator          Recursive mask token expansion
└── presentation/                     CLI and user interaction
    ├── ConsoleUtils.hpp              Portable UTF-8 / ASCII console strings
    ├── ArgParser.hpp/.cpp            argc/argv flag parser
    └── InteractiveCLI.hpp/.cpp       Guided step-by-step prompt
```

**Key patterns:**
- **Strategy** — `IGeneratorStrategy` / `IOutputWriter` for pluggable generation and output.
- **Builder** — `DictConfigBuilder` as the single construction path into `DictConfig`.
- **Factory** — `GeneratorStrategyFactory` and `OutputWriterFactory` own the mode-to-implementation mapping.
- **Decorator** — `OutputSplitter` wraps `FileWriter`; `FilteringWriter` (internal to `GeneratorService`) wraps any writer.
- **Facade** — `GeneratorService` exposes a single `run()` entry point.

---

## Running the tests

```bash
cmake -S . -B build -DLEXFORGE_BUILD_TESTS=ON
cmake --build build
cd build && ctest --output-on-failure
```

Tests use plain `assert`-based checks with no external framework dependency.
Each test binary covers one unit: `test_config_validator` and `test_arg_parser`.

---

## License

Lexforge is released under the MIT License. See [LICENSE](LICENSE) for the
full text.

This tool is intended for lawful security auditing, penetration testing on
systems you own or have explicit written permission to test, and CTF
competitions. The authors are not responsible for misuse.
