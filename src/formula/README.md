# Formula

This directory contains the math typesetting system (as opposed to the [`math/`](../math/README.md) directory, which is where arithmetic lives).

Why does this subsystem live in a different directory than the paragraph and box building of [`compositors/`](../compositors/README.md)? Because TeX handles math as a genuinely different task. When inside math mode, TeX builds an intermediate linked list of abstract math structures called "noads" (a Knuthian portmanteau for "math nodes"). These are things like ordinary symbols, accents, delimiters, operators (etc), all of which hold a nucleus (and potentially optional super/sub scripts). TeX builds an AST of these noads (the "`mlist`"), and when the formula closes the engine runs `mlist-to-hlist`, a pass that turns the math list into ordinary horizontal and vertical boxes. This function is where we still have semantic information about the math AST, so it's where we also handle math tagging.

In addition to support for accessibility (e.g., emitting MathML when accessible PDF tagging is on), we also diverge from TeX82 in terms of font support. Classical TeX draws on up to 16 separate `.tfm` font families; we keep that legacy capacity, while also supporting modern OpenType math fonts. See [docs/design/otf_math.md](../../docs/design/otf_math.md) for more details about semantic handling of modern math fonts.

## Main pieces

* `MathListBuilder`: The core of the formula subsystem, handling the orchestration of the entire process.
* `MathParameters`: An interface for querying formula-related parameters (script shifts, fraction gaps, axis height, radical clearances, and so on). It shields the `MathListBuilder` from caring whether a formula is being arranged using Knuth's legacy symbol/extension `\fontdimen` rules or using an OpenType `MATH` table.
* `math_alphabets`: Codepoint-mapping helpers that normalize incoming ASCII or Unicode characters and project them into styled Unicode math blocks (bold, blackboard bold, script, fraktur, etc.). This lets a system of "virtual" math alphabets work from a single OpenType math font.
* `MathBox`: Box-assembly helpers for creating the vertical stacks math needs (e.g., fractions, overbars and underbars, stacked accents, subscript/superscript pairs, and large-operator limits).

## Relation to other subsystems

* **Primary subsystem:** From [`engine/`](../engine/README.md), `TeXEngineState` owns `MathListBuilder`, and the `Executor` routes math-mode tokens and primitives into it. When a math command needs to scan further input (like delimiters or codes), `MathListBuilder` calls out to the [`scanner/`](../scanner/README.md).
* **Building blocks:** Relies on [`nodes/`](../nodes/README.md) and [`state/`](../state/README.md). Noads live in `TeXMemory` using views defined in `nodes/`. Math families, math codes, and the mode stack come from `ScopedStateRegistry` and `SemanticNest`.
* **Additional connections:** From the [`foundry/`](../foundry/README.md), `TeXFontManager` and `FontStore` can supply either legacy metrics or OpenType math constants, as well as the virtual-alphabet vs. external-font family configuration.

`MathBox` and `MathListBuilder` use [`packaging/`](../packaging/README.md) to do the actual box packing, and record MathML structure through [`tagging/`](../tagging/README.md). 
Additionally, since display equations pause and then resume surrounding prose, the `MathListBuilder` talks to [`galley/`](../galley/README.md) (and [`hyphenation/`](../hyphenation/README.md)). It also talks to the [`impositor/`](../impositor/README.md) to handle page building around the display equation.

## What's with the directory name?

The TeXbook has a delightful little nugget: "... we are using $ as the math bracket in this manual, in accord with the plain TeX format defined in Appendix B, because mathematics is supposedly expensive."

Accordingly, I wanted to name this directory something related to penalty copy... but I also thought that would be inscrutable / confusing. For now, we'll just say "formula", and leave this note as a compromise.
