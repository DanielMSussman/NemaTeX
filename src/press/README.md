# Press

This directory is the back-end of the document processing pipeline. It is responsible for taking `IR::Page` snapshots from the [`impositor/`](../impositor/README.md) and turning them into output files.

TeX82 is fundamentally a single-threaded engine which serialized paged into `.dvi` files. This architecture was extended by pdfTeX with a bifurcated output backend (with `\shipout` following either dvi- or pdf-specific gymnastics, depending on the selected output mode). We separate the output format from the typesetting by using the `IR::Page` intermediate representation. Furthermore, the `OutputDriver` introduces an asynchronous execution layer: when a page is read to be typeset, the main thread fills an `IR::Page` and submits it; a background worker can then start rendering the page, and compressing streams while the engine continuous typesetting the next page (and, during document finalization, different workers can be simultaneously subsetting different fonts, or compressing images, etc etc).

## Main pieces

* `OutputDriver`: This is the interface for all of the backends. It hands synchronous vs asynchronous page processing, various metadata tasks, and parallel task submission. It can also do raw `IR::Page` dumps for testing and debugging.
* `NullGenerator`: A no-op driver that generates no physical output itself.
* `DVIGenerator`: A TeX82-compatible DVI writer, basically just used for trip/etrip verification and legacy DVI workflows.
* `PDFGenerator` (and the `pdf/` subdirectory): The backend that translates `IR::Page` commands into PDF (2.0) files. The PDF-specific machinery lives in `press/pdf/`, with helpers like:
    * `PDFTextBuffer`: In charge of batching consecutive glyphs into compact `TJ` text runs so output files stay smaller and faster to write.
    * `PDFSerializer`: In charge of the needed low-level PDF object numbering, and also of handling compressed object streams, cross-reference streams, and doing asynchronous stream compression.
    * `PDFXObjectManager`: In charge of de-duplicating and embedding images and external PDF XObjects fetched from the [`registry/`](../registry/README.md).
    * `PDFStructureManager`: In charge of constructing the PDF accessibility structure tree via deferred structural binding. It has to interleave marked content and structure elements sequentially as pages are walked so reading order matches the rendered stream. I think this is already hard enough to do with the whole engine at my fingertips -- the [LaTeX tagging project](https://latex3.github.io/tagging-project/) is heroic.
* `HTMLGeneratorBase`, `FixedHTMLGenerator`, and `HTMLTextBuffer`: Emits self-contained fixed-layout HTML/CSS pages with embedded fonts, links, and assets. A "semantic" (reflowing) html generator is planned.

## Relation to other subsystems

* **Primary subsystem:** Instantiated by the CLI (`nematex.cpp`) and attached to `TeXEngineState` in [`engine/`](../engine/README.md) and `PageBuilder` in [`impositor/`](../impositor/README.md).
* **Building blocks:** Consumes `IR::Page` snapshots from [`ir/`](../ir/README.md) and relies on concurrency and compression primitives (`SPSCWorker`, `ThreadPool`, deflate helpers) from [`utility/`](../utility/README.md).
* **Additional connections:** Reads font embedding info and subsetted font streams from `FontStore` in [`foundry/`](../foundry/README.md), fetches decoded images and external files from `AssetManager` in [`registry/`](../registry/README.md), queries document structure from `TaggingContext` in [`tagging/`](../tagging/README.md), and reports output errors through [`diagnostics/`](../diagnostics/README.md).
