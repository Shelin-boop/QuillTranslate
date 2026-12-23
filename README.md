# QuillTranslate 0.1 RC1

[English and German installation guide](Guide.md) · [Desktop builds](https://github.com/Shelin-boop/QuillTranslate/actions/workflows/build.yml)

Translate German ↔ American English inside Quillbinder. Type or paste, or import a manuscript selection with optional nearby context. Switch between the inspector and a separate window without losing the text. Review alternatives, request an explanation, or check meaning before copying or inserting plain text.

**Requirements.** Quillbinder desktop 0.109.1 or later with the matching Qt 6.12 r2 runtime, and [Ollama](https://ollama.com/download) running locally on its default port. Select one of four local Qwen3.5 sizes and download once. No model is bundled. Start with **4b** on 16 GB. Treat **2b** as experimental even for short passages. It reversed the speaker and listener in a request for help during testing.

**Limits.** This is an unsigned independent test package. Use a copy of your document. Generated explanations and checks can be wrong. Always review the result. RC1 has no automatic hardware detection, built-in engine, direct GGUF import, dictionary database, glossary, background live translation or saved session history. No guarantee of unrestricted output or parity with DeepL. The interface uses German for German system locales and English otherwise.

## Building and testing

Use CMake 3.20+, C++17 and Qt 6 Widgets and Network. CI uses Qt 6.8.3 with MSVC on Windows or GCC on Linux, targeting the newer compatible Qt 6.12 desktop hosts. Use a clean build directory.

```
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release
ctest --test-dir build -C Release --output-on-failure
python package.py
```

The smoke test loads the plugin, uses a simulated editor selection and moves the session between views. Set QT_REAL_TEST=1 to also require a live local 2b translation. Run `python benchmark/ollama_sample.py qwen3.5:4b` for the RC prompt sample. The general evaluation runner below uses a different prompt.

GPL-3.0. ToolApi.h is copied from [Quillbinder Translation Helper v0.109.3-rc10](https://github.com/Shelin-boop/Quillbinder_Collection/tree/v0.109.3-rc10/addons/translation-proofreading/source/third_party/quillbinder). Ollama and models are distributed separately under their own licenses.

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
