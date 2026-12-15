# Common

This directory holds header-only definitions that nearly every other module in the engine depends on: fundamental types, shared enums, engine-wide constants, and the table of TeX primitives. Because this is the bottom layer of the dependency graph, it mostly defines data shapes and compile-time tables rather than behavior. For the list of non-TeX82 primitives defined here, see [docs/primitives.md](../../docs/primitives.md).

## Main pieces

* `primitive_types.h` and `nodeptr.h`: The core low-level types carried over and adapted from TeX82. This includes `memory_word` (the 64-bit storage unit underlying TeX's node memory), `scaled` (16.16 fixed-point dimensions, where 1pt = 65536 scaled points), and strongly typed handles like `NodePtr` and `TokenListID` that replace raw integer pointers.
* `primitives.h` and `primitives_table.h`: Uses an x-macro database to establish TeX primitives and built-in string pool entries.
* `constants.h`, `enums.h`, and `math_constants.h`: Shared limits, engine banners, mode/scanner/conditional enums, and math style definitions used across the front-end, middle-end, and back-end.
* `geometry.h`, `color_types.h`, and `asset_types.h`: Lightweight value types (`Rect`, `BoxDimension`, `ColorData`, `AssetType`) shared across layout, [`registry/`](../registry/README.md), [`ir/`](../ir/README.md), and [`press/`](../press/README.md).
