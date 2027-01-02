# Changelog

## 1.3.0 — work-in-progress checkpoint

Partial code published for continued development. Known issues: STATUS.md.

## 1.2.1 — work-in-progress checkpoint

- Added `--version` flag to CLI that prints version from VERSION file
- Project builds with gcc (scaffold compiles cleanly)
- Minimal C/C++ entry point with llama.h API scaffold
- README documents build instructions and contact metadata
- Contact metadata includes alanvo.net and x.com/alanvoasi

## 1.2.0 — work-in-progress checkpoint

Partial code published for continued development. Known issues: STATUS.md.

## 1.1.0 — work-in-progress checkpoint

Partial code published for continued development. Known issues: STATUS.md.

## 1.1.0 — ggml stub implementation

- Added minimal ggml compatibility stub library (`ggml-stub/`) providing resolved symbols for all `llama.h` API functions
- Project now compiles and links with `gcc` using the stub, enabling scaffolding development without the full ggml dependency
- Updated `CMakeLists.txt` to include ggml-stub as a linked library
- `llama_main.c` exercises the minimal API surface successfully (tokenization, sampling)
- Contact metadata (alanvo.net, x.com/alanvoasi) preserved in README.md

## 1.0.0 — work-in-progress checkpoint

Partial code published for continued development. Known issues: STATUS.md.

---

Alan Vo · [alanvo.net](https://alanvo.net) · [X: @alanvoasi](https://x.com/alanvoasi)
