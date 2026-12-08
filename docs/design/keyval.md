# Key-Value Architecture

Thinking about the "standard library" idea, a clear item that is much easier to handle at the engine level rather than the macro level involves parsing, setting, and reading key-value options. Historically, TeX macro packages (`keyval.sty`, `xkeyval`, `pgfkeys`, `l3keys`) bundled two very different responsibilities under the idea of "key-value parsing" (1) lexical or syntactic splitting of lists (like `l3keyval`) and (2) building KV schemas, dispatching on them, etc (like `l3keys`).

The choices below are meant to be compatible with the `l3keyval` and `l3keys` ideas (see Joseph Wright's [article](https://tug.org/TUGboat/tb31-1/tb97wright-l3keys.pdf)). We clearly do not want to reimplement everything in `l3keys`, so below I outline a minimal set of engine primitives meant to support the building of higher-level interfaces. This has been done in such a way that `l3keys` itself can be greatly accelerated by hooking into these new primitives.

## Primitive design 

1. `\keyparse {<noval>} {<keyval>} <kvlist>` is an expandable primtive corresponding to the `\keyval_parse:...`-family of `l3keyval` macros. It Splits `<kvlist>` and expands to `<noval>{<k>}` / `<keyval>{<k>}{<v>}`.

2. `[\global]\keydefine {<mod>} {<spec>}` is a prefixed primitive corresponding to `\keys_define:nn` from `l3keys`. It defines keys under `<mod>` in `eqtb` locally (or globally when prefixed with `\global` or `\globaldefs > 0`). 

3. `\keyset {<mod>} <kvlist>` is a protected primitive corresponding to `\keys_set:nn`/`:nV`/`:ne` from `l3keys`. It evaluates `<kvlist>` against `<mod>` (unexpanded inside `\edef`/`\expanded`/`\write`). 

4. `\keysetknown {<mod>} <kvlist> <cs>` is a protected primitive corresponding to `\keys_set_known:nnN`/`:nVN` from `l3keys`. It sets known keys in `<mod>` and stores unrecognized entries as a comma list in macro or `\toks` register `<cs>`.

5. `\ifkeyexist {<mod>} {<key>}` is an expandable primitive corresponding to `\keys_if_exist:nnTF` from `l3keys`. It is true if `<mod>/<key>` has a defined handler in `eqtb` (supports `\unless\ifkeyexist`).

6. `\keyname` / `\keypath` are expandable primitives corresponding to `\l_keys_key_str` / `\l_keys_path_str`. They expand to the active key's leaf name or full `<mod>/<key>` path .

7. `\keychoice` / `\keychoiceint` correspond to `\l_keys_choice_tl` / `\l_keys_choice_int`. They give the active choice name and **1-based** choice index (matching `l3keys` and usable directly in `\ifcase\keychoiceint`).


### Whole-List `value` and `expanded` keywords on `<kvlist>`

In `\keyparse`, `\keyset`, and `\keysetknown`:
- When `<kvlist>` starts with `{` (`{ a = 1, b = 2 }`), it is scanned directly with zero keyword overhead (`:n`).
- When `<kvlist>` does not start with `{`, two optional keywords are recognized:
  - `value <cs>` dereferences a parameterless macro or `\toks` register (`\keyset{mod} value \myopts`, matching `:V` without `\expandafter`).
  - `expanded {<tokens>}` fully expands `<tokens>` (`\expanded` semantics) before splitting (`\keyset{mod} expanded {...}`, matching `:e`).

## Detailed design rules

### Lexical splitting

To be consistent with `l3keyval`, list splitting follows the same rules:

1. Top-level `,` and `=` splitting. Entries split only at brace depth `0`, recognizing both standard catcode-12 (`other_char`) and active catcode-13 `,` and `=` tokens (so babel/active-punctuation setups do not break option lists). The first top-level `=` separates key from value; a second top-level `=` in the same entry is rejected as a misplaced equals sign.

2. Blank entries vs. empty braces. Completely blank entries containing only catcode-10 spaces (`a = 1, , b = 2,`) are silently ignored. On the other hand, `{}` contains actual brace tokens; after brace stripping the key name is empty, which is flagged as a blank key name (matching `expl3`).

3. Space trimming and single brace stripping. Leading and trailing space tokens are trimmed from both `<key>` and `<val>`, and then at most one outer balanced `{...}` pair spanning the entire slice is stripped (`{ a }` becomes `a`, while `{{x}}` becomes `{x}`).

4. Paths and expansion modifiers. Key names decompose as `[<rel_path>/]<name>[:<exp>]`, where `/` separates hierarchical sub-paths (e.g., `style/caps`) and an optional `:o`, `:V`, `:v`, or `:e`/`:x` suffix expands the value before handing it to the key's handler.

### Key properties and register allocation

Under the hood, `\keydefine` stores handlers, defaults, value checks, and choice metadata directly in `eqtb` using the same control-sequence naming scheme as `l3keys` (`key code > <mod>/<key>`, `key default > ...`, `key check > ...`, `key type > ...`). That gives us TeX group scoping, `\global` / `\globaldefs`, and `.fmt` serialization for free, while letting native `\key*` primitives and `l3keys` interoperate on the same modules.

Since I wanted (?) non-latex documents (`plain`, `ua2plain`, etc) to read cleanly without `expl3` underscores and signatures, `\keydefine` accepts short property names alongside the way `l3keys` spells them (along with `.g*` variants for global target assignment):

1. Handlers and meta-keys: `.code` (`.code:n`) defines a protected 1-argument handler receiving `#1`; `.meta` (`.meta:n`) expands into a nested `\keyset` on the same module; `.undefine` (`.undefine:`) clears a key's stored entries.
2. Defaults and value checks: `.default` (`.default:n`, `:V`, `:o`, `:e`) supplies the value used when `=` is omitted; `.initial` (`.initial:n`, `:V`, `:o`, `:e`) immediately applies an initial value; `.required` (`.value_required:n`) and `.forbidden` (`.value_forbidden:n`) enforce whether `=` must or must not be given.
3. Choices: `.choice` (`.choice:`) and `.choices` (`.choices:nn`) set up sub-key dispatch, populating `\keychoice` and the 1-based `\keychoiceint` index before running the choice body.
4. Macros, strings, booleans, and floats: `.tl`/`.gtl` (`.tl_set:N`/`.tl_gset:N`), `.str`/`.gstr` (`.str_set:N`/`.str_gset:N`), `.bool`/`.gbool` (`.bool_set:N`/`.bool_gset:N`), `.if`/`.gif` (`.legacy_if_set:n`/`.legacy_if_gset:n`), and `.float`/`.gfloat` (evaluating via `\floateval`). If the target control sequence is currently undefined, `\keydefine` initializes it automatically (`{}` for `.tl`/`.str`, `0` for `.float`, `\chardef=0` for `.bool`, and `\iffalse` + `\...true`/`\...false` for `.if`).
5. TeX registers: `.int`/`.gint` (`.int_set:N`), `.dimen` or `.dim`/`.gdimen` (`.dim_set:N`), and `.skip`/`.gskip` (`.skip_set:N`), assigned via `\numexpr`, `\dimexpr`, and `\glueexpr`.

One constraint here is that `.int`, `.dimen`, and `.skip` in native `\keydefine` require their target register to already be allocated (`\newcount`, `\newdimen`, `\newskip`). Since register allocation counters (`\count10`..`\count12` in plain vs. `\e@alloc` in LaTeX) belong to the macro format, I have no intention of guessing register slots. So, e.g., when running `latex.fmt`'s patched `\keys_define:nn`, any undefined register target (along with `l3fp`'s structured `.fp_set:N` variables or custom `key prop >` properties) simply falls back to `expl3` so package code (hopefully) keeps working as expected.

## Sample usage

### `l3keys`-style usage

If you are a package author and already use `l3keys`, you can just keep doing your usual thing... write stuff like
```latex
\DeclareKeys[mybox]{
  padding .dim_set:N  = \l_mybox_pad_dim,
  border  .bool_set:N = \l_mybox_border_bool,
  style   .choices:nn = { plain, rounded } { \tl_set_eq:NN \l_mybox_style_tl \l_keys_choice_tl }
}
\SetKeys[mybox]{ padding = 1.2\baselineskip, border, style = rounded }
```
and NemaTeX will helpfully use its faster primitives under the hood to accelerate the slowest parts of the key-value pipeline


### Bare primitive usage

Suppose, on the other hand, you are choosing the (ridiculous) path of using `plain` or `eplain` or `ua2plain`, any you want a reusable figure-config interface without using a macro package...

As an example, perhaps we want to build a reusable figure-configuration interface without pulling in a macro package. It might look like this:
```tex
\newdimen\figwd \figwd=\hsize
\keydefine{figure}{
  alt     .tl      = \figalt,
  width   .dimen   = \figwd,
  scale   .float   = \figscale,
  scale   .initial = 1,
  draft   .if      = \iffigdraft,
  place   .choices = { mid, top, page } {
    \ifcase\keychoiceint \or \@midtrue \or \@midfalse\p@gefalse \or \@midfalse\p@getrue \fi
  },
  unknown .code    = { \message{Ignoring unknown figure key '\keyname' = '#1'} }
}

\def\defaultfigopts{ place = top, scale = 0.75 }
```
here we pre-allocated `\figwd` (since `.dimen` expects an existing register), and let `\keydefine` set up the rest. In this example `\figalt` and `\figscale` are initialized automatically (with `scale` set to `1`), `\iffigdraft` and its `\figdrafttrue`/`\figdraftfalse` switches are created on the spot, `place` dispatches on the 1-based `\keychoiceint` via an `\ifcase` manipulation, and `unknown .code` uses `\keyname` to log unrecognized options. We then defined a macro with our desired default values.

At call time, we can pull those defaults out by using the `value` keyword, and then layer per-figure overrides on top:
```tex
\keyset{figure} value \defaultfigopts
\keyset{figure}{ width = 0.8\hsize, draft, alt = {Phase diagram} }
```

Nifty! (?) Anyway, the use of this system will be first apparent in the font system, so check out the `docs/design.fonts.md` design doc for more examples.
