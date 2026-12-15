# Compositors

Box and list construction in this TeX project has been split across two directories: `compositors/` has the stateful workflows, whereas [`packaging/`](../packaging/README.md) handles stateless workflows. 

In more detail, this directory handles things that turn incoming TeX tokens and primitives into layout structures. This includes paragraphs, explicitly boxes (like `\hbox`, `\vbox`, `\vtop` and `\vsplit`), and alignments. The seemingly similar  task of typesetting math has a very different flow (from token streams to an `mlist` AST and back to a horizontal list), and lives in [`formula/`](../formula/README.md).

## Main pieces

* `ParagraphBuilder`: Handles starting and ending paragraphs (entering and leaving horizontal mode, indentation, horizontal glue, kerns, penalties, and discretionaries) and hands completed horizontal lists off to [`galley/`](../galley/README.md) for line breaking and [`impositor/`](../impositor/README.md) for page building. Inserts "weak" paragraph tagging requests when building accessible semantic structure.
* `BoxBuilder`: Manages TeX's box constructions (`\hbox`, `\vbox`, `\vtop`), box register assignments, unboxing, rule specifications, leaders, and vertical splitting (`\vsplit`).
* `AlignmentBuilder`: Implements `\halign` and `\valign` tables and display alignments, including preamble parsing, row and cell state, spanning columns, and table-level accessibility tagging. I've always found the alignment part of TeX pretty gnarly.

## Relation to other subsystems

* **Primary subsystem:** Owned by `TeXEngineState` in [`engine/`](../engine/README.md), where `Executor` routes paragraph, box, and alignment commands into the three builders. They call directly into [`scanner/`](../scanner/README.md) whenever a command needs to parse box dimensions, rules, or alignment preambles.
* **Building blocks:** Operates on [`state/`](../state/README.md) (`TeXMemory`, `SemanticNest`, `ScopedStateRegistry`, `PackagingState`, `TokenStore`) using node views from [`nodes/`](../nodes/README.md).
* **Additional connections:** Delegates box packing and multi-column span solving to [`packaging/`](../packaging/README.md), sends completed paragraphs to [`galley/`](../galley/README.md) (and [`hyphenation/`](../hyphenation/README.md)), triggers page building in [`impositor/`](../impositor/README.md), queries font metrics from [`foundry/`](../foundry/README.md), records paragraph and table structure through [`tagging/`](../tagging/README.md), and reports errors to [`diagnostics/`](../diagnostics/README.md).
