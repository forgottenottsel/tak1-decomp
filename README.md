# Tak and the Power of Juju (PS2 US / SLUS-20519) — Clean-Room Decompilation

[![Matched Functions](https://img.shields.io/endpoint?url=https%3A%2F%2Fforgottenottsel.github.io%2Ftak1-decomp%2Fbadges%2Ffunctions.json)](https://forgottenottsel.github.io/tak1-decomp/)
[![Matched Code](https://img.shields.io/endpoint?url=https%3A%2F%2Fforgottenottsel.github.io%2Ftak1-decomp%2Fbadges%2Fcode.json)](https://forgottenottsel.github.io/tak1-decomp/)
[![Complete Units](https://img.shields.io/endpoint?url=https%3A%2F%2Fforgottenottsel.github.io%2Ftak1-decomp%2Fbadges%2Funits.json)](https://forgottenottsel.github.io/tak1-decomp/)

- **Live Progress Dashboard:** [https://forgottenottsel.github.io/tak1-decomp/](https://forgottenottsel.github.io/tak1-decomp/)
- **Raw Objdiff Report:** [`decomp/tak1/progress/report.json`](decomp/tak1/progress/report.json) (also uploaded as the `us_report` CI artifact)
- **Parent Port & Launcher Project:** [OpenTak (`forgottenottsel/OpenTak`)](https://github.com/forgottenottsel/OpenTak)

---

## About the Game

*Tak and the Power of Juju* is a 3D action-platformer released in **October 2003** for the PlayStation 2, developed by **Avalanche Software** and published by **THQ** and **Nickelodeon**. Players guide Tak through the world of the Pupanunu village using Juju magic, platforming abilities, and environmental puzzles to stop Tlaloc after he turns the villagers into sheep.

This repository targets the **USA NTSC PlayStation 2 release (`SLUS-20519` / `SLUS_205.19`)**, built on Avalanche Software's proprietary **Avalanche Engine v1** and compiled for the PS2 **Emotion Engine**:
- **CPU:** MIPS R5900 (64-bit integer with 128-bit **MMI** SIMD extensions)
- **FPU:** Single-precision IEEE-like MIPS COP1 floating-point unit
- **Vector Units:** VU0 (macro/micro mode math) and VU1 (custom geometry & skinning microprograms)
- **Graphics / Audio / I/O:** Graphics Synthesizer (GS), IOP, and SPU2

---

## About This Project & What We Are Doing

This repository is a **clean-room, byte-for-byte matching C and C++ decompilation** of `SLUS_205.19`.

- **Exact binary matching:** Every decompiled function under `decomp/tak1/src/` is compiled with authentic PS2 Emotion Engine compiler profiles (`SN ProDG ee-gcc 2.95.3-136`, `ee-gcc 2.95.3-114`, `ee-gcc 2.96`, `ee-gcc 2.95.2`, and `dvp-as` for VU1) and compared instruction-for-instruction (with relocation-aware checking) against the retail ELF by [`tools/decomp/verify_bytematch.py`](tools/decomp/verify_bytematch.py).
- **Zero fake matches:** We do not use `.word`, `.insn`, `.byte`, `.half`, or `__attribute__((naked))` stubs to fake C/C++ matches. Every verified match is genuine C or C++ that compiles identically on PS2 `ee-gcc` and cleanly passes 64-bit host `gcc -std=c11` / `g++ -std=c++11` syntax checks in CI.
- **Public progress tracking:** `verify_bytematch.py` emits standard `objdiff` `report.proto` v2 JSON at `decomp/tak1/progress/report.json`. On every push to `main`, GitHub Actions validates the report, runs the clean-room guard and host C11/C++11 checks, uploads the `us_report` artifact, and publishes the live [GitHub Pages dashboard](https://forgottenottsel.github.io/tak1-decomp/) and shields.io badges.
- **Relationship to OpenTak:** This repo holds the standalone public decompilation and progress tracker for *Tak 1*. Its clean-room reconstructed engine and gameplay functions feed directly into **OpenTak**, a multi-game native PC port, Vulkan 1.3 renderer, and ISO-to-Native launcher covering *Tak 1–4*.

---

## Current Progress

| Metric | Matched | Total | Percent |
| --- | ---: | ---: | ---: |
| Functions | 8,593 | 9,342 | 91.98% |
| Code (bytes) | 1,788,048 | 2,702,812 | 66.16% |
| Complete Units | 3,194 | 3,208 | 99.56% |

---

## AI Assistance & Tooling Disclosure

In the interest of full transparency, **both Google Gemini and Anthropic Claude models** have been used extensively throughout this project's decompilation effort, including:

- Reading and reverse-engineering MIPS R5900, FPU, VU0, and MMI disassembly and authoring matching C/C++ implementations.
- Building and iterating on decompilation tooling: automated MIPS-to-C/C++ lifters, register-allocation and instruction-ordering solvers, permuter harnesses, compiler-idiom regression tests, and automated verification & debugging loops.
- Maintaining clean-room repository exports, CI workflows, and progress reporting dashboards.

**Quality & verification:** AI-generated code is never assumed correct on its own. Every claimed match is mechanically verified byte-for-byte against the retail `SLUS_205.19` ELF by `verify_bytematch.py` using authentic PS2 compilers, and every commit is checked by the automated clean-room guard and host C11/C++11 syntax checks in GitHub Actions.

---

## Repository Layout

| Path | Contents |
| --- | --- |
| `decomp/common/` | Shared clean-room PS2 headers (`ps2_types.h`, `ps2_vu0_mmi.h`, `ps2_new.h`, `ee_math.h`, `ps2_syscalls.h`, etc.) |
| `decomp/tak1/src/` | Matched C (`.c`) and C++ (`.cpp`) translation units for `SLUS-20519` |
| `decomp/tak1/include/` | Tak 1 / Avalanche Engine v1 headers (`avalanche_cpp.h`, `avalanche_vu0_math.h`) |
| `decomp/tak1/vu1/` | VU1 microprogram metadata & overlays |
| `decomp/tak1/progress/` | Verified `objdiff` `report.json` (v2) and `functional.json` |
| `decomp/tak1/` | `objdiff.json`, `units.json`, `subsystems.json`, `symbol_addrs.txt`, `splat.yaml`, `compiler_id.json` |
| `tools/decomp/` | `verify_bytematch.py` (byte-match oracle) and `build_progress_site.py` (GitHub Pages & badge builder) |
| `.github/workflows/` | Automated clean-room guard, report validation, C11/C++11 syntax check, `us_report` artifact, and Pages deploy |

---

## Clean-Room Legal Notice

This repository contains **only** clean-room C/C++ source code, headers, metadata,
progress reports, and build/verification scripts. It contains **zero** copyrighted
game assets, disc images, or retail binaries (`SLUS-20519`).

To verify byte-for-byte matches locally, you must supply your own legally dumped
US PS2 copy of *Tak and the Power of Juju* (`SLUS_205.19`) placed under
`build/elf_cache/tak1/SLUS_205.19` (gitignored).

---

## Local Quickstart

### 1. Host C11 / C++11 syntax check (no retail binary required)

```bash
python3 - <<'PY'
import concurrent.futures, glob, subprocess, sys
c_files = sorted(glob.glob("decomp/tak1/src/*.c"))
cpp_files = sorted(glob.glob("decomp/tak1/src/*.cpp"))
def check(item):
    path, is_cpp = item
    cc = ["g++", "-std=c++11"] if is_cpp else ["gcc", "-std=c11"]
    r = subprocess.run(
        cc + ["-fsyntax-only", "-I", "decomp/common", "-I", "decomp/tak1/include", path],
        capture_output=True, text=True,
    )
    return path, r.returncode, r.stderr.strip()
tasks = [(p, False) for p in c_files] + [(p, True) for p in cpp_files]
with concurrent.futures.ThreadPoolExecutor() as ex:
    results = list(ex.map(check, tasks))
failed = [x for x in results if x[1] != 0]
print(f"Checked {len(c_files)} C + {len(cpp_files)} C++ files, failed={len(failed)}")
for path, _, err in failed[:10]:
    print(f"FAIL: {path}\n{err}", file=sys.stderr)
sys.exit(1 if failed else 0)
PY
```

### 2. Local byte-for-byte verification (requires local `SLUS_205.19` + PS2 toolchain)

```bash
python3 tools/decomp/verify_bytematch.py \
  --game tak1 \
  --elf-cache build/elf_cache \
  --out-dir decomp/tak1/progress \
  --flat-out
```
