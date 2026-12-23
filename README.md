# QuillTranslate

An offline German ↔ American English writing tool in development for Quillbinder on Windows and Linux. Planned views share an editable translation in the inspector and a detachable window. Authors can paste text or select a passage and optionally supply nearby sentences. No manuscript indexing.

This first milestone contains developer evaluation tools only. No installation or compilation is needed by authors at this stage.

## Evaluating candidates

Start with [Qwen3.5 2B](https://huggingface.co/Qwen/Qwen3.5-2B) and [4B](https://huggingface.co/Qwen/Qwen3.5-4B). Compare [HY-MT1.5 1.8B](https://huggingface.co/tencent/HY-MT1.5-1.8B) using its recommended prompt separately. [Qwen4 9B Preview](https://huggingface.co/AGofficial/Qwen4-9b-Preview) is an experimental community reduction with English examples. Check German fidelity before considering distribution. No weights are included or endorsed.

Run `python benchmark/run.py` with Python 3.9+ to validate the dataset. For local chat servers with reasoning disabled, run e.g.

```
python benchmark/run.py --model local --output contextual.jsonl
python benchmark/run.py --model local --no-context --output isolated.jsonl
```

Use the server's model alias and optional --port (default 8080). Requests go to IPv4 loopback only. Ensure the server itself runs offline. References and grading notes stay out of prompts. Output files must be new.

Each pipe-separated case contains German, US English, alternative phrasing fragments, a semantic check, then optional register or paired German/English context before and optionally after. References are editorial drafts. Accept idiomatic equivalents. Blind reviewers to model identity and score meaning, naturalness and tone separately from 0 (failed) through 1 (minor issue) to 2 (fully preserved). Count reversals, omissions, refusals and invented details as meaning failures regardless of fluency. For isolated ambiguous inputs accept any defensible reading. Compare paired context cases separately.

Record model revision, quantization, server settings, hardware, peak RAM/VRAM and median latency alongside reviews. Test with Quillbinder open on 8 GB CPU-only, 16 GB CPU-only and 16 GB with 8 GB VRAM. No performance results yet.
