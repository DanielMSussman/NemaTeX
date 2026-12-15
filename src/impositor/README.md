# Impositor

This directory handles TeX's page-building and "shipout" stages: this means collecting vertical material, scoring candidate page breaks, managing footnotes and floats (things TeX calls "insertions") along with running-header marks, invoking the `\output` routine, and finally shipping completed pages out to the back-end.

The shipout stage is a place where NemaTeX diverges from TeX82's pipeline. In TeX82, `\shipout` walks the finished page box and writes the DVI bytes to disk -- no fuss, no muss. Instead, we translate the finished box tree into a `IR::Page` snapshot (see [`ir/`](../ir/README.md)) and hands it off to an `OutputDriver` in [`press/`](../press/README.md). The backend can then generate whatever it needs to (possibly on a background thread as the main engine moves on to typesetting the next page). To keep this directory independent of `TeXEngineState`, shipout-time extension whatsits (`\write`, `\openout`, `\special`, `\savepos`) call back into the engine through the `ShipoutExtensionDelegate` interface. I worry that that choice might be me being too rigid about what I think the cmake structure should be rather than how the code should be organized...

## Main pieces

* `PageBuilder`: Coordinates page breaking as items move from the "contribution list" onto the current page, handles vertical box splitting, and drives page commitment / shipout.
* `PageCommitter`: Commits a chosen page break by updating marks and `\outputpenalty`, splitting and packing insertions, pruning the main vertical list, packaging `\box255`, and firing the `\output` routine. This abstraction exists so that we can do Knuth-Plass-style dynamic programming on the question of how to break a vertical lists into pages.
* `Shipout` and `PageEmitter`: Walk a shipped-out box tree (including e-TeX right-to-left visual reflection via `rtl_reflector`) and emit a `IR::Page`.
* `ShipoutExtensionDelegate`: The abstract callback interface implemented by `EngineShipoutDelegate` in [`engine/`](../engine/README.md) so shipout can execute deferred file writes and specials without circular dependencies.

## Relation to other subsystems

* **Primary subsystem:** Owned by `TeXEngineState` in [`engine/`](../engine/README.md) and invoked as vertical material is contributed (by `Executor`, [`compositors/`](../compositors/README.md), and [`formula/`](../formula/README.md)).
* **Building blocks:** Operates on [`state/`](../state/README.md) (`PageState`, `TeXMemory`, `SemanticNest`, `ScopedStateRegistry`), [`nodes/`](../nodes/README.md), and [`packaging/`](../packaging/README.md).
* **Additional connections:** Emits `IR::Page` snapshots and sends them to the `OutputDriver`; reads font metrics from [`foundry/`](../foundry/README.md) and structure state from [`tagging/`](../tagging/README.md); executes deferred `\write` streams via `EngineShipoutDelegate` (and [`registry/`](../registry/README.md)); and reports `\tracingpages` and shipout progress to [`diagnostics/`](../diagnostics/README.md).

## What's with the name?

Don't worry: I know "impositor" isn't a real word.
