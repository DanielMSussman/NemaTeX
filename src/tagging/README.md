# Tagging

This directory manages the logical document structure tree (paragraphs, headings, lists, tables, MathML formulas, links, and artifacts) needed to produce accessible, tagged PDF 2.0 documents (eventually, also, structured HTML). This is deeply inspired by the latex tagging project.

Building a valid accessibility tree inside a TeX engine is tricky because TeX layouts are routinely built out of reading order (floating inserts, running headers, saved boxes), and user macros may open or close tags in ways that violate PDF 2.0 containment rules. We take the approach of having the engine have a `TaggingContext` that runs a schema-aware transition engine (similar in spirit to HTML5 tree construction). It automatically closes / inserts intermediate elements to keep nesting valid, while supporting suspended and detached box contexts for out-of-order boxes.

## Main pieces

* `TaggingContext`: Owns the logical structure tree, the active parent stack, suspended/box contexts, element attributes (such as `ActualText` and element IDs), and the schema-aware transition engine that emits `TagAction` records (`BeginContent` / `EndContent`).
* `tagging_schema` and `tags`: Defines the supported PDF 2.0 and MathML tags, tag categories, and parent-child containment rules (`TagSchema`).

## Relation to other subsystems

* **Primary subsystem:** Owned via a shared pointer on `TeXEngineState` in [`engine/`](../engine/README.md) and shared with the active `OutputDriver` in [`press/`](../press/README.md).
* **Additional connections:** Driven during typesetting by `Executor` (for explicit tagging primitives), [`compositors/`](../compositors/README.md) (paragraphs, boxes, and tables), [`formula/`](../formula/README.md) (MathML structure emitted during `mlist-to-hlist`), and [`packaging/`](../packaging/README.md) (wrapping packaged lists and artifacts)... The idea, of course, being that there are only a few places where TeX knows about the semantics needed for tagging; once we've got boxes with nodes it's usually too late. Tagging markers travel through [`nodes/`](../nodes/README.md) and [`ir/`](../ir/README.md) via [`impositor/`](../impositor/README.md) at shipout and are assembled into the final PDF structure tree by `PDFStructureManager` in [`press/`](../press/README.md).
