One of my deep motivations in this project is to learn things -- about how TeX works, about the LaTeX ecosystem, and about how to implement various things at the boundaries of my programming knowledge / experience. For the most part, I consider that inconsistent with using AI to write the code for me; in this document I intend to record the cases where I used AI (for the record: largely from the "Gemini" family of models from Google).

## Learning

Probably the most helpful use of LLMs for me so far: I've definitely asked chatbots to teach me any number of things (How does LaTeX organize it's test suite? What exactly is the MathML3.0 standard, and how does it interact with PDF accessibility / screen reader technology? What are standard ways to write parsers for programming languages? Etc). Some of these have been one-off chats, some have been "provide me with a structured sequence of things to read to teach myself such-and-such", and so on.

## Tests

Important parts of the cmake infrastructure were written by agents (including some of the `.cmake` comparison scripts, and a first draft of all of the python files used for parsing pdfs); some in chats, some via GeminiCLI and Antigravity. Several of the `.cpp` test executables were also drafted by LLMs, prompted in the TDD style of "here's the API I plan to implement, write a test suite for it".

I have noticed that many of these are often very basic "happy path" tests with lots of repeated boilerplate across files, but I frequently have not bothered to adjust them very much. This observation prompted me to record [this video](https://youtu.be/0BztuGIUyII).

## Source code

I once asked GeminiCLI to go through and add comments for many of the constants, global variables, etc etc, that were in the codebase at the time. The results were, for the most part, extremely unhelpful. The fact that I committed them anyway is a deep mark against this whole project.

The `KnuthSubtractivePRNG` header and implementation file were written via a "translate the implementation from the metafont `mf.web`)"-style prompt.

## Documentation

I offloaded the task of generating 1-line summaries of the new primitives and entries in the eqtb (`docs/primitives.md` and `docs/eqtb_entries.md`)... I lightly edited most but not all of these.
