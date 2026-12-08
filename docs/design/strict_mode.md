# NemaTeX "Strict Mode" / "Subset of a Superset" Architecture

TeX is an unbounded, Turing-complete macro language. In unrestricted TeX, category codes can mutate mid-sentence, macro expansion can span arbitrarily nested input files, group scopes can cross file boundaries, and side effects can occur at any token. This radical flexibility is how you end up with amazing feats like TikZ. But because lexical analysis, parsing, and execution are completely entangled, TeX cannot be modeled with a traditional context-free grammar, so all of the usual modern compiler optimizations (AST construction, dead-code elimination, pipelined execution, etc) are off the table.

I've been tinkering with a "subset of a superset" philosophy, in which it should be possible to (a) faithfully preserve 100% of normal TeX semantics (with full compatibility with arbitrary legacy macro packages) and (b) signal an opt-in to a more limited set of the TeX language. When a document adheres to various architectural promises and structural conventions, we should be able to do some fun, interesting things. Ideally, if a document violates a strict constraint or runs without strict flags, NemaTeX degrades gracefully to standard execution without breaking or aborting.


