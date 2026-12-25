#!/usr/bin/env python3
"""OpenTak ByteMatch (bytematch.dev / objdiff report.proto v2) verification harness.

Compiles decompiled PS2 C units using the MIPS R5900 / LLVM MIPS toolchain into
an isolated temporary directory, extracts compiled function bytes from ELF
symbols via pyelftools, verifies exact byte-for-byte equality against extracted
retail SLUS_* ELFs in --elf-cache, and deterministically emits objdiff
report.proto v2 JSON (report.json) and functional.json.
"""

from __future__ import annotations

import argparse
import hashlib
import json
import os
import re
import shutil
import struct
import subprocess

COMPILE_TIMEOUT_S = int(os.environ.get("OPENTAK_COMPILE_TIMEOUT", "180"))
import sys
import tempfile
import zlib
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from typing import Any

from elftools.common.exceptions import ELFError
from elftools.elf.elffile import ELFFile
from elftools.elf.relocation import RelocationSection
from elftools.elf.sections import StringTableSection, SymbolTableSection

ELF_PARSE_ERRORS = (
    ELFError,
    OSError,
    ValueError,
    TypeError,
    LookupError,
    ArithmeticError,
    AttributeError,
    UnicodeError,
    struct.error,
    zlib.error,
)

GAME_IDS = ("tak1", "tak2", "tak3", "tak4")
VALID_CONFIDENCE = {"high", "medium", "low", "unrated"}
FILL_WORD_BYTES = b"\xcd\xcd\xcd\xcd"
FORBIDDEN_REPO_TOP_DIRS = {
    ".git",
    "isos",
    "art",
    "tools",
    "runtime",
    "sdk",
    "launcher",
    "games",
    "tests",
    "cmake",
    "docs",
}


VALID_COMPILER_KINDS = ("ee-gcc", "ee-gcc-2.96", "ee-gcc-2.95.3-114", "ee-gcc-2.95.3-136", "clang")
VALID_CODE_SECTIONS = (".text", "text.renderer3")
_LITERAL_SECTIONS = (".rodata", ".sdata")  # where ee-gcc keeps constants it loads from memory (.sdata: -G8)
R_MIPS_32 = 2
R_MIPS_26 = 4
R_MIPS_HI16 = 5
R_MIPS_LO16 = 6
R_MIPS_GPREL16 = 7


# The start-up function g++ writes for a file's global objects. It is local to its object file, so several units have one.
STATIC_INIT_NAME = "__static_initialization_and_destruction_0"


class ByteMatchError(RuntimeError):
    """Raised when ELF validation, compilation, or byte matching fails."""


def _resolve_compiler_binary(cand: str, label: str) -> str | None:
    if not cand:
        return None
    if "/" not in cand:
        return shutil.which(cand)
    try:
        return cand if Path(cand).is_file() else None
    except OSError as exc:
        raise ByteMatchError(f"{label} compiler inaccessible '{cand}': {exc}") from exc


def _is_ee_gcc_binary(compiler_path: str) -> bool:
    base = Path(compiler_path).name.lower()
    return "ee-gcc" in base or "mips64r5900el" in base or "r5900" in base


def _find_bundled_ee_gcc(repo_root: Path | None = None) -> str | None:
    candidates: list[Path] = []
    if repo_root is not None:
        candidates.append(repo_root / "cache" / "tools" / "ee-gcc" / "bin" / "ee-gcc")
    tool_relative = Path(__file__).resolve().parents[2] / "cache" / "tools" / "ee-gcc" / "bin" / "ee-gcc"
    if tool_relative not in candidates:
        candidates.append(tool_relative)
    for cand in candidates:
        found = _resolve_compiler_binary(str(cand), "bundled ee-gcc")
        if found:
            return found
    return None


def _find_bundled_ee_gcc_296(repo_root: Path | None = None) -> str | None:
    env_296 = os.environ.get("OPENTAK_EE_GCC_296", "").strip()
    if env_296:
        resolved = _resolve_compiler_binary(env_296, "OPENTAK_EE_GCC_296")
        if not resolved:
            raise ByteMatchError(f"OPENTAK_EE_GCC_296 compiler not found: {env_296}")
        return resolved
    candidates: list[Path] = []
    if repo_root is not None:
        candidates.append(repo_root / "cache" / "tools" / "ee-gcc-2.96" / "bin" / "ee-gcc")
    tool_relative = Path(__file__).resolve().parents[2] / "cache" / "tools" / "ee-gcc-2.96" / "bin" / "ee-gcc"
    if tool_relative not in candidates:
        candidates.append(tool_relative)
    for cand in candidates:
        found = _resolve_compiler_binary(str(cand), "bundled ee-gcc-2.96")
        if found:
            return found
    return None


def _find_wibo(repo_root: Path | None = None) -> str | None:
    env_wibo = os.environ.get("OPENTAK_WIBO", "").strip()
    if env_wibo:
        return _resolve_compiler_binary(env_wibo, "OPENTAK_WIBO")
    candidates: list[Path] = []
    if repo_root is not None:
        candidates.append(repo_root / "cache" / "tools" / "wibo")
    tool_relative = Path(__file__).resolve().parents[2] / "cache" / "tools" / "wibo"
    if tool_relative not in candidates:
        candidates.append(tool_relative)
    for cand in candidates:
        found = _resolve_compiler_binary(str(cand), "bundled wibo")
        if found:
            return found
    return shutil.which("wibo")


def _find_bundled_ee_gcc_2953_114(repo_root: Path | None = None) -> str | None:
    env_114 = os.environ.get("OPENTAK_EE_GCC_2953_114", "").strip()
    if env_114:
        resolved = _resolve_compiler_binary(env_114, "OPENTAK_EE_GCC_2953_114")
        if not resolved:
            raise ByteMatchError(f"OPENTAK_EE_GCC_2953_114 compiler not found: {env_114}")
        return resolved
    candidates: list[Path] = []
    if repo_root is not None:
        candidates.append(repo_root / "cache" / "tools" / "ee-gcc2.95.3-114" / "bin" / "ee-gcc.exe")
    tool_relative = Path(__file__).resolve().parents[2] / "cache" / "tools" / "ee-gcc2.95.3-114" / "bin" / "ee-gcc.exe"
    if tool_relative not in candidates:
        candidates.append(tool_relative)
    for cand in candidates:
        found = _resolve_compiler_binary(str(cand), "bundled ee-gcc-2.95.3-114")
        if found:
            return found
    return None


def _find_bundled_ee_gcc_2953_136(repo_root: Path | None = None) -> str | None:
    env_136 = os.environ.get("OPENTAK_EE_GCC_2953_136", "").strip()
    if env_136:
        resolved = _resolve_compiler_binary(env_136, "OPENTAK_EE_GCC_2953_136")
        if not resolved:
            raise ByteMatchError(f"OPENTAK_EE_GCC_2953_136 compiler not found: {env_136}")
        return resolved
    candidates: list[Path] = []
    repo_root_path = Path(repo_root) if repo_root is not None else None
    if repo_root_path is not None:
        candidates.append(repo_root_path / "cache" / "tools" / "ee-gcc2.95.3-136" / "bin" / "ee-gcc.exe")
    tool_relative = Path(__file__).resolve().parents[2] / "cache" / "tools" / "ee-gcc2.95.3-136" / "bin" / "ee-gcc.exe"
    if tool_relative not in candidates:
        candidates.append(tool_relative)
    for cand in candidates:
        found = _resolve_compiler_binary(str(cand), "bundled ee-gcc-2.95.3-136")
        if found:
            return found
    return None


def _resolve_ee_gcc_fallback(repo_root: Path | None = None) -> str | None:
    for cand in ("ee-gcc", "mips64r5900el-ps2-elf-gcc"):
        found = _resolve_compiler_binary(cand, cand)
        if found:
            return found
    return _find_bundled_ee_gcc(repo_root=repo_root)


def _find_compiler(
    compiler_mode: str = "auto",
    preferred_compiler: str | None = None,
    repo_root: Path | None = None,
) -> tuple[str, str]:
    """Locate the MIPS R5900 / PS2 compiler and return (path, kind).

    kind is 'ee-gcc' (Cygnus ee-gcc-2.95.2 / mips64r5900el-ps2-elf-gcc) or 'clang'.
    Selection precedence:
      - compiler_mode == 'ee-gcc': OPENTAK_EE_GCC -> ee-gcc on PATH -> mips64r5900el-ps2-elf-gcc -> bundled ee-gcc
      - compiler_mode == 'clang': OPENTAK_R5900_CC -> clang -> /usr/lib/llvm-18/bin/clang
      - compiler_mode == 'auto':
          OPENTAK_EE_GCC (if set) -> OPENTAK_R5900_CC (if set) ->
          (if preferred_compiler == 'ee-gcc': ee-gcc -> clang fallback) else (clang -> ee-gcc fallback)
    """
    if compiler_mode not in ("auto", "ee-gcc", "ee-gcc-2.96", "ee-gcc-2.95.3-114", "ee-gcc-2.95.3-136", "clang"):
        raise ByteMatchError(f"Unsupported compiler mode '{compiler_mode}'")
    if preferred_compiler is not None and preferred_compiler not in VALID_COMPILER_KINDS:
        raise ByteMatchError(
            f"Invalid preferred_compiler '{preferred_compiler}' (expected one of {VALID_COMPILER_KINDS})"
        )

    env_ee_gcc = os.environ.get("OPENTAK_EE_GCC", "").strip()
    env_cc = os.environ.get("OPENTAK_R5900_CC", "").strip()

    if compiler_mode == "ee-gcc-2.95.3-114":
        found_114 = _find_bundled_ee_gcc_2953_114(repo_root=repo_root)
        if found_114:
            return found_114, "ee-gcc"
        raise ByteMatchError(
            "No PS2 SN ProDG ee-gcc 2.95.3-114 compiler found (set OPENTAK_EE_GCC_2953_114 or install cache/tools/ee-gcc2.95.3-114/bin/ee-gcc.exe)"
        )

    if compiler_mode == "ee-gcc-2.95.3-136":
        found_136 = _find_bundled_ee_gcc_2953_136(repo_root=repo_root)
        if found_136:
            return found_136, "ee-gcc"
        raise ByteMatchError(
            "No PS2 SN ProDG ee-gcc 2.95.3-136 compiler found (set OPENTAK_EE_GCC_2953_136 or install cache/tools/ee-gcc2.95.3-136/bin/ee-gcc.exe)"
        )

    if compiler_mode == "ee-gcc-2.96":
        found_296 = _find_bundled_ee_gcc_296(repo_root=repo_root)
        if found_296:
            return found_296, "ee-gcc"
        raise ByteMatchError(
            "No PS2 ee-gcc 2.96 compiler found (set OPENTAK_EE_GCC_296 or install cache/tools/ee-gcc-2.96/bin/ee-gcc)"
        )

    if compiler_mode == "ee-gcc":
        if env_ee_gcc:
            resolved = _resolve_compiler_binary(env_ee_gcc, "OPENTAK_EE_GCC")
            if not resolved:
                raise ByteMatchError(f"OPENTAK_EE_GCC compiler not found: {env_ee_gcc}")
            return resolved, "ee-gcc"
        found = _resolve_ee_gcc_fallback(repo_root=repo_root)
        if found:
            return found, "ee-gcc"
        raise ByteMatchError(
            "No PS2 ee-gcc compiler found (set OPENTAK_EE_GCC or run tools/decomp/setup_ee_gcc.sh)"
        )

    if compiler_mode == "clang":
        if env_cc:
            resolved = _resolve_compiler_binary(env_cc, "OPENTAK_R5900_CC")
            if not resolved:
                raise ByteMatchError(f"OPENTAK_R5900_CC compiler not found: {env_cc}")
            kind = "ee-gcc" if _is_ee_gcc_binary(resolved) else "clang"
            return resolved, kind
        for cand in ("clang", "/usr/lib/llvm-18/bin/clang"):
            found = _resolve_compiler_binary(cand, cand)
            if found:
                return found, "clang"
        raise ByteMatchError(
            "No MIPS clang compiler found (expected 'clang' with --target=mipsel-unknown-elf or OPENTAK_R5900_CC)"
        )

    # compiler_mode == "auto"
    if env_ee_gcc:
        resolved = _resolve_compiler_binary(env_ee_gcc, "OPENTAK_EE_GCC")
        if not resolved:
            raise ByteMatchError(f"OPENTAK_EE_GCC compiler not found: {env_ee_gcc}")
        return resolved, "ee-gcc"

    if env_cc:
        resolved = _resolve_compiler_binary(env_cc, "OPENTAK_R5900_CC")
        if not resolved:
            raise ByteMatchError(f"OPENTAK_R5900_CC compiler not found: {env_cc}")
        kind = "ee-gcc" if _is_ee_gcc_binary(resolved) else "clang"
        return resolved, kind

    if preferred_compiler == "ee-gcc":
        found_ee = _resolve_ee_gcc_fallback(repo_root=repo_root)
        if found_ee:
            return found_ee, "ee-gcc"
        for cand in ("clang", "/usr/lib/llvm-18/bin/clang"):
            found = _resolve_compiler_binary(cand, cand)
            if found:
                return found, "clang"
    else:
        for cand in ("clang", "/usr/lib/llvm-18/bin/clang"):
            found = _resolve_compiler_binary(cand, cand)
            if found:
                return found, "clang"
        found_ee = _resolve_ee_gcc_fallback(repo_root=repo_root)
        if found_ee:
            return found_ee, "ee-gcc"

    raise ByteMatchError(
        "No MIPS compiler found (expected 'clang' with --target=mipsel-unknown-elf, OPENTAK_EE_GCC, or OPENTAK_R5900_CC)"
    )


def _load_json(path: Path) -> Any:
    try:
        if not path.is_file():
            raise ByteMatchError(f"Missing required JSON file: {path}")
        return json.loads(path.read_text(encoding="utf-8"))
    except (UnicodeDecodeError, OSError, ValueError) as exc:
        raise ByteMatchError(f"Failed to load JSON from {path}: {exc}") from exc


def _resolve_retail_elf(elf_cache: Path, game_id: str, game_info: dict[str, Any]) -> Path:
    boot_elf_raw = game_info.get("boot_elf")
    if not isinstance(boot_elf_raw, str) or not boot_elf_raw.strip():
        raise ByteMatchError(f"{game_id}: missing or invalid 'boot_elf' in games/games.json")
    boot_elf = boot_elf_raw.strip()

    try:
        if not elf_cache.is_dir():
            raise ByteMatchError(f"--elf-cache directory does not exist: {elf_cache}")

        candidates = [
            elf_cache / game_id / boot_elf,
            elf_cache / boot_elf,
        ]
        for cand in candidates:
            if cand.is_file():
                return cand

        matches = sorted(p for p in elf_cache.rglob(boot_elf) if p.is_file())
    except OSError as exc:
        raise ByteMatchError(
            f"Failed to access --elf-cache '{elf_cache}' while resolving '{boot_elf}' for {game_id}: {exc}"
        ) from exc

    if matches:
        return matches[0]

    raise ByteMatchError(f"Retail boot ELF '{boot_elf}' for {game_id} not found under {elf_cache}")


def _validate_and_map_retail_elf(
    elf_path: Path,
    game_id: str,
    game_info: dict[str, Any],
    required_sections: set[str] | None = None,
) -> tuple[bytes, list[tuple[int, int, int]], dict[str, tuple[int, int]], int | None]:
    if "elf_size" not in game_info:
        raise ByteMatchError(f"{game_id}: missing 'elf_size' in games/games.json")
    raw_elf_size = game_info["elf_size"]
    if isinstance(raw_elf_size, bool) or isinstance(raw_elf_size, float) or not isinstance(raw_elf_size, (int, str)):
        raise ByteMatchError(f"{game_id}: invalid 'elf_size' {raw_elf_size!r} in games/games.json")
    try:
        expected_size = int(raw_elf_size)
    except ValueError as exc:
        raise ByteMatchError(f"{game_id}: invalid 'elf_size' {raw_elf_size!r} in games/games.json") from exc
    if expected_size <= 0:
        raise ByteMatchError(f"{game_id}: invalid 'elf_size' {expected_size} in games/games.json")

    raw_sha = game_info.get("elf_sha256")
    if not isinstance(raw_sha, str) or not raw_sha.strip():
        raise ByteMatchError(f"{game_id}: missing or invalid 'elf_sha256' in games/games.json")
    expected_sha = raw_sha.strip().lower()

    named_sections: dict[str, tuple[int, int]] = {}
    retail_gp: int | None = None

    try:
        actual_size = elf_path.stat().st_size
        if actual_size == 0:
            raise ByteMatchError(f"{game_id}: retail ELF {elf_path} is empty (0 bytes)")
        if actual_size != expected_size:
            raise ByteMatchError(
                f"{game_id}: retail ELF size mismatch at {elf_path}: got {actual_size}, expected {expected_size}"
            )

        raw = elf_path.read_bytes()
        actual_sha = hashlib.sha256(raw).hexdigest().lower()
        if actual_sha != expected_sha:
            raise ByteMatchError(
                f"{game_id}: retail ELF SHA-256 mismatch at {elf_path}: got {actual_sha}, expected {expected_sha}"
            )

        with elf_path.open("rb") as fh:
            elf = ELFFile(fh)
            if elf["e_ident"]["EI_CLASS"] != "ELFCLASS32" or elf["e_ident"]["EI_DATA"] != "ELFDATA2LSB":
                raise ByteMatchError(f"{game_id}: {elf_path} is not little-endian ELF32")
            if elf["e_type"] != "ET_EXEC" or elf["e_machine"] != "EM_MIPS":
                raise ByteMatchError(
                    f"{game_id}: {elf_path} unexpected ELF type/machine ({elf['e_type']}/{elf['e_machine']})"
                )
            pt_loads: list[tuple[int, int, int]] = []
            for seg in elf.iter_segments():
                if seg["p_type"] == "PT_LOAD":
                    pt_loads.append((int(seg["p_vaddr"]), int(seg["p_offset"]), int(seg["p_filesz"])))
            if not pt_loads:
                raise ByteMatchError(f"{game_id}: {elf_path} has no PT_LOAD segments")

            reginfo_sec = elf.get_section_by_name(".reginfo")
            if reginfo_sec is not None:
                reg_data = reginfo_sec.data()
                if len(reg_data) >= 24:
                    retail_gp = struct.unpack_from("<I", reg_data, 20)[0]

            for sec_name in sorted(required_sections or ()):
                if sec_name == ".text":
                    continue
                sec = elf.get_section_by_name(sec_name)
                if sec is None:
                    raise ByteMatchError(
                        f"{game_id}: retail ELF {elf_path} missing required section '{sec_name}'"
                    )
                named_sections[sec_name] = (int(sec["sh_addr"]), int(sec["sh_size"]))
    except ELF_PARSE_ERRORS as exc:
        raise ByteMatchError(f"{game_id}: invalid retail ELF '{elf_path}': {exc}") from exc

    return raw, pt_loads, named_sections, retail_gp


# The retail image last read through _read_retail_bytes; jump-table checks read the retail table from it.
_RETAIL_IMAGE: tuple[bytes, list[tuple[int, int, int]]] | None = None


def _read_retail_bytes(
    raw_elf: bytes, pt_loads: list[tuple[int, int, int]], vaddr: int, size: int
) -> bytes:
    global _RETAIL_IMAGE
    _RETAIL_IMAGE = (raw_elf, pt_loads)
    if size <= 0:
        raise ByteMatchError(f"Invalid target function size {size} at 0x{vaddr:08x}")
    for p_vaddr, p_offset, p_filesz in pt_loads:
        if p_vaddr <= vaddr and (vaddr + size) <= (p_vaddr + p_filesz):
            off = p_offset + (vaddr - p_vaddr)
            if 0 <= off and off + size <= len(raw_elf):
                return raw_elf[off : off + size]
    raise ByteMatchError(
        f"Virtual address range [0x{vaddr:08x}, 0x{vaddr + size:08x}) is outside PT_LOAD"
    )


# Most of tak1's float code was built by an ee-gcc 2.95.x whose `divsf3`, `sqrtsf2` and `rsqrtsf2` output
# templates work around the EE FPU divide-unit bug: two nops before every div.s / sqrt.s / rsqrt.s, inside
# `.set noreorder`. SCE's own ee-gcc 2.9-ee-991111 and 2.96-ee-001003 carry exactly these templates
# (`%(nop\n\tnop\n\tdiv.s\t%0,%1,%2%)`); the 2.95.3-114/-136 builds we have do not. This marker in
# ee_gcc_flags asks for those templates: compile to assembly, emit the three instructions the way the
# workaround compilers do, then assemble. Only the compiler's own output templates change; the C source is
# compiled as is. It is never passed to the compiler.
# VU0 `vrsqrt` gets the same padding: every one in tak1 (9 of 9) has two nops in front. `vdiv` and `vsqrt` do
# not occur in the code checked, so they are left alone.
EE_FPU_NOPS_FLAG = "--opentak-ee-fpu-nops"
# Part of the console library was compiled by ee-gcc 2.9 but assembled by binutils 2.10 (the `as` that comes with
# ee-gcc 2.96), whose delay-slot and padding choices differ from those of the 2.9 assembler. This marker in
# ee_gcc_flags selects that assembler; it becomes the gcc driver's `-B` option, never reaching the compiler proper.
EE_AS_210_FLAG = "--opentak-ee-as-2.10"
_EE_FPU_BUG_RE = re.compile(r"^(\s*)(?:(?:div|sqrt|rsqrt)\.s|vrsqrt)\s")


def _apply_ee_fpu_nops(asm: str) -> str:
    """Rewrite ee-gcc assembly so each div.s/sqrt.s/rsqrt.s/vrsqrt is emitted as `.set noreorder; nop; nop; insn;
    .set reorder`, the workaround template. An instruction the compiler already put in a branch delay slot
    (inside its own noreorder block) is left alone: the workaround compilers never place one there."""
    out: list[str] = []
    noreorder = False
    for line in asm.split("\n"):
        st = line.strip()
        if st.startswith(".set"):
            if re.match(r"^\.set\s+noreorder\b", st):
                noreorder = True
            elif re.match(r"^\.set\s+reorder\b", st):
                noreorder = False
        m = _EE_FPU_BUG_RE.match(line)
        if m and not noreorder:
            ind = m.group(1)
            out.extend([f"{ind}.set\tnoreorder", f"{ind}nop", f"{ind}nop", line, f"{ind}.set\treorder"])
            continue
        out.append(line)
    return "\n".join(out)


# SN's assembler (ps2eeas, `-snas`) is one-pass: it only addresses an external through $gp when it already
# knows the symbol's size at the first use. ee-gcc 2.95.3 writes its `.extern sym, size` lines at the end of
# the file, so under -snas every extern access becomes an absolute lui/lw pair, while retail code assembled
# by SN uses $gp for those same small externs (with SN's nop padding around them). This marker models the
# retail build's ordering: the `.extern` lines are moved to the top of the assembly before it is assembled.
# The compiler's output is otherwise untouched. It is never passed to the compiler.
EE_EXTERNS_FIRST_FLAG = "--opentak-ee-externs-first"
# Selective variant: SN knew the size of only some externs at their first use (typically scalars defined or
# declared with a size earlier in the retail unit), so only those go through $gp while the rest stay absolute
# lui/lw macros. Drafts name such $gp-at-first-use scalars `av1_gp_*`; this marker hoists only their `.extern`
# lines and leaves every other `.extern` at the end, where ee-gcc wrote it.
EE_GP_EXTERNS_FIRST_FLAG = "--opentak-ee-gp-externs-first"
_EXTERN_DIRECTIVE_RE = re.compile(r"^\s*\.extern\s")
_GP_EXTERN_DIRECTIVE_RE = re.compile(r"^\s*\.extern\s+av1_gp_")


def _apply_ee_externs_first(asm: str, *, only_gp: bool = False) -> str:
    """Move `.extern` directives (all, or only the `av1_gp_*` ones) to the start of the assembly, keeping
    their relative order."""
    pat = _GP_EXTERN_DIRECTIVE_RE if only_gp else _EXTERN_DIRECTIVE_RE
    lines = asm.split("\n")
    ext = [ln for ln in lines if pat.match(ln)]
    if not ext:
        return asm
    rest = [ln for ln in lines if not pat.match(ln)]
    return "\n".join(ext + rest)


def _ee_as_210_option(repo_root: Path | None) -> str:
    """The driver option that makes ee-gcc assemble with the `as` of the bundled ee-gcc 2.96."""
    gcc_296 = _find_bundled_ee_gcc_296(repo_root=repo_root)
    as_dir = Path(gcc_296).resolve().parents[1] / "ee" / "bin" if gcc_296 else None
    if as_dir is None or not (as_dir / "as").is_file() or (as_dir / "cc1").exists():
        raise ByteMatchError(f"{EE_AS_210_FLAG} needs the assembler of ee-gcc 2.96 (cache/tools/ee-gcc-2.96/ee/bin/as)")
    return f"-B{as_dir}/"


def _compile_ee_with_fpu_nops(cmd: list[str], obj_path: Path) -> None:
    """Back-compatible entry: compile with the FPU workaround templates only."""
    _compile_ee_with_asm_fixups(cmd, obj_path, fpu_nops=True, externs_first=False)


def _compile_ee_with_asm_fixups(cmd: list[str], obj_path: Path, *, fpu_nops: bool, externs_first: bool,
                                gp_externs_first: bool = False, cwd: str | None = None) -> None:
    """Run an ee-gcc `-c` command as `-S`, apply the requested toolchain fixups (FPU workaround templates,
    `.extern` ordering), then assemble the result with the same driver and flags."""
    asm_raw = obj_path.with_suffix(".fpn_raw.s")
    asm_fix = obj_path.with_suffix(".fpn.s")
    i_c = cmd.index("-c")
    s_cmd = cmd[:i_c] + ["-S"] + cmd[i_c + 1:]
    s_cmd[s_cmd.index("-o") + 1] = str(asm_raw)
    try:
        cp = subprocess.run(s_cmd, capture_output=True, text=True, timeout=COMPILE_TIMEOUT_S, cwd=cwd)
        if cp.returncode != 0:
            raise ByteMatchError(f"Compilation failed for {cmd[i_c + 1]} (exit {cp.returncode}):\n{cp.stderr.strip()}")
        asm_txt = asm_raw.read_text(encoding="utf-8", errors="replace")
        if fpu_nops:
            asm_txt = _apply_ee_fpu_nops(asm_txt)
        if externs_first:
            asm_txt = _apply_ee_externs_first(asm_txt)
        elif gp_externs_first:
            asm_txt = _apply_ee_externs_first(asm_txt, only_gp=True)
        asm_fix.write_text(asm_txt, encoding="utf-8")
        a_cmd = [c for c in cmd[:i_c] if c not in ("-x", "c++", "c")] + ["-c", str(asm_fix), "-o", str(obj_path)]
        cp = subprocess.run(a_cmd, capture_output=True, text=True, timeout=COMPILE_TIMEOUT_S, cwd=cwd)
        if cp.returncode != 0:
            raise ByteMatchError(f"Assembly failed for {asm_fix} (exit {cp.returncode}):\n{cp.stderr.strip()}")
    except subprocess.TimeoutExpired as exc:
        raise ByteMatchError(f"Compilation timed out for {cmd[i_c + 1]}") from exc
    finally:
        for pth in (asm_raw, asm_fix):
            try:
                pth.unlink()
            except OSError:
                pass


def _compile_unit_to_obj(
    compiler: str,
    src_path: Path,
    common_inc: Path,
    obj_path: Path,
    compiler_cfg: dict[str, Any],
    compiler_kind: str = "clang",
    repo_root: Path | None = None,
) -> None:
    try:
        if not src_path.is_file():
            raise ByteMatchError(f"Missing decomp source file: {src_path}")
    except (OSError, ValueError) as exc:
        raise ByteMatchError(f"Failed to access decomp source file '{src_path}': {exc}") from exc

    opt = str(compiler_cfg.get("opt", "-O2"))
    flags_raw = compiler_cfg.get("flags", [])
    if not isinstance(flags_raw, list):
        raise ByteMatchError(f"units.json 'compiler.flags' must be a list, got {type(flags_raw).__name__}")
    extra_flags = [str(f) for f in flags_raw]
    is_cpp = src_path.suffix.lower() in (".cpp", ".cc", ".cxx") or str(
        compiler_cfg.get("language", "")
    ).lower() in ("c++", "cpp")
    game_inc = src_path.parent.parent / "include"
    inc_flags: list[str] = ["-I", str(common_inc)]
    if game_inc.is_dir():
        inc_flags.extend(["-I", str(game_inc)])
    extra_incs = compiler_cfg.get("include_dirs", [])
    if isinstance(extra_incs, list):
        for p_inc in extra_incs:
            inc_p = Path(str(p_inc))
            if inc_p.is_dir() and str(inc_p) not in inc_flags:
                inc_flags.extend(["-I", str(inc_p)])

    cwd: str | None = None
    if compiler_kind == "ee-gcc":
        # gcc hashes the text of inline asm statements together with the name of the source file, and stack slots can follow that
        # hash. So the compiler sees a name relative to the repository: the result must not depend on where the checkout is.
        src_arg = str(src_path)
        root = (repo_root or Path(__file__).resolve().parents[2]).resolve()
        if src_path.resolve().is_relative_to(root):
            cwd, src_arg = str(root), src_path.resolve().relative_to(root).as_posix()
            obj_path = obj_path.resolve()
            inc_flags = [f if f == "-I" else str(Path(f).resolve()) for f in inc_flags]
            if os.sep in compiler:
                compiler = str(Path(compiler).absolute())
        is_win_exe = compiler.lower().endswith(".exe") and os.name != "nt"
        default_ee_flags = ["-G8", "-fno-common"] if is_win_exe else ["-G8", "-fno-common", "-mips3", "-mcpu=r5900", "-mabi=eabi"]
        ee_flags_raw = compiler_cfg.get("ee_gcc_flags", default_ee_flags)
        ee_flags = [str(f) for f in ee_flags_raw] if isinstance(ee_flags_raw, list) else []
        fpu_nops = EE_FPU_NOPS_FLAG in ee_flags
        externs_first = EE_EXTERNS_FIRST_FLAG in ee_flags
        gp_externs_first = EE_GP_EXTERNS_FIRST_FLAG in ee_flags
        ee_flags = [f for f in ee_flags if f not in (EE_FPU_NOPS_FLAG, EE_EXTERNS_FIRST_FLAG, EE_GP_EXTERNS_FIRST_FLAG)]
        if EE_AS_210_FLAG in ee_flags:
            ee_flags = [_ee_as_210_option(repo_root) if f == EE_AS_210_FLAG else f for f in ee_flags]
        cpp_flags: list[str] = []
        if is_cpp:
            for fl in ("-fno-exceptions", "-fno-rtti"):  # the last flag wins, so never after its opposite
                if fl not in ee_flags and fl.replace("-fno-", "-f") not in ee_flags:
                    cpp_flags.append(fl)
        lang_flags = ["-x", "c++"] if is_cpp else []
        prefix: list[str] = []
        if is_win_exe:
            wibo = _find_wibo(repo_root=repo_root)
            if not wibo:
                raise ByteMatchError(
                    f"Windows compiler '{compiler}' requires 'wibo' (install cache/tools/wibo or set OPENTAK_WIBO)"
                )
            prefix = [str(Path(wibo).absolute()) if os.sep in wibo else wibo]
        cmd = [
            *prefix,
            compiler,
            opt,
            "-ffreestanding",
            *ee_flags,
            *cpp_flags,
            "-Wall",
            *inc_flags,
            *lang_flags,
            "-c",
            src_arg,
            "-o",
            str(obj_path),
        ]
        if fpu_nops or externs_first or gp_externs_first:
            _compile_ee_with_asm_fixups(cmd, obj_path, fpu_nops=fpu_nops, externs_first=externs_first,
                                        gp_externs_first=gp_externs_first, cwd=cwd)
            return
    else:
        target = str(compiler_cfg.get("target", "mipsel-unknown-elf"))
        arch = str(compiler_cfg.get("arch", "mips2"))
        abi = str(compiler_cfg.get("abi", "32"))
        cpp_flags = []
        if is_cpp:
            for fl in ("-fno-exceptions", "-fno-rtti"):  # the last flag wins, so never after its opposite
                if fl not in extra_flags and fl.replace("-fno-", "-f") not in extra_flags:
                    cpp_flags.append(fl)
        lang_flags = ["-x", "c++"] if is_cpp else []
        cmd = [
            compiler,
            f"--target={target}",
            f"-march={arch}",
            f"-mabi={abi}",
            opt,
            "-ffreestanding",
            *extra_flags,
            *cpp_flags,
            "-Wall",
            "-Wextra",
            "-Werror",
            *inc_flags,
            *lang_flags,
            "-c",
            str(src_path),
            "-o",
            str(obj_path),
        ]
    try:
        # ee-gcc under wibo occasionally hangs on pathological input; a hang is a failed compile.
        proc = subprocess.run(cmd, stdout=subprocess.PIPE, stderr=subprocess.PIPE, text=True, check=False,
                              timeout=COMPILE_TIMEOUT_S, cwd=cwd)
    except subprocess.TimeoutExpired as exc:
        raise ByteMatchError(f"Compiler '{compiler}' timed out after {COMPILE_TIMEOUT_S}s on {src_path}") from exc
    except (OSError, ValueError) as exc:
        raise ByteMatchError(f"Failed to invoke compiler '{compiler}' for {src_path}: {exc}") from exc
    if proc.returncode != 0:
        raise ByteMatchError(
            f"Compilation failed for {src_path} (exit {proc.returncode}):\n{proc.stderr.strip()}"
        )


def _extract_compiled_object_info(obj_path: Path) -> dict[str, Any]:
    funcs: dict[str, dict[str, Any]] = {}
    func_by_shndx_val: dict[tuple[int, int], str] = {}
    gp0 = 0
    try:
        with obj_path.open("rb") as fh:
            elf = ELFFile(fh)
            num_sections = elf.num_sections()
            symtab = elf.get_section_by_name(".symtab")
            if not isinstance(symtab, SymbolTableSection):
                raise ByteMatchError(f"Compiled object {obj_path} missing .symtab")

            symtab_link = int(symtab["sh_link"])
            if symtab_link < 0 or symtab_link >= num_sections:
                raise ByteMatchError(
                    f"Compiled object {obj_path} has out-of-range .symtab sh_link {symtab_link}"
                )
            if not isinstance(getattr(symtab, "stringtable", None), StringTableSection):
                raise ByteMatchError(
                    f"Invalid .symtab sh_link in {obj_path}: expected SHT_STRTAB section"
                )

            reginfo = elf.get_section_by_name(".reginfo")
            if reginfo is not None:
                reg_data = reginfo.data()
                if len(reg_data) >= 24:
                    gp0 = struct.unpack_from("<I", reg_data, 20)[0]

            num_syms = symtab.num_symbols()
            relocs_by_shndx: dict[int, list[dict[str, Any]]] = {}
            for sec in elf.iter_sections():
                if isinstance(sec, RelocationSection):
                    is_rela = bool(sec.is_RELA())
                    target_shndx = int(sec["sh_info"])
                    entries = relocs_by_shndx.setdefault(target_shndx, [])
                    for rel in sec.iter_relocations():
                        sym_idx = int(rel["r_info_sym"])
                        if sym_idx < 0 or sym_idx >= num_syms:
                            raise ByteMatchError(
                                f"Compiled object {obj_path} relocation in '{sec.name}' has invalid symbol index {sym_idx}"
                            )
                        sym = symtab.get_symbol(sym_idx)
                        sym_shndx = sym["st_shndx"]
                        if isinstance(sym_shndx, int) and not isinstance(sym_shndx, bool):
                            if not (0 <= sym_shndx < num_sections):
                                raise ByteMatchError(
                                    f"Relocation symbol '{sym.name}' has invalid section index {sym_shndx!r} in {obj_path}"
                                )
                            sym_sec_obj = elf.get_section(sym_shndx)
                            sym_sec_name = str(sym_sec_obj.name) if sym_sec_obj is not None else ""
                        else:
                            sym_sec_name = str(sym_shndx)
                        entries.append(
                            {
                                "r_offset": int(rel["r_offset"]),
                                "r_info_type": int(rel["r_info_type"]),
                                "is_rela": is_rela,
                                "r_addend": int(rel["r_addend"]) if is_rela else 0,
                                "sym_idx": sym_idx,
                                "sym_name": str(sym.name),
                                "sym_bind": str(sym["st_info"]["bind"]),
                                "sym_type": str(sym["st_info"]["type"]),
                                "sym_shndx": sym_shndx,
                                "sym_sec_name": sym_sec_name,
                                "sym_value": int(sym["st_value"]),
                            }
                        )

            for entries in relocs_by_shndx.values():
                for ent in entries:
                    if ent["sym_type"] == "STT_SECTION" and ent["sym_sec_name"].startswith(_LITERAL_SECTIONS):
                        data_sec = elf.get_section(ent["sym_shndx"])
                        ent["sym_sec_data"] = data_sec.data()
                        ent["sym_sec_relocs"] = relocs_by_shndx.get(ent["sym_shndx"], [])

            for sym in symtab.iter_symbols():
                if sym["st_info"]["type"] != "STT_FUNC":
                    continue
                size = int(sym["st_size"])
                shndx = sym["st_shndx"]
                if size <= 0:
                    continue
                if isinstance(shndx, bool) or not isinstance(shndx, int) or not (0 <= shndx < num_sections):
                    raise ByteMatchError(
                        f"Symbol '{sym.name}' has invalid section index {shndx!r} in {obj_path}"
                    )
                sec = elf.get_section(shndx)
                if sec is None:
                    raise ByteMatchError(
                        f"Symbol '{sym.name}' references missing section {shndx} in {obj_path}"
                    )
                sec_data = sec.data()
                val = int(sym["st_value"])
                if val < 0 or val + size > len(sec_data):
                    raise ByteMatchError(
                        f"Symbol '{sym.name}' bounds [{val}, {val + size}) exceed section '{sec.name}' in {obj_path}"
                    )
                fn_relocs = [
                    rel for rel in relocs_by_shndx.get(shndx, ()) if val <= rel["r_offset"] < val + size
                ]
                fn_relocs.sort(key=lambda r: r["r_offset"])
                funcs[sym.name] = {
                    "bytes": sec_data[val : val + size],
                    "shndx": shndx,
                    "st_value": val,
                    "st_size": size,
                    "sec_name": str(sec.name),
                    "relocs": fn_relocs,
                }
                if sym.name:
                    func_by_shndx_val.setdefault((shndx, val), sym.name)
    except ELF_PARSE_ERRORS as exc:
        raise ByteMatchError(f"Failed to parse compiled object '{obj_path}': {exc}") from exc
    return {
        "gp0": gp0,
        "funcs": funcs,
        "func_by_shndx_val": func_by_shndx_val,
    }


def _extract_compiled_functions(obj_path: Path) -> dict[str, tuple[bytes, int]]:
    info = _extract_compiled_object_info(obj_path)
    return {
        name: (entry["bytes"], len(entry["relocs"]))
        for name, entry in info["funcs"].items()
    }


def _is_linker_fill(name: str, data: bytes) -> bool:
    low = name.lower()
    if "fill" in low or "cdcdcdcd" in low:
        return True
    if len(data) >= 4 and len(data) % 4 == 0:
        if data == FILL_WORD_BYTES * (len(data) // 4):
            return True
    return False


def _compute_word_fuzzy_percent(compiled: bytes, retail: bytes) -> float:
    if compiled == retail:
        return 100.0
    n_words = max(len(compiled) // 4, len(retail) // 4, 1)
    min_words = min(len(compiled) // 4, len(retail) // 4)
    same = 0
    for i in range(min_words):
        if compiled[i * 4 : i * 4 + 4] == retail[i * 4 : i * 4 + 4]:
            same += 1
    pct = round(100.0 * same / n_words, 2)
    return min(pct, 99.9)


def _make_measures(
    *,
    total_code: int,
    matched_code: int,
    complete_code: int,
    total_data: int,
    matched_data: int,
    complete_data: int,
    total_functions: int,
    matched_functions: int,
    total_units: int,
    complete_units: int,
    fuzzy_sum: float,
) -> dict[str, Any]:
    def _pct(num: int, den: int) -> float:
        if den <= 0:
            return 0.0
        return round(100.0 * num / den, 4)

    fuzzy_pct = round(fuzzy_sum / total_code, 4) if total_code > 0 else 0.0
    fuzzy_pct = max(0.0, min(100.0, fuzzy_pct))

    return {
        "fuzzy_match_percent": fuzzy_pct,
        "total_code": total_code,
        "matched_code": matched_code,
        "matched_code_percent": _pct(matched_code, total_code),
        "total_data": total_data,
        "matched_data": matched_data,
        "matched_data_percent": _pct(matched_data, total_data),
        "total_functions": total_functions,
        "matched_functions": matched_functions,
        "matched_functions_percent": _pct(matched_functions, total_functions),
        "complete_code": complete_code,
        "complete_code_percent": _pct(complete_code, total_code),
        "complete_data": complete_data,
        "complete_data_percent": _pct(complete_data, total_data),
        "total_units": total_units,
        "complete_units": complete_units,
    }


def _load_symbol_addrs_functions(symbol_addrs_path: Path) -> list[tuple[int, str, int]]:
    """Parse type:func entries (vram, name, size) from symbol_addrs.txt, deduplicated by VRAM."""
    line_re = re.compile(r"^([A-Za-z0-9_.$@]+)\s*=\s*(0x[0-9a-fA-F]+)\s*;")
    size_re = re.compile(r"size:(0x[0-9a-fA-F]+|\d+)")
    seen_vrams: set[int] = set()
    entries: list[tuple[int, str, int]] = []
    for raw_line in symbol_addrs_path.read_text(encoding="utf-8", errors="replace").splitlines():
        line = raw_line.strip()
        if not line or line.startswith("//") or line.startswith("#"):
            continue
        if "type:func" not in line:
            continue
        m_decl = line_re.match(line)
        m_size = size_re.search(line)
        if not m_decl or not m_size:
            continue
        name = m_decl.group(1)
        low_name = name.lower()
        if "cdcdcdcd" in low_name or "fill" in low_name:
            continue
        vram = int(m_decl.group(2), 16)
        sz_tok = m_size.group(1)
        sz = int(sz_tok, 16) if sz_tok.lower().startswith("0x") else int(sz_tok, 10)
        if sz <= 0 or vram in seen_vrams:
            continue
        seen_vrams.add(vram)
        entries.append((vram, name, sz))
    return entries


def _resolve_path(path: Path, label: str) -> Path:
    try:
        return path.resolve()
    except (OSError, RuntimeError, ValueError) as exc:
        raise ByteMatchError(f"Failed to resolve {label} '{path}': {exc}") from exc


def _nearest_existing_path(path: Path) -> Path:
    cur = path
    try:
        while not cur.exists() and not cur.is_symlink():
            parent = cur.parent
            if parent == cur:
                break
            cur = parent
    except (OSError, ValueError) as exc:
        raise ByteMatchError(f"Failed to inspect path '{cur}': {exc}") from exc
    return cur


def _is_allowed_decomp_progress_path(
    rel_parts: tuple[str, ...], game_id: str | None = None
) -> bool:
    if game_id not in GAME_IDS:
        return False
    return (
        len(rel_parts) >= 3
        and rel_parts[1] == game_id
        and rel_parts[2] == "progress"
    )


def _validate_out_dir_path(
    out_dir: Path, repo_root: Path, *, game_id: str | None = None
) -> Path:
    if any(part.lower() == ".git" for part in out_dir.parts):
        raise ByteMatchError(f"--out-dir '{out_dir}' targets protected '.git' directory")

    try:
        if out_dir.exists() or out_dir.is_symlink():
            if not out_dir.is_dir():
                raise ByteMatchError(f"--out-dir '{out_dir}' exists and is not a directory")
        else:
            ancestor = _nearest_existing_path(out_dir)
            if (ancestor.exists() or ancestor.is_symlink()) and not ancestor.is_dir():
                raise ByteMatchError(
                    f"--out-dir '{out_dir}' has non-directory ancestor '{ancestor}'"
                )
    except (OSError, ValueError) as exc:
        raise ByteMatchError(f"Failed to access --out-dir '{out_dir}': {exc}") from exc

    resolved_out = _resolve_path(out_dir, "--out-dir")

    if any(part.lower() == ".git" for part in resolved_out.parts):
        raise ByteMatchError(f"--out-dir '{resolved_out}' resolves inside protected '.git' directory")

    git_roots: list[Path] = [_resolve_path(repo_root, "--repo-root")]
    try:
        probe_parent = _nearest_existing_path(resolved_out)
        while probe_parent != probe_parent.parent and any(
            part.lower() == ".git" for part in probe_parent.parts
        ):
            probe_parent = probe_parent.parent
        if probe_parent.is_dir():
            git_top = subprocess.run(
                ["git", "-C", str(probe_parent), "rev-parse", "--show-toplevel"],
                text=True,
                capture_output=True,
                check=False,
            )
            if git_top.returncode == 0 and git_top.stdout.strip():
                detected_root = _resolve_path(Path(git_top.stdout.strip()), "git toplevel")
                if detected_root not in git_roots:
                    git_roots.append(detected_root)

        for groot in git_roots:
            if resolved_out == groot:
                raise ByteMatchError(f"--out-dir '{resolved_out}' cannot be the repository root")
            if groot in resolved_out.parents:
                rel = resolved_out.relative_to(groot)
                rel_posix = rel.as_posix()
                first_seg = rel.parts[0].lower()
                if first_seg in FORBIDDEN_REPO_TOP_DIRS:
                    raise ByteMatchError(
                        f"--out-dir '{rel_posix}' targets protected repository path '{rel.parts[0]}/'"
                    )
                if first_seg == "decomp":
                    if not _is_allowed_decomp_progress_path(rel.parts, game_id=game_id):
                        raise ByteMatchError(
                            f"--out-dir '{rel_posix}' targets protected decomp source/config path"
                        )
                elif (groot / ".git").exists():
                    ls_res = subprocess.run(
                        ["git", "-C", str(groot), "ls-files", "--", rel_posix],
                        text=True,
                        capture_output=True,
                        check=False,
                    )
                    if ls_res.returncode == 0 and ls_res.stdout.strip():
                        raise ByteMatchError(
                            f"--out-dir '{rel_posix}' contains git-tracked files and is forbidden"
                        )

        if resolved_out.exists():
            if not resolved_out.is_dir():
                raise ByteMatchError(f"--out-dir '{resolved_out}' is not a directory")
            if not os.access(resolved_out, os.W_OK | os.X_OK):
                raise ByteMatchError(f"--out-dir '{resolved_out}' is not writable")
        else:
            nearest = _nearest_existing_path(resolved_out)
            if not nearest.is_dir() or not os.access(nearest, os.W_OK | os.X_OK):
                raise ByteMatchError(f"--out-dir '{resolved_out}' parent '{nearest}' is not writable")
    except OSError as exc:
        raise ByteMatchError(f"Failed to validate --out-dir '{out_dir}': {exc}") from exc

    return resolved_out


def _atomic_write_json(path: Path, payload: Any) -> None:
    try:
        if path.is_symlink():
            raise ByteMatchError(f"Refusing to write through symlink output path: {path}")
        path.parent.mkdir(parents=True, exist_ok=True)
        text = json.dumps(payload, indent=2) + "\n"
        tmp_path = path.with_suffix(path.suffix + ".tmp")
        if tmp_path.is_symlink():
            raise ByteMatchError(f"Refusing to write through symlink temp path: {tmp_path}")
        tmp_path.write_text(text, encoding="utf-8")
        os.replace(tmp_path, path)
    except (OSError, ValueError) as exc:
        raise ByteMatchError(f"Failed to write output JSON '{path}': {exc}") from exc


_HEX_VRAM_RE = re.compile(r"^0[xX][0-9a-fA-F]+$")
_SIZE_STR_RE = re.compile(r"^(?:0[xX][0-9a-fA-F]+|[0-9]+)$")


def _parse_u32_addr(raw: Any, ctx_label: str, field_name: str = "vram") -> int:
    if isinstance(raw, bool) or isinstance(raw, float) or not isinstance(raw, (int, str)):
        raise ByteMatchError(f"{ctx_label}: invalid {field_name} {raw!r} (expected hex string or int)")
    if isinstance(raw, str):
        s = raw.strip()
        if not _HEX_VRAM_RE.fullmatch(s):
            raise ByteMatchError(f"{ctx_label}: invalid hex {field_name} {raw!r}")
        try:
            val = int(s, 16)
        except ValueError as exc:
            raise ByteMatchError(f"{ctx_label}: invalid hex {field_name} {raw!r}") from exc
    else:
        val = int(raw)
    if val < 0 or val > 0xFFFFFFFF:
        raise ByteMatchError(f"{ctx_label}: {field_name} 0x{val:x} out of 32-bit range")
    return val


def _parse_fn_vram(fn_spec: dict[str, Any], ctx_label: str) -> int:
    if "vram" not in fn_spec:
        raise ByteMatchError(f"{ctx_label}: missing 'vram' field")
    return _parse_u32_addr(fn_spec["vram"], ctx_label, "vram")


def _parse_fn_size(fn_spec: dict[str, Any], ctx_label: str) -> int:
    if "size" not in fn_spec:
        raise ByteMatchError(f"{ctx_label}: missing 'size' field")
    raw = fn_spec["size"]
    if isinstance(raw, bool) or isinstance(raw, float) or not isinstance(raw, (int, str)):
        raise ByteMatchError(f"{ctx_label}: invalid function size {raw!r}")
    if isinstance(raw, str):
        s = raw.strip()
        if not _SIZE_STR_RE.fullmatch(s):
            raise ByteMatchError(f"{ctx_label}: invalid function size {raw!r}")
        try:
            return int(s, 16) if s.lower().startswith("0x") else int(s, 10)
        except ValueError as exc:
            raise ByteMatchError(f"{ctx_label}: invalid function size {raw!r}") from exc
    return int(raw)


def _parse_reloc_map(raw: Any, ctx_label: str, field_name: str) -> dict[str, int]:
    if not isinstance(raw, dict):
        raise ByteMatchError(f"{ctx_label}: '{field_name}' must be a JSON object")
    out: dict[str, int] = {}
    for k, v in raw.items():
        if not isinstance(k, str) or not k.strip():
            raise ByteMatchError(f"{ctx_label}: '{field_name}' keys must be non-empty strings, got {k!r}")
        out[k] = _parse_u32_addr(v, f"{ctx_label} ({field_name}[{k!r}])", field_name)
    return out


def _validate_compiler_cfg(game_id: str, compiler_cfg: dict[str, Any]) -> tuple[str | None, int | None]:
    preferred_compiler: str | None = None
    if "preferred_compiler" in compiler_cfg:
        raw_pref = compiler_cfg["preferred_compiler"]
        if not isinstance(raw_pref, str) or raw_pref not in VALID_COMPILER_KINDS:
            raise ByteMatchError(
                f"{game_id}: invalid compiler.preferred_compiler {raw_pref!r} "
                f"(expected one of {VALID_COMPILER_KINDS})"
            )
        preferred_compiler = raw_pref

    gp_value: int | None = None
    if "gp_value" in compiler_cfg:
        gp_value = _parse_u32_addr(compiler_cfg["gp_value"], f"{game_id}: compiler", "gp_value")

    if "ee_gcc_flags" in compiler_cfg:
        raw_ee_flags = compiler_cfg["ee_gcc_flags"]
        if not isinstance(raw_ee_flags, list) or not all(isinstance(item, str) for item in raw_ee_flags):
            raise ByteMatchError(f"{game_id}: compiler.ee_gcc_flags must be a list of strings")

    if "flags" in compiler_cfg:
        raw_flags = compiler_cfg["flags"]
        if not isinstance(raw_flags, list) or not all(isinstance(item, str) for item in raw_flags):
            raise ByteMatchError(f"{game_id}: compiler.flags must be a list of strings")

    return preferred_compiler, gp_value


def _validate_units_manifest(game_id: str, unit_defs: list[Any], game_dir: Path | None = None) -> set[str]:
    seen_units: set[str] = set()
    seen_fns: set[str] = set()
    ranges: list[tuple[int, int, str, str]] = []
    required_sections: set[str] = set()
    resolved_game_dir = game_dir.resolve() if game_dir is not None else None

    for unit in unit_defs:
        if (
            not isinstance(unit, dict)
            or not isinstance(unit.get("name"), str)
            or not unit["name"].strip()
            or not isinstance(unit.get("source"), str)
            or not unit["source"].strip()
        ):
            raise ByteMatchError(f"{game_id}: invalid unit entry in units.json")
        unit_name = unit["name"]
        if unit_name in seen_units:
            raise ByteMatchError(f"{game_id}: duplicate unit name '{unit_name}' in units.json")
        seen_units.add(unit_name)

        unit_ctx = f"{game_id} ({unit_name})"
        if "compiler" in unit:
            u_comp = unit["compiler"]
            if not isinstance(u_comp, str) or u_comp not in VALID_COMPILER_KINDS:
                raise ByteMatchError(
                    f"{unit_ctx}: invalid unit compiler {u_comp!r} (expected one of {VALID_COMPILER_KINDS})"
                )
        if "opt" in unit and not isinstance(unit["opt"], str):
            raise ByteMatchError(f"{unit_ctx}: unit 'opt' must be a string")
        if "ee_gcc_flags" in unit:
            u_flags = unit["ee_gcc_flags"]
            if not isinstance(u_flags, list) or not all(isinstance(item, str) for item in u_flags):
                raise ByteMatchError(f"{unit_ctx}: unit 'ee_gcc_flags' must be a list of strings")
        if "relocs" in unit:
            _parse_reloc_map(unit["relocs"], unit_ctx, "relocs")
        if "section_relocs" in unit:
            _parse_reloc_map(unit["section_relocs"], unit_ctx, "section_relocs")

        src_rel = unit["source"].strip()
        if (
            "\x00" in src_rel
            or src_rel.startswith(("/", "\\"))
            or Path(src_rel).is_absolute()
            or (len(src_rel) >= 2 and src_rel[0].isalpha() and src_rel[1] == ":")
            or ".." in src_rel.replace("\\", "/").split("/")
        ):
            raise ByteMatchError(
                f"{game_id} ({unit_name}): source path '{src_rel}' must be a safe relative path inside decomp/{game_id}/"
            )
        if resolved_game_dir is not None:
            resolved_src = (resolved_game_dir / src_rel).resolve()
            if not resolved_src.is_relative_to(resolved_game_dir) or resolved_src == resolved_game_dir:
                raise ByteMatchError(
                    f"{game_id} ({unit_name}): source path '{src_rel}' escapes decomp/{game_id}/"
                )

        fn_list = unit.get("functions", [])
        if not isinstance(fn_list, list):
            raise ByteMatchError(f"{game_id} ({unit_name}): functions must be a list")

        for fn_spec in fn_list:
            if (
                not isinstance(fn_spec, dict)
                or not isinstance(fn_spec.get("name"), str)
                or not fn_spec["name"].strip()
            ):
                raise ByteMatchError(f"{game_id} ({unit_name}): invalid function entry in units.json")
            fn_name = fn_spec["name"]
            if fn_name in seen_fns and fn_name != STATIC_INIT_NAME:
                raise ByteMatchError(
                    f"{game_id}: duplicate function name '{fn_name}' in units.json"
                )
            seen_fns.add(fn_name)

            ctx_label = f"{game_id} ({unit_name}): function '{fn_name}'"
            vaddr = _parse_fn_vram(fn_spec, ctx_label)
            retail_size = _parse_fn_size(fn_spec, ctx_label)
            if retail_size <= 0 or (retail_size % 4) != 0:
                raise ByteMatchError(
                    f"{game_id} ({unit_name}): invalid function size {retail_size} for '{fn_name}'"
                )
            if vaddr < 0x00100000 or (vaddr % 4) != 0:
                raise ByteMatchError(
                    f"{game_id} ({unit_name}): invalid function vram 0x{vaddr:08x} for '{fn_name}'"
                )

            if "section" in fn_spec:
                sec_name = fn_spec["section"]
                if not isinstance(sec_name, str) or sec_name not in VALID_CODE_SECTIONS:
                    raise ByteMatchError(
                        f"{ctx_label}: invalid section {sec_name!r} (expected one of {VALID_CODE_SECTIONS})"
                    )
                required_sections.add(sec_name)
            else:
                required_sections.add(".text")

            if "relocs" in fn_spec:
                _parse_reloc_map(fn_spec["relocs"], ctx_label, "relocs")
            if "section_relocs" in fn_spec:
                _parse_reloc_map(fn_spec["section_relocs"], ctx_label, "section_relocs")

            ranges.append((vaddr, vaddr + retail_size, fn_name, unit_name))

    ranges.sort(key=lambda item: (item[0], item[1]))
    for idx in range(1, len(ranges)):
        prev_start, prev_end, prev_fn, prev_unit = ranges[idx - 1]
        curr_start, curr_end, curr_fn, curr_unit = ranges[idx]
        if curr_start < prev_end:
            raise ByteMatchError(
                f"{game_id}: overlapping address range in units.json: "
                f"'{prev_unit}/{prev_fn}' [0x{prev_start:08x}, 0x{prev_end:08x}) overlaps "
                f"'{curr_unit}/{curr_fn}' [0x{curr_start:08x}, 0x{curr_end:08x})"
            )
    return required_sections


def _s16(val: int) -> int:
    v = val & 0xFFFF
    return v - 0x10000 if (v & 0x8000) else v


# When set to a list (check_func does), a jump table that differs from retail is noted here and placed at 0, so
# the caller still gets a diff. It cannot match that way. When None, the difference raises ByteMatchError.
JUMP_TABLE_NOTES: list[str] | None = None


def _resolve_jump_tables(
    buf: bytearray,
    fn_relocs: list[dict[str, Any]],
    fn_st_value: int,
    fn_vaddr: int,
    merged_sec_relocs: dict[str, int],
    ctx_label: str,
) -> dict[str, int]:
    """Place a function's switch jump table (.rodata) at its retail address, and prove the table.

    The table address comes from the retail lui/addiu pair. It is accepted only when the compiled reference
    points at the start of a jump table (a run of R_MIPS_32 words against this function's text), and every
    entry of that table, relocated, equals the retail word at the same position. A table with other cases,
    another order or another length therefore fails, so the instruction bytes alone never prove a switch.
    """
    if _RETAIL_IMAGE is None:
        return {}
    try:
        retail = _read_retail_bytes(_RETAIL_IMAGE[0], _RETAIL_IMAGE[1], fn_vaddr, len(buf))
        raw_elf, pt_loads = _RETAIL_IMAGE
    except ByteMatchError:
        return {}
    bases: dict[str, int] = {}
    rejected: set[str] = set()  # sections holding a table that is wrong: placed at 0 even if another table is right
    fn_end = fn_st_value + len(buf)
    for i, hi in enumerate(fn_relocs):
        sec = hi["sym_sec_name"]
        if (
            hi["r_info_type"] != R_MIPS_HI16
            or hi.get("is_rela")
            or hi["sym_type"] != "STT_SECTION"
            or not sec.startswith(".rodata")
            or sec in merged_sec_relocs
        ):
            continue
        lo = next(
            (r for r in fn_relocs[i + 1 :] if r["r_info_type"] == R_MIPS_LO16 and r["sym_idx"] == hi["sym_idx"]),
            None,
        )
        if lo is None:
            continue
        hi_off, lo_off = hi["r_offset"] - fn_st_value, lo["r_offset"] - fn_st_value
        if not (0 <= hi_off < len(buf) and 0 <= lo_off < len(buf)):
            continue
        c_hi, c_lo = struct.unpack_from("<I", buf, hi_off)[0], struct.unpack_from("<I", buf, lo_off)[0]
        r_hi, r_lo = struct.unpack_from("<I", retail, hi_off)[0], struct.unpack_from("<I", retail, lo_off)[0]
        if (c_hi >> 16) != (r_hi >> 16) or (c_lo >> 16) != (r_lo >> 16):
            continue
        table_off = ((_s16(c_hi & 0xFFFF) << 16) + _s16(c_lo & 0xFFFF)) & 0xFFFFFFFF
        table_addr = ((r_hi & 0xFFFF) << 16) + _s16(r_lo & 0xFFFF)
        data = hi.get("sym_sec_data") or b""
        words = {
            r["r_offset"]: r
            for r in hi.get("sym_sec_relocs") or []
            if r["r_info_type"] == R_MIPS_32 and r["sym_type"] == "STT_SECTION" and r["sym_sec_name"].startswith(".text")
        }
        n = 0
        while (table_off + 4 * n) in words and table_off + 4 * n + 4 <= len(data):
            n += 1
        if n == 0:
            continue
        retail_table = _read_retail_bytes(raw_elf, pt_loads, table_addr, 4 * n)
        problem = None
        for k in range(n):
            target = struct.unpack_from("<I", data, table_off + 4 * k)[0]
            if not (fn_st_value <= target < fn_end):
                problem = f"jump table entry {k} leaves the function"
            elif struct.unpack_from("<I", retail_table, 4 * k)[0] != fn_vaddr + (target - fn_st_value):
                problem = f"jump table entry {k} differs from retail table at 0x{table_addr:08x}"
            if problem:
                break
        if problem:
            if JUMP_TABLE_NOTES is None:
                raise ByteMatchError(f"{ctx_label} at 0x{fn_vaddr:08x}: {problem}")
            JUMP_TABLE_NOTES.append(problem)
            rejected.add(sec)
            continue
        base = (table_addr - table_off) & 0xFFFFFFFF
        if bases.setdefault(sec, base) != base:
            raise ByteMatchError(f"{ctx_label} at 0x{fn_vaddr:08x}: jump tables disagree on the '{sec}' address")
    for sec in rejected:
        bases[sec] = 0
    # A jump table the retail code does not line up with (other layout or registers) is placed at 0, so the
    # function still compiles to a readable diff; retail tables lie far above 0, so it can never match.
    for rel in fn_relocs:
        sec = rel["sym_sec_name"]
        if (
            rel["sym_type"] == "STT_SECTION"
            and sec.startswith(".rodata")
            and sec not in merged_sec_relocs
            and sec not in bases
            and any(r["r_info_type"] == R_MIPS_32 and r["sym_sec_name"].startswith(".text")
                    for r in rel.get("sym_sec_relocs") or [])
        ):
            bases[sec] = 0
    return bases


# Load opcodes a literal can be read with, and how many bytes each reads.
_LITERAL_LOAD_BYTES = {0x20: 1, 0x24: 1, 0x21: 2, 0x25: 2, 0x23: 4, 0x27: 4, 0x31: 4, 0x37: 8, 0x1E: 16}


def _resolve_literal_pool(
    buf: bytearray,
    fn_relocs: list[dict[str, Any]],
    fn_st_value: int,
    fn_vaddr: int,
    merged_sec_relocs: dict[str, int],
) -> dict[str, int]:
    """Place a function's anonymous constants (.rodata, or .sdata with -G8) at their retail address.

    The address comes from the retail lui/load pair. A section is placed only when every reference to it is
    a plain lui + load pair that lines up with retail (a further lui may share the load), the bytes at each retail address equal the compiled
    constant over the width loaded, and all references agree on one section address. Anything else puts
    the section at 0, which never equals retail, so a wrong constant can never pass.
    """
    if _RETAIL_IMAGE is None:
        return {}
    raw_elf, pt_loads = _RETAIL_IMAGE
    try:
        retail = _read_retail_bytes(raw_elf, pt_loads, fn_vaddr, len(buf))
    except ByteMatchError:
        return {}
    bases: dict[str, int] = {}
    rejected: set[str] = set()
    pending: dict[str, dict[str, Any]] = {}
    for rel in fn_relocs:
        sec = rel["sym_sec_name"]
        if rel["sym_type"] != "STT_SECTION" or not sec.startswith(_LITERAL_SECTIONS) or sec in merged_sec_relocs:
            continue
        off = rel["r_offset"] - fn_st_value
        if rel.get("is_rela") or rel.get("sym_sec_relocs") or not (0 <= off <= len(buf) - 4):
            rejected.add(sec)
            continue
        if rel["r_info_type"] == R_MIPS_HI16:
            pending[sec] = rel
            continue
        hi = pending.get(sec)
        c_lo, r_lo = struct.unpack_from("<I", buf, off)[0], struct.unpack_from("<I", retail, off)[0]
        width = _LITERAL_LOAD_BYTES.get(c_lo >> 26)
        if rel["r_info_type"] != R_MIPS_LO16 or hi is None or width is None:
            rejected.add(sec)
            continue
        hi_off = hi["r_offset"] - fn_st_value
        c_hi, r_hi = struct.unpack_from("<I", buf, hi_off)[0], struct.unpack_from("<I", retail, hi_off)[0]
        if (c_hi >> 16) != (r_hi >> 16) or (c_lo >> 16) != (r_lo >> 16):
            rejected.add(sec)
            continue
        pool_off = ((_s16(c_hi & 0xFFFF) << 16) + _s16(c_lo & 0xFFFF)) & 0xFFFFFFFF
        addr = (((r_hi & 0xFFFF) << 16) + _s16(r_lo & 0xFFFF)) & 0xFFFFFFFF
        want = (rel.get("sym_sec_data") or b"")[pool_off : pool_off + width]
        try:
            have = _read_retail_bytes(raw_elf, pt_loads, addr, width)
        except ByteMatchError:
            have = b""
        base = (addr - pool_off) & 0xFFFFFFFF
        if len(want) != width or want != have or bases.setdefault(sec, base) != base:
            rejected.add(sec)
    # gcc copies a lui into a second delay slot, so one load can serve two luis. Only the paired one places the
    # section; the extra lui is then relocated and compared with retail like any other word.
    rejected.update(sec for sec in pending if sec not in bases)
    # A rejected section is placed at 0, like an unaligned jump table: the function still gives a readable
    # diff, and it can never match because retail constants lie far above 0 (its lui would load 0).
    return {**{sec: base for sec, base in bases.items() if sec not in rejected}, **{sec: 0 for sec in rejected}}


def _patch_function_relocations(
    *,
    compiled_bytes: bytes,
    fn_relocs: list[dict[str, Any]],
    fn_st_value: int,
    fn_vaddr: int,
    merged_relocs: dict[str, int],
    merged_sec_relocs: dict[str, int],
    same_unit_vrams: dict[str, int],
    compiled_funcs: dict[str, Any],
    func_by_shndx_val: dict[tuple[int, int], str],
    obj_gp0: int,
    retail_gp: int | None,
    ctx_label: str,
) -> bytes:
    if not fn_relocs:
        return compiled_bytes

    buf = bytearray(compiled_bytes)
    jt_bases = _resolve_jump_tables(buf, fn_relocs, fn_st_value, fn_vaddr, merged_sec_relocs, ctx_label)
    if jt_bases:
        merged_sec_relocs = {**merged_sec_relocs, **jt_bases}
    lit_bases = _resolve_literal_pool(buf, fn_relocs, fn_st_value, fn_vaddr, merged_sec_relocs)
    if lit_bases:
        merged_sec_relocs = {**merged_sec_relocs, **lit_bases}
    pending_hi16: dict[tuple[int, str, str], list[tuple[int, int, int]]] = {}
    last_hi_addend: dict[tuple[int, str, str], int] = {}
    pending_lo16: dict[tuple[int, str, str], list[tuple[int, int, int]]] = {}
    seen_lo_addend: dict[tuple[int, str, str], int] = {}

    for rel in fn_relocs:
        rel_off = rel["r_offset"] - fn_st_value
        if rel_off < 0 or rel_off + 4 > len(buf) or (rel_off % 4) != 0:
            raise ByteMatchError(
                f"{ctx_label} at 0x{fn_vaddr:08x}: relocation offset {rel_off} out of bounds for function size {len(buf)}"
            )

        r_type = rel["r_info_type"]
        is_rela = bool(rel.get("is_rela", False))
        r_addend = int(rel.get("r_addend", 0))
        sym_idx = rel["sym_idx"]
        sym_name = rel["sym_name"]
        sym_bind = rel["sym_bind"]
        sym_type = rel["sym_type"]
        sym_shndx = rel["sym_shndx"]
        sym_sec_name = rel["sym_sec_name"]
        sym_value = rel["sym_value"]

        w = struct.unpack_from("<I", buf, rel_off)[0]
        same_tu_text_call = False
        target_addr: int | None = None

        if sym_type != "STT_SECTION":
            if sym_name in merged_relocs:
                target_addr = merged_relocs[sym_name]
            elif sym_name in same_unit_vrams and sym_name in compiled_funcs:
                target_addr = same_unit_vrams[sym_name]
            else:
                raise ByteMatchError(
                    f"{ctx_label} at 0x{fn_vaddr:08x} has unresolved relocation(s) for symbol '{sym_name}' (type {r_type})"
                )
        else:
            if sym_sec_name == ".text" and r_type == R_MIPS_26 and isinstance(sym_shndx, int):
                inline_off = (w & 0x03FFFFFF) << 2
                target_fn = func_by_shndx_val.get((sym_shndx, inline_off))
                if target_fn is not None and target_fn in merged_relocs:
                    target_addr = merged_relocs[target_fn]
                    same_tu_text_call = True
                elif target_fn is not None and target_fn in same_unit_vrams:
                    target_addr = same_unit_vrams[target_fn]
                    same_tu_text_call = True
                elif ".text" in merged_sec_relocs:
                    target_addr = merged_sec_relocs[".text"] + sym_value
            elif sym_sec_name.startswith(".text."):
                target_fn = sym_sec_name[6:]
                if target_fn in merged_relocs:
                    target_addr = merged_relocs[target_fn]
                elif target_fn in same_unit_vrams and target_fn in compiled_funcs:
                    target_addr = same_unit_vrams[target_fn]
                elif sym_sec_name in merged_sec_relocs:
                    target_addr = merged_sec_relocs[sym_sec_name] + sym_value
            elif sym_sec_name in merged_sec_relocs:
                target_addr = merged_sec_relocs[sym_sec_name] + sym_value

            if target_addr is None:
                raise ByteMatchError(
                    f"{ctx_label} at 0x{fn_vaddr:08x} has unresolved relocation(s) for section '{sym_sec_name}' (type {r_type})"
                )

        if r_type == R_MIPS_32:
            patched = ((target_addr + r_addend) if is_rela else (w + target_addr)) & 0xFFFFFFFF
            struct.pack_into("<I", buf, rel_off, patched)
        elif r_type == R_MIPS_26:
            eff_target = (target_addr + r_addend) if is_rela else target_addr
            if (eff_target & 0x3) != 0:
                raise ByteMatchError(
                    f"{ctx_label} at 0x{fn_vaddr:08x}: R_MIPS_26 relocation target 0x{eff_target:08x} is not 4-byte aligned"
                )
            pc_plus_4 = fn_vaddr + rel_off + 4
            if (eff_target >> 28) != (pc_plus_4 >> 28):
                raise ByteMatchError(
                    f"{ctx_label} at 0x{fn_vaddr:08x}: R_MIPS_26 relocation target 0x{eff_target:08x} "
                    f"crosses 256MB segment boundary from 0x{pc_plus_4:08x}"
                )
            if is_rela or same_tu_text_call:
                target_field = (eff_target >> 2) & 0x03FFFFFF
            else:
                target_field = ((target_addr >> 2) + (w & 0x03FFFFFF)) & 0x03FFFFFF
            struct.pack_into("<I", buf, rel_off, (w & 0xFC000000) | target_field)
        elif r_type == R_MIPS_HI16:
            if is_rela:
                val = (target_addr + r_addend) & 0xFFFFFFFF
                hi_imm = ((val + 0x8000) >> 16) & 0xFFFF
                struct.pack_into("<I", buf, rel_off, (w & 0xFFFF0000) | hi_imm)
            else:
                key = (sym_idx, str(sym_shndx), sym_name)
                if pending_lo16.get(key):
                    ahi = _s16(w & 0xFFFF)
                    hi_imm = ((target_addr + (ahi << 16) + 0x8000) >> 16) & 0xFFFF
                    for lo_off, lo_w, lo_target in pending_lo16.pop(key):
                        alo = _s16(lo_w & 0xFFFF)
                        val = (lo_target + (ahi << 16) + alo) & 0xFFFFFFFF
                        struct.pack_into("<I", buf, lo_off, (lo_w & 0xFFFF0000) | (val & 0xFFFF))
                        hi_imm = ((val + 0x8000) >> 16) & 0xFFFF
                    struct.pack_into("<I", buf, rel_off, (w & 0xFFFF0000) | hi_imm)
                    last_hi_addend[key] = ahi
                else:
                    pending_hi16.setdefault(key, []).append((rel_off, w, target_addr))
        elif r_type == R_MIPS_LO16:
            if is_rela:
                val = (target_addr + r_addend) & 0xFFFFFFFF
                struct.pack_into("<I", buf, rel_off, (w & 0xFFFF0000) | (val & 0xFFFF))
            else:
                key = (sym_idx, str(sym_shndx), sym_name)
                alo = _s16(w & 0xFFFF)
                seen_lo_addend[key] = alo
                if pending_hi16.get(key):
                    val = 0
                    for hi_off, hi_w, _ in pending_hi16.pop(key):
                        ahi = _s16(hi_w & 0xFFFF)
                        val = (target_addr + (ahi << 16) + alo) & 0xFFFFFFFF
                        hi_imm = ((val + 0x8000) >> 16) & 0xFFFF
                        struct.pack_into("<I", buf, hi_off, (hi_w & 0xFFFF0000) | hi_imm)
                        last_hi_addend[key] = ahi
                    struct.pack_into("<I", buf, rel_off, (w & 0xFFFF0000) | (val & 0xFFFF))
                elif key in last_hi_addend:
                    ahi = last_hi_addend[key]
                    val = (target_addr + (ahi << 16) + alo) & 0xFFFFFFFF
                    struct.pack_into("<I", buf, rel_off, (w & 0xFFFF0000) | (val & 0xFFFF))
                else:
                    pending_lo16.setdefault(key, []).append((rel_off, w, target_addr))
        elif r_type == R_MIPS_GPREL16:
            if retail_gp is None:
                raise ByteMatchError(
                    f"{ctx_label} at 0x{fn_vaddr:08x} has R_MIPS_GPREL16 relocation(s) but gp_value is missing"
                )
            addend = r_addend if is_rela else _s16(w & 0xFFFF)
            if sym_bind == "STB_LOCAL" or sym_type == "STT_SECTION":
                disp = (target_addr + addend + obj_gp0) - retail_gp
            else:
                disp = (target_addr + addend) - retail_gp
            if not (-32768 <= disp <= 32767):
                raise ByteMatchError(
                    f"{ctx_label} at 0x{fn_vaddr:08x}: R_MIPS_GPREL16 relocation displacement {disp} out of signed 16-bit range"
                )
            struct.pack_into("<I", buf, rel_off, (w & 0xFFFF0000) | (disp & 0xFFFF))
        else:
            raise ByteMatchError(
                f"{ctx_label} at 0x{fn_vaddr:08x}: unsupported relocation type {r_type}"
            )

    # A HI16 with no LO16 after it (a `lui` the compiler re-issued at a loop back-edge, whose `%lo` use
    # came earlier) pairs with the LO16 addend already seen for the same symbol, as the linker does.
    for key in [k for k in pending_hi16 if k in seen_lo_addend]:
        alo = seen_lo_addend[key]
        for hi_off, hi_w, hi_target in pending_hi16.pop(key):
            val = (hi_target + (_s16(hi_w & 0xFFFF) << 16) + alo) & 0xFFFFFFFF
            struct.pack_into("<I", buf, hi_off, (hi_w & 0xFFFF0000) | (((val + 0x8000) >> 16) & 0xFFFF))
    if pending_hi16:
        raise ByteMatchError(
            f"{ctx_label} at 0x{fn_vaddr:08x}: unpaired R_MIPS_HI16 relocation(s)"
        )
    for items in pending_lo16.values():
        for lo_off, lo_w, lo_target in items:
            alo = _s16(lo_w & 0xFFFF)
            val = (lo_target + alo) & 0xFFFFFFFF
            struct.pack_into("<I", buf, lo_off, (lo_w & 0xFFFF0000) | (val & 0xFFFF))

    return bytes(buf)


def _run_vu1_verify(game_id: str, elf_path: Path, vu1_manifest: Path, repo_root: Path) -> dict[str, Any]:
    candidates = [
        Path(__file__).resolve().parent / "vu1_as.py",
        repo_root / "tools" / "decomp" / "vu1_as.py",
    ]
    vu1_script = next((c for c in candidates if c.is_file()), None)
    if vu1_script is None:
        raise ByteMatchError(
            f"{game_id}: --verify-vu1 requested and '{vu1_manifest}' exists, but tools/decomp/vu1_as.py not found"
        )
    cmd = [
        sys.executable,
        str(vu1_script),
        "--verify",
        "--elf",
        str(elf_path),
        "--manifest",
        str(vu1_manifest),
        "--json",
    ]
    try:
        proc = subprocess.run(cmd, stdout=subprocess.PIPE, stderr=subprocess.PIPE, text=True, check=False)
    except (OSError, ValueError) as exc:
        raise ByteMatchError(f"{game_id}: failed to invoke vu1_as.py: {exc}") from exc

    payload: Any = None
    if proc.stdout.strip():
        try:
            payload = json.loads(proc.stdout)
        except ValueError:
            payload = None

    if proc.returncode != 0 or not isinstance(payload, dict) or not payload.get("ok"):
        err_detail = ""
        if isinstance(payload, dict) and payload.get("error"):
            err_detail = str(payload["error"])
        elif proc.stderr.strip():
            err_detail = proc.stderr.strip()
        else:
            err_detail = f"exit {proc.returncode}"
        raise ByteMatchError(f"{game_id}: VU1 overlay verification failed: {err_detail}")

    return payload


def verify_game(
    *,
    game_id: str,
    games_registry: dict[str, Any],
    repo_root: Path,
    elf_cache: Path,
    out_dir: Path,
    compiler: str | None = None,
    compiler_kind: str | None = None,
    compiler_mode: str = "auto",
    flat_out: bool = False,
    verify_vu1: bool = False,
) -> dict[str, Any]:
    if game_id not in games_registry:
        raise ByteMatchError(f"Game '{game_id}' missing from games/games.json")

    game_out_dir = out_dir if flat_out else (out_dir / game_id)
    resolved_game_out = _validate_out_dir_path(game_out_dir, repo_root, game_id=game_id)

    game_info = games_registry[game_id]
    if not isinstance(game_info, dict):
        raise ByteMatchError(f"Game '{game_id}' entry in games/games.json must be a JSON object")
    game_dir = repo_root / "decomp" / game_id
    common_inc = repo_root / "decomp" / "common"

    units_manifest = _load_json(game_dir / "units.json")
    if not isinstance(units_manifest, dict):
        raise ByteMatchError(f"{game_id}: units.json must be a JSON object")
    objdiff_cfg = _load_json(game_dir / "objdiff.json")
    if not isinstance(objdiff_cfg, dict):
        raise ByteMatchError(f"{game_id}: objdiff.json must be a JSON object")

    compiler_cfg = units_manifest.get("compiler", {})
    if not isinstance(compiler_cfg, dict):
        raise ByteMatchError(f"{game_id}: units.json 'compiler' must be a JSON object")
    preferred_compiler, manifest_gp = _validate_compiler_cfg(game_id, compiler_cfg)

    unit_defs = units_manifest.get("units", [])
    if not isinstance(unit_defs, list) or not unit_defs:
        raise ByteMatchError(f"{game_id}: units.json has empty or invalid units[]")
    required_sections = _validate_units_manifest(game_id, unit_defs, game_dir=game_dir)

    if compiler is not None:
        resolved_compiler = compiler
        resolved_compiler_kind = (
            compiler_kind
            if compiler_kind is not None
            else ("ee-gcc" if _is_ee_gcc_binary(compiler) else "clang")
        )
    else:
        resolved_compiler, resolved_compiler_kind = _find_compiler(
            compiler_mode=compiler_mode,
            preferred_compiler=preferred_compiler,
            repo_root=repo_root,
        )

    elf_path = _resolve_retail_elf(elf_cache, game_id, game_info)
    raw_elf, pt_loads, named_sections, elf_gp = _validate_and_map_retail_elf(
        elf_path, game_id, game_info, required_sections=required_sections
    )
    retail_gp = manifest_gp if manifest_gp is not None else elf_gp

    vu1_summary: dict[str, Any] | None = None
    if verify_vu1:
        vu1_manifest = game_dir / "vu1_overlays.json"
        if vu1_manifest.is_file():
            vu1_summary = _run_vu1_verify(game_id, elf_path, vu1_manifest, repo_root)

    report_units: list[dict[str, Any]] = []
    functional_entries: list[dict[str, Any]] = []
    unverified_drafts: list[dict[str, Any]] = []
    matched_names: set[str] = set()
    covered_vrams: set[int] = set()
    mismatch_errors: list[str] = []

    agg_total_code = 0
    agg_matched_code = 0
    agg_complete_code = 0
    agg_total_fns = 0
    agg_matched_fns = 0
    agg_total_units = 0
    agg_complete_units = 0
    agg_fuzzy_sum = 0.0

    try:
        with tempfile.TemporaryDirectory(prefix=f"opentak_bm_{game_id}_") as tmp_dir_str:
            tmp_dir = Path(tmp_dir_str)
            resolved_game_dir = game_dir.resolve()
            for u_idx, unit in enumerate(unit_defs):
                unit_name = str(unit["name"])
                src_rel = str(unit["source"]).strip()
                src_path = (resolved_game_dir / src_rel).resolve()
                if not src_path.is_relative_to(resolved_game_dir) or src_path == resolved_game_dir:
                    raise ByteMatchError(
                        f"{game_id} ({unit_name}): source path '{src_rel}' escapes decomp/{game_id}/"
                    )
                obj_path = tmp_dir / f"unit_{u_idx}.o"

                unit_compiler = resolved_compiler
                unit_compiler_kind = resolved_compiler_kind
                unit_compiler_override = unit.get("compiler")
                if isinstance(unit_compiler_override, str) and unit_compiler_override:
                    if unit_compiler_override == "ee-gcc-2.95.3-114":
                        found_114 = _find_bundled_ee_gcc_2953_114(repo_root=repo_root)
                        if found_114:
                            unit_compiler = found_114
                            unit_compiler_kind = "ee-gcc"
                        elif any(bool(f.get("matched", False)) for f in unit.get("functions", [])):
                            raise ByteMatchError(
                                f"{game_id} ({unit_name}): requires ee-gcc-2.95.3-114 "
                                f"(set OPENTAK_EE_GCC_2953_114 or install cache/tools/ee-gcc2.95.3-114/bin/ee-gcc.exe)"
                            )
                    elif unit_compiler_override == "ee-gcc-2.95.3-136":
                        found_136 = _find_bundled_ee_gcc_2953_136(repo_root=repo_root)
                        if found_136:
                            unit_compiler = found_136
                            unit_compiler_kind = "ee-gcc"
                        elif any(bool(f.get("matched", False)) for f in unit.get("functions", [])):
                            raise ByteMatchError(
                                f"{game_id} ({unit_name}): requires ee-gcc-2.95.3-136 "
                                f"(set OPENTAK_EE_GCC_2953_136 or install cache/tools/ee-gcc2.95.3-136/bin/ee-gcc.exe)"
                            )
                    elif unit_compiler_override == "ee-gcc-2.96":
                        found_296 = _find_bundled_ee_gcc_296(repo_root=repo_root)
                        if found_296:
                            unit_compiler = found_296
                            unit_compiler_kind = "ee-gcc"
                        elif any(bool(f.get("matched", False)) for f in unit.get("functions", [])):
                            raise ByteMatchError(
                                f"{game_id} ({unit_name}): requires ee-gcc-2.96 "
                                f"(set OPENTAK_EE_GCC_296 or install cache/tools/ee-gcc-2.96/bin/ee-gcc)"
                            )
                    elif unit_compiler_override == "ee-gcc":
                        unit_compiler, unit_compiler_kind = _find_compiler(
                            compiler_mode="ee-gcc", repo_root=repo_root
                        )
                    elif unit_compiler_override == "clang":
                        unit_compiler, unit_compiler_kind = _find_compiler(
                            compiler_mode="clang", repo_root=repo_root
                        )

                effective_compiler_cfg = dict(compiler_cfg)
                if "opt" in unit:
                    effective_compiler_cfg["opt"] = unit["opt"]
                if "ee_gcc_flags" in unit:
                    effective_compiler_cfg["ee_gcc_flags"] = unit["ee_gcc_flags"]

                _compile_unit_to_obj(
                    unit_compiler,
                    src_path,
                    common_inc,
                    obj_path,
                    effective_compiler_cfg,
                    compiler_kind=unit_compiler_kind,
                    repo_root=repo_root,
                )
                obj_info = _extract_compiled_object_info(obj_path)
                compiled_funcs = obj_info["funcs"]
                func_by_shndx_val = obj_info["func_by_shndx_val"]
                obj_gp0 = int(obj_info["gp0"])

                unit_relocs = _parse_reloc_map(unit["relocs"], f"{game_id} ({unit_name})", "relocs") if "relocs" in unit else {}
                unit_sec_relocs = (
                    _parse_reloc_map(unit["section_relocs"], f"{game_id} ({unit_name})", "section_relocs")
                    if "section_relocs" in unit
                    else {}
                )
                same_unit_vrams = {
                    str(f["name"]): _parse_fn_vram(f, f"{game_id} ({unit_name}): function '{f['name']}'")
                    for f in unit.get("functions", [])
                }

                unit_total_code = 0
                unit_matched_code = 0
                unit_total_fns = 0
                unit_matched_fns = 0
                unit_fuzzy_sum = 0.0
                unit_functions: list[dict[str, Any]] = []
                unit_sections_seen: list[str] = []
                first_vaddr: int | None = None

                for fn_spec in unit.get("functions", []):
                    fn_name = str(fn_spec["name"])
                    ctx_label = f"{game_id} ({unit_name}): function '{fn_name}'"
                    vaddr = _parse_fn_vram(fn_spec, ctx_label)
                    covered_vrams.add(vaddr)
                    retail_size = _parse_fn_size(fn_spec, ctx_label)
                    expect_matched = bool(fn_spec.get("matched", False))
                    sec_name = str(fn_spec.get("section", ".text"))
                    if sec_name not in unit_sections_seen:
                        unit_sections_seen.append(sec_name)

                    if first_vaddr is None:
                        first_vaddr = vaddr

                    if sec_name != ".text":
                        sec_bounds = named_sections.get(sec_name)
                        if sec_bounds is None:
                            raise ByteMatchError(
                                f"{ctx_label}: section '{sec_name}' not found in retail ELF"
                            )
                        sec_start, sec_size = sec_bounds
                        if vaddr < sec_start or (vaddr + retail_size) > (sec_start + sec_size):
                            raise ByteMatchError(
                                f"{ctx_label}: range [0x{vaddr:08x}, 0x{vaddr + retail_size:08x}) "
                                f"is outside retail section '{sec_name}' [0x{sec_start:08x}, 0x{sec_start + sec_size:08x})"
                            )

                    if fn_name not in compiled_funcs:
                        raise ByteMatchError(
                            f"{game_id} ({unit_name}): compiled object missing expected symbol '{fn_name}'"
                        )

                    fn_obj = compiled_funcs[fn_name]
                    compiled_bytes = fn_obj["bytes"]
                    fn_relocs = fn_obj["relocs"]
                    retail_bytes = _read_retail_bytes(raw_elf, pt_loads, vaddr, retail_size)

                    if _is_linker_fill(fn_name, retail_bytes):
                        raise ByteMatchError(
                            f"{game_id} ({unit_name}): function '{fn_name}' at 0x{vaddr:08x} is linker fill (0xCDCDCDCD)"
                        )

                    # Patch relocations for functional (non-exact) entries too so their similarity is measured
                    # against retail the same way as exact matches (call targets resolved, not zero).
                    if fn_relocs:
                        merged_relocs = dict(unit_relocs)
                        if "relocs" in fn_spec:
                            merged_relocs.update(_parse_reloc_map(fn_spec["relocs"], ctx_label, "relocs"))
                        merged_sec_relocs = dict(unit_sec_relocs)
                        if "section_relocs" in fn_spec:
                            merged_sec_relocs.update(
                                _parse_reloc_map(fn_spec["section_relocs"], ctx_label, "section_relocs")
                            )
                        compiled_bytes = _patch_function_relocations(
                            compiled_bytes=compiled_bytes,
                            fn_relocs=fn_relocs,
                            fn_st_value=fn_obj["st_value"],
                            fn_vaddr=vaddr,
                            merged_relocs=merged_relocs,
                            merged_sec_relocs=merged_sec_relocs,
                            same_unit_vrams=same_unit_vrams,
                            compiled_funcs=compiled_funcs,
                            func_by_shndx_val=func_by_shndx_val,
                            obj_gp0=obj_gp0,
                            retail_gp=retail_gp,
                            ctx_label=ctx_label,
                        )

                    is_exact = compiled_bytes == retail_bytes
                    if expect_matched:
                        if not is_exact:
                            mismatch_errors.append(
                                f"{game_id}/{unit_name}/{fn_name} @ 0x{vaddr:08x}: "
                                f"byte mismatch (compiled {len(compiled_bytes)}B vs retail {len(retail_bytes)}B)"
                            )
                        fuzzy_pct = 100.0 if is_exact else _compute_word_fuzzy_percent(compiled_bytes, retail_bytes)
                    else:
                        fuzzy_pct = _compute_word_fuzzy_percent(compiled_bytes, retail_bytes)
                        if is_exact:
                            # Non-matching functional tracking must stay strictly distinct from 100%-matched functions
                            fuzzy_pct = 99.9

                    unit_total_code += retail_size
                    unit_total_fns += 1
                    unit_fuzzy_sum += fuzzy_pct * retail_size
                    if expect_matched and is_exact:
                        unit_matched_code += retail_size
                        unit_matched_fns += 1
                        matched_names.add(fn_name)
                    else:
                        conf = str(fn_spec.get("confidence", "medium")).lower()
                        if conf not in VALID_CONFIDENCE:
                            conf = "medium"
                        # A non-exact function only counts as functional if an emulator run proves the
                        # compiled code behaves identically to retail (calls, stores, return values).
                        import behave as _behave

                        _behave.GP0 = int(retail_gp) if retail_gp else _behave.GP0
                        verdict, detail = _behave.compare(retail_bytes, compiled_bytes, vaddr)
                        if verdict == "equivalent":
                            functional_entries.append(
                                {
                                    "name": fn_name,
                                    "unit": unit_name,
                                    "address": vaddr,
                                    "size": retail_size,
                                    "confidence": conf,
                                    "fuzzy_match_percent": fuzzy_pct,
                                    "behavior": detail,
                                }
                            )
                        else:
                            unverified_drafts.append({"name": fn_name, "address": vaddr, "verdict": verdict, "detail": detail})

                    unit_functions.append(
                        {
                            "name": fn_name,
                            "size": retail_size,
                            "fuzzy_match_percent": fuzzy_pct,
                            "address": vaddr,
                            "metadata": {
                                "virtual_address": vaddr,
                            },
                        }
                    )

                unit_is_complete = (
                    unit_total_fns > 0
                    and unit_matched_fns == unit_total_fns
                    and unit_matched_code == unit_total_code
                )
                unit_complete_code = unit_matched_code if unit_is_complete else 0
                unit_complete_units = 1 if unit_is_complete else 0
                unit_measures = _make_measures(
                    total_code=unit_total_code,
                    matched_code=unit_matched_code,
                    complete_code=unit_complete_code,
                    total_data=0,
                    matched_data=0,
                    complete_data=0,
                    total_functions=unit_total_fns,
                    matched_functions=unit_matched_fns,
                    total_units=1,
                    complete_units=unit_complete_units,
                    fuzzy_sum=unit_fuzzy_sum,
                )

                section_addr = first_vaddr if first_vaddr is not None else 0x00100000
                unit_section_name = unit_sections_seen[0] if len(unit_sections_seen) == 1 else ".text"
                report_units.append(
                    {
                        "name": unit_name,
                        "measures": unit_measures,
                        "sections": [
                            {
                                "name": unit_section_name,
                                "size": unit_total_code,
                                "fuzzy_match_percent": unit_measures["fuzzy_match_percent"],
                                "address": section_addr,
                                "metadata": {
                                    "virtual_address": section_addr,
                                },
                            }
                        ],
                        "functions": unit_functions,
                        "metadata": {
                            "complete": unit_is_complete,
                            "source_path": src_rel,
                        },
                    }
                )

                agg_total_code += unit_total_code
                agg_matched_code += unit_matched_code
                agg_complete_code += unit_complete_code
                agg_total_fns += unit_total_fns
                agg_matched_fns += unit_matched_fns
                agg_total_units += 1
                agg_complete_units += unit_complete_units
                agg_fuzzy_sum += unit_fuzzy_sum
    except OSError as exc:
        raise ByteMatchError(f"{game_id}: temporary workspace I/O failed: {exc}") from exc

    if mismatch_errors:
        raise ByteMatchError("ByteMatch verification failed:\n  " + "\n  ".join(mismatch_errors))

    # Guarantee zero double-counting between 100%-matched report functions and functional.json
    functional_entries = [e for e in functional_entries if e["name"] not in matched_names]

    sym_addrs_path = game_dir / "symbol_addrs.txt"
    if sym_addrs_path.is_file():
        all_syms = _load_symbol_addrs_functions(sym_addrs_path)
        unmatched_syms = [(v, name, sz) for (v, name, sz) in all_syms if v not in covered_vrams]
        if unmatched_syms:
            unmatched_fn_count = len(unmatched_syms)
            unmatched_code_bytes = sum(sz for _, _, sz in unmatched_syms)
            first_unmatched_vram = min(v for v, _, _ in unmatched_syms)
            unmatched_measures = _make_measures(
                total_code=unmatched_code_bytes,
                matched_code=0,
                complete_code=0,
                total_data=0,
                matched_data=0,
                complete_data=0,
                total_functions=unmatched_fn_count,
                matched_functions=0,
                total_units=1,
                complete_units=0,
                fuzzy_sum=0.0,
            )
            report_units.append(
                {
                    "name": "unmatched_elf",
                    "measures": unmatched_measures,
                    "sections": [
                        {
                            "name": ".text",
                            "size": unmatched_code_bytes,
                            "fuzzy_match_percent": 0.0,
                            "address": first_unmatched_vram,
                            "metadata": {
                                "virtual_address": first_unmatched_vram,
                            },
                        }
                    ],
                    "functions": [],
                    "metadata": {
                        "complete": False,
                        "source_path": "symbol_addrs.txt",
                    },
                }
            )
            agg_total_code += unmatched_code_bytes
            agg_total_fns += unmatched_fn_count
            agg_total_units += 1

    raw_cats = objdiff_cfg.get("progress_categories", [])
    if not isinstance(raw_cats, list):
        raise ByteMatchError(f"{game_id}: objdiff.json 'progress_categories' must be a JSON array")
    categories = [
        {"id": str(cat["id"]), "name": str(cat.get("name", cat["id"]))}
        for cat in raw_cats
        if isinstance(cat, dict) and cat.get("id")
    ]

    top_measures = _make_measures(
        total_code=agg_total_code,
        matched_code=agg_matched_code,
        complete_code=agg_complete_code,
        total_data=0,
        matched_data=0,
        complete_data=0,
        total_functions=agg_total_fns,
        matched_functions=agg_matched_fns,
        total_units=agg_total_units,
        complete_units=agg_complete_units,
        fuzzy_sum=agg_fuzzy_sum,
    )

    report_payload = {
        "version": 2,
        "categories": categories,
        "measures": top_measures,
        "units": report_units,
    }

    bytematch_ver = str(game_info.get("bytematch_version") or game_info.get("serial") or game_id)
    functional_payload = {
        "version": 1,
        "game_id": game_id,
        "bytematch_version": bytematch_ver,
        "functions": functional_entries,
        "unverified_drafts": unverified_drafts,
    }

    report_path = resolved_game_out / "report.json"
    functional_path = resolved_game_out / "functional.json"
    _atomic_write_json(report_path, report_payload)
    _atomic_write_json(functional_path, functional_payload)

    res: dict[str, Any] = {
        "game_id": game_id,
        "bytematch_version": bytematch_ver,
        "compiler": resolved_compiler,
        "compiler_kind": resolved_compiler_kind,
        "matched_functions": agg_matched_fns,
        "total_functions": agg_total_fns,
        "matched_functions_percent": top_measures["matched_functions_percent"],
        "matched_code": agg_matched_code,
        "total_code": agg_total_code,
        "matched_code_percent": top_measures["matched_code_percent"],
        "functional_count": len(functional_entries),
        "report_path": str(report_path),
        "functional_path": str(functional_path),
    }
    if vu1_summary is not None:
        res["vu1_overlays"] = vu1_summary
    return res


def main(argv: list[str] | None = None) -> int:
    parser = argparse.ArgumentParser(
        description="Compile OpenTak PS2 decompilation units and verify byte-for-byte matches against retail SLUS_* ELFs."
    )
    parser.add_argument(
        "--game",
        required=True,
        choices=(*GAME_IDS, "all"),
        help="Target game ID (tak1, tak2, tak3, tak4, or all)",
    )
    parser.add_argument(
        "--elf-cache",
        required=True,
        help="Directory containing extracted retail SLUS_* boot ELFs",
    )
    parser.add_argument(
        "--out-dir",
        required=True,
        help="Output directory where <game>/report.json and <game>/functional.json will be written",
    )
    parser.add_argument(
        "--repo-root",
        default=str(Path(__file__).resolve().parents[2]),
        help="Path to OpenTak repository root (defaults to auto-detected repo root)",
    )
    parser.add_argument(
        "--flat-out",
        action="store_true",
        help="Write report.json and functional.json directly into --out-dir (single --game only)",
    )
    parser.add_argument(
        "--compiler",
        default="auto",
        choices=("auto", "ee-gcc", "ee-gcc-2.96", "ee-gcc-2.95.3-114", "ee-gcc-2.95.3-136", "clang"),
        help="Compiler backend selection: auto (per-game preferred_compiler / OPENTAK_EE_GCC), ee-gcc, ee-gcc-2.96, ee-gcc-2.95.3-114, ee-gcc-2.95.3-136, or clang",
    )
    parser.add_argument(
        "--verify-vu1",
        action="store_true",
        help="Verify VU1 overlays via tools/decomp/vu1_as.py when decomp/<game>/vu1_overlays.json exists",
    )
    parser.add_argument(
        "--json",
        action="store_true",
        help="Emit structured JSON summary to stdout",
    )

    args = parser.parse_args(argv)
    elf_cache = Path(args.elf_cache)
    out_dir = Path(args.out_dir)

    target_games = list(GAME_IDS) if args.game == "all" else [args.game]

    try:
        repo_root = _resolve_path(Path(args.repo_root), "--repo-root")

        if args.flat_out and args.game == "all":
            raise ByteMatchError("--flat-out can only be used with a single --game (tak1..tak4)")
        target_game_id = None if args.game == "all" else args.game
        _validate_out_dir_path(out_dir, repo_root, game_id=target_game_id)
        games_registry = _load_json(repo_root / "games" / "games.json")
        if not isinstance(games_registry, dict):
            raise ByteMatchError("games/games.json must be a JSON object")

        results: dict[str, Any] = {}
        for gid in target_games:
            results[gid] = verify_game(
                game_id=gid,
                games_registry=games_registry,
                repo_root=repo_root,
                elf_cache=elf_cache,
                out_dir=out_dir,
                compiler_mode=args.compiler,
                flat_out=bool(args.flat_out),
                verify_vu1=bool(args.verify_vu1),
            )
    except (ByteMatchError, *ELF_PARSE_ERRORS) as exc:
        if args.json:
            print(json.dumps({"ok": False, "error": str(exc)}, indent=2))
        else:
            print(f"ERROR: {exc}", file=sys.stderr)
        return 1

    first_res = results[target_games[0]]
    if args.json:
        top_payload: dict[str, Any] = {
            "ok": True,
            "compiler": first_res["compiler"],
            "compiler_kind": first_res["compiler_kind"],
            "decomp_priority": "primary_usa",
            "games": results,
        }
        if args.verify_vu1 and len(target_games) == 1 and "vu1_overlays" in first_res:
            top_payload["vu1_overlays"] = first_res["vu1_overlays"]
        print(json.dumps(top_payload, indent=2))
    else:
        for gid in target_games:
            r = results[gid]
            print(
                f"[{gid}] {r['bytematch_version']}: "
                f"{r['matched_functions']}/{r['total_functions']} matched functions ({r['matched_functions_percent']:.2f}%), "
                f"({r['matched_code']}/{r['total_code']} B, {r['matched_code_percent']:.2f}%), "
                f"{r['functional_count']} working-but-not-byte-exact (conversion queue, not counted as matched)"
            )
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
