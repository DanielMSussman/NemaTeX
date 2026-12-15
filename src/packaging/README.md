# Packaging

Box and list construction in this TeX project has been split across two directories: `packaging/` handles stateless workflows, whereas [`compositors/`](../compositors/README.md) handles the stateful building of paragraphs, boxes, tables, etc.

In more detail, this directory holds the stateless layout operations shared across the typesetting middle-end: packing horizontal and vertical node lists into sized boxes (`hpack` and `vpack`), managing vertical-list operations like interline glue, solving multi-column alignment spans, and wrapping node lists with accessibility tags. These operations are used by many other subsystems in the "middle end."

## Main pieces

* `BoxPacker`: Implements `hpack` and `vpack` (computing dimensions, stretch and shrink glue ratios, badness, and overfull/underfull diagnostics), along with `hpack_to_ir_line` for packing paragraph lines directly into IR storage.
* `vlist_operations`: Implements shared vertical-list helpers for appending boxes with `\baselineskip`/`\lineskip` interline glue, stripping top glue, handling discarded nodes, and updating mark registers.
* `SpanSolver`: Extracts out the constraint-solving logic need for alignment / table calculations. 
* `tagging_helpers`: Utilities for wrapping packaged node lists in accessibility tags or artifact markers when PDF tagging is enabled.

This directory contains service classes called by [`compositors/`](../compositors/README.md), [`formula/`](../formula/README.md), [`galley/`](../galley/README.md), and [`impositor/`](../impositor/README.md). They read and allocates nodes in [`state/`](../state/README.md) through [`nodes/`](../nodes/README.md), look up glyph metrics in [`foundry/`](../foundry/README.md), write packed lines into [`ir/`](../ir/README.md), coordinate structure nodes with [`tagging/`](../tagging/README.md), and report overfull/underfull boxes to [`diagnostics/`](../diagnostics/README.md).
