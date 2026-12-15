# Hyphenation

This directory implements Frank Liang's pattern-based hyphenation algorithm and word reconstitution. When line breaking in [`galley/`](../galley/README.md) cannot break a paragraph nicely on the first pass, it invokes the hyphenator to locate possible break points within words, rewriting those words into node sequences containing discretionary hyphenation breaks (`disc_node`). Because hyphenation can split ligatures or alter kerning, this is pretty fussy; we support both legacy `.tfm` fonts (where we follow Knuth's ligature/kern reconstruction rules) and OpenType fonts (where we re-shape through HarfBuzz).

## Main pieces

* `Trie`: Compiles and packs the hyphenation patterns into a trie supporting ASCII (as a fast path) and Unicode patterns.
* `LiangHyphenator`: An orchestrator, which holds both the pattern trie and per-language exception dictionaries. It scans candidate words from a horizontal list, computes break masks, and dispatches to the appropriate "reconstituter".
* `LegacyWordReconstituter` and `OTFWordReconstituter`: In charge of rebuilding a hyphenated word into glyph, kern, and discretionary nodes, for `.tfm` fonts and OpenType fonts respectively.

## Relation to other subsystems

* **Primary subsystem:** Owned by the `TeXEngineState` in [`engine/`](../engine/README.md) (which loads `\patterns` and `\hyphenation` exceptions and serializes the trie into `.fmt` files) and called by the `LineBreaker` in [`galley/`](../galley/README.md) during multi-pass line breaking.
* **Building blocks:** Operates on node lists in [`state/`](../state/README.md) (`TeXMemory`, `ScopedStateRegistry`) using views from [`nodes/`](../nodes/README.md).
* **Additional connections:** Queries font metrics, ligature/kern tables, and HarfBuzz shaping through `FontStore` in [`foundry/`](../foundry/README.md), and emits overflow or font diagnostics through [`diagnostics/`](../diagnostics/README.md).
