# Registry

This directory manages external files and non-TeX resources involved in a compilation run. This includes images and external PDF assets, records of opened source files, and TeX's text output streams; keeping these together separates external I/O and asset lifecycle management from typesetting.

## Main pieces

* `AssetManager`: Tracks external assets (PNG, JPEG, imported PDF pages, etc.) referenced by document primitives. Because typesetting only needs an asset's bounding box while the back-end needs the compressed pixel or stream data, `AssetManager` deduplicates assets, supplies layout metrics, and can decode or compress payloads asynchronously on a `ThreadPool` from [`utility/`](../utility/README.md) while typesetting continues.
* `FileRegistry`: Records source files opened during a run (mapping TeX `str_number` handles to requested names and resolved paths)... used for diagnostics and format checkpointing.
* `WriteStreamManager`: Manages TeX's `\openout`, `\write`, and `\closeout` output streams for auxiliary files like `.aux` and `.toc`.

`TeXEngineState` in [`engine/`](../engine/README.md) owns all three registries. The [`scanner/`](../scanner/README.md) and [`engine/`](../engine/README.md) work together to  register files and assets during execution, [`impositor/`](../impositor/README.md) flushes deferred `\write` whatsits through `WriteStreamManager` at shipout, and [`press/`](../press/README.md) resolves asset payloads from `AssetManager` when embedding images and external files.
