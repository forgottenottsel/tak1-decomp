# Tak and the Power of Juju (PS2 US / SLUS-20519) — Clean-Room Decompilation

[![Matched Functions](https://img.shields.io/endpoint?url=https%3A%2F%2Fforgottenottsel.github.io%2Ftak1-decomp%2Fbadges%2Ffunctions.json)](https://forgottenottsel.github.io/tak1-decomp/)
[![Matched Code](https://img.shields.io/endpoint?url=https%3A%2F%2Fforgottenottsel.github.io%2Ftak1-decomp%2Fbadges%2Fcode.json)](https://forgottenottsel.github.io/tak1-decomp/)
[![Complete Units](https://img.shields.io/endpoint?url=https%3A%2F%2Fforgottenottsel.github.io%2Ftak1-decomp%2Fbadges%2Funits.json)](https://forgottenottsel.github.io/tak1-decomp/)

- **Live Progress Dashboard:** [https://forgottenottsel.github.io/tak1-decomp/](https://forgottenottsel.github.io/tak1-decomp/)
- **Raw Objdiff Report:** [`decomp/tak1/progress/report.json`](decomp/tak1/progress/report.json) (also uploaded as the `us_report` CI artifact)

## Current Progress

| Metric | Matched | Total | Percent |
| --- | ---: | ---: | ---: |
| Functions | 6,709 | 9,454 | 70.96% |
| Code (bytes) | 743,044 | 2,704,720 | 27.47% |
| Complete Units | 1,347 | 1,380 | 97.61% |

## Clean-Room Legal Notice

This repository contains **only** clean-room C source code, headers, metadata,
progress reports, and build/verification scripts. It contains **zero** copyrighted
game assets, disc images, or retail binaries (`SLUS-20519`).

To verify byte-for-byte matches locally, you must supply your own legally dumped
US PS2 copy of *Tak and the Power of Juju* (`SLUS_205.19`) placed under
`build/elf_cache/tak1/SLUS_205.19` (gitignored).

## Local Quickstart

### 1. Host C11 syntax check (no retail binary required)

```bash
python3 - <<'PY'
import concurrent.futures, glob, subprocess, sys
files = sorted(glob.glob("decomp/tak1/src/*.c"))
def check(path):
    r = subprocess.run(
        ["gcc", "-std=c11", "-fsyntax-only", "-I", "decomp/common", "-I", "decomp/tak1/include", path],
        capture_output=True, text=True,
    )
    return path, r.returncode, r.stderr.strip()
with concurrent.futures.ThreadPoolExecutor() as ex:
    results = list(ex.map(check, files))
failed = [x for x in results if x[1] != 0]
print(f"Checked {len(results)} files, failed={len(failed)}")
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
