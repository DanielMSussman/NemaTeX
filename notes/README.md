*But, Mousie, thou art no thy lane,* and all that, except these aren't even best-laid.

# Refactoring roadmap 

The first few milestones are all about incremental refactoring; the guiding principle is that we will start with a working tex82 implementation in c (web2c source?), and incrementally refactor it (as opposed to starting from the TeXBook and a blank slate). At all times we will try to keep the trip test passing, while trying to make the code more modular, more declarative, easier to reason about, etc.

Our rough roadmap is split into [completed.md](notes/completed.md) for milestones that have been finished (retained out of some duty to the past, or something) and the unfinished milestones below. Adjustments will be made as we go, and the milestones will not be done strictly in order.

## Milestone 10: e-TeX and LaTeX

- [x] e-tex extensions
- [x] things required for the l3 kernel (`notes/l3kernel.md`)
    - [x] implemented primitives and passing tests
    - [x] [rename](https://chat.stackexchange.com/transcript/message/69172815#69172815) pdftex primitives prefixed with `pdf` to the xetex/hitex/prote equivalent. For instance, [here](https://github.com/TeX-Live/texlive-source/blob/trunk/texk/web2c/hitexdir/hitex.w#L27168) 
- [ ] latex test suite
    - [ ] support relevant cli options that l3build expects
    - [ ] tests
- [ ] tagging polish
    - [ ] setglue

- [x] compile anything with latex and a package
- [ ] compile with base packages... see `notes/latex.md`

- [x] made some helpers in scanner_raii_guards, etc; could be reused elsewhere? 

- [ ] various monkeying around with latex cfg files, etc... audit the `assets/latex` directory, think hard about this, etc.

## Milestone 11: ~~error~~help messages

- [x] finish the reorganization so that all warnings and errors use the `reporter->emit(...)` framework
- [x] allow swapping the tex error reporter with a different one (`notes/errors.md`)
    - [x] proof of principle implementation with clang-inspired diagnostics for 3-4 types of errors
- [ ] expressive errors for all messages (?)
    - [ ] decision: do we actually want to introduce token provenance? If so, how?

## Milestone 13: Semantic HTML generation

In addition to fixed-layout, we should have semantic html (reflowable text, mathML instead of drawing glyphs, blah blah)

- [ ] prereqs and refactoring 
    - [x] accessibility
        - [x] semantic spaces instead of SetGlue events
        - [x] soft hyphens for broken words
    - [ ] maintenence
        - [ ] refactor possibly duplicative state-tracking in html and pdf generators
        - [ ] parallelize html generation

- [ ] semantic HTML output

- [ ] this would be an excellent time to actually set up our tagging tests both for html and pdf. A few sample files are in the `test/tagging` directory to think about.

# Milestone 14: the junk drawer

Naturally, as the engine evolves, I want the ability to shuffle some tasks or ideas to a later time... 

- [ ] system for pdf metadata

- [ ] native handling of pdf embedding

- [ ] `src/common` sudirectory. Are we happy with the things that are in this space?
    - [ ] constants
    - [ ] geometry
    - [ ] enums
    - [ ] primitive types
    - [ ] primitives
    - [ ] structs

- [ ] all those node offsets... do we need them? should we reorganize scan_math?

- [ ] continued state decoupling and class organization.
    - [x] compositor/galley/scanner/engine entanglements... pretty fundamental, but think about it 
    - [x] pagebuilder 
    - [ ] executor: split off the hyphenation stuff, an ExtensionProcessor, an AssignmentProcessor, and something for group-closers / right-braces
    - [x] alignment: 
    - [ ] math list
        - [ ] split candidates: a MathRenderer (AST->hlist), MathModeManager, and something to do with all of the MathParameters (depends on FontManager reorg)
        - [ ] extract out the math AST noads from the main Memory?
    - [x] continue transitioning to tex_memory iterators as appropriate

- [ ] Think about what luatex did... right now we are using a memory word in box nodes (etc) to hold a struct tree root... would could index (also? instead of?) into a side-table registry for nodes in general. 
    - [ ] somewhat related: synctex info

- [ ] tagging correctness: verapdf has worked for a while, but check screen reading, show-pdf-tags, and more

- [ ] PageIR stuff:
    - [x] clean up the Page lifecycle (current move-then-reset pattern should be changed to actually reuse vector allocations; page default_reset() doesn't reserve all active side tables, keeps stale metadata, etc). 
    - [ ] Do we need the std::string allocations in StructureOpenData?
    - [x] Are we doing extra FontStore lookups in the PdfGenerator (test_font_change_in_buffer and find_glyph_pos_by_id)?

- [ ] see comment in the outputdriver.h about the tagging context refactor

## Milestone 15: Parallel execution macros

Goal: introduce engine-level primitives to allow safe, concurrent macro expansion and layout without corrupting TeX's heavily mutated global state. Don't worry: I appreciate that this is ridiculous.

- [ ] Implement Copy-On-Write `eqtb`?: One possible idea is to think about the paged array structure of the eqtb, but as shared pointers? This would give read-only snapshots for background threads, while the main thread only has to copy pages it mutates.
- [ ] thread-local memory arenas: Needs something for the background threads so they can run `get_node`/`free_node` without locking the global `mem` array. Bump allocators?
- [ ] Isolate string pools and scanners: Ensure background threads have independent input contexts so they don't advance the main file pointer, and string buffers that only merge to the global pool upon completion.
- [ ] primary primitives
    - [ ] `\parallelmeasure`: A "pure oracle" primitive for side-effect-free measurement (e.g., table cells). Evaluates tokens in the background, returns physical dimensions to the main thread, and instantly discards its local node tree.
    - [ ] `\asyncbox`: A promise-based primitive (e.g., `\setbox0=\asyncbox{...}`). Dispatches layout work to a background thread and merges its node arena into the global pool on completion (?). The main thread only blocks if it attempts to access the box before the promise resolves.
    - [ ] `\spawnengine`: A clean, completely isolated sub-engine primitive to natively parallelize heavy standalone tasks (like `TikZ` graphics or independent chapters) without the overhead of OS-level process spawning. Have to think hard and refine what exactly the output of an "engine" is... what IR, what internal state should be transmitted, what final output, etc.

# Milestone 18: a standard library

Perhaps in keeping with the "where is the boundary between the engine and macro layers", we should think hard about implementing a small number of extremely standard packages at the engine level.

- [x] macro profiling instrumentation as a pre-req
- [ ] consider patching in primitive versions of a small subset of latex core macros (e.g., combinators, or keys_set:nn, or string utilities, regex stuff)
    - [x] idea: if we are about to dump the latex format and if we detect that expl3 is active, monkey with the setup and redirect to the appropriate engine-level routine. 
    - [ ] current best idea for a name for monkey-patching macros: macaque-ro patching. Come up with either a better or a worse pun.
- [x] core key-value engine (small subset of l3keys)
- [x] floating point math evaluator
    - [ ] switch to base-10 ieee to align with fp_eval?
- [ ] Think about others, and think about where the boundary should be.

# Milestone 20: microtypography

margin stuff should be straightforward... hz I have to think about.

# Milestone 21: incremental compilation

Of course... everyone is thinking about this. Probably a lot follows naturally from the right architecture for parallelization, so wait until after milestone 14

# Milestone X:  unsorted ideas (i.e., the staging ground for future milestones)

- [ ] audit third party dependencies... we typically leaned toward picking the easiest to integrate, not (necessarily) the ideal choice. Examples:
    - [x] miniz --> libdeflate
    - [ ] tsl::robin-map --> ?

- [ ] Revisit pageIR. 
    - [ ] Drawing operations?
    - [ ] proliferation of special, beginspecial, endspecial, the structure open/close things... can/should these be pared down? Is the full state machine for the begin/end specials implemented, or is it only used in html, etc?
        - [ ] sub-aim: audit all new primitives, etc, both in their function and their organization
        - [ ] specials: probably restrict to special and scopedspecial

- [ ] IR of enough state and memory before linebreaking?

- [ ] citations (eplain? something else?)

- [ ] engine self-signalling: to help with multipass compilation, give the engine a way to detect that it needs to run again, and optionally let this signal restart an outer loop from the main executable.

- [ ] anything still in the notes directory

# Milestone Y: Strict mode

Perhaps the parallel primitives could then be used to re-imagine how TeX works for "standard" documents. I'm imagining two primary components that would substantially help, while still maintaining the full ability of TeX to work.

### Transparent keywords

The first is a dynamically configurable set of keywords that you promise are transparent in the main body of the document, where by "transparent" I mean "trivially scannable by a preprocessor rather than the full tex engine". For instance,  `\input`, `\include`, `\chapter`, `\section`, `\begin{x}...\end{x}` (for a subset of `x`) are transparent, a preprocessor could very quickly build a DOM that could then be accessed by the TeX engine's actual run to have already resolved label references and citations. Page references would still require multiple compilation (of at least some parts of a document), but this would allow single-pass compilation rather than tex-bibtex-tex.

### Strict scoping

Separately, one could imagine a promise of strict scoping. The preamble would be parsed to create a common initial state, and in between  `\begin{document}` `\end{document}` markers for the preprocessor could be used to demarcate the boundaries of independently-compilable sections of a document (i.e., sections that depend only on the DOM and the preamble state). Sample markers might be `\newpage` or `\chapter{}`, etc. This, in turn, opens the door to parallel document typesetting (followed by serial document generation). 

