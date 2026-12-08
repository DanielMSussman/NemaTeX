# Completed milestones

## Milestone 0: Foundations and build automation (tedious / trivial / done. Forgot to track time. Lets say 8 hours to get the build and first trip integration right) -- Done

Goal: set up basic infrastructure to make development and testing more convenient.

- [x] Use CMake: We have an out-of-source build process that is easy / standard.

- [x] Integrate Trip Test via CTest: Implemented an automated test that compiles the code, runs it on `trip.tex` twice, and verifies the output against the canonical `trip.log`.
    - [x] Each of the two runs uses the tripman.tex's specified sequence of keypresses (as encoded, e.g., in the `triptest/first_trip_input.txt` file), and compares the outputs to the canonical ones. The `triptest/CompareLogs.cmake` script does some simple regex stuff so that some parts of the trip.log file that are *allowed* to be different (dates, string numbers... see CompareX.cmake for details) still pass the test.
    - [x] (From milestone 2 work): the DVI comparison part of the trip test is now also implemented.

## Milestone 1: Basic decomposition and mechanical cleanup (easy. 15-ish hours, but some of that blended together with milestone 0) -- Done

Goal: Make a bunch of elementary (mostly mechanical) changes to the c source, without altering actual algorithms or data structures. These changes should help prepare for encapsulation in the next Milestone.

- [x] Convert Preprocessor Macros to Inline Functions: Systematically replace most function-like macros (`#define`) with `inline` C++ functions.

- [x] Decompose Monolithic File: 20k lines of code is too many all at once. Start by breaking down the monolithic file into a collection of headers to begin clarifying dependencies.
    - [x] Collect global variables: All global variables get put in a single file.

- [x] Create separate compilation units: We're not actually untangling anything yet, but we're setting up cmake so that a few "libraries" get compiled and linked together (broad strokes: IO, mathlists, scanning, linebreaking, etc).
    - [x] extern shenanigans on the global variables so that separate compilation will still work with everything accessing everything.


## Milestone 2: Encapsulation of global state and removal of gotos (plenty of work, but straightforward. 33-ish hours) -- Done

Goal: global state is encapsulated (and perhaps starts to be spread among natural units). Also, get rid of goto statements and replace them with state machines, functions, and loops

- [x] Consolidate Global State: Create a single "god `TeXEngineState` struct" that contains every global variable from the program. Functions modified to access state through a single global instance of this struct (e.g., `state->selector` instead of `selector`).

- [x] Pass `TeXEngineState` Explicitly to Functions: Modify every function to accept a reference to the `TeXEngineState` struct. Success means no longer having a `cpptex_globals.h` file.

- [x] Reduction of goto statements: replace complex goto logic in core functions (like `main_control`) with more readable/understandable (?) enum-based state machines. Should help make the code more testable, and help enable further modularization in the next milestone.

- [x] Decompose `TeXEngine` Break down the monolithic `TeXEngine` class into smaller, collaborating classes with single responsibilities (e.g., `Scanner`, `Parser`, `MemoryManager`, `PageBuilder`), to the extent possible.

- [x] Identification of "leaf" components: Even at this stage, it is clear that some components can be split off from the TeXEngineState struct: the memory array, the logger, etc.
    * At this stage, we still allow entangled behavior even for a "leaf" node. For instance, the TeXMemory needs to `succumb()`, or the logger needs to access `new_line_char()` from the eqtb. This will be done with member reference variables and callback functions for now. The TeXEngineState constructor will be responsible for setting these interdependencies.

- [x] Pass `TeXEngineState` everywhere: Modify every function to accept a reference to the `TeXEngineState` struct. Success means there is no longer a global state, and only `int main()` creates an engine state.

## Milestone 3: Actual Refactoring (120 hours-ish) -- Done

With the state encapsulated, this milestone tackles the internal logic and structure of the engine itself.

- [x] eliminate goto statements

- [x] refactored fontmanager to route calls through FontInterfaces, and replaced the old tfm functions with a LegacyFont class.

- [x] pageIR 

- [x] Lots of internal rearrangement

## Milestone 4: pdf output and otf fonts (60-ish? I've stopped keeping careful track) -- Done

- [x] harfbuzz for opentype fonts

- [x] basic unicode math 

- [x] basic pdf output

- [x] partial reorganization of texenginestate
    - [x] Reporter facade for logger / interaction manager / error handler
    - [x] ListBuilder class that owns par / align / box / math by composition (produce lists from tokens)

## Milestone 5: Tagging and architecture -- Done

- [x] better unicode math

- [x] more complete otf integration with harfbuzz. Generalize things like `get_ligature_interaction` to `shape_run`. Give OTF fonts access to traditional tex ligatures.

- [x] basic pdf and mathml tagging

## Milestone 6: Architecture, cleaning, improvements, part 1 -- Done

...Many of the above implementations are the basic version. There's lots of cleaning, refactoring, and improvement to work on. The goal is to carve nature at the joints; for now we've hacked at it with a spoon.

- [x] Null output driver 

- [x] "File registry" for more cohesive handling of file paths / names / extensions across engine and reporters

- [x] Cmake subsystem organiziation, and corresponding class / function organiztion
    - [x] Press
    - [x] Utils
    - [x] Diagnostics
    - [x] Assets
    - [x] Tagging
    - [x] Fonts
    - [x] State
    - [x] Hyphenation

## Milestone 7: Architecture, cleaning, improvements, part 2 -- Done

...Many of the above implementations are the basic version. There's lots of cleaning, refactoring, and improvement to work on. The goal is to carve nature at the joints; for now we've hacked at it with a spoon.

- [x]  make an iterator for the texMemory, replacing a lot of the `while (p!=nullword)` stuff
    - [x] use throughout where appropriate

- [x] Various primitives, etc
    - [x] tex engine version / existence
    - [x] update timer to align with pdftex (for l3kernel)

- [x] continued state decoupling and class organization.
    - [x] tokenReader -- ExpressionParser, MacroExpander, ValueScanner, ConditionalManager
    - [x] font manager and font interface need to be refactored. Font stores, TeX-related font interfaces, and then a simpler manager. The kind of thing we can pass around with no reference to the engine (i.e., what the output routines want to have)
    - [x] LineBreaker 
        - [x] extract a KnuthPlass core that is independent of the engine state
- [x] reorganize the cli so that we can actually use it, naturally, from outside of the build dir

## Milestone 8: Architecture, cleaning, improvements, part 3 (deeper font stuff, etc)

...getting better, but still lots of cleaning, refactoring, and improvement to work on. The goal is to carve nature at the joints; for now we've mangled it with a butter knife.

- [x] Rework the diagnostic system, focusing on separating out concerns and removing the possibility of logging heisenbugs.

- [x] Reorganize the TeXCore library -- split it up into subsystems so that the libraries fall into a real hierarchy instead of the current tangled mess

- [x] OTF reconstituter improvements

- [x] OTF Math 
    - [x] finish implementation of equivalent of unicode-math; make otf math fonts the default

- [x] font selection scheme and primitives for otf font features (see `docs/design/fonts.md`)

## Milestone 9: macro storage and dynamic memory -- Done

- [x] macros / immutable token sequences separate memory arrays / vectors? (`notes/tokenStore.md`)
- [x] system for ephemeral macros 

## Milestone 12: Basic HTML generation -- Done

Frustrated with trying to get videos in pfds to work, it's time to implement a fixed-layout html generator. Should be visually the same as pdf output

- [x] base class to handle common boilerplate and fonts

- [x] fixed-layout HTML

- [x] cleaning
    - [x] separate out harfbuzz subsetting to be used by both html and pdf
    - [x] implement a system of compression for html, with brotli only at level 9

- [x] primitive merging: things like `\pdfpageheight` should just be an alias for a more general pageheight macro, etc.

# Milestone 16: unicode input -- Done

Currently, the `input_character_map` just enforces 7 (7!)-bit input (but our nodes are arranged to have room for 21 bits). We should build out an actual unicode scanner that can hand the engine codepoints, and then start confronting all of the times that the number `256` is used in the codebase

- [x] unify char nodes and glyph nodes
- [x] input scanner
    - [x] fold in, e.g., uni-algo
- [x] hyphenation / reconstitution

# Milestone 17: dynamic and separated memory -- Done

- [x] strong typing of the pointer -> NodePtr (or similar), which will use 32 bits to hold both an index and a tag.
- [x] Split the monolithic vector of nodes into a small number of vectors, one for each different size of node / noad. Use the tagged pointer to index into the correct vector
- [x] greatly simplify the get_node mechanism, etc -- just a bunch of simple free lists

# Milestone 19: first strict-mode feature (auto-fmt) -- Done

- [x] auto-format generation... 
    * the idea would be something like `nematex --auto-checkpoint main.tex` checks for a `main.nema.fmt` file. If missing (or see below), parse main.tex, record dependencies, hit a `\checkpointformat`, dump the format with a manifest, and continue typesetting. If not missing, memory-map `main.tex`, find the checkpoint, tally up newlines (for error reporting), loads the fmt file, and points the scanner at the byte after the checkpoint. For dependencies, need to keep track of a manifest of every file opened and their hashes (for input) or names (for output). On load, read the manifest from the fmt file, check if the hashes are the same, and if any file has change just invalidate the cache of files.
    * need some rules, like "using this means the checkpoint primitive must be in main", etc

