# Contributing to Lexforge

Contributions are welcome. Please read this document before opening a pull
request to understand the project's conventions and workflow.

---

## Development setup

```bash
git clone https://github.com/YuriRCDev/lexforge.git
cd lexforge
cmake -S . -B build -DLEXFORGE_BUILD_TESTS=ON
cmake --build build
cd build && ctest --output-on-failure
```

---

## Code style

Lexforge follows a consistent style throughout the codebase. Before
submitting a patch, make sure your code matches these conventions:

- **Identifiers**: camelCase for variables, functions and parameters.
  `m`-prefix for member variables (`mConfig`, `mWriter`).
  PascalCase for types and classes (`DictConfig`, `EntryFilter`).
- **Braces**: opening brace on its own line for all compound statements.
- **Indentation**: 4 spaces, no tabs.
- **Alignment**: single space between type and name; no alignment padding
  across multiple declarations.
- **Documentation**: professional prose in block comments, not bullet lists.
  Every public header must document its purpose, design decisions, and the
  responsibilities it does and does not own.
- **Namespaces**: closing brace annotated with `// namespace <name>`.
- **Include order**: own header first, then standard library headers in
  alphabetical order. No blank line between groups unless it aids readability.

---

## Architecture rules

- The dependency direction is strictly Presentation → Application → Domain ← Infrastructure.
  A layer may only include headers from the layer directly below it, with the
  single documented exception in `DryRunEstimator` (see its source comment).
- `DictConfig` must remain a plain data structure with no methods or
  dependencies beyond the standard library.
- Validation logic belongs exclusively in `ConfigValidator`. Neither the builder
  nor the presentation layer may duplicate validation rules.
- Generator strategies must not perform I/O directly and must not reference
  concrete writer types.

---

## Adding a new generator strategy

1. Create `src/infrastructure/generators/MyGenerator.hpp` and `.cpp`,
   inheriting from `domain::IGeneratorStrategy`.
2. Add a new value to `domain::GenerationMode` if needed.
3. Register it in `infrastructure::GeneratorStrategyFactory::create()`.
4. Add a corresponding menu entry in `presentation::InteractiveCLI::promptMode()`
   and a flag in `presentation::ArgParser`.
5. Add at least one test in `tests/`.

---

## Adding a new output writer

1. Create `src/infrastructure/MyWriter.hpp` and `.cpp`, inheriting from
   `domain::IOutputWriter`.
2. Register it in `infrastructure::OutputWriterFactory::create()` with the
   appropriate config condition.
3. Add the corresponding `DictConfig` field and builder setter if a new flag
   is needed.

---

## Pull request checklist

- [ ] Code follows the style guide above.
- [ ] All existing tests pass (`ctest --output-on-failure`).
- [ ] New behaviour is covered by at least one test.
- [ ] Public headers are documented.
- [ ] `CHANGELOG.md` has an entry under `[Unreleased]`.
- [ ] No new external dependencies have been introduced without prior discussion.
