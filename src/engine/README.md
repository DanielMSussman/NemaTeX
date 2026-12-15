# Engine

This directory is the highest-level coordinator: it owns the subsystems, runs TeX's central execution loop, and handles everything related to TeX's `.fmt` files. TeX82 was structured as a monolith with global data; here the `TeXEngineState` owns each subsystem and the `Executor` drives the "Big Switch" that turns expanded tokens into typesetting actions / state changes.

Beyond classic TeX82 and e-TeX execution, a few NemaTeX-specific features are wired together here: automatic preamble checkpointing (see [docs/design/format_checkpointing.md](../../docs/design/format_checkpointing.md)), semantic typeface primitives (see [docs/design/fonts.md](../../docs/design/fonts.md)), and the engine hooks supporting "strict-mode" experiments (see [docs/design/strict_mode.md](../../docs/design/strict_mode.md)). For the broader list of added primitives dispatched by `Executor`, see [docs/primitives.md](../../docs/primitives.md).

## Main pieces

* `TeXEngineState`: The root container that owns and wires together all subsystems. Manages startup, format loading, and session teardown.
* `Executor`: The "chief executive" running TeX's main loop. It pulls expanded tokens from [`scanner/`](../scanner/README.md), inspects the current operating mode (vertical, horizontal, math, etc.), and routes each command to the appropriate subsystem.
* `nematex::fmt`: Handles reading and writing `.fmt` format files. While the spirit is the same, we have substantially changed many details compared to the TeX82 implementation to make format-file loading fast (and to avoid recopying data from the file into the engine state, where possible).
* `EngineShipoutDelegate` and `ErrorRecovery`: Small bridge classes that keep other subsystems decoupled from `TeXEngineState` (is this good? is it unnecessary architecture that slows down compilation?). 
* `typeface_primitives`: Executes the high-level semantic typeface primitives against [`foundry/`](../foundry/README.md).
* `constraints.h`: Compile-time `static_assert` checks encoding the structural size and range assumptions that TeX's semantics and our packed bit layouts rely on. This file started as a static version of Knuth's checks, but could probably be retired (with the asserts moving to their respective homes).

## Relation to other subsystems

To be clear: `engine/` sits at the center of the dependency graph and owns nearly every other module. The main executable (`nematex.cpp`) constructs `TeXEngineState`, attaches an `OutputDriver` from [`press/`](../press/README.md), initializes the input/format, and calls `Executor::execute_main_loop()`. From there, `Executor` reads tokens from [`scanner/`](../scanner/README.md), mutates [`state/`](../state/README.md), dispatches layout commands to [`compositors/`](../compositors/README.md), [`formula/`](../formula/README.md), and [`impositor/`](../impositor/README.md), manages fonts in [`foundry/`](../foundry/README.md), registers assets and files in [`registry/`](../registry/README.md), updates [`tagging/`](../tagging/README.md), and reports events through [`diagnostics/`](../diagnostics/README.md).
