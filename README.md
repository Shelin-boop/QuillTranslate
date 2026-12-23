# QuillTranslate 0.1.1 RC2

[English and German installation guide](Guide.md) · [Desktop builds](https://github.com/Shelin-boop/QuillTranslate/actions/workflows/build.yml)

Translate German ↔ American English inside Quillbinder. Type or paste, or import a manuscript selection with optional nearby context. Switch between the inspector and a separate window without losing the text. Review alternatives, request an explanation, or check meaning before copying or inserting plain text.

**Requirements.** Quillbinder desktop 0.109.1 or later with the Qt 6.12 r2 runtime on x86-64 (AVX, BMI2 and SSE4.2). The package includes a CPU-only llama.cpp engine. Choose one Qwen3.5 model and confirm the download inside the translator. No server, second application, terminal or account is required. Only model downloads contact the network. The file provider is registry.ollama.ai. Each GGUF is verified against the pinned size and SHA-256 before installation. RC1 users need one new download.

**Limits.** Unsigned independent test package. Use a copy of your document. Review every translation. Try 4B on 16 GB. Treat 2B as experimental. Larger models are untested. No automatic hardware detection, direct GGUF import, dictionary database, glossary, background live translation or saved session history. No guarantee of unrestricted output or parity with DeepL. The interface uses German for German system locales and English otherwise.

## Building and testing

Use CMake 3.20+, C++17 and Qt 6 Widgets and Network. CI uses Qt 6.8.3 with MSVC on Windows or GCC on Linux, targeting the newer compatible Qt 6.12 desktop hosts. Use a clean build directory.

```
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release
ctest --test-dir build -C Release --output-on-failure
python package.py
```

The smoke test loads the plugin, uses a simulated editor selection and moves the session between views. For the optional offline test, set QT_REAL_TEST=1 and QT_MODEL_DIR to the directory containing the downloaded GGUF named by digest. QT_MODEL_INDEX defaults to 0 (2B) or use 1 (4B). Set QT_DOWNLOAD_TEST=1 with an empty QT_MODEL_DIR only to test a real network download (the test automatically confirms the selected model). Model files are released after each job. The benchmark directory contains historical RC1 comparisons with a different engine.

GPL-3.0. ToolApi.h is copied from [Quillbinder Translation Helper v0.109.3-rc10](https://github.com/Shelin-boop/Quillbinder_Collection/tree/v0.109.3-rc10/addons/translation-proofreading/source/third_party/quillbinder). The statically linked llama.cpp b8500 engine is MIT licensed. Qwen3.5 language data downloads separately under Apache 2.0. Both notices are included.

## Evaluating candidates

Start with [Qwen3.5 2B](https://huggingface.co/Qwen/Qwen3.5-2B) and [4B](https://huggingface.co/Qwen/Qwen3.5-4B). Compare [HY-MT1.5 1.8B](https://huggingface.co/tencent/HY-MT1.5-1.8B) using its recommended prompt separately. [Qwen4 9B Preview](https://huggingface.co/AGofficial/Qwen4-9b-Preview) is an experimental community reduction with English examples. Check German fidelity before considering distribution. No weights are included or endorsed.

Run `python benchmark/run.py` with Python 3.9+ to validate the dataset. For local chat servers with reasoning disabled, run e.g.

```
python benchmark/run.py --model local --output contextual.jsonl
python benchmark/run.py --model local --no-context --output isolated.jsonl
```

Use the server's model alias and optional --port (default 8080). Requests go to IPv4 loopback only. Ensure the server itself runs offline. References and grading notes stay out of prompts. Output files must be new.

Each pipe-separated case contains German, US English, alternative phrasing fragments, a semantic check, then optional register or paired German/English context before and optionally after. References are editorial drafts. Accept idiomatic equivalents. Blind reviewers to model identity and score meaning, naturalness and tone separately from 0 (failed) through 1 (minor issue) to 2 (fully preserved). Count reversals, omissions, refusals and invented details as meaning failures regardless of fluency. For isolated ambiguous inputs accept any defensible reading. Compare paired context cases separately.

Record model revision, quantization, server settings, hardware, peak RAM/VRAM and median latency alongside reviews. Test with Quillbinder open on 8 GB CPU-only, 16 GB CPU-only and 16 GB with 8 GB VRAM.
