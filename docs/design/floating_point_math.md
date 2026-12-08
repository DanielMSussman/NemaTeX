# Floating point arithmetic

We have a Pratt parser that handles the evaluation of floating point math. This document covers some design decisions, operator precedence, function coverage, etc. We chose Pratt in part because it is so easy to extend in pieces, so this document has grown quite a bit. The two primitives, `\floateval` and `\floatevald` are identical except insofar as by default `\floateval` uses radians for trig functions and `\floatevald` uses degrees. 

## Expansion & Return Type

The expected syntax is `\floateval{<expression>}` and `\floateval{<expression>}`. Both primitives are fully expandable in expansion-only contexts (e.g. `\edef`, `\write`, `\expanded`, `\special`). The braced group `{...}` is scanned without executing non-expandable tokens. The evaluated result is converted to a string and injected back into the input stream as character tokens of category code 12 (`other_char`), with leading/trailing spaces stripped. Integers with trailing decimal zeros are snapped to non-decimal strings (e.g., `42.00000` becomes `42`), and float outputs use shortest fixed-point representation with deadband epsilon cleanup around zero.

## Syntax 

1. Direct register and dimension dereferencing. TeX dimensions (`\dimen0`, `\hsize`, `\wd0`, `\baselineskip`, etc), integer registers (`\count0`, `\c@mycount`, etc), and glue widths (`\skip0`, `\muskip0`, etc) can be placed directly in expressions, and evaluate in points (`pt`) or integer values. Negative registers are automatically parenthesized internally to avoid operator misinterpretation (so that, e.g., `2\dimen1` always evaluates as multiplication).

2. Units. Physical units (`pt`, `mm`, `cm`, `in`, `bp`, `pc`, `dd`, `cc`, `sp`) and font units (`em`, `ex`, `mu`) are evaluated as postfix scaling factors. Since I'm trying to be ergonomic, I've even made angle units (`deg`, `rad`, `r`) convert dynamically depending on the active primitive mode. (i.e.Inside `\floateval`, `deg` scales by $\pi/180$, while `rad` and `r` are identity ($1.0$). Inside `\floatevald`, `deg` is identity ($1.0$), while `rad` and `r` scale by $180/\pi$.)

3. Implicit multiplication. Implicit multiplication is permitted between numeric quantities and delimiters, constants, registers, functions, or parenthesized expressions (e.g., `2\pgf@x`, `2(3+4)`, `3pi`, `2e`, `2sin(pi/6)`). To match standard mathematical convention and LaTeX3 `\fpeval` behavior, we have a two-tier precedence hierarchy for this. Here are the rules:
    * Non-parenthesized juxtaposition (`2pi`, `2e`, `2\dimen0`, `2exp(1)`): binds tighter than binary `*` and `/`. Thus, `1 / 2pi` evaluates as $1 / (2\pi) \approx 0.15915$, and `1 / 2sin(pi/6)` evaluates as $1 / (2 \cdot 0.5) = 1.0$.
    * Parenthesized juxtaposition (`2(3)`, `(1+2)3`, `(1+2)(3+4)`): shares standard multiplicative precedence with `*` and `/` (left-associative). Thus, `1 / 2(3)` evaluates as $(1/2) \cdot 3 = 1.5$, `1 / 2(pi)` evaluates as $(1/2) \cdot \pi$, and `1 / (1+2)pi` evaluates as $(1/3) \cdot \pi$.
    * Exponentiation (`^`, `**`): binds tighter than implicit multiplication (`2^3pi` evaluates as $(2^3)\pi = 8\pi$, and `2pi^3` evaluates as $2(\pi^3)$).
    * Consecutive bare numbers without operators (`2 3`, `-2 3`, or `(1+2) 3 4`): rejected with an explicit syntax error.

4. Operators & Precedence:
  1. Subscript / Indexing: `[i]`
  2. Postfix: Factorial `!`, units (`pt`, `cm`, `deg`, etc.)
  3. Exponentiation: `^`, `**` (right-associative)
  4. Prefix: Unary `+`, `-`, logical NOT `!`, bitwise NOT `~`
  5. Non-parenthesized Implicit Multiplication: `2pi`, `2e`, `2exp(1)`, `2\dimen0` (tighter than division)
  6. Multiplicative: Binary `*`, `/`, truncating `mod`, flooring `Mod`, and parenthesized implicit multiplication `2(3)`, `(1+2)3` (left-associative)
  7. Additive: Binary `+`, `-`
  8. Bitwise shift: `<<`, `>>`
  9. Relational: `<`, `<=`, `>`, `>=`
  10. Equality: `==`, single `=`, `!=` (supports both numbers and strings)
  11. Bitwise AND: `&`
  12. Bitwise OR: `|`
  13. Logical AND: `&&` (short-circuiting)
  14. Logical OR: `||` (short-circuiting)
  15. Ternary conditional: `? :` (right-associative, short-circuiting)

## Math coverage

1. Trigonometry: `sin`, `cos`, `tan`, `asin`, `acos`, `atan`, `atan2`, `sec`, `cosec`/`csc`, `cot`, and explicit degree forms (`sind`, `cosd`, `tand`, `asind`, `acosd`, `atand`, `atan2d`, `secd`, `cosecd`, `cotd`).
2. Angle Conversions: `rad(x)` / `radians(x)` and `deg(x)`.
3. Hyperbolic: `sinh`, `cosh`, `tanh`.
4. Exponential & Logarithmic: `sqrt`, `exp`, `ln`, `log10`, `log2`, `pow(x, y)`.
5. Vector Geometry: `veclen(x, y)` ($\sqrt{x^2+y^2}$), `scalar(dimen)` (dimensionless magnitude in pt).
6. Modulo: Truncating modulo `mod(x, y)` / `x mod y` ($x - y \cdot \operatorname{trunc}(x/y)$, sign of $x$) and flooring modulo `Mod(x, y)` / `x Mod y` ($x - y \cdot \lfloor x/y \rfloor$, sign of $y$).
7. Rounding & Truncation: `abs`, `round(x)` or `round(x, n)` ($n$ decimal places), `roundto(x, n)`, `floor`, `ceil`, `trunc`, `int`, `sign`/`sgn`, `frac`.
8. Arithmetic Aliases: `add(a, b)`, `sub(a, b)` / `subtract(a, b)`, `multiply(a, b)`, `divide(a, b)`, `div(a, b)`, `neg(x)`, `reciprocal(x)`, `factorial(n)`.
9. Bitwise Functions: `bitand(a, b)`, `bitor(a, b)`, `bitxor(a, b)`, `bitnot(x)`, `shiftleft(x, n)`, `shiftright(x, n)`.
10. Number Theory & Integer: `gcd(a, b)`, `isprime(n)`, `isodd(n)`, `iseven(n)`, `real(x)`.
11. Logic & Relations: `and(a, b)`, `or(a, b)`, `not(x)`, `equal(a, b)`, `notequal(a, b)`, `greater(a, b)`, `less(a, b)`, `notgreater(a, b)`, `notless(a, b)`, `approxequalto(a, b)` ($|a - b| < 0.0001$), `ifthenelse(c, x, y)`.
12. Radix Base Conversions: `bin(x)` (binary), `oct(x)` (octal), `hex(x)` (lowercase hex), `Hex(x)` (uppercase hex).
13. Multidimensional Arrays: Array literals `{1, 2, 3}`, nested arrays `{{1, 2}, {3, 4}}`, chained indexing `matrix[i][j]`, `dim(array)` (element count), `array(arr, i)`.
14. String Operations & Text Measurement: String literals `"..."` or `'...'`, string repetition `strrepeat(count, "text")`, and active font dimensions `width("text")`, `height("text")`, `depth("text")` in points.
15. PRNG: `rnd` ($[0, 1)$), `rand` ($[-1, 1]$), `random()` / `random(max)` / `random(min, max)`.
