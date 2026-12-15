# Nodes

"Nodes" are the fundamental building block / memory representation in TeX. Tokens, glyphs, rules, kerns, glue, penalties, discretionaries, whatsits, math noads -- all represented as one or more "memory words".

In TeX82, all nodes live in the same array of fixed-size memory words, and the information is accessed through a web of macros that pack the different information each node needs into different bits in a set of memory words. We have kept the essence of TeX's `memory_word` storage model (with the memory words owned by `TeXMemory` in [`state/`](../state/README.md)), but we have replaced the untyped macro-based accessing of information with c++ view facades. Each typed view wraps a pointer into a node's `memory_word` slice in the `TeXMemory`, and provides named accessors (which, in turn, are provided by bit-field descriptors). This makes each node's layout in memory explicit (and flexible!), while also avoiding virtual overhead.

## Main pieces

* `node_views.h`: Defines the "`NodeView`" hierarchy (`BoxNodeView`, `GlyphNodeView`, `RuleNodeView`, etc), which provides named access to node payloads.
* `noad_views.h`: Like the `node_views`, provides views for math noads (`MathFieldView`, `NoadView`, `FractionNoadView`, etc.) used by [`formula/`](../formula/README.md) to represent nuclei, scripts, accents, radicals, and delimiters.
* `node_organization.h`: The enums and classifications for node types, whatsit subtypes, glue roles, box flags, etc. 
* `memory_layout.h`: Defines a `DEFINE_FIELD_ACCESSORS` mechanism (used by the above), which can map typed fields to specific (a) word indices, (b) bit offsets, and (c) bit widths inside a `memory_word` array.
* `glue.h`: Types and math for TeX's stretchable glue (`GlueDimension` with normal, `fil`, `fill`, and `filll` orders of infinity) along with Knuth's badness calculation for measuring how poorly a box had to stretch or shrink.

Node lists are the lingua franca of TeX, so this directory is used by basically every typesetting subsystem.
