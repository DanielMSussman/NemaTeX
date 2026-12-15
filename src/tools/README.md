# Tools

This directory contains standalone build-time command-line tools that live outside the main engine executable.

Right now, that's just one things: `nematex_indexer.cpp`. Instead of parsing TeX Live's text `ls-R` databases at startup or linking against `kpathsea`, NemaTeX uses compact binary file indices for asset and file lookup. The indexer scans either the local repository (`assets/` and `test/`) or TeX Live directory trees and writes out those binary index files using the `FileIndexWriter` format from [`utility/`](../utility/README.md). At runtime, the file lookup helpers in [`utility/`](../utility/README.md) read these indices to resolve `\input` files, fonts, and packages.
