# static-arena-c17

[![License: MIT](https://img.shields.io/badge/License-MIT-blue.svg)](LICENSE)
[![DOI](https://zenodo.org/badge/DOI/10.5281/zenodo.25305934.svg)](https://doi.org/10.5281/zenodo.25305934)
[![Standard: ISO C17](https://img.shields.io/badge/Standard-ISO%20C17-00599C.svg)]()
[![ORCID](https://img.shields.io/badge/ORCID-0009--0009--8291--4263-A6CE39.svg)](https://orcid.org/0009-0009-8291-4263)
[![Bitcoin Prior Art](https://img.shields.io/badge/Bitcoin%20Block-%23980431-F7931A.svg)](proof/registrarobra/README.md)

**Reproducible artifact for ZND-10:** *"Static Linear Arenas (Zero-Malloc) and Sub-4 KiB Stack Discipline (__chkstk) in Deterministic ISO C17"* (R. Morbeck, Merun Labs, Brasília, DF, Brazil).

## Overview

A zero-dependency ISO C17 artifact addressing the dual memory trap in systems C — dynamic heap jitter (`malloc`/`free`) and implicit Windows x64 `__chkstk` guard-page stack probes (`>= 4 KiB` frames):
1. **Static Disassembly Proof (`MSVC 19.50 x64 /O2`):** `stack_safe_3072b` (`36` insns) emits **`0` `__chkstk` calls**, whereas `stack_probe_4096b` (`39` insns) immediately injects `call __chkstk` at offset `0x05`.
2. **Fail-Closed Wraparound-Safe Arena:** verifies bit-exact parity (`0xfb6ae379`), peak working set (`9,600 B / 16,384 B`), and `2/2` fail-closed rejections (OOM + `size_t` wraparound).
3. **16.22x Allocation Speedup & 5.15x Tighter Dispersion (`ABBA r=15`):** `10,000` frames x `64` heterogeneous allocations (`32–384 B`).

## Quick Reproduction

### Linux / macOS (GCC or Clang)
```bash
make test
```

### Windows (MSVC x64 Developer Command Prompt)
```bat
build_msvc.bat
```

## Reference Results (`MSVC 19.50 x64 /O2`, `r = 15` ABBA, `10,000` frames x `64` allocs)

| Strategy / Symbol | Insns | `__chkstk` | Frame (`us`) | Per-Alloc (`ns`) | `rIQR` | Speedup |
| :--- | :---: | :---: | :---: | :---: | :---: | :---: |
| `stack_safe_3072b` (`< 4 KiB`) | `36` | **`0`** | --- | --- | --- | PASS |
| `stack_probe_4096b` (`>= 4 KiB`) | `39` | **`1` (`0x05`)** | --- | --- | --- | FAIL (Probe) |
| `HEAP_MALLOC_64` (`128` calls/frame) | `68` | `0` | `2.211` | `34.54` | `7.11%` | `1.00x` |
| **`STATIC_ARENA_64` (`0` heap calls)** | **`58`** | **`0`** | **`0.136`** | **`2.13`** | **`1.38%`** | **`16.22x`** (`rIQR 5.89%`) |

## Companion Papers & Provenance

- **Bilingual Preprints (`CC BY 4.0`):** [`paper/ZND-10_Static_Linear_Arenas_Stack_C17_EN.pdf`](paper/ZND-10_Static_Linear_Arenas_Stack_C17_EN.pdf) (`EN`) · [`paper/ZND-10_Arenas_Estaticas_Pilha_C17_PT-BR.pdf`](paper/ZND-10_Arenas_Estaticas_Pilha_C17_PT-BR.pdf) (`PT-BR`).
- **Prior-Art Anchoring (Bitcoin Block `#980431`):** Independent Bitcoin mainnet timestamping via RegistrarObra in [`proof/registrarobra/`](proof/registrarobra/README.md) (`TX 649e5a3540511b4a08b392751b2f48c07128f000c3e2c7defbe2efbcd43c861f` — 8-language certificates + `.ots` OpenTimestamps proofs).

## Methodology Note

*AI-Accelerated Research:* Conception, architecture, experimental hypotheses, engineering decisions, and full accountability belong to the human author (R. Morbeck, Merun Labs). AI coding and editorial assistants were used to accelerate drafting, typesetting, and bilingual editing; all benchmarks, disassembly audits, and formal proofs were executed deterministically on real hardware and are independently reproducible with the build/test scripts above.

## License

Code is released under the **MIT License** (`LICENSE`). Accompanying bilingual preprints (`EN` and `PT-BR`) in `paper/` and on Zenodo are licensed under **CC BY 4.0**.

## v1.2.0 Dual-Silicon Update (ACM/USENIX AE Guidelines)
- **Bare-Metal Linux v1.2 Verification ([`results/linux_arrow_lake_v12.txt`](results/linux_arrow_lake_v12.txt)):** `ABBA_SPEEDUP = 3.20×` (`rIQR 0.95% [PASS]`), `fail_closed = PASS (2/2)`, `stack_safe_3072b PASS` (`0 CHK`), and `stack_probe_4096b BLOCK` (`CHK=1` inline GCC stack-clash probe caught by `ISA Gate v1.2`).
