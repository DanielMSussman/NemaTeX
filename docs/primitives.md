# new primitives

A brief list / summary of primitives we're adding beyond the tex82 set. Many have direct equivalents in pdftex or xe/luatex, etc.

## "Strict mode"

These primitives to different degrees embrace the "subset of a superset" idea.

- `\checkpointformat`: when coupled with a command-line flag, dumps a custom format file. Because we're doing this at the engine level, we can be more sophisticated than macro-based attempts at the same idea (see docs).

## Unsorted

- `\NemaTeXversion`: An integer query evaluating to the current version (0).  Exists, in principle, to be able to do things like `\ifdefined\NemaTeXversion`, etc
- `\NemaTeXrevision`: An expandable query that returns a string representing the current engine revision (e.g., the comical "0.7.8.9.10.11.13.14.15.16.[8]"). Exists, in principle, to be able to do things like `\ifdefined\NemaTeXrevision`, etc

## Tagging Primitives

- `\taggingactive`: An integer parameter that enables (non-zero) or disables (zero) the structural tagging engine's logic during typesetting.
- `\tagstructbegin {tag}`: Begins a new structural element in the document's logical structure tree with the specified tag name (e.g., "P", "H1"). Explicitly requested tags invoke the engines html5-style allowed-tag parsing (implicit parent healing, invalid tag rejection, etc).
- `\tagstructend`: Ends the current structural element, closing the most recently opened tag in the logical structure.
- `\tagproperty {key} {value}`: Associates a key-value attribute pair with the current structural element for accessibility and semantic metadata.
- `\tagmcartifact {type}`: Marks the beginning of a "marked content" artifact, signifying content that is not part of the logical structure (e.g., headers/footers).
- `\tagmcartifactend`: Marks the end of a marked content artifact.


## Floating-Point Arithmetic Primitives (`\floateval` and `\floatevald`)

We have two native IEEE 754 floating point evaluation primitives. See `docs/floating_point_math.md` for details.

- `\floateval {<expression>}`: An expandable primitive that evaluates `<expression>` with trigonometric functions expressed in radians.
- `\floatevald {<expression>}`: An expandable primitive that evaluates `<expression>` with trigonometric functions expressed in degrees (thanks, TikZ).

## Key-Value Primitives (`\key*`)

We have implemented a small number of key-value primitives. These are meant to be compatible with `l3keyval` and `l3keys`, but are not a complete reimplementation of all of `l3keys` in particular. See `docs/design/keyval.md` for more details.

- `\keyparse {<no-val code>} {<key-val code>} [value <cs> | expanded {<kvlist>} | {<kvlist>}]`: An expandable primitive that splits `<kvlist>` at top-level commas and `=` signs (catcode 12 or active catcode 13), trims surrounding spaces, strips at most one outer balanced `{...}` pair from each key and value, elides blank entries, and emits `<no-val code>{<key>}` or `<key-val code>{<key>}{<val>}`.

- `[\global]\keydefine {<module>} {<spec>}`: Defines keys under `<module>` in the `eqtb`. Supports property names (like `.default`, `.choices`, etc), along with some core `l3keys` aliases. Details in the design doc.
- `\keyset {<module>} [value <cs> | expanded {<kvlist>} | {<kvlist>}]`: A protected (unexpanded inside `\edef`/`\expanded`/`\write`) setter that evaluates `<kvlist>` against `<module>`. Supports hierarchical `/` paths and call-site `:n`, `:o`, `:V`, `:v`, and `:e` value-expansion modifiers.
- `\keysetknown {<module>} [value <cs> | expanded {<kvlist>} | {<kvlist>}] <target>`: Evaluates recognized keys in `<module>` and stores unrecognized entries as a comma-separated list into macro or `\toks` register `<target>`.

- `\ifkeyexist {<module>} {<key>}`: An expandable conditional that evaluates to true if `<module>/<key>` is defined.
- `\keyname` / `\keypath` / `\keychoice`: Expandable string queries returning the active key's leaf name, full `<module>/<key>` path, or active choice name.
- `\keychoiceint`: A read-only integer query returning the 1-based index of the active `.choices` selection (`0` when none is active).

## Output-driver-related primitives

### new primitives

So far, we have three new primitives not directly related to TeX82 or pdftex ones... First, there are scoped versions of the `\special` primitive: `\special` is self-closing, but sometimes we want to wrap content with specific open and close strings. (Note that, in principle, we could have build our tagging system on top of these primitives, but we opted for an alternate pattern. See below.). Then, there is an output injection primitive, which let's us transmit special instructions to the output driver at any point, and have the output driver use that information at the appropriate time (This is currently only used for the HTML output driver (to inject repeating css at specific points in the output, or javascript at the end).

- `\beginspecial {<tokens>}`: Emits a `SpecialOpen` node to the pageIR stream. Unlike `\special`, it acts as a block-level wrapper that groups subsequent content together.
- `\endspecial {<tokens>}`: Emits a `SpecialClose` node to the pageIR stream. Closes a block started by `\beginspecial`.
- `\outputinject <index> {<tokens>}`: Injects the unexpanded token list as a string into the output driver's "specific information" vector at the given index. Different output drivers could use this differently.

### primitives with existing parallels

The primitives here are all like the corresponding pdftex primitives in function, but renamed since they are not just for pdfs.

- `\pagewidth`: A dimension parameter that sets the width of the generated output page (maps directly to the media box width in PDF, and explicitly sets the inline style width in HTML).
- `\pageheight`: A dimension parameter that sets the height of the generated output page (maps directly to the media box height in PDF, and explicitly sets the inline style height in HTML).
- `\outputhorigin`: A dimension parameter that sets the horizontal origin for the page layout mapping (default is 1 inch).
- `\outputvorigin`: A dimension parameter that sets the vertical origin for the page layout mapping (default is 1 inch).
- `\outputcompresslevel`: An integer parameter controlling the output compression level (0-9). In PDF, this controls zlib stream compression; in HTML, 1 starts with font subsetting and some css inhernitance, and 9 enables the slowest minifications (and WOFF2).
- `\outputobjcompresslevel`: An integer parameter (currently a no-op) reserved for object stream compression level configuration.
- `\loadasset {path}`: Registers an external media file (e.g., PDF, PNG, JPG, MP4) and stores its assigned index in `\lastasset`.
- `\drawasset <index>`: References and places a previously registered asset in the current output page using its index.
- `\lastasset`: An integer parameter that stores the index of the most recently loaded media asset from a `\loadasset` command.
- `\savestate`: Saves the current output graphics state (e.g., emits the `q` operator in PDF).
- `\restorestate`: Restores the previously saved output graphics state (e.g., emits the `Q` operator in PDF).
- `\setmatrix {a b c d}`: Concatenates the current transformation matrix with the given values.
- `\annotation {dict}`: Injects a raw annotation dictionary into the output file.
- `\startlink attr {attr_dict} goto name {dest_name}` or `\startlink attr {attr_dict} action {action_dict}`: Begins a clickable hyperlink area that spans text and rules until `\endlink` is called.
- `\endlink`: Ends the current clickable link area.
- `\destination name {dest_name} <fit_type>`: Defines a named destination for links to target (e.g., `xyz`, `fit`, etc.).

## Color Primitives

- `\pushcolor R G B A`: Pushes a new RGB+Alpha color onto the active color stack. The color parameters must be given as integers in the range `0` to `255`. This state persists across pages and controls both text color and rule background colors.
- `\popcolor`: Pops the top color off the active color stack, restoring the previously active color.

## PDF Primitives -- subset of pdftex

- `\resettimer`: Uses `std::chrono::steady_clock::now()` to reset the engine's internal timer to the current time.
- `\elapsedtime`: A read-only integer that evaluates to the time elapsed since the last `\resettimer` command (or the start of the engine run), measured in scaled seconds (where 65536 = 1 second).

*Note: The following `\pdf...` primitives are preserved for legacy backward compatibility.
Internally, they are just aliases for the cross-output primitives documented above.*

- `\pdfximage {path}`: Alias for `\loadasset`.
- `\pdfrefximage <index>`: Alias for `\drawasset`.
- `\pdflastximage`: Alias for `\lastasset`.
- `\pdfhorigin`: Alias for `\outputhorigin`.
- `\pdfvorigin`: Alias for `\outputvorigin`.
- `\pdfcompresslevel`: Alias for `\outputcompresslevel`.
- `\pdfobjcompresslevel`: Alias for `\outputobjcompresslevel`.
- `\pdfsave`: Alias for `\savestate`.
- `\pdfrestore`: Alias for `\restorestate`.
- `\pdfsetmatrix {a b c d}`: Alias for `\setmatrix`.
- `\pdfannot {dict}`: Alias for `\annotation`.
- `\pdfstartlink attr {attr_dict} goto name {dest_name}` or `\pdfstartlink attr {attr_dict} action {action_dict}`: Alias for `\startlink`.
- `\pdfendlink`: Alias for `\endlink`.
- `\pdfdest name {dest_name} <fit_type>`: Alias for `\destination`.


## Unicode Math Primitives 

### New OTF math support

- `\Umathfamilyconfig <fam> [=] <kind> <alphabet>`: Configures the math family routing and typeface style for the specified family index (0-63). `<kind>` specifies the family type (`0` for `VirtualAlphabet` routing into the active OpenType math font, `1` for `ExternalFont` preserving base ASCII/BMP codepoints for text fonts like `\mathrm`). For virtual alphabets, `<alphabet>` specifies the target Unicode mathematical style (`0`: Default, `1`: Upright, `2`: Italic, `3`: Bold, `4`: BoldItalic, `5`: Script, `6`: BoldScript, `7`: Fraktur, `8`: BoldFraktur, `9`: DoubleStruck, `10`: SansSerif, `11`: SansSerifBold, `12`: SansSerifItalic, `13`: SansSerifBoldItalic, `14`: Monospace).

### standard unicode math:

- `\Umathcode <char> [=] <class> <fam> <slot>`: Sets the math code for a Unicode character, allowing for extended family and character slot ranges.
- `\Umathcodenum <char> [=] <number>`: Sets or queries the math code for a Unicode character as a single packed 32-bit integer.
- `\Udelcode <char> [=] <fam> <slot>`: Sets the delimiter code for a Unicode character, specifying the font family and character slot for math delimiters.
- `\Udelcodenum <char> [=] <number>`: Sets or queries the delimiter code for a Unicode character as a single packed integer.
- `\Umathchardef <cs> [=] <class> <fam> <slot>`: Defines a control sequence as a Unicode math character with the specified class, family, and slot.
- `\Umathcharnumdef <cs> [=] <number>`: Defines a control sequence as a Unicode math character using a single packed 32-bit integer (formatted by `\meaning` as `\Umathchar"<cls>"<fam>"<slot>`).
- `\Umathchar <class> <fam> <slot>`: Directly injects a Unicode math character into the current math list based on the provided parameters.
- `\Umathcharnum <number>`: Directly injects a Unicode math character into the current math list using a single packed 32-bit integer.
- `\Umathaccent [top|center|bottom|both|overlay] [fixed] <class> <fam> <slot> [[fixed] <bot_class> <bot_fam> <bot_slot>]`: Specifies a math accent using extended Unicode character definitions with optional leading placement and sizing keywords (in any order before the first triple). Placement selects `top` (default; `center` aliases `top`), `bottom` (below an uncramped nucleus, preserving baseline with `-min(0, glyph_height)` vertical clearance), `both` (top accent followed by an optional `fixed` and second `<bot_class> <bot_fam> <bot_slot>` triple for the bottom accent), or `overlay` (centered vertically over the nucleus). `fixed` disables horizontal variant lookup and extensible assembly so the base accent glyph is rendered at its natural width. When MathML tagging is active, placements map to `Mover`, `Munder`, `Munderover`, and `Mrow` respectively.
- `\Udelimiter <class> <fam> <slot>`: Injects a delimiter into the math list, where the class determines its spacing and behavior as a math atom.
- `\Uradical <fam> <slot>`: Specifies a radical symbol using a Unicode character from the given family and slot.
- `\Uroot <fam> <slot>`: Specifies a root symbol (supporting an index) using a Unicode character from the given family and slot.

## e-TeX Primitives

- `\eTeXversion`: An integer query evaluating to the current e-TeX version (2).
- `\eTeXrevision`: An expandable query that returns a string representing the revision (e.g. ".6").
- `\marks <class> {text}`: Extension of the `\mark` primitive that allows for multiple independent mark classes (0-32767).
- `\topmarks <class>`: Returns the token list of the `\topmark` for the specified mark class.
- `\firstmarks <class>`: Returns the token list of the `\firstmark` for the specified mark class.
- `\botmarks <class>`: Returns the token list of the `\botmark` for the specified mark class.
- `\splitfirstmarks <class>`: Returns the token list of the `\splitfirstmark` for the specified mark class.
- `\splitbotmarks <class>`: Returns the token list of the `\splitbotmark` for the specified mark class.
- `\protected`: A prefix primitive that marks a macro definition as protected, preventing it from being expanded in contexts like `\edef`, `\write`, and `\message`.
- `\unexpanded {text}`: Expands to the token list `text` without expanding the tokens within it.
- `\detokenize {text}`: Serializes the token list `text` into a sequence of character tokens (catcode 12, except spaces which get catcode 10).
- `\showtokens {text}`: Displays the unexpanded token list `text` to the terminal and log file.
- `\scantokens {text}`: Processes the token list `text` as if it were read from a file, re-tokenizing it according to current catcodes.
- `\readline <number> to <cs>`: Reads a line from the specified input stream and assigns it to the control sequence as a token list of character tokens (catcode 12/10), bypassing standard tokenization.
- `\everyeof`: A token register that is automatically inserted by the scanner at the end of a file or a `\scantokens` string before closing it.
- `\ifdefined <token>`: Evaluates to true if the given token is defined.
- `\ifcsname ... \endcsname`: Evaluates to true if the given string represents a defined control sequence, without actively defining it as `\relax`.
- `\iffontchar <font> <char>`: Evaluates to true if the specified character exists in the given font.
- `\unless`: A prefix primitive that inverts the boolean result of the following conditional (`\if...`) primitive.
- `\numexpr`: Evaluates an integer arithmetic expression containing `+`, `-`, `*`, `/`, and parentheses, yielding an integer.
- `\dimexpr`: Evaluates a dimension arithmetic expression, automatically coercing integers and supporting dimension units.
- `\glueexpr`: Evaluates a glue (skip) arithmetic expression, tracking the base width as well as stretch and shrink components.
- `\muexpr`: Evaluates a math glue (muskip) arithmetic expression.
- `\middle`: An extensible delimiter used inside a `\left` ... `\right` group that stretches to match the height and depth of the enclosing formula.
- `\gluestretch`: Extracts the stretch amount of a given glue as a dimension.
- `\glueshrink`: Extracts the shrink amount of a given glue as a dimension.
- `\gluestretchorder`: Extracts the stretch order of infinity (e.g., normal, fil, fill, filll) as an integer.
- `\glueshrinkorder`: Extracts the shrink order of infinity as an integer.
- `\mutoglue`: Converts a mu glue (math skip) into a normal glue (skip).
- `\gluetomu`: Converts a normal glue (skip) into a mu glue (math skip).
- `\fontcharwd`: Queries the width of a given character in a given font.
- `\fontcharht`: Queries the height of a given character in a given font.
- `\fontchardp`: Queries the depth of a given character in a given font.
- `\fontcharic`: Queries the italic correction of a given character in a given font.
- `\savingvdiscards`: An integer parameter that enables saving nodes discarded at page and split breaks when `> 0`.
- `\pagediscards`: Appends the list of nodes discarded from the last page break to the current vertical list.
- `\splitdiscards`: Appends the list of nodes discarded from the last `\vsplit` to the current vertical list.
- `\tracingassigns`: When `> 0`, prints a diagnostic message every time a variable, register, or hash table entry is modified.
- `\tracinggroups`: When `> 0`, prints a diagnostic message every time a group is entered or exited.
- `\tracingifs`: When `> 0`, prints a diagnostic message every time a conditional is evaluated, suspended, or exited.
- `\tracingscantokens`: When `> 0`, traces the opening and closing of pseudo-files generated by `\scantokens`.
- `\tracingnesting`: When `> 0`, enforces stricter bounds checking and logging on the `\input` nesting levels.
- `\showgroups`: Displays the current stack of active grouping levels.
- `\showifs`: Displays the current stack of active conditional (`\if...`) evaluations.
- `\showtokens`: Evaluates and displays a token list to the terminal and log.
- `\interactionmode`: An integer parameter that allows reading and dynamically writing the engine's interaction mode.
- `\savinghyphcodes`: An integer parameter that, when > 0, caches hyphenation codes to accurately reproduce hyphenation across different environments.
- `\lastlinefit`: An integer parameter controlling the stretchability adjustment of the last line of a paragraph.
- `\predisplaydirection`: An integer parameter holding the text direction of the line preceding a display math equation.
- `\currentgrouptype`: An integer query evaluating to the type of the current group.
- `\currentgrouplevel`: An integer query evaluating to the depth of the current group nesting.
- `\currentiftype`: An integer query evaluating to the command code of the innermost conditional.
- `\currentiflevel`: An integer query evaluating to the depth of the current conditional nesting.
- `\currentifbranch`: An integer query evaluating to the branch currently being processed (`0` for the true branch, `1` for `\or`, `-1` for `\else`).
- `\lastnodetype`: An integer query evaluating to the type of the last node in the current list.
- `\interlinepenalties`: An array of penalties applied between lines of a paragraph.
- `\clubpenalties`: An array of penalties applied after the first lines of a paragraph.
- `\widowpenalties`: An array of penalties applied before the last lines of a paragraph.
- `\displaywidowpenalties`: An array of penalties applied before the last lines of a paragraph preceding a display math formula.
- `\parshapelength`: An integer query evaluating to the length of the Nth line of the current `\parshape`.
- `\parshapeindent`: An integer query evaluating to the indent of the Nth line of the current `\parshape`.
- `\parshapedimen`: A dimension query evaluating to the indent or length of the Nth line of the current `\parshape`.


## l3kernel utility primitives

- `\shellescape`: A read-only integer query evaluating to the shell escape status (`0` for disabled, `1` for restricted, `2` for unrestricted).
- `\randomseed`: A read-only integer query evaluating to the current pseudo-random number generator (PRNG) seed.
- `\setrandomseed <number>`: Sets the engine's internal PRNG seed to the specified integer value.
- `\uniformdeviate <number>`: An integer query that returns a pseudo-random integer uniformly distributed in the range `[0, N)`.
- `\normaldeviate`: An integer query that returns a pseudo-random integer drawn from a normal (Gaussian) distribution (mean 0, standard deviation $2^{16}$).
- `\strcmp {<text>} {<text>}`: An expandable primitive that exhaustively expands two general text arguments and compares their string representations lexicographically, returning `-1` (less than), `0` (equal), or `1` (greater than).
- `\pdfcreationdate`: An expandable primitive that returns the current date and time formatted as a PDF date string (e.g., `D:YYYYMMDDHHmmSS+HH'mm'`), respecting the `SOURCE_DATE_EPOCH` environment variable if set.
- `\pdfmdfivesum [file] {<text>}`: An expandable primitive that computes the 128-bit MD5 digest (as a 32-character lowercase hex string) of either an exhaustively expanded text argument or the contents of a file.
- `\pdffilesize {<filename>}`: An expandable primitive that evaluates to the size in bytes of the specified file as a string (or empty if the file is not found).
- `\pdffilemoddate {<filename>}`: An expandable primitive that evaluates to the modification date of the specified file in PDF date string format.
- `\pdffiledump [offset <int>] [length <int>] {<filename>}`: An expandable primitive that evaluates to the hex-encoded byte dump of a slice of the specified file.
- `\ifincsname`: A conditional that evaluates to true if the engine is currently scanning tokens within the character stream of `\csname ... \endcsname` or `\ifcsname ... \endcsname`.
- `\expanded {<general text>}`: An expandable primitive that exhaustively expands the provided token list (preserving `\protected` macros) and injects the resulting tokens back into the input stream.
- `\primitive <cs>`: An expandable prefix that executes or evaluates the specified control sequence with its original primitive definition, bypassing any macro redefinitions.
- `\ifprimitive <cs>`: A conditional that evaluates to true if the specified control sequence retains its original primitive definition.
- `\Uchar <number>`: An expandable primitive that converts a Unicode code point into a character token with catcode 12 (or catcode 10 for space).
- `\Ucharcat <char code> <catcode>`: An expandable primitive that constructs a character token with the specified Unicode character code and category code.
- `\savepos`: Emits a whatsit node to record the current absolute `(x, y)` coordinates on the page during shipout.
- `\lastxpos`: A read-only integer query evaluating to the last recorded x-coordinate from `\savepos` in scaled points (`sp`).
- `\lastypos`: A read-only integer query evaluating to the last recorded y-coordinate from `\savepos` in scaled points (`sp`).

## Font selection primitives

See the [design doc](docs/design/fonts.md) for more details and examples

- `\typefamilydeclare {<family>} {<keyval-spec>}`: declares a semantic typeface family 
- `\typeselectfamily {<family>}`: Sets the active semantic typeface family in the `eqtb`
- `\typeweight {<spec>}`: Sets the active semantic weight (`1..1000`, named keywords `thin`..`black`, signed deltas `+200`/`-100`, or CSS `bolder`/`lighter`) and clears any explicit `wght` variation override.
- `\typewidth {<spec>}`: Sets the active percentage width (`1..1000`, optional `%`, named keywords `ultracondensed`..`ultraexpanded`, or signed deltas) and clears any explicit `wdth` variation override.
- `\typeposture {upright | italic | oblique | toggle}`: Sets or toggles the active posture and clears any explicit `ital`/`slnt` variation overrides.
- `\typestyle {<style-list>}`: Updates the set of active stylistic presets (`caps`, `+swash`, `-caps`/`!caps`, `~swash`/`toggle/swash`, or `normal`/`none`/`reset` to clear).
- `\typesize {<dimen>}`: Sets the active semantic body size without modifying `\baselineskip`, clearing any explicit `opsz` variation override.
- `\typebodysize {<dimen>} {<leading>}`: Sets the active semantic body size to `<dimen>` and assigns `\baselineskip` at the same scope level using either a unitless line-spread factor (multiplying `<dimen>`) or a TeX dimension/glue specification (with `em`/`ex` measured against `<dimen>`).
- `\typefeature {<feature-list>}`: Updates scoped OpenType feature and script/language overrides (`+tag`, `-tag`/`!tag`, `~tag`/`toggle/tag`, `tag=<int|bool>`, `lang=<tag>`, `script=<tag>`, `default/<tag|lang|script>`, or `reset`).
- `\typevariation {<axis-list>}`: Updates scoped OpenType `fvar` variation overrides (`TAG=<float>`, `default/TAG`, or `reset`).
- `\currenttypesize`: A read-only dimension query evaluating to the active semantic body size (`10pt` default).
- `\currenttypeweight`: A read-only integer query evaluating to the active semantic weight (`400` default).
- `\currenttypewidth`: A read-only integer query evaluating to the active semantic percentage width (`100` default).
- `\currenttypeposture`: A read-only integer query evaluating to the active semantic posture (`0` = upright, `1` = italic, `2` = oblique).
- `\currenttypefamily`: An expandable primitive expanding to the active semantic typeface family name (empty when legacy `\font` mode is active).
- `\currenttypestyle`: An expandable primitive expanding to the comma-separated list of active stylistic preset names.
- `\iftypefeature {<tag>}`: A conditional evaluating to true if the OpenType feature `<tag>` (or `tlig`) is effectively enabled on the active text font.
- `\tracingtypefonts`: An integer parameter (`0` by default) that, when `> 0`, writes diagnostic traces of semantic typeface resolution, fallback chains, and variable-axis matching to the `.log` file.

