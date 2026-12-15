# Galley

This directory is where the engine turns a single horizontal list (representing a paragraph) into a stack of justified horizontal line boxes.

We have substantially changed how this works v/v TeX82. Classically, this part of the program (walking the nodes, hyphenating words, running the Knuth-Plass algorithm) is tangled together in a big streaming loop.
Instead, we have a `LineBreaker` that orchestrates a multi-pass workflow: building a flat vector of pre-extracted break candidates, sending it to a non-streaming version of the dynamic programming solver (preserving the usual "pretolerance" / "hyphenation-plus-tolerance" / "emergency stretch" passes), and then emitting any recorded diagnostic events (in the order that maintains trip-test compliance... getting that right took some thought.). When the optimal breaks are chosen, the `LineBreaker` can pack finished lines into the [`ir/`](../ir/README.md)'s (`LineStore`), a little optimization that avoids node allocations for lines (unless a TeX macro explicitly tries to unpack it, after which we lazily reconstruct things).

## Main pieces

* `LineBreaker`: Orchestrates the multi-pass line-breaking pipeline: extracting candidate break points, triggering [`hyphenation/`](../hyphenation/README.md) when the first pass fails, slicing the list at the chosen breaks, and packaging the resulting lines.
* `KnuthPlassOptimizer`: A (non-streaming) dynamic programming solver that evaluates a span of break candidates and finds the globally optimal break sequence which minimizes demerits (badness, penalties, fitness-class transitions, and looseness).

## Relation to other subsystems

* **Primary subsystem:** Owned by `TeXEngineState` in [`engine/`](../engine/README.md) and invoked by `ParagraphBuilder` in [`compositors/`](../compositors/README.md) whenever a paragraph finishes (and by `MathListBuilder` in [`formula/`](../formula/README.md) for breaking lines preceding a display equation... this is a little entanglement I mean to clean up some day).
* **Building blocks:** Walks node lists in [`state/`](../state/README.md) (`TeXMemory`, `ScopedStateRegistry`, `SemanticNest`) using views from [`nodes/`](../nodes/README.md), and queries glyph widths from [`foundry/`](../foundry/README.md).
* **Additional connections:** Calls [`hyphenation/`](../hyphenation/README.md) on demand for hyphenation passes, delegates line-box packing (including [`ir/`](../ir/README.md) emission) to [`packaging/`](../packaging/README.md), and emits `\tracingparagraphs` traces and overfull/underfull warnings through [`diagnostics/`](../diagnostics/README.md).

## What's up with the directory name?

For now this feels like a stretch... a "galley" is supposed to be a continuous column of typeset lines that will later be cut into pages. But we plan to apply the Knuth-Plass approach to pagebreaking, so consider the name a bit aspirational.
