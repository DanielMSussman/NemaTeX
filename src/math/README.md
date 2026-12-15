# Math

This directory handles arithmetic and expression evaluation (as opposed to [`formula/`](../formula/README.md), which handles math typesetting).

TeX82 runs largely on integer and 16.16 fixed-point (`scaled`) arithmetic... TeX82, of course, came before IEEE standardization of floating-point math (first standardized in 1985!), and working with non-floats meant that documents would be constructed identically across different computers. Modern LaTeX does make use of floating-point calculations, which have traditionally been implemented in extremely impressive macro packages. We handle all three flavors of arithmetic here. See [docs/design/floating_point_math.md](../../docs/design/floating_point_math.md) for the full grammar and function coverage of the floating-point engine. 


## Main pieces

* `integer_math.h`: Overflow-checked integer and scaled-point helpers that match TeX82 and e-TeX truncation / rounding / overflow semantics. We use type promotion rather than Knuth's 32-but workarounds (thanks, language standardization!).
* `fixed_point_math.h`: Conversion functions for moving between floating-point values and TeX's 16.16 fixed-point representation.
* `FloatEvaluator`: A Pratt-parser-based floating-point expression evaluator, serving as the backend of the `\floateval` and `\floatevald` primitives. Again, see the design docs for details.

The integer and fixed-point helpers are used broadly across layout modules like [`packaging/`](../packaging/README.md), [`galley/`](../galley/README.md), [`impositor/`](../impositor/README.md), and [`formula/`](../formula/README.md), while `FloatEvaluator` is driven by the [`scanner/`](../scanner/README.md) and [`engine/`](../engine/README.md) when expanding floating-point primitives.
