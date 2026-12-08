# Native OpenType math subsystem

TeX82 math rendering was designed around an 8-bit character model and a limit of 16 font families. In that architecture, each font family corresponded to distinct `.tfm` font files containing up to 256 glyphs (`cmr10` for roman letters and operators, `cmex10` for large / extensible symbols, `msam10` for AMS symbols, etc etc). Math style changes (like `\mathcal{O}`) operated by switching the `\fam` and hence pointing the engine to a glyph in a different font file.

In contrast to math spread across many legacy font files, current typesetting has converged on the OpenType Math format. In this format all math glyphs (thousands of symbols, delimiters, variants, etc) are consolidated into a single font file. Stylistic variants of glyphs (blackboard bold, sans-serif, script, etc) sit in dedicated codepoint ranges in the Unicode SMP 1 (`U+1D400` - `U+1D7FF`) along with a handful of legacy holes in the basic multilingual plane. This document is my attempt to describe how nematex handles this different model of math typesetting (while also, of course, maintaining the legacy font paths).

## Goals

My goal was to fully support otf math without using the (amazing) `unicode-math` package. In XeTeX and LuaTeX, briding the LaTeX NFSS with OTF math required this massive macro package in order to redefine thousands of characters as active tokens or macros. We'll try to solve this at the engine level. 

The idea: we'll map the idea of "math families" to "math alphabets," with the actual shift from character to codepoint only happening when we convert the math char into a physical box. In order to eventually support unicode input, I've made the choice to have *any* input character (ascii, an SMP1 codepoint) mapped to its base character and then remapped using the requested style (see "bidirectional canonicalization" below). I want to set things up so that classical NFSS command (`\mathbf`, etc) and their `unicode-math` aliases (`\symbf`, etc) will work out of the box.

## Subsystem architecture

The OpenType math subsystem spans four core modules across the codebase:

### `src/formula/math_alphabets.h` / `.cpp`

Defines the `MathAlphabet` enum and provides pure functions:
- `to_base_char(cp)`: maps an input codepoint back to its base character.
- `apply_math_alphabet(cp, alphabet)`: maps base characters to their styled OpenType math counterparts.

### `src/foundry/fontManager.h` / `.cpp`

Manages font family dispatching and classification. Important elements:
- `MathFamilyKind`: an enum specifying whether a family is a `VirtualAlphabet` or an `ExternalFont` (external fonts, like putting a text font inside a formula)
- `MathFamilyConfig`: struct storing `{ MathFamilyKind kind, MathAlphabet alphabet }`.
- `math_family_configs`: an array of 64 family configuration slots... of which we currently use 13, and provide a primitive to use more.

### `src/formula/mathlist.cpp`

Integrates virtual family dispatching into the `MathListBuilder::load_character_metrics` function... for legacy fonts, we still do the Knuthian thing, but for OTF math fonts we check if we are working with a `VirtualAlphabet` or an `ExternalFont`. For the external fonts, we just retain the codepoint and load metrics from the external font; for a virtual alphabet we use the `apply_math_alphabet` function to loads metric from the primary OpenType math font (`latinmodern-math.otf`) scaled to the active math size (`Text`, `Script`, or `ScriptScript`).

### `src/state/scoped_state_registry.cpp`

The eqtb provides automatic sparse defaults in it's `get_sparse_default` function.  Letters and marks go to C7F1 (variable for italic math alphabet); binary operators, relations, fences, and punctuation go to F0 in their standard math classes, and delimiter codes are properly set up.

## Various concepts

### Bidirectional canonicalization

The core idea for handling math characters cleanly is bidirectional canonicalization. The goal is simple: no matter how a character enters the engine (whether as plain ASCII, a direct UTF-8 character, a legacy basic multilingual plane hole, or a pre-styled Plane 1 codepoint) I want it to pass through the engine in the same way. The two functions listed above achieve this.

The first function, `to_base_char`, inspects an incoming codepoint and collapses any styled character back to its neutral, unstyled base representation. For example, whether we see a bold Latin $A$, an italic $A$, a sans-serif $A$, or a blackboard bold $\mathbb{A}$, we collapse it back to the ASCII value 65. We can't be overzealous (in plane 1 there are holes, some historic equivalents exist in the BMP block, things like Fraktur $\Re$ are symbols and not letters, etc). The only BMP hole that genuinely represents an alphanumeric letter is the Planck constant $h$ (`U+210E`), which Unicode deliberately left unassigned at `U+1D455` to reserve for italic small $h$.

Once a character is reduced to its canonical base, `apply_math_alphabet` takes that base character and maps it into the target OpenType math block. If the input is an ordinary letter, it projects it into the requested style: bold, italic, script, fraktur, blackboard bold, sans-serif, or monospace. Digits only shift when the requested style actually exists in Unicode (such as bold, double-struck, sans-serif, or monospace), falling back to standard upright digits otherwise. For Greek characters, default math mode preserves the classical TeX convention where lowercase Greek is italic and uppercase Greek is upright, while explicit alphabet commands like `\mathbf` bold both cases.

I'm sure there are bugs to be worked out.

### Virtual alphabets vs external fonts

The virtual alphabet and external font split is designed to deal with the practical headache of dealing with families that aren't part ofthe primary opentype math font. When the engine evaluates a family font, it checks whether that font has OpenType math constants via HarfBuzz. If it does (or if it is null), it is treated as a virtual alphabet that routes back to the primary math font (`latinmodern-math.otf`) using `apply_math_alphabet`. If it does not have math constants, we know it is an external text font. In that case, we bypass alphabet transformation entirely, leave the codepoint in its base ASCII range, and let the external font handle text metrics and ligatures as usual.

To give formats and packages explicit control over this, we expose a `\Umathfamilyconfig` primitive. This lets a format assign any family slot to either an internal virtual alphabet (bold, fraktur, script, etc.) or declare it as an external font.

#### Note: math alphabets vs. NFSS text fonts

If I understand the ecosystem correctly, in LaTeX's `unicode-math.sty`, macros like `\mathbf`/`\mathit`/`\mathrm` switch to *text* fonts and reserve `\symbf`/`\symit`/etc for the OpenType math font's SMP blocks. While I could do this, I think it is semantically more correct (?)  to default all math alphabets directly to Unicode SMP Mathematical Alphanumeric Symbols (`U+1D400`–`U+1D7FF`) within the primary OpenType math font. 

In the future, we could change this or, perhaps, provide a NFSS compatibility hook (e.g., by wiring up `fontmath.cfg` to allow `\mathbf` to route through a `MathAlphabet::ExternalFont`

### Class 7 variable mechanics

In TeX, characters assigned to Class 7 automatically adopt the family currently stored in `\fam`, provided `\fam` is non-negative. In our default setup, Latin letters are assigned to Family 1, which is configured as `MathAlphabet::Default` (mapping letters to math italic). Digits are assigned to Family 0, which is configured as `MathAlphabet::Upright` (keeping them upright). When someone writes `\mathbf{x}`, LaTeX NFSS sets `\fam` to 4. Because both letters and digits are Class 7, they both inherit Family 4. Family 4 is configured as `MathAlphabet::Bold`, so both the letter $x$ and any digits shift to their corresponding bold SMP codepoints in the primary math font without any macro token rewriting.

### Direct UTF-8 input and sparse defaults

Another goal was to support direct UTF-8 math input, so typing `$α + β ≤ γ$` works out of the box without needing macro packages. We haven't yet let the scanner read generic UTF-8 symbols, but when we do this should be nice.

Normally, an engine requires thousands of lines of `\Umathcode` definitions to map every Unicode character. Because NemaTeX stores the equivalents table in a sparse, paged data structure, we can handle this much more pragmatically inside `get_sparse_default`. When an unconfigured character above 128 is encountered in math mode, we query its Unicode general category through HarfBuzz.

If the codepoint is a letter or mark, we default it to Class 7 in Family 1, ensuring that a raw UTF-8 $\alpha$ naturally typesets in math italic. If it is a mathematical symbol, we inspect its codepoint to classify it into standard TeX classes: large operators like summation and integrals become Class 1 (`mathop`), binary operators like $\pm$ and $\times$ become Class 2 (`mathbin`), and relations like $\le$ and $\approx$ become Class 3 (`mathrel`). For opening and closing fences like angle brackets or floor brackets, we set up opening and closing classes along with delimiter codes.

### Misc: Primes  and format setup

In classical LaTeX, the prime symbol is an active character that runs a recursive macro loop (`\prim@s`). OpenType math fonts, however, provide dedicated composite glyphs for single, double, triple, and quadruple primes (`U+2032` through `U+2057`). Relying on adjacent single primes looks clumsy because modern math fonts rarely include the kerning pairs to tuck them together properly. In our format setup, active prime peeks ahead at subsequent primes and coalesces them into the single appropriate OpenType glyph. Because lookahead tokens in the input buffer arrive with catcode 12, the macro definition compares against an explicit catcode 12 prime. I think this is correct, but need to revisit it at some point

Finally, to get this to work in LaTeX we provide a `tulmm.fd` and `fontmath.cfg`. We declare Latin Modern Math as the default font family under the `TU` encoding, adding silent shape substitutions for bold and italic shapes so NFSS sets the family cleanly without spitting warnings. We pre-populate our symbol codes, define radicals through `\Uradical`, set up standard alphabets, and alias modern `unicode-math` names like `\symbf` and `\symcal` to their classical equivalents. The end result: by-default OTF math without the macro overhead.
