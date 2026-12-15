# Foundry

This directory handles all things font-related: loading font files, supplying glyph metrics, supplying  kerning/ligature data, shaping runs of text into glyphs, assembling stretchy math delimiters from font pieces, managing semantic typeface families, etc. 

TeX82 only worked with 8-bit `.tfm` ("TeX Font Metric") files, with each `\font` command pointing to a fixed size of a 256-glyph file. We have kept this legacy support (of course), although I have not done the work needed to, e.g., embed legacy fonts in generated `.html` files or do legacy font subsetting. We also also support OpenType, TrueType, and variable fonts by working through HarfBuzz, and introduce a semantic typeface model which acts as an alternative to the NFSS. See [docs/design/fonts.md](../../docs/design/fonts.md) and [docs/design/otf_math.md](../../docs/design/otf_math.md) for details.

## Main pieces

* `FontInterface`: An abstract interface representing a loaded font. The rest of the engine basically just needs to talk to this interface, without caring whether it is dealing with a legacy font or a modern font.
* `LegacyFont` and `OpenTypeFont` (and `NullFont`): These are the concrete font implementations that implement all of the details of the `FontInterface` for their respective kinds of font files. 
* `FontStore` and `TeXFontManager`: `FontStore` acts as the registry and cache of loaded fonts (while also handling format serialization and dealing with the `TypefaceRegistry`). `TeXFontManager` handles engine-level operations like `\font` loading, math family/scale resolution, text-run shaping, and extensible math delimiter assembly.
* `ClassicLigKernShaper`: Implements Knuth's ligature and kerning state machine for runs in a `LegacyFont`(HarfBuzz does the equivalent for an `OpenTypeFont`).
* `TypefaceRegistry`: A manager for our model of semantic typeface families, styles, weight/width/posture resolution, and OpenType feature presets. Again, see the design doc for details.
* `FontSubsetter`: Uses HarfBuzz to produce slimmed-down font streams containing only the glyphs that have been used in a document.

## Relation to other subsystems

* **Primary subsystem:** Owned by `TeXEngineState` in [`engine/`](../engine/README.md), which executes `\font` and semantic typeface primitives and serializes `FontStore` into `.fmt` files.
* **Building blocks:** Uses [`state/`](../state/README.md) (`TeXMemory`, `SemanticNest`, `ScopedStateRegistry`) and [`nodes/`](../nodes/README.md) when emitting shaped glyph runs, plus caches and serializers from [`utility/`](../utility/README.md).
* **Additional connections:** Queried across the entire middle-end and back-end. The [`compositors/`](../compositors/README.md) and [`engine/`](../engine/README.md) shape runs of text through the `TeXFontManager`; [`formula/`](../formula/README.md) queries math constants, virtual alphabets, and extensible delimiters; [`hyphenation/`](../hyphenation/README.md) uses font data to reconstitute hyphenated words; [`packaging/`](../packaging/README.md) and [`galley/`](../galley/README.md) read glyph dimensions; and [`press/`](../press/README.md) fetches embedding metadata and subsetted font streams directly from `FontStore`.
