# Changelog

All notable changes to Lexforge are documented here.
This project follows [Semantic Versioning](https://semver.org/).

---

## [0.2.0] - 2025

### Added

- **Output splitting** (`--split-entries`, `--split-mb`): automatically
  partitions output across multiple numbered shard files. The two modes are
  mutually exclusive; both require `--output` to be set. Shard names follow
  the pattern `<stem>_NNN<ext>` (e.g. `dict_001.txt`).

- **Entry filters**: five independent predicates applied after generation and
  before writing, combinable freely:
  - `--max-consecutive N`: rejects entries containing any run of more than N
    identical consecutive characters.
  - `--require-digit`: rejects entries with no ASCII digit.
  - `--require-upper`: rejects entries with no uppercase letter.
  - `--require-lower`: rejects entries with no lowercase letter.
  - `--require-special`: rejects entries with no printable non-alphanumeric
    character.

- **Per-position charsets** (`--cs1` through `--cs4`): up to four independent
  character sets that can be referenced inside pattern masks as `?1` through
  `?4`, compatible with the Hashcat mask syntax.

- **`ConsoleUtils`**: compile-time OS detection that substitutes ASCII-safe
  separators on Windows, fixing mojibake output of box-drawing characters in
  terminals that use CP1252 or other non-UTF-8 code pages.

- **`DryRunEstimator`** now reports the estimated shard count and notes when
  active filters will reduce the actual entry count below the estimate.

- **`FilteringWriter`** (internal decorator in `GeneratorService`): all
  generator strategies remain filter-unaware; filtering is applied transparently
  as a virtual dispatch wrapper around the real writer. The wrapper is only
  instantiated when at least one filter is active, incurring no overhead on
  unfiltered jobs.

### Changed

- `PatternGenerator` now resolves `?1`–`?4` tokens against
  `DictConfig::positionalCharsets`. The method signature of `buildTokens` and
  `resolveQualifier` was extended to accept a `const DictConfig&` reference.
- `ConfigValidator` gained two new validation groups: `validateSplit` (mutual
  exclusion, output path requirement) and an extended `validatePattern` that
  checks positional charset slot emptiness before generation begins.
- `DictConfig` gained seven new fields: `positionalCharsets`, `splitEntries`,
  `splitBytes`, `maxConsecutive`, `requireDigit`, `requireUpper`,
  `requireLower`, `requireSpecial`.
- `CMakeLists.txt` version bumped to 0.2.0; `EntryFilter.cpp` and
  `OutputSplitter.cpp` added to the source list.

---

## [0.1.0] - 2025

### Added

- Initial release with sequential, permutation, and pattern generation modes.
- Fifteen preset charsets plus custom and full-ASCII modes.
- Numeric range mode (`--start`, `--end`) for partitioning numeric jobs.
- Zero-padding support (`--padding`).
- Dry-run mode (`--dry-run`) with entry count and disk size estimation.
- Live progress bar rendered to stderr in TTY environments during numeric range
  generation. Bar is silenced automatically when stderr is redirected.
- Buffered `FileWriter` (1 MB userspace buffer) and `StdoutWriter` for
  high-throughput output.
- `ArgParser` with short and long GNU-style flags.
- `InteractiveCLI` guided prompt for use without arguments.
- `ConfigValidator` with full cross-field semantic validation.
- CMake build with optional test target (`LEXFORGE_BUILD_TESTS`).
- MIT License.
