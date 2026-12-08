# Auto-checkpointed format files

TeX makes heavy use of `.fmt` files. Even though many documents follow a "the preamble rarely changes, and the document is compiled many times" lifecycle, the user experience of generating a custom format file (hence, avoiding repeatedly paying the cost of heavy package loading) is relatively poor.

The idea, in a nutshell: "Auto-checkpointing" will help enable the usual iterative authoring experience. Rather than re-parsing thousands of lines of macro packages (`\documentclass`, `\usepackage{...}`, preamble configuration) on every edit, NemaTeX captures a live, dependency-tracked snapshot of the engine state at the preamble boundary, and then resumes from that snapshot in subsequent runs. I want this to be as automatic as possible -- if I change the preamble, everything should just work, and that includes tweaking files in deeply nested input paths (or even providing a config file on a subsequent run that wasn't there on the first run).

## How to use

At the moment, this is set up with a *paired* use of a new primitive and a command-line flag, like this.

### document markup

There is a new primitive, `\checkpointformat`, that must be the only item on its own line, which should be placed in the document preamble. In the context of LaTeX that is probably immediately before a `\begin{document}` command, but with some restrictions (see below). A sample:
```latex
\documentclass[11pt]{article}
\usepackage{amsmath,amssymb,graphicx}
\usepackage{tikz}

\newcommand{\R}{\mathbb{R}}

% Mark the checkpoint boundary, alone on its line... this could have been earlier, but not later
\checkpointformat

\begin{document}
Remarkable!
\end{document}
```

### compilation

The command line flag is like this:
```bash
nematex --fmt=latex --auto-checkpoint main.tex
```
Under the hood, here's what happens. On the first (cold) run, the engine will track all opened files, parse the preamble, etc. When it encounters the `\checkpointformat` primitive, it snapshots the engine state (with a dependency manifest) into `main__nematex__checkpointed.fmt` in the same directory as `main.tex` (or in a dedicated output directory). It then continues typesetting the document body in the same process, as normal. On subsequent (hot) runs, the engine checks for this special format file, checks for changes in the preamble or to anything in the dependency manifest, etc. If nothing has been changed, the new format is loaded, and the scanner is set to the byte after the `\checkpointformat` primitive (with refreshed dynamic runtime parameters like `\time`), and carries on from there.

When `--auto-checkpoint` is not passed to the engine, `\checkpointformat` acts as a `\relax` no-op.

To make this portable across other engines, we just need to have a pattern that says "if NemaTeX, use this primitive, otherwise it corresponds to a no-op" pattern. In the context of LaTeX, this is as easy as doing
```latex
%earlier preamble
\providecommand{\checkpointformat}{}
\checkpointformat
\begin{document}
%rest of document
```

## Strict Mode Requirements

Here is what you have to opt into in order for this to work. If a document violates any of these requirements, NemaTeX does not abort or throw a fatal error: it simply emits an informative diagnostic event (`DiagStrictMode`), skips dumping the custom format, and continues running a normal one-pass compilation.

1. "Put `\checkpointformat` in your main `.tex` file, not inside an `\input` file" (`in_open == 1`, `input_ptr == 0`). The requirement is that `\checkpointformat` must reside directly in the root input file (`main.tex`), and not inside an input or include subfile. At this top level, all subsidiary preamble files (like LaTeX's `.cls`, `.sty`, `.def`) have completed reading and closed, and only `main.tex` is active in memory. This eliminates the need to serialize nested input stack frames (`input_stack`, `line_stack`). We could probably eventually get rid of this requirement, but it would be more work.

2. "Must be on its own line". The requirement is that `\checkpointformat` must be the final active token on its line (in the docs I'll just say "put it on its own line", but this is the real rule), with only trailing whitespace, tabs, or comments on the same physical line of the file. TeX decouples line reading from token scanning, and this rule makes it easier to avoid corrupting tokens following the primitive (and, e.g., makes it so I don't have to deal with the `new_line` vs `mid_line` state of the scanner).

3. "Must be before `\begin{document}`" (`save_ptr ==0`). The requirement is that `\checkpointformat` must be executed at the base scope level (`savestack.group_nesting_level == level_one` and `save_ptr == 0`), since we are not serializing the save stack. In practice, for a LaTeX document that means placing the primitive *before* `\begin{document}.`

4. "No unresolved if statements" (`condition_stack_head == nullword`). The requirement is that there are no unresolved `\if...` blocks when the `\checkpointformat` primitive is encountered. (Snapshotting in the middle of a conditional branch would require serializing conditional evaluation stacks and scanner skipping states).

5. "No open read/write files" (`\openin` / `\openout`). The requirement is that no file read or write streams can be active at checkpoint time. Re-opening, seeking, and truncating live OS file descriptors across separate processes is just going to be too fragile and fussy (and platform-dependent), and prohibiting open streams at the checkpoint guarantees that multi-pass `.aux` files on disk remain undisturbed, etc.

6. "No unboxed vertical spacing or completed page material" (`page_head` is empty). The requirement is that the current page list must be empty (`memory.link(memory.page_head) == nullword`) and `pagebuilder.output_routine_running == false`. This enforces Knuth's invariant for the `\dump` primitive. Whatsits and specials are fine -- they hang off of the `contrib_head` -- but we will not handle any nodes on `page_head`.

7. "No stray text or inline math in the preamble" (`cur_list.mode_field == vmode`). The requirement is that the engine must be in outer vertical mode (`semanticnest.cur_list.mode_field == vmode` and `semanticnest.nest_ptr == 0`) when it hits the checkpoint. If any stray preamble text or unclosed macros triggered `hmode` or `mmode`, an active paragraph / math list would be underway, but the semantic nest isn't serialized. I.e., snapshotting mid-paragraph won't work.

8. "Don't render graphics or diagrams into boxes before the checkpoint" (No pre-registered assets). The requirement is that no graphics, images, or vector assets may be registered before `\checkpointformat` (`asset_manager.asset_count() == 0` and `equivalents_table.last_asset() == 0`). If an author renders an image or diagram into a reusable box in the preamble (`\sbox{\mybox}{\includegraphics{logo.png}}`),  the `AssetManager` assigns an asset ID and stores it in the box node. But currently `AssetManager` payload buffers are not serialized in the format file, so on a subsequent run the `AssetManager` would be empty. Thus, for now, pre-rendered asset boxes must be defined after `\checkpointformat`.

## Assumptions about reloading from the checkpoint format

When reloading from an auto-generated checkpoint format, what gets reset, what gets restored, and what needs special care? Loading a snapshot isn't just about reading raw memory pages off disk; we have to re-synchronize the running engine with the current operating system, file state, and command-line intent. Here ar the invariants maintained by the engine:

1. Refreshing ephemeral runtime parameters. The dumped `eqtb` brings back the timestamps and parameters from the cold run. Immediately after deserializing, we call `equivalents_table.fix_date_and_time()` so `\time`, `\day`, `\month`, and `\year` reflect the current system clock rather than whenever the format was baked. We reseed the PRNG from system entropy so randomized packages don't output identical sequences on every incremental build. Finally, we sync the reporter with the deserialized `interaction_mode` while re-applying any explicit CLI overrides (tracked via `std::optional`, such as `--interaction` or `--synctex`) so user flags take precedence over whatever the preamble configured.

2. Safe string re-interning for job name and source path. `StringPool::deserialize()` wipes the pool tables and rebuilds them strictly from the format data. Any integer string index created before deserialization is completely invalid. To prevent segfaults or pointing at garbage strings, we preserve `cli_job_name` and `main_file_path` on the C++ side as `std::string`s, and intern them fresh into `StringPool` right after deserialization. We assign `jobname` to `eqtb` so macros like `\input{\jobname.aux}` resolve cleanly, and set `cur_input.name_field` so error reporting knows what file it is in.

3. Clean scanner bootstrap and diagnostic safety. On a hot run, we don't start reading `main.tex` from line 1. We open the file, seek the buffer cursor directly to `manifest.checkpoint_byte_offset`, and prime the input frame with `state_field = new_line`. Crucially, we initialize `start_field`, `loc_field`, and `limit_field` all to `scanner.first`. This forces the scanner to trigger `input_ln_from_memory()` on the very first token fetch, and it guarantees that TeX's error reporter (`show_context()`) won't read uninitialized memory if an author makes a typo on the first line of the document body.

4. Bypassing `\everyjob`. In standard TeX, loading a format queues the tokens stored in `\everyjob`. But for an auto-checkpointed run, `\everyjob` already ran during the cold run when `latex.fmt` was originally booted. Running it again right before `\begin{document}` would inject duplicate banner text or duplicate tokens into the input stream. When resuming from a checkpoint, we explicitly skip running `\everyjob`.

5. Re-linking the preamble vertical list (`contrib_head`). Packages like `geometry` (for page dimensions) or `hyperref` (for driver specials) emit whatsits into the main vertical list during the preamble. These nodes hang off `memory.contrib_head` and get saved in the format. But `SemanticNest` is instantiated fresh on startup, and its initial `tail` points to the empty sentinel. Right after deserializing memory, we have to call `semanticnest.initialize(memory)` to walk `contrib_head` and point `tail()` to the end of the existing chain. Otherwise, the very first vertical node emitted in the document body would overwrite the link on `contrib_head`, completely orphaning the preamble's layout specials.

6. Document-anchored "negative dependency" testing. LaTeX packages love doing things like `\IfFileExists{local.cfg}{\input{local.cfg}}{}`. If `local.cfg` wasn't there on Run 1, the package falls back to defaults. In order to catch things if an author later creates `local.cfg`, the manifest records local candidate paths that failed to resolve during the cold run (anchored to the document directory so running from another working directory doesn't throw it off). On Run 2, if any of those previously missing files suddenly exist on disk, the checkpoint is invalidated automatically.

7. Output directory routing. When `--output-directory` is passed, the format file (and its temporary swap file) is routed into that folder instead of sitting next to `main.tex`. This keeps build artifacts where the user expects them and avoids crashing with write-permission errors if the source directory is mounted read-only.
