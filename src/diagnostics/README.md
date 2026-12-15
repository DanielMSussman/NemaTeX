# Diagnostics

This directory takes care of all terminal output, logging, error reporting, tracing, and internal inspection commands (`\show`, `\showbox`, `\showlists`, `\tracing...`).

In TeX82, error formatting and log printing are woven directly into every procedure of the program. As one goal of this project is a more expressive style of help messages, we have built a `Reporter` interface that consumes `DiagnosticEvent`s. A classic (trip-test-compatible) `KnuthReporter` outputs things in the usual style, and the `ExpressiveReporter` is a Clang-inspired version that can generate (arguably) nicer and more helpful diagnostics.

## Main pieces

* `Logger`: Low-level output routing for terminal stdout, the `.log` file, and in-memory string sinks, handling TeX's line-wrapping rules and optional ANSI styling.
* `Reporter` and `DiagnosticEvent`: The abstract base class and structured event variant through which all other subsystems report errors, warnings, tracing output, and run summaries.
* `KnuthReporter`: Reproduces standard TeX82 and e-TeX diagnostic formatting and tracing output.
* `DisplayPrinter`: Standard TeX82 pretty-printing of TeX's internal data structures (node lists, IR-backed lines, token lists, input context, group/conditional stacks, and `eqtb` entries) for tracing and error messages. Again, trip-test-compatible.
* `ExpressiveReporter`: An alternative reporter aspiring to more helpful diagnostics (companion formatting in `ExpressiveDisplayPrinter`).

## Relation to other subsystems

* **Primary subsystem:** `TeXEngineState` in [`engine/`](../engine/README.md) constructs the active `Reporter` (`KnuthReporter` or `ExpressiveReporter`) and injects it into almost every subsystem in the codebase.
* **Building blocks:** Uses `StringPool` from [`state/`](../state/README.md) for string lookups and log/formatting helpers from [`utility/`](../utility/README.md).
* **Additional connections:** To inspect engine state without creating circular dependencies among the compiled libraries, `DisplayPrinter` reads through a lightweight `EngineDisplayContext` referencing [`state/`](../state/README.md), [`nodes/`](../nodes/README.md), [`foundry/`](../foundry/README.md), [`scanner/`](../scanner/README.md), and [`ir/`](../ir/README.md) (so `\showbox` and overfull-box diagnostics work identically on IR-backed lines and classic node lists). A classic "if we hadn't split the codebase into a bunch of different libraries, we could get rid of some code" issue.
