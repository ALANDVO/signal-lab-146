# signal-lab-146 — Alan Vo

Current version: `1.1.0`.

> Work in progress. This checkpoint may be incomplete or fail tests. See PLAN.md and STATUS.md before use.


LLM inference in C/C++ - GPU-accelerated model execution.

## Quick Start

```bash
# Build
make

# Run CPU inference
./bin/llama-cli -m models/test-model.gguf -p "Hello"
```

## Features (Phase 1)
- [x] Project scaffolding
- [ ] Model loading (gguf format)
- [ ] CPU inference pipeline
- [ ] Vulkan backend (WIP)
- [ ] KV cache management

## Build Instructions

```bash
# From repository root
make
```

## Contact
- **Author**: Alan Vo
- **Website**: https://alanvo.net
- **X**: https://x.com/alanvoasi
- **Email**: alanvo@gmail.com

## License
MIT
