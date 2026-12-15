# State

This directory takes care of the memory and runtime state of the engine. This includes node storage, token lists, the control-sequence hash table, the string pool, the table of equivalents, the group save stack, and the active mode stack.

Each of the major concepts here map directly onto TeX82's data structures, but we have updated, rearranged, and/or reimagined many of the details. Each major kind of data gets an organization that I think is suited to its particular access patterns, while preserving all of TeX's scoping semantics. 

## Main pieces

* `TeXMemory`: Allocates and stores nodes using size-segregated pools of `memory_words`s that can be indexed by `NodePtr` handles (accessed through views from [`nodes/`](../nodes/README.md)).
* `TokenStore`: Stores token sequences (macro bodies, `\toks` registers, mark text) in contiguous memory arenas rather than as a linked list. It splits storage between a "static" arena (for macro bodies defined in a format file, for instance) and a "dynamic" arena (for things that happen at runtime).
* `ScopedStateRegistry`: This class manages TeX's "table of equivalents" (`eqtb`), which is a structure mapping control sequences, registers, parameters, and character codes ("catcodes", mathcodes, etc) to their current values. We use a sparse `PagedArray` structure so that we can cover the entire unicode codepoint range without needing massive contiguous allocations. See [docs/eqtb_extensions.md](../../docs/eqtb_extensions.md) for beyond-TeX82 parameters and registers. 
* `SaveStack`: Works together with the `ScopedStateRegistry` to undo local assignments when a `{ ... } ` group closes.
* `HashTable` and `StringPool`: The string pool stores... strings, and the hash table maps the names of control sequences to slots in the `eqtb`. Both separate read-only format data from runtime additions.
* `SemanticNest`: The semantic nest tracks the stack of active typesetting modes (vertical, horizontal, math, and restricted variants) along with the in-progress node list and auxiliary state at each nesting level.
* `PageState`, `PackagingState`, and `EnvironmentState`: Structures that hold page-builder progress and recent box-packing diagnostics/badness. The "environment" here holds things like timers and seeded PRNGs. 
* `format_patches`: We have a bizarre (but I think correct) system of monkey patching the macros that are defined in files that generate `.fmt` files to use faster native operations that the engine implements. For instance, we have a native system for parsing and evaluation floating point operations, so if `latex.fmt` is being build we intercept `fp_eval:n` and replace it with a call to our native system. For now: "macro monkey patch" -> "macaque-ro patch". I've tried to target just a handful of high-traffic, slow LaTeX format macros.

## Relation to other subsystems

* **Primary subsystem:** Owned by `TeXEngineState` in [`engine/`](../engine/README.md), which wires these objects together and serializes them in and out of `.fmt` files (and preamble checkpoints; see [docs/design/format_checkpointing.md](../../docs/design/format_checkpointing.md)).
* **Building blocks:** Built on the primitive types from [`common/`](../common/README.md), the node views in [`nodes/`](../nodes/README.md), and serialization helpers from [`utility/`](../utility/README.md).
* **Additional connections:** Essentially every part of the engine reads or mutates state here.
