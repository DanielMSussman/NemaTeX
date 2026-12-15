# IR

This directory sets up NemaTeX's intermediate representations of various stages of the typesetting pipeline. It has no counterpart with TeX82; the IR boundaries we set up are the primary refactoring tool we've used to extend TeX in fun ways (supporting multiple output formats, supporting novel pagebreaking, etc) while still being "TeX" and staying compatible with the trip test.

Currently, we have two different IR layers:

* **Page IR (`page_ir`):** A self-contained stream of `IR::Command` "commands", where each command is an action like "set a glyph" or "draw a rule" or "a tagging marker should be logically inserted here", etc. Since it is self-contained, the [`impositor/`](../impositor/README.md) can hand it across a thread boundary to [`press/`](../press/README.md) at shipout and let the back-end process it concurrently as TeX moves on to typesetting the next page. 
* **Line IR (`line_ir` and `LineStore`):** Horizontal (slab-allocated) line storage (`LineSlab`, `LineItem`) which is written during paragraph line breaking. Since most finished lines move straight from line breaking to shipout without ever being inspected or unpacked, storing them in flat slabs avoids allocating node lists for them. If a macro does need to inspect or `\unhbox` a line, the [`state/`](../state/README.md)'s `line_materializer` lazily reconstructs classic nodes on demand.
* **Shared whatsits (`whatsit_ir`):** A representation of a `WhatsitPayload` which is shared between `LineStore` and `PageEmitter`, which lets extension whatsits pass through the IR layers without needing to reference `TeXMemory` pointers.

## Relation to other subsystems

* **Producers:** [`packaging/`](../packaging/README.md) and [`galley/`](../galley/README.md) populate `LineStore`, while `Shipout` and `PageEmitter` in [`impositor/`](../impositor/README.md) emit `IR::Page` snapshots.
* **Consumers:** `OutputDriver` subclasses in [`press/`](../press/README.md) turn `IR::Page` into PDF, HTML, or DVI; `TeXMemory` and `line_materializer` in [`state/`](../state/README.md) materialize `LineStore` entries when TeX macros inspect a line; and `DisplayPrinter` in [`diagnostics/`](../diagnostics/README.md) reads `LineStore` directly for `\showbox` and box warnings.
* **Building blocks:** Uses core value types from [`common/`](../common/README.md), glue and node classifications from [`nodes/`](../nodes/README.md), and tagging IDs from [`tagging/`](../tagging/README.md).
