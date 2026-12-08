# Semantic Font Selection

Knuth's font model is built around the `\font\cs = <tfm-file> at <dimen>` primitive, in which each control sequence defined this way refers to a font instance whose metrics are supplied by a TFM file, instantiated at a particular size. Selecting it updates the current-font reference (`cur_font_loc`) in the `eqtb`. This leaves semantic manipulation of fonts ("I \emph{need} to tell you...") to the macro layer, and means that the rich features that modern fonts expose need to be manipulated at a very low level.

Indeed, I think that a modern version of TeX ought to elevate the set of font primitives that exist, and I think that bridging between the existing "here's an integer identifying a font instance" and (a) families of OpenType fonts or (b) variable fonts is at least somewhat painful. From my admittedly limited understanding, the current landscape looks a bit like this:
1. LaTeX's `NFSS` and `NNFSS` encode things like `(encoding, family, series, shape, size)` as logical font identifiers, represented through macro-level naming conventions. These identifiers are resolved to specific fonts via control sequences.
2. The very cool `nfssext-cfr` extension provides a better vocabulary for manipulating font attributes: figures, weights, widths, shapes, swashes, etc etc, and combinations thereof. This is done in part through string manipulation of `NFSS` family, series, and shape codes, allowing individual attributes to be manipulated without necessarily affecting other atttributes. (It also, importantly, provides substantial compatibility machinery for the move from NFSS to NNFSS)
3. The `fontspec` package maps OpenType font configurations into a NFSS-compatible system. Rather than mutating a shared font instance in place, it handles different feature configurations by making use of distinct font instances and NFSS identifiers. This is a nice bridge between the rich feature model of otf fonts and the NFSS model.

An interesting feature of TeX's paragraph-processing model is that hyphenation generally happens at a `\par` token rather than as characters are scanned. The character / glyph nodes retain references to the font instance selected when those nodes were created. This means that if an implementation mutates an existing font instance's otf features in place, previosly created nodes referencing that font could be affected when the paragraph is later processed. This is a good reason for treating font instances as immutable, creating distinct instances for distinct feature configurations.

So, what exactly are we trying to do here? Rather than expose just TeX's bare `\font` primitive, we want to design a small set of new font-related primitives that will allow for semantic declaration of sets of modern fonts with various otf features and properties. We, of course, want to preserve the original `\font` primitive and let standard LaTeX NFSS (etc) continue working as is, and we also want to try to keep the lessons learned from NNFSS.

## Primitive design

Here is the basic set of primitives, all of which live in group 4 of `cmd_code` so that they work in assignment contexts, obey grouping semantics, etc (with the exception of the `\typefamilydeclare` primitive, which registers globally into the typeface table just like `\hyphenation` does).

1. `\typefamilydeclare {<FamilyName>} {<Key-Value Spec>}` parses `<Key-Value Spec>` (see the next section, and the examples below, for the "Key-Value Spec" to use), validates the referenced files in `FontStore`, inspects their variable axis ranges and static style metadata (`OS/2`, `STAT`, `head`), and registers an immutable family descriptor under `<FamilyName>`. As noted above, this is registered globally and serialized into fmt files by `\dump` and `\checkpointformat`.

2. `\typeselectfamily {<FamilyName>}` sets the active typeface family in `eqtb` without changing the current weight, width, posture, body size, style preset set, and feature/variation overrides.

3. `\typeweight {<WeightSpec>}` sets the active weight (`1..1000`, default `400`). It accepts named keywords (`thin=100`, `extralight=200`, `light=300`, `regular`/`normal=400`, `medium=500`, `semibold=600`, `bold=700`, `extrabold=800`, `black=900`), explicit integers (`1..1000`), signed deltas (`+200`, `-100`), and CSS relative steps (`bolder`, `lighter`).

4. `\typewidth {<WidthSpec>}` sets percentage width (`1..1000`, default `100`, optional `%` allowed). It accepts keywords (`ultracondensed=50`, `extracondensed=62`, `condensed=75`, `semicondensed=87`, `normal=100`, `semiexpanded=112`, `expanded=125`, `extraexpanded=150`, `ultraexpanded=200`), explicit percentages, or signed deltas (`+25`, `-15`).

5. `\typeposture {upright | italic | oblique | toggle}` sets the active posture. `toggle` switches `upright` to `italic`, and `italic` or `oblique` back to `upright`.

6. `\typestyle {<StyleList>}` updates a set of active stylistic presets (a `StyleSetId` in `eqtb`), allowing styles like `caps` and `swash` to compose nicely. Bare names or `+name` add to the set (`\typestyle{caps}`, `\typestyle{+swash}`), `-name` / `!name` removes a preset, `~name` or `toggle/name` flips it, and `normal` / `none` / `reset` clears the set back to empty (`0`). `caps` is pre-registered globally with `fallback = { +smcp }`, so `\typestyle{caps}` works out of the box.

7. `\typesize {<Dimen>}` sets the active body size using TeX's dimension scanner (this does not affect `\baselineskip`).

8. `\typebodysize {<SizeDimen>} {<LeadingSpec>}` sets the body size to `<SizeDimen>` and assigns `\baselineskip` at the same scope level. `<LeadingSpec>` accepts either a TeX dimension/glue (`13.5pt` or `13.5pt plus 0.5pt`, with `em` measured against the new `<SizeDimen>`) or a numerical line-spread factor (e.g., `\typebodysize{12pt}{1.25}` to set the body size to 12pt and `\baselineskip` to 15pt).

9. `\typefeature {<FeatureList>}` updates the OpenType feature and script/language configuration, working via [key-value](`docs/design/keyval.md`) system. A feature list with `+tag` or `tag=<int>` will enable that feature, `-tag` or `!tag` or `tag=0` will disable it, and `~tag` will toggle that tag's boolean state (as will `toggle/tag`). OpenType language/script tags can be set with `lang=<tag>` and `script=<tag>`, with `default/lang` and `default/script` dropping any user-declared overrides and using family/style defaults. A `reset` clears all user overrides and uses only defaults.

10. `\typevariation {<AxisList>}` updates explicit variable-font axis overrides left-to-right: `TAG=<float>` pins a 4-character OpenType axis (e.g., `wght=560` or `opsz=18`... the user is responsible for looking up the available axes for the font in question). One can get back to the font's `fvar` default via `default/TAG`, and `reset` again clears all user values.

### Key-Value spec for `\typefamilydeclare`

We use the [key-value](`docs/design/keyval.md`) internal system for parsing family declarations -- in brief, this is meant to be a minimal version of a key-value system that is compatible with (i.e., "steals the essential design of") `l3keyval` and provides a very small subset of the functionality in `l3keys`. Keep in mind that this system supports expl3-style suffixes (so, suffixes like `:V` or `:e:` modifiers work). Here is the plan:

1. Files and faces: `file = <filename>` uses the standard font-loading paths to find a single font file and declare it as a single-font family. `faces = {<file_or_spec>,... }` registers a list of files a declares it as a family. 

2. Explicit face descriptors: That spec could look like `face = { file = ..., weight = ..., width = ..., posture = ..., range = [<low>]..[<high>], style = <StyleOrList> }`. This allows one to override default font options, declare intervals for optiical sizing, or setting up specific-style parts of the family (e.g., `style = caps` or `style = { titling, caps }`).

3. Role shorthands: `upright`, `italic`, `oblique`, `bold`, `bolditalic`, and `boldoblique` accept either a bare filename or a braced sub-spec (`upright = { file = lmroman10-regular.otf, range = 9.5pt..11pt }`), seeding standard weight (`400` or `700`) and posture defaults before applying any sub-keys.

4. Optical calibration and scaling: `scale = <float>` multiplies `type_body_size` when instantiating the family's faces (this defaults to `1.0`, but is handy for doing things like x-height-matching a monospaced font without mutating the `type_body_size`). The semantic meaning of things like normal (default `400`), bold (default `700`), and normal width (default `100`) can be modified by 
`regularweight = <int>`, `boldweight = <int>`, and `defaultwidth = <int>`.  Automatic binding to `opsz` (default `true`) can be toggled with `opticalsize = true | false`.

5. Features, script/language, and spacing: `features = { ... }`, `script = <tag>`, and `language = <tag>` set family shaping default. Per-family hyphenation and inter-word glue is controlled by `hyphenchar = <int>` (or `hyphenate = false`, which sets the integer to `-1`) and `wordspace = { space = <factor>, stretch = <factor>, shrink = <factor>, extraspace = <factor> }`. For instance, on a monospace font one might set `hyphenate = false, wordspace = { stretch = 0, shrink = 0 }`.

6. Math companions: One can optionally bind OpenType math and "bold-math" companion faces with `math = <filename>` and `boldmath = <filename>`, so that the boldmath font will be used when  `active weight >= boldweight`.

7. Fallbacks: One defines a style preset with `style/<name> = { face = <optional file>, features = {...}, fallback = {...} }`. The `fallback = { <FamilyName>, ... }` part sets up an chain of potential fallbacks in case the primary family doesn't have a particular codepoint. If an existing `<FamilyName>` is declared, this allocates a new descriptor and updates `type_family_id` if that family is currently active.

### Introspection and diagnostics

Since (macro package) authors might want to inspect what is active, we provide a handful of queries:

1. Numeric and dimension queries: `\currenttypesize` is a `dimen_val` with a default of `10pt`, `\currenttypeweight` is an integer with a default of `400`, `\currenttypewidth` has a default of `100`, and `\currenttypeposture` has the mapping `0` = upright, `1` = italic, `2` = oblique.

2. String and conditional queries: `\currenttypefamily` and `\currenttypestyle` expanding to the active family name and comma-separated active style presets and `\iftypefeature {<tag>}` is true if `<tag>` is effectively enabled on the active font.

We additionally have a `\tracingtypefonts` tracing state which is off (`0`) by default; setting it to `1` logs  stuff to the `.log` file.

## Sample usage

Here's are a few examples of how the above primitives could be used (bypassing entirely the need to use `fontspec`, for instance). These should work with the latex format, or the plain format, etc -- they all just rely on the new engine-level primitives rather than any macro packages.

### Basic/standard usage

First, here's an example analogous to how one might use the `fontspec` package to set up serif, sans, and mono, families (along with semantic toggles for them). For illustrative purposes, we set up a 4-face serif family, a multi-weight sans family (calibrated so normal body text uses `400` and bold uses a "SemiBold" value of `600`), and a monospaced family with `scale = 0.925` (my rough guess for matching the x-height of StixTwo and JetBrainsMono without looking anything up), rigid interword spaces, and hyphenation disabled.

```tex
\typefamilydeclare{serif}{
  upright    = STIXTwoText-Regular.otf,
  italic     = STIXTwoText-Italic.otf,
  bold       = STIXTwoText-Bold.otf,
  bolditalic = STIXTwoText-BoldItalic.otf,
  features   = { +liga, +tlig, +onum }
}

\typefamilydeclare{sans}{
  faces      = {
    FiraSans-Regular.otf,
    FiraSans-Italic.otf,
    FiraSans-SemiBold.otf,
    FiraSans-Bold.otf,
    FiraSans-BoldItalic.otf
  },
  boldweight = 600,
  features   = { +liga, +tlig }
}

\typefamilydeclare{mono}{
  file      = JetBrainsMono-Regular.otf,
  scale     = 0.925,
  hyphenate = false,
  wordspace = { stretch = 0, shrink = 0 },
  features  = { -liga, -tlig }
}

% set the default family and size/leading
\typeselectfamily{serif}
\typebodysize{11pt}{13.5pt}

%LaTeX-like semantic toggles and switches
\def\emph#1{{\typeposture{toggle}#1}}
\def\textbf#1{{\typeweight{bold}#1}}
\def\strong#1{{\typeweight{bolder}#1}}
\def\textsc#1{{\typestyle{caps}#1}}
\def\sffamily{\typeselectfamily{sans}}
\def\ttfamily{\typeselectfamily{mono}}

\emph{Penicillin} {\ttfamily was discovered} in September 1928 by \emph{Scottish \emph{bacteriologist}} \textbf{Alexander \emph{Fleming} at \textsc{St. Mary's Hospital}} in \textsc{London}.
After {\sffamily\textbf{a vacation,} he noticed a dish contaminated with the mold had an area free of \emph{Staphylococcus} bacteria.}
```

### Optical masters, composable styles, localized shaping

A family like Latin Modern that has a multi-master optical set can declare explicit size ranges alongside dedicated drawn small-caps files, while a Renaissance family like EB Garamond can compose OpenType style presets (`\typestyle{caps, swash}`) alongside localized shaping (`lang=tr`). Here's an example:

```tex
\typefamilydeclare{lmr}{
  face = { file = lmroman6-regular.otf,  range = ..6.5pt },
  face = { file = lmroman8-regular.otf,  range = 6.5pt..9.5pt },
  face = { file = lmroman10-regular.otf, range = 9.5pt..11pt },
  face = { file = lmroman12-regular.otf, range = 11pt..15pt },
  face = { file = lmroman17-regular.otf, range = 15pt.. },
  face = { file = lmroman10-italic.otf,  posture = italic },
  face = { file = lmroman10-bold.otf,    weight = bold },
  face = { file = lmromancaps10-regular.otf, style = caps, posture = upright },
  face = { file = lmromancaps10-oblique.otf, style = caps, posture = oblique },
  style/caps = { fallback = { +smcp } }
}

\typefamilydeclare{garamond}{
  upright     = EBGaramond-VariableFont_wght.ttf,
  italic      = EBGaramond-Italic-VariableFont_wght.ttf,
  style/caps  = { fallback = { +smcp } },
  style/swash = { features = { +swsh, +dlig } }
}

{\typeselectfamily{garamond}\typeposture{italic}\typestyle{caps, swash}%
  De Crystallographia \& Symmetria Materiei\par
}

{\typeselectfamily{garamond}\typeposture{italic}\typestyle{swash}%
  Quod crystallographia et structura materiei docent.\par
}

{\typeselectfamily{serif}\typefeature{lang=tr}% lang=tr means that fizikte has no "fi" ligature
  Kristalografi ve fizikte kristal yapının simetrisi, öteleme ve dönme
  işlemlerinin yanı sıra yansıma düzlemleriyle
  de belirlenir.\par
}

{\typeselectfamily{garamond}%
  The morphology of a crystal is governed by its
  {\typefeature{+smcp}space group}, whose symmetry
  operations include translations, rotations, and
  reflections.\par
}

{\typeselectfamily{lmr}%
  {\typestyle{caps}Crystallographia: symmetry of the atomic lattice.}\par
  {\typesize{6pt}Crystallographia: symmetry of the atomic lattice.}\par
  {\typesize{9pt}Crystallographia: symmetry of the atomic lattice.}\par
  {\typesize{12pt}%
    Crystallographia: symmetry of the atomic lattice.\par
    {\typeposture{italic}Crystallographia: symmetry of the atomic lattice.}\par
    {\typeweight{bold}Crystallographia: symmetry of the atomic lattice.}\par
  }%
  {\typesize{17pt}Crystallographia: symmetry of the atomic lattice.}\par
}
```

### Variable fonts, optical sizing, and custom axes

Here's an example handling a multi-axis variable font (Google's Sans Flex). 

```tex
\typefamilydeclare{gsans}{
  file = {GoogleSansFlex-VariableFont_ROND,opsz,slnt,wdth,wght.ttf}
}

\typeselectfamily{gsans}
\typebodysize{10.5pt}{13pt}

\def\sectionheading#1{%
  \par\bigskip
  {\typebodysize{18pt}{1.2}\typeweight{650}\typevariation{ROND=50}#1\par}%
  \nobreak\smallskip\noindent
}

\sectionheading{Book review of E. Study's Geometrie der Dynamen}

These pages contain a
{\typevariation{wght=350, ROND=100}%
    kernel of sterling value concealed within an immense husk of almost
    \textbf{impenetrable material} % clears wght -> 700, keeps ROND=100
    which would prove trying to even the strongest intellectual teeth.%
}

```

## More design details

Note: I wrote this design doc before the implementation... that should explain any inconsistent use of tense. Now that the features are implemented, I'm tempted to delete all of these, but perhaps it's interesting to keep them as a record / a set of breadcrumbs to follow if I decided I need to change something.

### Scoped state and lazy resolution

The semantic coordinates, `family_id`, `weight`, `width`, `posture`, `style_set`, `feature_set`, `variation_set`, and  `body_size`, will live in a `EqtbRegion::TypeState` block next to the current `cur_font_loc` entries. Because four of these (`FamilyId`, `StyleSetId`, `FeatureOverrideId`, `VariationOverrideId`) store registry handles rather than user integers, we do not expose them as `assign_int` registers. Instead, mutations to them go through the `\type*` primitives and read access goes through the `\currenttype*` and `\iftypefeature` primitives. 

Mutating the slots will not in itself load or instantiate fonts. Doing something like  `\typeselectfamily{serif}\typeweight{bold}\typeposture{italic}\typebodysize{18pt}{22pt}` just writes the integers to the `eqtb`. Physical face resolution happens when `FontStore::resolve_active_text_font(eqtb)`  is called to actually shape characters / build space glue, etc. On the character-scanning path, `resolve_active_text_font` will just compares the semantic state against its cached state, so that most of the time there is no hashing, no heap manipulations, and no `SaveStack` side effects. 

### Face matching, family calibration, `scale`, and variable axes

Switching one axis leaves the others intact in `eqtb`, while per-family calibration (`regularweight`, `boldweight`, `defaultwidth`, `scale`) adapts those requests to each typeface at resolution time:

1. `scale` vs. `opsz`, `range`, and `em`: When a family declares `scale = s`, `scaled_size = round(type_body_size * s)` is the physical point size passed to face instantiation, optical `range` matching, and automatic `opsz` binding (since optical masters and `opsz` axes are designed for the rendered size on the page). Meanwhile, `type_body_size` in `eqtb` stays unscaled so switching from `mono` (e.g., `scale = 0.925`) back to `serif` restores the exact body size, and `1em` / `1ex` reflect the active font as usual in TeX.

2. Font matching and multi-style subsets: `match_face` filters for faces whose `style_set` is a maximal subset of the active `StyleSetId` (falling back to normal `style_set = 0` faces), then matches width, posture, weight, and optical size intervals.

3. Fixed-point coordinates: OpenType `fvar` coordinates are signed 16.16 fixed-point (`Fixed`), which nicely match TeX's fixed-point-math `scaled` dimensions. User floats are converted to to `int32_t` 16.16 values at parse time.

4. "Last intent wins": Setting `\typevariation{wght=540, GRAD=-25}` overrides `wght`, while a subsequent `\typeweight{bold}` removes *only* `wght` from the active variation override map (keeping `GRAD=-25`). Symmetrically, `\typewidth` clears `wdth`, `\typeposture` clears `ital` and `slnt`, and `\typesize` / `\typebodysize` clear `opsz`.

### Instance immutability, GPOS vs. shared metrics, and output embedding

`FontStore` and the output drivers have three notions / views of font data:

1. Shared raw geometry: `SharedOpenTypeMetrics` holds raw per-GID nominal advances, bounding boxes, and nominal `cmap` tables. Even when GPOS features (`+cpsp`, `+palt`, GPOS `+tnum`, kerning) alter shaped advances, sharing raw `hmtx` widths is both safe and required: `FoundryDetail::append_cluster_nodes` compares HarfBuzz's shaped `x_advance` against the nominal `hmtx` width and emits explicit `kern_node` deltas.

2. Shaping instances: Every distinct feature/script/language and variation combination gets its own immutable 16-bit `internal_font_number` (`65,536` slots, stored in `GlyphNodeView`'s 16-bit header field and `IR::SetGlyph`'s `{uint16_t font, glyph}` pair). Each instance owns its 7-slot `font_params` (`\fontdimen`) array.

3. Output font streams and `.fmt` portability: `PDFGenerator` keys embedded CIDFonts by `(PhysicalFaceId, EffectiveVariationSetId)`, pinning variable axes via `hb_subset_input_pin_axis_location` and merging used glyphs and `ToUnicode` maps across sizes and feature variants. HTML output keys `@font-face` rules by `PhysicalFaceId` alone, embedding one unpinned WOFF2 subset per font file and emitting `font-feature-settings` and `font-variation-settings` in CSS. Across `\dump`, `FontStore` serializes logical font filenames rather than machine-specific paths, re-resolving via `resolve_file_path` when `hb_face_t*` is materialized (`--auto-checkpoint`, by contrast, records resolved paths in `CheckpointManifest`). 

I'm not going to lie: fonts are complicated beasts.

### Legacy `\font` coexistence

When `type_family_id == 0`, the `resolve_active_text_font` function reduces to a simple branch returning `eqtb.cur_font()`, and using any standard `\font` selector resets `type_family_id=0` if it isn't already. This is my simple solution to have legacy and NFSS (etc) font systems continue to work as is, while allowing this alternate semantic system to sit next to it.
