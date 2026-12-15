# Scanner

Knuth had a delighful "anatomy" of the TeX program; and in it this directory corresponds to the "eyes" and "mouth".  It handles reading characters from input files, turning them into tokens, expanding macros and conditionals, and parsing TeX's typed grammar (of integers, dimensions, glue specs, and expressions) before things reach the execution loop.

The implementation diverges from TeX82 in one particularly notably way. Since we know we are often targeting "LaTeX-like" formats, and in such formats macro expansion is basically the hottest path, our `MacroExpander` uses contiguous arenas in the `TokenStore` and uses temporary structures (`EphemeralTokenSpan`s) to avoid allocating token lists during transient expansions. 

## Main pieces

* `TokenReader`: Orchestrates the front-end. The token store owns the input stack (i.e., a nested set of files, and active token lists), performs character-to-token scanning, and exposes the subcomponents below.
* `MacroExpander`: Handles macro definitions, parameter matching, and macro expansion.
* `ValueScanner`: Parses TeX's typed arguments from the token stream (integers, dimensions, glue specifications, box specs, math codes, and internal register lookups).
* `ConditionalManager`: Evaluates `\if...` conditionals and tracks nested conditional branches when skipping false text (`\else`, `\or`, `\fi`).
* `FileManager`: Manages open input and `\read` file buffers, and handles TeX filename parsing.
* `KeyValEngine`: Implements a minimal (but native) key-value parser and dispatcher, directly inspired by and meant to be compatible with `l3keyval` and `l3keys`.  native `\keydefine`, `\keyset`, `\keysetknown`, and `\ifkeyexist` primitives, storing handlers in the `eqtb` so normal TeX grouping and `.fmt` serialization work automatically. See [docs/design/keyval.md](../../docs/design/keyval.md)
* `MathParser`: Handles e-TeX streaming expressions (`\numexpr`, `\dimexpr`, `\glueexpr`, `\muexpr`) and floating-point evaluation (`\floateval`, `\floatevald`).

## Relation to other subsystems

* **Primary subsystem:** Owned by `TeXEngineState` in [`engine/`](../engine/README.md). The `Executor` pulls expanded tokens from `TokenReader` on every iteration of the main loop and invokes scanning helpers as primitives ask for arguments.
* **Building blocks:** Tightly coupled to [`state/`](../state/README.md), reading and updating `ScopedStateRegistry`, `HashTable`, `StringPool`, `TokenStore`, `TeXMemory`, and `SemanticNest`.
* **Additional connections:** `MathParser` delegates floating-point evaluation to `FloatEvaluator` in [`math/`](../math/README.md). `TokenReader` also consults [`foundry/`](../foundry/README.md) (`FontStore`) for font-related scans, [`registry/`](../registry/README.md) (`FileRegistry`) when opening source files, and [`diagnostics/`](../diagnostics/README.md) for syntax/runaway errors and macro tracing. Downstream subsystems (e.g., in [`compositors/`](../compositors/README.md) and [`formula/`](../formula/README.md)) can call directly into `TokenReader` when typesetting commands need to parse box specs, delimiters, or arguments. This is yet another reminder that TeX's model of document processing is different from the modern compiler paradigm.
