#ifndef OPENTAK_PS2_VU0_MMI_H
#define OPENTAK_PS2_VU0_MMI_H

/* Clean-room EE MMI & VU0 macro-mode helpers for C89 (ee-gcc) and C11 (host). */

#include "ps2_types.h"

#if defined(__mips__)
__extension__ typedef unsigned int ps2_u128 __attribute__((mode(TI)));
__extension__ typedef int ps2_s128 __attribute__((mode(TI)));

#define PS2_LQ(ptr) (*(const ps2_u128 *)(const void *)(ptr))
/* The aligned quadword that `ptr` lies in: lq ignores the low four address bits, the PC has to do that itself. For
 * the two loads in front of a funnel shift (MTSAB, QFSRV). */
#define PS2_LQ_FLOOR(ptr) (*(const ps2_u128 *)(const void *)(ptr))
#define PS2_SQ(ptr, val) (*(ps2_u128 *)(void *)(ptr) = (ps2_u128)(val))
#define PS2_ZERO_QWORD(ptr) do { *(ps2_u128 *)(void *)(ptr) = (ps2_u128)0; } while (0)
/* Value form of a zero quadword (por $x,$zero,$zero); use as `q = PS2_U128_ZERO;`. */
#define PS2_U128_ZERO ((ps2_u128)0)
/* Reinterpret a scalar GPR as a quadword operand without emitting a move or extension. */
#define PS2_U128_FROM_S32(x) (__extension__ ({ ps2_u128 _ps2_q; __asm__("" : "=r"(_ps2_q) : "0"(x)); _ps2_q; }))
#define PS2_COPY_QWORD(dst, src) do { *(ps2_u128 *)(void *)(dst) = *(const ps2_u128 *)(const void *)(src); } while (0)
/* The game's own 16-byte copy: always through $6, load and store together. Both addresses are 16-byte aligned. */
#define PS2_MMI_COPY_Q(dst, src) \
    __asm__ __volatile__("lq $6, 0(%1)\n\tsq $6, 0(%0)" : : "r"(dst), "r"(src) : "$6", "memory")

#define PS2_MMI_POR(out, a, b) \
    __asm__ __volatile__("por %0, %1, %2" : "=r"(out) : "r"(a), "r"(b))
#define PS2_MMI_PAND(out, a, b) \
    __asm__ __volatile__("pand %0, %1, %2" : "=r"(out) : "r"(a), "r"(b))
#define PS2_MMI_PNOR(out, a, b) \
    __asm__ __volatile__("pnor %0, %1, %2" : "=r"(out) : "r"(a), "r"(b))
#define PS2_MMI_PCPYLD(out, rs_hi, rt_lo) \
    __asm__ __volatile__("pcpyld %0, %1, %2" : "=r"(out) : "r"(rs_hi), "r"(rt_lo))
#define PS2_MMI_PEXTLW(out, rs_hi, rt_lo) \
    __asm__ __volatile__("pextlw %0, %1, %2" : "=r"(out) : "r"(rs_hi), "r"(rt_lo))
#define PS2_MMI_PEXTUW(out, rs_hi, rt_lo) \
    __asm__ __volatile__("pextuw %0, %1, %2" : "=r"(out) : "r"(rs_hi), "r"(rt_lo))
#define PS2_MMI_PCPYUD(out, rs_hi, rt_lo) \
    __asm__ __volatile__("pcpyud %0, %1, %2" : "=r"(out) : "r"(rs_hi), "r"(rt_lo))
/* PEXCW: exchange the middle words, rd = {rt.w0, rt.w2, rt.w1, rt.w3}. */
#define PS2_MMI_PEXCW(out, rt) \
    __asm__ __volatile__("pexcw %0, %1" : "=r"(out) : "r"(rt))
#define PS2_MMI_PEXCW_NV(out, rt) __asm__("pexcw %0, %1" : "=r"(out) : "r"(rt))
#define PS2_MMI_TRANSPOSE4X4(dst, src) \
    __asm__ __volatile__( \
        "lq $8, 0x0(%1)\n\t" \
        "lq $9, 0x10(%1)\n\t" \
        "lq $10, 0x20(%1)\n\t" \
        "lq $11, 0x30(%1)\n\t" \
        "pextlw $12, $9, $8\n\t" \
        "pextuw $13, $9, $8\n\t" \
        "pextlw $14, $11, $10\n\t" \
        "pextuw $15, $11, $10\n\t" \
        "pcpyld $8, $14, $12\n\t" \
        "pcpyud $9, $12, $14\n\t" \
        "pcpyld $10, $15, $13\n\t" \
        "pcpyud $11, $13, $15\n\t" \
        "sq $8, 0x0(%0)\n\t" \
        "sq $9, 0x10(%0)\n\t" \
        "sq $10, 0x20(%0)\n\t" \
        "sq $11, 0x30(%0)" \
        : : "r"(dst), "r"(src) \
        : "$8", "$9", "$10", "$11", "$12", "$13", "$14", "$15", "memory")
#define PS2_MMI_PREVH(out, rt) \
    __asm__ __volatile__("prevh %0, %1" : "=r"(out) : "r"(rt))
/* PROT3W rotates the low three words left: {w0,w1,w2,w3} -> {w1,w2,w0,w3}. ee-gcc uses it to bring
 * word 1 of a quadword into the low word. */
#define PS2_MMI_PROT3W(out, rt) \
    __asm__ __volatile__("prot3w %0, %1" : "=r"(out) : "r"(rt))
/* Low 32/64 bits of a quadword or 64-bit value held in a GPR; register-tie avoids spurious por/dsll32/dsra32. */
#define PS2_U128_LO32(q) (__extension__ ({ s32 _ps2_s; __asm__("" : "=r"(_ps2_s) : "0"(q)); _ps2_s; }))
#define PS2_U128_LO64(q) (__extension__ ({ u64 _ps2_d; __asm__("" : "=r"(_ps2_d) : "0"(q)); _ps2_d; }))
#define PS2_U64_AS_S32(d) (__extension__ ({ s32 _ps2_s; __asm__("" : "=r"(_ps2_s) : "0"(d)); _ps2_s; }))
/* Funnel shift: MTSAB sets the byte shift amount, QFSRV shifts (rs:rt) right by it. They are issued
 * back to back, so the shift amount register is programmed here and consumed by the next QFSRV. */
#define PS2_MMI_MTSAB(rs, imm) \
    __asm__ __volatile__("mtsab %0, %1" : : "r"(rs), "i"(imm))
#define PS2_MMI_QFSRV(out, rs_hi, rt_lo) \
    __asm__ __volatile__("qfsrv %0, %1, %2" : "=r"(out) : "r"(rs_hi), "r"(rt_lo))
/* One word of a quadword into a scalar (s32 or f32; an f32 output gets the raw bits via mtc1).
 * _W1: word 1 (prot3w brings it to the low word). _W2: word 2 of rt (pextuw with rs = rt). */
#define PS2_MMI_PROT3W_W1(out, rt) \
    __asm__ __volatile__("prot3w %0, %1" : "=r"(out) : "r"(rt))
#define PS2_MMI_PEXTUW_W2(out, rs_hi, rt_lo) \
    __asm__ __volatile__("pextuw %0, %1, %2" : "=r"(out) : "r"(rs_hi), "r"(rt_lo))
/* Word 2 of rt with $zero as rs (the form ee-gcc emits for a scalar upper-half extract). */
#define PS2_MMI_PEXTUW_Z_W2(out, rt) \
    __asm__ __volatile__("pextuw %0, $0, %1" : "=r"(out) : "r"(rt))
/* Word 0 of a quadword already in a GPR, reinterpreted as an s32/f32 scalar: no instruction is needed
 * (the low word is the register's low 32 bits), so the template is empty and only the type changes. */
#define PS2_MMI_W0(out, q) __asm__("" : "=r"(out) : "0"(q))
/* Word 0 copied to another GPR with an explicit move, leaving the quadword live. */
#define PS2_MMI_W0_MOVE_NV(out, q) __asm__("move %0, %1" : "=r"(out) : "r"(q))
/* Word 0 of a quadword moved straight into an FPU register (mtc1), leaving the quadword live. */
#define PS2_MMI_W0_F(out, q) __asm__("mtc1 %1, %0" : "=f"(out) : "r"(q))
/* Non-volatile forms of the pure GPR-only MMI ops: they read only their register operands and write only
 * their output, so gcc may schedule them like ordinary arithmetic (as retail's compiler did). VU0 ops
 * keep hidden VU register state and stay volatile. */
#define PS2_MMI_ZERO_NV(out) __asm__("por %0, $0, $0" : "=r"(out))
#define PS2_MMI_PMAXW_NV(out, a, b) __asm__("pmaxw %0, %1, %2" : "=r"(out) : "r"(a), "r"(b))
#define PS2_MMI_PMINW_NV(out, a, b) __asm__("pminw %0, %1, %2" : "=r"(out) : "r"(a), "r"(b))
#define PS2_MMI_PABSW_S32(out, a) __asm__ __volatile__("pabsw %0, %1" : "=r"(out) : "r"(a))
#define PS2_MMI_PMINW_S32(out, a, b) __asm__ __volatile__("pminw %0, %1, %2" : "=r"(out) : "r"(a), "r"(b))
#define PS2_MMI_PMAXW_S32(out, a, b) __asm__ __volatile__("pmaxw %0, %1, %2" : "=r"(out) : "r"(a), "r"(b))
#define PS2_MMI_PEXTLW_NV(out, rs_hi, rt_lo) __asm__("pextlw %0, %1, %2" : "=r"(out) : "r"(rs_hi), "r"(rt_lo))
#define PS2_MMI_PEXTUW_NV(out, rs_hi, rt_lo) __asm__("pextuw %0, %1, %2" : "=r"(out) : "r"(rs_hi), "r"(rt_lo))
#define PS2_MMI_PCPYLD_NV(out, rs_hi, rt_lo) __asm__("pcpyld %0, %1, %2" : "=r"(out) : "r"(rs_hi), "r"(rt_lo))
#define PS2_MMI_PCPYUD_NV(out, rs_hi, rt_lo) __asm__("pcpyud %0, %1, %2" : "=r"(out) : "r"(rs_hi), "r"(rt_lo))
#define PS2_MMI_PROT3W_NV(out, rt) __asm__("prot3w %0, %1" : "=r"(out) : "r"(rt))
#define PS2_MMI_PROT3W_W1_NV(out, rt) __asm__("prot3w %0, %1" : "=r"(out) : "r"(rt))
#define PS2_MMI_PEXTUW_Z_W2_NV(out, rt) __asm__("pextuw %0, $0, %1" : "=r"(out) : "r"(rt))
/* QFSRV also reads the SA register; MTSAB stays volatile, and ee-gcc 2.95 schedules nothing across a
 * volatile asm, so this cannot move above the MTSAB that programs it. */
#define PS2_MMI_QFSRV_NV(out, rs_hi, rt_lo) __asm__("qfsrv %0, %1, %2" : "=r"(out) : "r"(rs_hi), "r"(rt_lo))
/* The same pair for scheduled code: gcc may move other instructions between the two halves. gcc has no name for
 * the SA register, so both halves are tied to $27 instead: gcc never uses that one itself, and nothing is written
 * there. As hard register uses they keep their order, and two pairs cannot overlap. It was LO before, but a multiply
 * may stand between the two halves, and gcc then stopped with "forbidden register was spilled". Always use them as a pair. */
#define PS2_MMI_MTSAB_SA(rs, imm) __extension__ ({ \
    register s32 sa_ __asm__("$27"); \
    __asm__("mtsab %1, %2" : "=r"(sa_) : "r"(rs), "i"(imm)); })
#define PS2_MMI_QFSRV_SA(out, rs_hi, rt_lo) __extension__ ({ \
    register s32 sa_ __asm__("$27"); \
    __asm__("qfsrv %0, %1, %2" : "=r"(out) : "r"(rs_hi), "r"(rt_lo), "r"(sa_)); })
/* The 16 bytes at any address: the two aligned quadwords they lie in, joined by a funnel shift. The loads are asm
 * because retail's stay below the stores that fill the vector, also the high one, which plain C loads do not. Both
 * name the quadword at `ptr` as their operand. That is all gcc knows of the high load: it is not told about the
 * bytes at ptr + 16, so do not use this right after code that changes those alone.
 * Not a do-while: gcc takes that for a loop and then allocates registers differently. */
#define PS2_MMI_LOAD_UNALIGNED(q, ptr) __extension__ ({ \
    ps2_u128 _u_high; \
    PS2_MMI_MTSAB_SA(PS2_ADDR(ptr), 0); \
    __asm__("lq %0, %1" : "=r"(q) : "m"(*(const ps2_u128 *)(const void *)(ptr))); \
    __asm__("lq %0, 16+%1" : "=r"(_u_high) : "m"(*(const ps2_u128 *)(const void *)(ptr))); \
    PS2_MMI_QFSRV_SA(q, _u_high, q); \
})
/* The same with the low half in a register of its own instead of in `q`: retail has both kinds. */
#define PS2_MMI_LOAD_UNALIGNED_SEP(q, ptr) __extension__ ({ \
    ps2_u128 _u_high, _u_low; \
    PS2_MMI_MTSAB_SA(PS2_ADDR(ptr), 0); \
    __asm__("lq %0, %1" : "=r"(_u_low) : "m"(*(const ps2_u128 *)(const void *)(ptr))); \
    __asm__("lq %0, 16+%1" : "=r"(_u_high) : "m"(*(const ps2_u128 *)(const void *)(ptr))); \
    PS2_MMI_QFSRV_SA(q, _u_high, _u_low); \
})
/* The same with both loads and the mtsab as one asm: in some of retail they stay back to back, high half first, and
 * other instructions only come before the qfsrv. Memory rule as for PS2_MMI_LOAD_UNALIGNED. */
#define PS2_MMI_LOAD_UNALIGNED_BLOCK(q, ptr) __extension__ ({ \
    ps2_u128 _u_high; \
    register s32 _u_sa __asm__("$27"); \
    __asm__("lq %1, 16+%3\n\tlq %0, %3\n\tmtsab %4, 0" \
            : "=&r"(q), "=&r"(_u_high), "=r"(_u_sa) \
            : "m"(*(const ps2_u128 *)(const void *)(ptr)), "r"(PS2_ADDR(ptr))); \
    __asm__("qfsrv %0, %1, %2" : "=r"(q) : "r"(_u_high), "r"(q), "r"(_u_sa)); \
})
/* R5900 FPU min.s / max.s. Pure, so not volatile: gcc may schedule around them like any FPU op. */
#define PS2_FPU_MIN_S(out, a, b) __asm__("min.s %0, %1, %2" : "=f"(out) : "f"(a), "f"(b))
#define PS2_FPU_MAX_S(out, a, b) __asm__("max.s %0, %1, %2" : "=f"(out) : "f"(a), "f"(b))
/* FPU sqrt.s without -ffast-math (which would also fuse 1/sqrt into rsqrt.s). Pure: not volatile. */
#define PS2_FPU_SQRT_S(out, a) __asm__("sqrt.s %0, %1" : "=f"(out) : "f"(a))
/* mtc1: the f32 whose bit pattern is held in a GPR. Retail's vector helpers return a length or distance as
 * raw bits in a GPR, and the caller moves it to the FPU with this. Pure: not volatile. */
#define PS2_FPU_MTC1(out, bits) __asm__("mtc1 %1, %0" : "=f"(out) : "r"(bits))
/* mfc1: the bit pattern of an f32, moved to a GPR (the counterpart of PS2_FPU_MTC1). Pure: not volatile. */
#define PS2_FPU_MFC1(bits, f) __asm__("mfc1 %0, %1" : "=r"(bits) : "f"(f))
/* The same into a quadword's low lane. */
#define PS2_FPU_MFC1_Q(q, f) __asm__("mfc1 %0, %1" : "=r"(q) : "f"(f))
/* The float whose bit pattern a GPR holds, without an instruction: PS2_FPU_MFC1 results read back as a value. */
#define PS2_BITS_F32(f, bits) __asm__("" : "=r"(f) : "0"(bits))
/* sw of a quadword's low word: writes only the 32-bit object at ptr (f32 * or s32 *). */
#define PS2_MMI_SW_W0(ptr, q) __asm__("sw %1, %0" : "=m"(*(ptr)) : "r"(q))
/* FPU abs.s without -ffast-math. Pure: not volatile. */
#define PS2_FPU_ABS_S(out, a) __asm__("abs.s %0, %1" : "=f"(out) : "f"(a))
/* multu: the high and low words of the 64-bit product of two u32 values, read from HI and LO. Pure: not volatile. */
#define PS2_EE_MULTU(high, low, a, b) __asm__("multu %2, %3" : "=l"(low), "=h"(high) : "d"(a), "d"(b))
/* EE memory barriers and the COP0 Count register (cycle counter). */
#define PS2_EE_SYNC() __asm__ __volatile__("sync" : : : "memory")
#define PS2_EE_SYNC_P() __asm__ __volatile__("sync.p" : : : "memory")
/* Enable interrupts (COP0 Status.EIE = 1). */
#define PS2_EE_EI() __asm__ __volatile__("ei" : : : "memory")
/* Disable interrupts (COP0 Status.EIE = 0). It can be ignored once, so kernel code repeats it until Status agrees. */
#define PS2_EE_DI() __asm__ __volatile__("di" : : : "memory")
/* COP0 Status ($12; EIE is bit 16), TagLo ($28) and Wired ($6). */
#define PS2_EE_MFC0_STATUS(out) __asm__ __volatile__("mfc0 %0, $12" : "=r"(out))
#define PS2_EE_MFC0_TAGLO(out) __asm__ __volatile__("mfc0 %0, $28" : "=r"(out))
#define PS2_EE_MTC0_WIRED(v) __asm__ __volatile__("mtc0 %z0, $6" : : "Jr"(v))
/* Data cache operation on the line `index` selects; `way` is the constant 0 or 1 in the address.
 * 0x10: load the line's tag into TagLo. 0x14: write back and invalidate. 0x16: invalidate. */
#define PS2_EE_DCACHE(op, way, index) __asm__ __volatile__("cache " #op ", " #way "(%0)" : : "r"(index) : "memory")
/* Writes the data cache lines of a range back to memory, one 64 byte line for each 4 quadwords, at least one line.
 * One loop: retail wrote it in assembly (trapping addi, a nop after each step; 0x25a460). */
#define PS2_EE_DCACHE_WRITE_BACK(address, quads) __extension__ ({ \
    u32 _line; \
    s32 _left; \
    __asm__ __volatile__(".set push\n\t.set noreorder\n\t" \
        "add %0, %2, $0\n" \
        "1:\tcache 0x1c, 0(%0)\n\t" \
        "addiu %0, %0, 0x40\n\tnop\n\t" \
        "addi %1, %1, -4\n\tnop\n\t" \
        "bgtz %1, 1b\n\tnop\n\tnop\n\t" \
        ".set pop" : "=&r"(_line), "=&r"(_left) : "r"(address), "1"(quads) : "memory"); })
/* A pipeline nop the compiler keeps in place (hardware-poll delay loops, 0x222688). */
#define PS2_EE_NOP() __asm__ __volatile__("nop")
#define PS2_EE_MFC0_COUNT(out) __asm__ __volatile__("mfc0 %0, $9" : "=r"(out))
/* Non-volatile read: the scheduler may move it like an ordinary instruction (retail VIF1 kick, 0x2233a0). */
#define PS2_EE_MFC0_COUNT_NV(out) __asm__("mfc0 %0, $9" : "=r"(out))

/* ---- VU0 macro mode (COP2) -------------------------------------------------------------------
 * Register arguments are the tokens vf0..vf31 (as in disassembly), `dest` is a token such as xyzw,
 * xyz, x ... and `bc` is one of x, y, z, w. Example: vaddy.x vf1, vf1, vf2y is
 *   PS2_VU0_VBC(add, y, x, vf1, vf1, vf2);
 * Each macro is one inline-asm instruction on the PS2 and an exact C model on the host (see
 * ps2_vu0_host.h). */
#define PS2_VU0_LQC2(vf, off, base) \
    __asm__ __volatile__("lqc2 " #vf ", " #off "(%0)" : : "r"(base) : "memory")
#define PS2_VU0_SQC2(vf, off, base) \
    __asm__ __volatile__("sqc2 " #vf ", " #off "(%0)" : : "r"(base) : "memory")
#define PS2_VU0_QMTC2(vf, gpr) \
    __asm__ __volatile__("qmtc2 %0, " #vf : : "r"(gpr))
#define PS2_VU0_QMFC2(gpr, vf) \
    __asm__ __volatile__("qmfc2 %0, " #vf : "=r"(gpr))
#define PS2_VU0_CTC2(gpr, idx) \
    __asm__ __volatile__("ctc2 %0, $" #idx : : "r"(gpr))
#define PS2_VU0_CFC2(gpr, idx) \
    __asm__ __volatile__("cfc2 %0, $" #idx : "=r"(gpr))
/* Interlocked forms (.i): the transfer waits for the VU0 micro program; the data moved is the same. */
#define PS2_VU0_QMTC2_I(vf, gpr) \
    __asm__ __volatile__("qmtc2.i %0, " #vf : : "r"(gpr))
#define PS2_VU0_QMFC2_I(gpr, vf) \
    __asm__ __volatile__("qmfc2.i %0, " #vf : "=r"(gpr))
#define PS2_VU0_CTC2_I(gpr, idx) \
    __asm__ __volatile__("ctc2.i %0, $" #idx : : "r"(gpr))
#define PS2_VU0_CFC2_I(gpr, idx) \
    __asm__ __volatile__("cfc2.i %0, $" #idx : "=r"(gpr))
#define PS2_VU0_VNOP() \
    __asm__ __volatile__("vnop")
#define PS2_VU0_VWAITQ() \
    __asm__ __volatile__("vwaitq")
#define PS2_VU0_VCALLMS(addr) \
    __asm__ __volatile__("vcallms " #addr)
#define PS2_VU0_OP(insn_str) \
    __asm__ __volatile__(insn_str)
#define PS2_VU0_V3(mn, dest, fd, fs, ft) \
    __asm__ __volatile__("v" #mn "." #dest " " #fd ", " #fs ", " #ft)
#define PS2_VU0_VBC(mn, bc, dest, fd, fs, ft) \
    __asm__ __volatile__("v" #mn #bc "." #dest " " #fd ", " #fs ", " #ft #bc)
#define PS2_VU0_VQ(mn, dest, fd, fs) \
    __asm__ __volatile__("v" #mn "q." #dest " " #fd ", " #fs ", Q")
#define PS2_VU0_VI(mn, dest, fd, fs) \
    __asm__ __volatile__("v" #mn "i." #dest " " #fd ", " #fs ", I")
#define PS2_VU0_A3(mn, dest, fs, ft) \
    __asm__ __volatile__("v" #mn "a." #dest " ACC, " #fs ", " #ft)
#define PS2_VU0_ABC(mn, bc, dest, fs, ft) \
    __asm__ __volatile__("v" #mn "a" #bc "." #dest " ACC, " #fs ", " #ft #bc)
#define PS2_VU0_AQ(mn, dest, fs) \
    __asm__ __volatile__("v" #mn "aq." #dest " ACC, " #fs ", Q")
#define PS2_VU0_AI(mn, dest, fs) \
    __asm__ __volatile__("v" #mn "ai." #dest " ACC, " #fs ", I")
#define PS2_VU0_V2(mn, dest, ft, fs) \
    __asm__ __volatile__("v" #mn "." #dest " " #ft ", " #fs)
#define PS2_VU0_VOPMULA(fs, ft) \
    __asm__ __volatile__("vopmula.xyz ACC, " #fs ", " #ft)
#define PS2_VU0_VOPMSUB(fd, fs, ft) \
    __asm__ __volatile__("vopmsub.xyz " #fd ", " #fs ", " #ft)
#define PS2_VU0_VDIV(fs, fsf, ft, ftf) \
    __asm__ __volatile__("vdiv Q, " #fs #fsf ", " #ft #ftf)
#define PS2_VU0_VSQRT(ft, ftf) \
    __asm__ __volatile__("vsqrt Q, " #ft #ftf)
#define PS2_VU0_VRSQRT(fs, fsf, ft, ftf) \
    __asm__ __volatile__("vrsqrt Q, " #fs #fsf ", " #ft #ftf)
#define PS2_VU0_VCLIPW(fs, ft) \
    __asm__ __volatile__("vclipw.xyz " #fs ", " #ft "w")

#else
#include <math.h>
#include <stdatomic.h>
#include <string.h>
#include <time.h>
#include "ps2_vu0_host.h"

typedef struct OPENTAK_ALIGNED(16) ps2_u128 {
    u64 lo;
    u64 hi;
} ps2_u128;

typedef struct OPENTAK_ALIGNED(16) ps2_s128 {
    u64 lo;
    s64 hi;
} ps2_s128;

/* Store raw 32 bits into a scalar output: an f32 gets the bit pattern (mtc1 on the PS2), not a conversion. */
static inline float ps2_bits_f32(u32 b) {
    float f;
    memcpy(&f, &b, sizeof(f));
    return f;
}
static inline s32 ps2_bits_s32(u32 b) { return (s32)b; }
#if defined(__cplusplus)
#define PS2_STATIC_ASSERT(test, text) static_assert(test, text)
#else
#define PS2_STATIC_ASSERT(test, text) _Static_assert(test, text)
#endif
#if defined(__cplusplus) /* C++ has no _Generic: overloads choose by the type instead */
extern "C++" {
static inline void ps2_bits_to(float &out, u32 bits) { out = ps2_bits_f32(bits); }
template <class T> static inline void ps2_bits_to(T &out, u32 bits) { out = static_cast<T>(ps2_bits_s32(bits)); }
}
#define PS2_BITS_TO(out, bits) ps2_bits_to((out), (u32)(bits))
#else
#define PS2_BITS_TO(out, bits) \
    do { (out) = _Generic((out), float: ps2_bits_f32, default: ps2_bits_s32)((u32)(bits)); } while (0)
#endif

static inline ps2_u128 ps2_lq_host(const void *ptr) {
    ps2_u128 v;
    memcpy(&v, ptr, sizeof(v));
    return v;
}

static inline void ps2_sq_host(void *ptr, ps2_u128 val) {
    memcpy(ptr, &val, sizeof(val));
}

#define PS2_LQ(ptr) ps2_lq_host((const void *)(ptr))
#define PS2_LQ_FLOOR(ptr) ps2_lq_host((const void *)((const u8 *)(ptr) - ((__UINTPTR_TYPE__)(ptr) & 15U)))
#define PS2_SQ(ptr, val) ps2_sq_host((void *)(ptr), (val))
#define PS2_ZERO_QWORD(ptr) do { memset((void *)(ptr), 0, 16U); } while (0)
#if defined(__cplusplus)
#define PS2_U128_ZERO (ps2_u128{0U, 0U})
#else
#define PS2_U128_ZERO ((ps2_u128){0U, 0U})
#endif
#define PS2_U128_FROM_S32(x) ((ps2_u128){(u64)(u32)(x), 0U})
#define PS2_COPY_QWORD(dst, src) do { memcpy((void *)(dst), (const void *)(src), 16U); } while (0)
#define PS2_MMI_COPY_Q(dst, src) do { memcpy((void *)(dst), (const void *)(src), 16U); } while (0)

#define PS2_MMI_POR(out, a, b) do { \
    (out).lo = (a).lo | (b).lo; \
    (out).hi = (a).hi | (b).hi; \
} while (0)

#define PS2_MMI_PAND(out, a, b) do { \
    (out).lo = (a).lo & (b).lo; \
    (out).hi = (a).hi & (b).hi; \
} while (0)

#define PS2_MMI_PNOR(out, a, b) do { \
    (out).lo = ~((a).lo | (b).lo); \
    (out).hi = ~((a).hi | (b).hi); \
} while (0)

#define PS2_MMI_PCPYLD(out, rs_hi, rt_lo) do { \
    (out).hi = (u64)(rs_hi); \
    (out).lo = (u64)(rt_lo); \
} while (0)

/* Operand-to-64-bit helper for the host MMI macros. On the PS2 the asm operand constraint "r"
 * moves a float into a GPR (mfc1), so retail code passes f32 values straight to the MMI
 * intrinsics; mirror that by taking the raw IEEE bits of an f32 and the low half of a quadword. */
static inline u64 ps2_mmi_op_f32(float v) {
    u32 b;
    memcpy(&b, &v, sizeof(b));
    return (u64)b;
}
static inline u64 ps2_mmi_op_u128(ps2_u128 v) { return v.lo; }
static inline u64 ps2_mmi_op_u64(u64 v) { return v; }
#if defined(__cplusplus)
extern "C++" {
static inline u64 ps2_mmi_op(float v) { return ps2_mmi_op_f32(v); }
static inline u64 ps2_mmi_op(ps2_u128 v) { return ps2_mmi_op_u128(v); }
template <class T> static inline u64 ps2_mmi_op(T v) { return static_cast<u64>(v); }
}
#define PS2_MMI_OP(x) ps2_mmi_op(x)
#else
#define PS2_MMI_OP(x) _Generic((x), \
    float: ps2_mmi_op_f32, \
    ps2_u128: ps2_mmi_op_u128, \
    default: ps2_mmi_op_u64)(x)
#endif

/* Upper-half MMI helpers: operands are full quadwords. */
#define PS2_MMI_PEXTUW(out, rs_hi, rt_lo) do { \
    ps2_u128 _ps2_rs = (rs_hi); \
    ps2_u128 _ps2_rt = (rt_lo); \
    (out).lo = (_ps2_rt.hi & 0xFFFFFFFFULL) | ((_ps2_rs.hi & 0xFFFFFFFFULL) << 32); \
    (out).hi = ((_ps2_rt.hi >> 32) & 0xFFFFFFFFULL) | (_ps2_rs.hi & 0xFFFFFFFF00000000ULL); \
} while (0)

#define PS2_MMI_PCPYUD(out, rs_hi, rt_lo) do { \
    ps2_u128 _ps2_rs = (rs_hi); \
    ps2_u128 _ps2_rt = (rt_lo); \
    (out).lo = _ps2_rt.hi; \
    (out).hi = _ps2_rs.hi; \
} while (0)

/* PEXCW: exchange the middle words, out = {rt.w0, rt.w2, rt.w1, rt.w3}. */
#define PS2_MMI_PEXCW(out, rt) do { \
    ps2_u128 _ps2_x = (rt); \
    (out).lo = (_ps2_x.lo & 0xFFFFFFFFULL) | ((_ps2_x.hi & 0xFFFFFFFFULL) << 32); \
    (out).hi = (_ps2_x.lo >> 32) | (_ps2_x.hi & 0xFFFFFFFF00000000ULL); \
} while (0)
#define PS2_MMI_PEXCW_NV(out, rt) PS2_MMI_PEXCW(out, rt)

static inline void ps2_mmi_transpose4x4_host(void *dst, const void *src) {
    u32 in_m[16];
    u32 out_m[16];
    int r;
    int c;
    memcpy(in_m, src, sizeof(in_m));
    for (r = 0; r < 4; r++) {
        for (c = 0; c < 4; c++) {
            out_m[r * 4 + c] = in_m[c * 4 + r];
        }
    }
    memcpy(dst, out_m, sizeof(out_m));
}
#define PS2_MMI_TRANSPOSE4X4(dst, src) ps2_mmi_transpose4x4_host((void *)(dst), (const void *)(src))

static inline u64 ps2_mmi_rev4h(u64 v) {
    return ((v & 0xFFFFULL) << 48) | ((v & 0xFFFF0000ULL) << 16) |
           ((v >> 16) & 0xFFFF0000ULL) | ((v >> 48) & 0xFFFFULL);
}
#define PS2_MMI_PREVH(out, rt) do { \
    ps2_u128 _ps2_rt = (rt); \
    (out).lo = ps2_mmi_rev4h(_ps2_rt.lo); \
    (out).hi = ps2_mmi_rev4h(_ps2_rt.hi); \
} while (0)

/* PROT3W: {w0,w1,w2,w3} -> {w1,w2,w0,w3} (word 0 is the least significant). */
#define PS2_MMI_PROT3W(out, rt) do { \
    ps2_u128 _ps2_rt = (rt); \
    u64 _ps2_w0 = _ps2_rt.lo & 0xFFFFFFFFULL, _ps2_w1 = _ps2_rt.lo >> 32; \
    u64 _ps2_w2 = _ps2_rt.hi & 0xFFFFFFFFULL, _ps2_w3 = _ps2_rt.hi >> 32; \
    (out).lo = _ps2_w1 | (_ps2_w2 << 32); \
    (out).hi = _ps2_w0 | (_ps2_w3 << 32); \
} while (0)
#define PS2_U128_LO32(q) ((s32)(u32)(q).lo)
#define PS2_U128_LO64(q) ((q).lo)
#define PS2_U64_AS_S32(d) ((s32)(u32)(d))

#define PS2_MMI_PEXTLW(out, rs_hi, rt_lo) do { \
    u64 _ps2_rsh = PS2_MMI_OP(rs_hi); \
    u64 _ps2_rtl = PS2_MMI_OP(rt_lo); \
    (out).lo = (_ps2_rtl & 0xFFFFFFFFULL) | ((_ps2_rsh & 0xFFFFFFFFULL) << 32); \
    (out).hi = ((_ps2_rtl >> 32) & 0xFFFFFFFFULL) | (_ps2_rsh & 0xFFFFFFFF00000000ULL); \
} while (0)

#define PS2_VU_IDX_vf0 0
#define PS2_VU_IDX_vf1 1
#define PS2_VU_IDX_vf2 2
#define PS2_VU_IDX_vf3 3
#define PS2_VU_IDX_vf4 4
#define PS2_VU_IDX_vf5 5
#define PS2_VU_IDX_vf6 6
#define PS2_VU_IDX_vf7 7
#define PS2_VU_IDX_vf8 8
#define PS2_VU_IDX_vf9 9
#define PS2_VU_IDX_vf10 10
#define PS2_VU_IDX_vf11 11
#define PS2_VU_IDX_vf12 12
#define PS2_VU_IDX_vf13 13
#define PS2_VU_IDX_vf14 14
#define PS2_VU_IDX_vf15 15
#define PS2_VU_IDX_vf16 16
#define PS2_VU_IDX_vf17 17
#define PS2_VU_IDX_vf18 18
#define PS2_VU_IDX_vf19 19
#define PS2_VU_IDX_vf20 20
#define PS2_VU_IDX_vf21 21
#define PS2_VU_IDX_vf22 22
#define PS2_VU_IDX_vf23 23
#define PS2_VU_IDX_vf24 24
#define PS2_VU_IDX_vf25 25
#define PS2_VU_IDX_vf26 26
#define PS2_VU_IDX_vf27 27
#define PS2_VU_IDX_vf28 28
#define PS2_VU_IDX_vf29 29
#define PS2_VU_IDX_vf30 30
#define PS2_VU_IDX_vf31 31
#define PS2_VU_D_x 1U
#define PS2_VU_D_y 2U
#define PS2_VU_D_z 4U
#define PS2_VU_D_w 8U
#define PS2_VU_D_xy 3U
#define PS2_VU_D_xz 5U
#define PS2_VU_D_xw 9U
#define PS2_VU_D_yz 6U
#define PS2_VU_D_yw 10U
#define PS2_VU_D_zw 12U
#define PS2_VU_D_xyz 7U
#define PS2_VU_D_xyw 11U
#define PS2_VU_D_xzw 13U
#define PS2_VU_D_yzw 14U
#define PS2_VU_D_xyzw 15U
#define PS2_VU_BCN_x PS2_VU_BC_X
#define PS2_VU_BCN_y PS2_VU_BC_Y
#define PS2_VU_BCN_z PS2_VU_BC_Z
#define PS2_VU_BCN_w PS2_VU_BC_W
#define PS2_VU_K_add PS2_VU_ALU_ADD
#define PS2_VU_K_sub PS2_VU_ALU_SUB
#define PS2_VU_K_mul PS2_VU_ALU_MUL
#define PS2_VU_K_madd PS2_VU_ALU_MADD
#define PS2_VU_K_msub PS2_VU_ALU_MSUB
#define PS2_VU_K_max PS2_VU_ALU_MAX
#define PS2_VU_K_mini PS2_VU_ALU_MINI
#define PS2_VU_U_move PS2_VU_UN_MOVE
#define PS2_VU_U_mr32 PS2_VU_UN_MR32
#define PS2_VU_U_abs PS2_VU_UN_ABS
#define PS2_VU_U_ftoi0 PS2_VU_UN_FTOI0
#define PS2_VU_U_ftoi4 PS2_VU_UN_FTOI4
#define PS2_VU_U_ftoi12 PS2_VU_UN_FTOI12
#define PS2_VU_U_ftoi15 PS2_VU_UN_FTOI15
#define PS2_VU_U_itof0 PS2_VU_UN_ITOF0
#define PS2_VU_U_itof4 PS2_VU_UN_ITOF4
#define PS2_VU_U_itof12 PS2_VU_UN_ITOF12
#define PS2_VU_U_itof15 PS2_VU_UN_ITOF15

#define PS2_VU0_LQC2(vf, off, base) \
    ps2_vu0_lqc2(PS2_VU_IDX_##vf, (const u8 *)PS2_VU0_PTR(base) + (off))
#define PS2_VU0_SQC2(vf, off, base) \
    ps2_vu0_sqc2(PS2_VU_IDX_##vf, (void *)((const u8 *)PS2_VU0_PTR(base) + (off)))
static inline void ps2_vu0_qmtc2_q(int idx, ps2_u128 v) { ps2_vu0_qmtc2_words(idx, v.lo, v.hi); }
static inline void ps2_vu0_qmtc2_i(int idx, s32 v) { ps2_vu0_qmtc2_words(idx, (u64)(u32)v, 0U); }
static inline ps2_u128 ps2_vu0_qmfc2_q(int idx) {
    ps2_u128 r;
    ps2_vu0_qmfc2_words(idx, &r.lo, &r.hi);
    return r;
}
static inline s32 ps2_vu0_qmfc2_i(int idx) {
    u64 lo;
    u64 hi;
    ps2_vu0_qmfc2_words(idx, &lo, &hi);
    return (s32)(u32)lo;
}
static inline void ps2_vu0_qmtc2_f(int idx, float v) {
    u32 b;
    memcpy(&b, &v, sizeof(b));
    ps2_vu0_qmtc2_words(idx, (u64)b, 0U);
}
static inline float ps2_vu0_qmfc2_f(int idx) { return ps2_bits_f32((u32)ps2_vu0_qmfc2_i(idx)); }
#if defined(__cplusplus)
extern "C++" {
static inline void ps2_vu0_qmtc2_any(int idx, ps2_u128 v) { ps2_vu0_qmtc2_q(idx, v); }
static inline void ps2_vu0_qmtc2_any(int idx, float v) { ps2_vu0_qmtc2_f(idx, v); }
template <class T> static inline void ps2_vu0_qmtc2_any(int idx, T v) { ps2_vu0_qmtc2_i(idx, static_cast<s32>(v)); }
static inline void ps2_vu0_qmfc2_any(ps2_u128 &out, int idx) { out = ps2_vu0_qmfc2_q(idx); }
static inline void ps2_vu0_qmfc2_any(float &out, int idx) { out = ps2_vu0_qmfc2_f(idx); }
template <class T> static inline void ps2_vu0_qmfc2_any(T &out, int idx) { out = static_cast<T>(ps2_vu0_qmfc2_i(idx)); }
}
#define PS2_VU0_QMTC2(vf, gpr) ps2_vu0_qmtc2_any(PS2_VU_IDX_##vf, (gpr))
#define PS2_VU0_QMFC2(gpr, vf) ps2_vu0_qmfc2_any((gpr), PS2_VU_IDX_##vf)
#else
#define PS2_VU0_QMTC2(vf, gpr) \
    _Generic((gpr), ps2_u128: ps2_vu0_qmtc2_q, float: ps2_vu0_qmtc2_f, \
             default: ps2_vu0_qmtc2_i)(PS2_VU_IDX_##vf, (gpr))
#define PS2_VU0_QMFC2(gpr, vf) \
    do { (gpr) = _Generic((gpr), ps2_u128: ps2_vu0_qmfc2_q, float: ps2_vu0_qmfc2_f, \
                          default: ps2_vu0_qmfc2_i)(PS2_VU_IDX_##vf); } while (0)
#endif
#define PS2_VU0_CTC2(gpr, idx) ps2_vu0_ctc2(idx, (u32)(gpr))
#define PS2_VU0_CFC2(gpr, idx) do { (gpr) = ps2_vu0_cfc2(idx); } while (0)
/* Interlocked forms only wait for a running micro program; the host runs none, so the move is the same. */
#define PS2_VU0_QMTC2_I(vf, gpr) PS2_VU0_QMTC2(vf, gpr)
#define PS2_VU0_QMFC2_I(gpr, vf) PS2_VU0_QMFC2(gpr, vf)
#define PS2_VU0_CTC2_I(gpr, idx) PS2_VU0_CTC2(gpr, idx)
#define PS2_VU0_CFC2_I(gpr, idx) PS2_VU0_CFC2(gpr, idx)
#define PS2_VU0_VNOP() do { } while (0)
#define PS2_VU0_VWAITQ() do { } while (0)
#define PS2_VU0_VCALLMS(addr) ps2_vu0_callms((u32)(addr))
/* Raw instruction strings cannot be modelled on the host; prefer the typed macros. */
#define PS2_VU0_OP(insn_str) do { (void)(insn_str); } while (0)
#define PS2_VU0_V3(mn, dest, fd, fs, ft) \
    ps2_vu0_alu(PS2_VU_K_##mn, 0, PS2_VU_D_##dest, PS2_VU_IDX_##fd, PS2_VU_IDX_##fs, PS2_VU_IDX_##ft, PS2_VU_BC_VEC)
#define PS2_VU0_VBC(mn, bc, dest, fd, fs, ft) \
    ps2_vu0_alu(PS2_VU_K_##mn, 0, PS2_VU_D_##dest, PS2_VU_IDX_##fd, PS2_VU_IDX_##fs, PS2_VU_IDX_##ft, PS2_VU_BCN_##bc)
#define PS2_VU0_VQ(mn, dest, fd, fs) \
    ps2_vu0_alu(PS2_VU_K_##mn, 0, PS2_VU_D_##dest, PS2_VU_IDX_##fd, PS2_VU_IDX_##fs, 0, PS2_VU_BC_Q)
#define PS2_VU0_VI(mn, dest, fd, fs) \
    ps2_vu0_alu(PS2_VU_K_##mn, 0, PS2_VU_D_##dest, PS2_VU_IDX_##fd, PS2_VU_IDX_##fs, 0, PS2_VU_BC_I)
#define PS2_VU0_A3(mn, dest, fs, ft) \
    ps2_vu0_alu(PS2_VU_K_##mn, 1, PS2_VU_D_##dest, 0, PS2_VU_IDX_##fs, PS2_VU_IDX_##ft, PS2_VU_BC_VEC)
#define PS2_VU0_ABC(mn, bc, dest, fs, ft) \
    ps2_vu0_alu(PS2_VU_K_##mn, 1, PS2_VU_D_##dest, 0, PS2_VU_IDX_##fs, PS2_VU_IDX_##ft, PS2_VU_BCN_##bc)
#define PS2_VU0_AQ(mn, dest, fs) \
    ps2_vu0_alu(PS2_VU_K_##mn, 1, PS2_VU_D_##dest, 0, PS2_VU_IDX_##fs, 0, PS2_VU_BC_Q)
#define PS2_VU0_AI(mn, dest, fs) \
    ps2_vu0_alu(PS2_VU_K_##mn, 1, PS2_VU_D_##dest, 0, PS2_VU_IDX_##fs, 0, PS2_VU_BC_I)
#define PS2_VU0_V2(mn, dest, ft, fs) \
    ps2_vu0_unary(PS2_VU_U_##mn, PS2_VU_D_##dest, PS2_VU_IDX_##ft, PS2_VU_IDX_##fs)
#define PS2_VU0_VOPMULA(fs, ft) ps2_vu0_opmula(PS2_VU_IDX_##fs, PS2_VU_IDX_##ft)
#define PS2_VU0_VOPMSUB(fd, fs, ft) ps2_vu0_opmsub(PS2_VU_IDX_##fd, PS2_VU_IDX_##fs, PS2_VU_IDX_##ft)
#define PS2_VU0_VDIV(fs, fsf, ft, ftf) \
    ps2_vu0_div(PS2_VU_IDX_##fs, PS2_VU_BCN_##fsf, PS2_VU_IDX_##ft, PS2_VU_BCN_##ftf, 0)
#define PS2_VU0_VSQRT(ft, ftf) ps2_vu0_div(0, 0, PS2_VU_IDX_##ft, PS2_VU_BCN_##ftf, 1)
#define PS2_VU0_VRSQRT(fs, fsf, ft, ftf) \
    ps2_vu0_div(PS2_VU_IDX_##fs, PS2_VU_BCN_##fsf, PS2_VU_IDX_##ft, PS2_VU_BCN_##ftf, 2)
#define PS2_VU0_VCLIPW(fs, ft) ps2_vu0_clipw(PS2_VU_IDX_##fs, PS2_VU_IDX_##ft)

/* Funnel shift (R5900 MTSAB/QFSRV). The shift amount lives in a file-scope register. */
__attribute__((unused)) static unsigned ps2_host_sa;
#define PS2_MMI_MTSAB(rs, imm) \
    do { ps2_host_sa = (((unsigned)(rs) ^ (unsigned)(imm)) & 0xFu) * 8u; } while (0)
#define PS2_MMI_QFSRV(out, rs_hi, rt_lo) do { \
    ps2_u128 _q_rs = (rs_hi); \
    ps2_u128 _q_rt = (rt_lo); \
    unsigned _q_sa = ps2_host_sa; \
    if (_q_sa == 0u) { (out) = _q_rt; } \
    else if (_q_sa < 64u) { \
        (out).lo = (_q_rt.lo >> _q_sa) | (_q_rt.hi << (64u - _q_sa)); \
        (out).hi = (_q_rt.hi >> _q_sa) | (_q_rs.lo << (64u - _q_sa)); \
    } else if (_q_sa == 64u) { (out).lo = _q_rt.hi; (out).hi = _q_rs.lo; } \
    else { \
        unsigned _q_s2 = _q_sa - 64u; \
        (out).lo = (_q_rt.hi >> _q_s2) | (_q_rs.lo << (64u - _q_s2)); \
        (out).hi = (_q_rs.lo >> _q_s2) | (_q_rs.hi << (64u - _q_s2)); \
    } \
} while (0)
#define PS2_MMI_PROT3W_W1(out, rt) PS2_BITS_TO(out, (rt).lo >> 32)
#define PS2_MMI_PEXTUW_W2(out, rs_hi, rt_lo) do { (void)(rs_hi); PS2_BITS_TO(out, (rt_lo).hi & 0xFFFFFFFFULL); } while (0)
/* pextuw rd, $0, rt -> {rt.w2, 0, rt.w3, 0}: a quadword output gets all of it, a scalar gets word 0. */
static inline ps2_u128 ps2_mmi_pextuw_z_q(ps2_u128 rt) {
    ps2_u128 r;
    r.lo = rt.hi & 0xFFFFFFFFULL;
    r.hi = rt.hi >> 32;
    return r;
}
static inline float ps2_mmi_pextuw_z_f(ps2_u128 rt) { return ps2_bits_f32((u32)(rt.hi & 0xFFFFFFFFULL)); }
static inline s32 ps2_mmi_pextuw_z_i(ps2_u128 rt) { return (s32)(u32)(rt.hi & 0xFFFFFFFFULL); }
#if defined(__cplusplus)
extern "C++" {
static inline void ps2_mmi_pextuw_z_any(ps2_u128 &out, ps2_u128 rt) { out = ps2_mmi_pextuw_z_q(rt); }
static inline void ps2_mmi_pextuw_z_any(float &out, ps2_u128 rt) { out = ps2_mmi_pextuw_z_f(rt); }
template <class T> static inline void ps2_mmi_pextuw_z_any(T &out, ps2_u128 rt) { out = static_cast<T>(ps2_mmi_pextuw_z_i(rt)); }
}
#define PS2_MMI_PEXTUW_Z_W2(out, rt) ps2_mmi_pextuw_z_any((out), (rt))
#else
#define PS2_MMI_PEXTUW_Z_W2(out, rt) \
    do { (out) = _Generic((out), ps2_u128: ps2_mmi_pextuw_z_q, float: ps2_mmi_pextuw_z_f, \
                          default: ps2_mmi_pextuw_z_i)(rt); } while (0)
#endif
#define PS2_MMI_W0(out, q) PS2_BITS_TO(out, (q).lo & 0xFFFFFFFFULL)
#define PS2_MMI_W0_MOVE_NV(out, q) PS2_BITS_TO(out, (q).lo & 0xFFFFFFFFULL)
#define PS2_MMI_W0_F(out, q) PS2_BITS_TO(out, (q).lo & 0xFFFFFFFFULL)
#define PS2_MMI_ZERO_NV(out) do { (out).lo = 0U; (out).hi = 0U; } while (0)
#define PS2_MMI_PMAXW_NV(out, a, b) \
    do { s32 _pa = (s32)(a), _pb = (s32)(b); (out) = _pa > _pb ? _pa : _pb; } while (0)
#define PS2_MMI_PMINW_NV(out, a, b) \
    do { s32 _pa = (s32)(a), _pb = (s32)(b); (out) = _pa < _pb ? _pa : _pb; } while (0)
#define PS2_MMI_PABSW_S32(out, a) do { \
    s32 _ps2_a = (a); \
    (out) = (_ps2_a == (-2147483647 - 1)) ? 0x7FFFFFFF : (_ps2_a < 0 ? -_ps2_a : _ps2_a); \
} while (0)
#define PS2_MMI_PMINW_S32(out, a, b) PS2_MMI_PMINW_NV((out), (a), (b))
#define PS2_MMI_PMAXW_S32(out, a, b) PS2_MMI_PMAXW_NV((out), (a), (b))
#define PS2_MMI_PEXTLW_NV(out, rs_hi, rt_lo) PS2_MMI_PEXTLW(out, rs_hi, rt_lo)
#define PS2_MMI_PEXTUW_NV(out, rs_hi, rt_lo) PS2_MMI_PEXTUW(out, rs_hi, rt_lo)
#define PS2_MMI_PCPYLD_NV(out, rs_hi, rt_lo) PS2_MMI_PCPYLD(out, rs_hi, rt_lo)
#define PS2_MMI_PCPYUD_NV(out, rs_hi, rt_lo) PS2_MMI_PCPYUD(out, rs_hi, rt_lo)
#define PS2_MMI_PROT3W_NV(out, rt) PS2_MMI_PROT3W(out, rt)
#define PS2_MMI_PROT3W_W1_NV(out, rt) PS2_MMI_PROT3W_W1(out, rt)
#define PS2_MMI_PEXTUW_Z_W2_NV(out, rt) PS2_MMI_PEXTUW_Z_W2(out, rt)
#define PS2_MMI_QFSRV_NV(out, rs_hi, rt_lo) PS2_MMI_QFSRV(out, rs_hi, rt_lo)
#define PS2_MMI_MTSAB_SA(rs, imm) PS2_MMI_MTSAB(rs, imm)
#define PS2_MMI_QFSRV_SA(out, rs_hi, rt_lo) PS2_MMI_QFSRV(out, rs_hi, rt_lo)
/* Reads all 16 bytes, also past a 12-byte vector, as the PS2 does: kept out of line so that the compiler does not
 * take that for a mistake. */
__attribute__((unused, noinline)) static ps2_u128 ps2_load_unaligned_host(const void *ptr) {
    ps2_u128 v;
    memcpy(&v, ptr, sizeof(v));
    return v;
}
#define PS2_MMI_LOAD_UNALIGNED(q, ptr) ((q) = ps2_load_unaligned_host((const void *)(ptr)))
#define PS2_MMI_LOAD_UNALIGNED_SEP(q, ptr) PS2_MMI_LOAD_UNALIGNED(q, ptr)
#define PS2_MMI_LOAD_UNALIGNED_BLOCK(q, ptr) PS2_MMI_LOAD_UNALIGNED(q, ptr)
/* min.s / max.s on ordinary values; the R5900 FPU has no NaN or infinity encodings. */
#define PS2_FPU_MIN_S(out, a, b) do { float _m_a = (a), _m_b = (b); (out) = _m_a < _m_b ? _m_a : _m_b; } while (0)
#define PS2_FPU_MAX_S(out, a, b) do { float _m_a = (a), _m_b = (b); (out) = _m_a > _m_b ? _m_a : _m_b; } while (0)
/* sqrt.s of a non-negative value; the R5900 returns sqrt(|x|) for a negative input. */
#define PS2_FPU_SQRT_S(out, a) do { float _s_a = (a); (out) = sqrtf(_s_a < 0.0f ? -_s_a : _s_a); } while (0)
#define PS2_FPU_MTC1(out, bits) do { (out) = ps2_bits_f32((u32)(bits)); } while (0)
#define PS2_BITS_F32(f, bits) do { (f) = ps2_bits_f32((u32)(bits)); } while (0)
/* mfc1 sign-extends to 64 bits; lanes 2 and 3 keep what the register held, which is no defined value here, so 0. */
#define PS2_FPU_MFC1_Q(q, f) do { s32 w_; PS2_FPU_MFC1(w_, f); (q).lo = (u64)(s64)w_; (q).hi = 0U; } while (0)
#define PS2_FPU_MFC1(bits, f) do { f32 f_ = (f); u32 b_; memcpy(&b_, &f_, sizeof(b_)); (bits) = (s32)b_; } while (0)
#define PS2_MMI_SW_W0(ptr, q) PS2_BITS_TO(*(ptr), (q).lo & 0xFFFFFFFFULL)
/* abs.s clears the sign bit, including that of -0.0f. */
#define PS2_FPU_ABS_S(out, a) do { (out) = fabsf(a); } while (0)
#define PS2_EE_MULTU(high, low, a, b) do { \
    u64 _p_mu = (u64)(u32)(a) * (u32)(b); \
    (high) = (u32)(_p_mu >> 32); \
    (low) = (u32)_p_mu; \
} while (0)
/* sync orders memory for other bus masters; the host model is a sequentially consistent fence. */
#define PS2_EE_SYNC() __atomic_thread_fence(__ATOMIC_SEQ_CST)
#define PS2_EE_SYNC_P() __atomic_thread_fence(__ATOMIC_SEQ_CST)
/* ei sets the COP0 Status.EIE bit. The host keeps that bit in one shared flag (weak, like ps2_vu0), which
 * code that delivers interrupts reads; the store is sequentially consistent (__atomic builtins: the
 * header is also included from C++), so a handler that sees the
 * bit set also sees every write made before the ei. */
extern int ps2_ee_status_eie;
__attribute__((weak)) int ps2_ee_status_eie;
#define PS2_EE_EI() __atomic_store_n(&ps2_ee_status_eie, 1, __ATOMIC_SEQ_CST)
#define PS2_EE_DI() __atomic_store_n(&ps2_ee_status_eie, 0, __ATOMIC_SEQ_CST)
/* Status holds the EIE bit (16) above; the other bits have no host counterpart and read as 0. */
#define PS2_EE_MFC0_STATUS(out) do { (out) = __atomic_load_n(&ps2_ee_status_eie, __ATOMIC_SEQ_CST) << 16; } while (0)
/* The host's memory is coherent, so the model of the EE data cache holds no lines: every tag reads as 0 (not valid),
 * and writing back or invalidating a line leaves memory as it is, ordered like the sync around it. */
extern u32 ps2_ee_taglo;
__attribute__((weak)) u32 ps2_ee_taglo;
#define PS2_EE_MFC0_TAGLO(out) do { (out) = ps2_ee_taglo; } while (0)
#define PS2_EE_DCACHE(op, way, index) do { \
    (void)(index); (void)(way); \
    if ((op) == 0x10) { ps2_ee_taglo = 0U; } else { __atomic_thread_fence(__ATOMIC_SEQ_CST); } } while (0)
#define PS2_EE_DCACHE_WRITE_BACK(address, quads) do { \
    (void)(address); (void)(quads); __atomic_thread_fence(__ATOMIC_SEQ_CST); } while (0)
/* Wired: how many TLB entries random replacement leaves alone. Kept, as the register is. */
extern u32 ps2_ee_wired;
__attribute__((weak)) u32 ps2_ee_wired;
#define PS2_EE_MTC0_WIRED(v) do { ps2_ee_wired = (u32)(v); } while (0)
/* nop has no architectural effect; on the host it is a compiler-only barrier so delay loops stay in order. */
/* The builtin form is the same in C and C++ (stdatomic.h is not usable from C++ before C++23). */
#define PS2_EE_NOP() __atomic_signal_fence(__ATOMIC_SEQ_CST)
/* COP0 Count ($9): a free-running counter that increments once per EE core cycle (294.912 MHz) and wraps at
 * 32 bits. The host model derives it from wall-clock time at that rate, so intervals measured with it (the
 * game's frame/DMA timing) keep their PS2 meaning. */
static inline u32 ps2_host_cop0_count(void) {
    struct timespec ts;
    if (timespec_get(&ts, TIME_UTC) != TIME_UTC) {
        return 0u;
    }
    return (u32)((u64)ts.tv_sec * 294912000u + (u64)ts.tv_nsec * 294912u / 1000000u);
}
#define PS2_EE_MFC0_COUNT(out) do { (out) = (s32)ps2_host_cop0_count(); } while (0)
#define PS2_EE_MFC0_COUNT_NV(out) PS2_EE_MFC0_COUNT(out)

#endif


/* Stop on a fatal error the way the game does (`break 0,1`). The PC build stops the program too. */
#if defined(__mips__)
#define PS2_EE_BREAK1() __asm__ __volatile__("break 0,1")
#else
#define PS2_EE_BREAK1() __builtin_trap()
#endif

/* Address helpers for 32-bit PS2 addresses held in s32/u32 registers. On the PS2 these are plain
 * casts; on a 64-bit host the address is zero-extended through uintptr_t so GCC stays warning-free. */
#if defined(__mips__)
#define PS2_PTR(x) ((void *)(s32)(x))
#define PS2_ADDR(p) ((s32)(p))
#else
/* Not inlined so GCC cannot prove a constant-zero base and emit false -Warray-bounds on drafts. */
__attribute__((noinline, unused)) static void *ps2_host_ptr(u32 x) { return (void *)(uintptr_t)x; }
#define PS2_PTR(x) ps2_host_ptr((u32)(x))
#define PS2_ADDR(p) ((s32)(u32)(uintptr_t)(p))
#endif

/* Indirect call through a 32-bit PS2 address (vtables, callbacks). The host form reinterprets a
 * pointer object as a function-pointer object, which -Wpedantic accepts, unlike a direct cast. */
#if defined(__mips__)
#define PS2_CALLFN(ret, args, x) ((ret (*)args)PS2_PTR(x))
#elif defined(__cplusplus) /* no compound literals in C++; reinterpret_cast is the sanctioned conversion there */
#define PS2_CALLFN(ret, args, x) (reinterpret_cast<ret (*)args>(PS2_PTR(x)))
#else
#define PS2_CALLFN(ret, args, x) (*(ret (**)args)(void *)&(void *){PS2_PTR(x)})
#endif

/* ---- Token-ordered (schedulable) VU0 ops ---------------------------------------------------------
 * The plain VU0 macros are volatile asm, and ee-gcc 2.95 treats every volatile asm as a full
 * scheduling barrier, so it cannot move loads, FPU ops or argument setup across them the way the
 * retail build did. These `_T` forms are non-volatile and are ordered only among themselves by a
 * token variable that each one reads and writes (declare it with PS2_VU0_TOK(t)). The token emits no
 * instruction but occupies a GPR across the sequence, so use them only where the volatile forms stall
 * on scheduling. LQC2_T/SQC2_T clobber memory, so C loads and stores stay ordered around them;
 * register and FPU work may move. The last op of a chain must have a real
 * effect (SQC2_T or QMFC2_T), or gcc deletes the chain. Host forms run the exact models above. */
#if defined(__mips__)
#define PS2_VU0_TOK(t) s32 t
#define PS2_VU0_LQC2_T(t, vf, off, base) \
    __asm__("lqc2 " #vf ", " #off "(%1)" : "=r"(t) : "r"(base), "0"(t) : "memory")
#define PS2_VU0_SQC2_T(t, vf, off, base) \
    __asm__("sqc2 " #vf ", " #off "(%2)" : "=m"(*(ps2_u128 *)((u8 *)(base) + (off))), "=r"(t) : "r"(base), "1"(t) \
            : "memory")
#define PS2_VU0_QMTC2_T(t, vf, gpr) __asm__("qmtc2 %1, " #vf : "=r"(t) : "r"(gpr), "0"(t))
#define PS2_VU0_QMFC2_T(t, gpr, vf) __asm__("qmfc2 %0, " #vf : "=r"(gpr), "=r"(t) : "1"(t))
#define PS2_VU0_INSN_T(t, str) __asm__(str : "=r"(t) : "0"(t))
#define PS2_VU0_V3_T(t, mn, dest, fd, fs, ft) PS2_VU0_INSN_T(t, "v" #mn "." #dest " " #fd ", " #fs ", " #ft)
#define PS2_VU0_VBC_T(t, mn, bc, dest, fd, fs, ft) \
    PS2_VU0_INSN_T(t, "v" #mn #bc "." #dest " " #fd ", " #fs ", " #ft #bc)
#define PS2_VU0_A3_T(t, mn, dest, fs, ft) PS2_VU0_INSN_T(t, "v" #mn "a." #dest " ACC, " #fs ", " #ft)
#define PS2_VU0_ABC_T(t, mn, bc, dest, fs, ft) \
    PS2_VU0_INSN_T(t, "v" #mn "a" #bc "." #dest " ACC, " #fs ", " #ft #bc)
#define PS2_VU0_V2_T(t, mn, dest, ft, fs) PS2_VU0_INSN_T(t, "v" #mn "." #dest " " #ft ", " #fs)
#define PS2_VU0_VQ_T(t, mn, dest, fd, fs) PS2_VU0_INSN_T(t, "v" #mn "q." #dest " " #fd ", " #fs ", Q")
#define PS2_VU0_VDIV_T(t, fs, fsf, ft, ftf) PS2_VU0_INSN_T(t, "vdiv Q, " #fs #fsf ", " #ft #ftf)
#define PS2_VU0_VSQRT_T(t, ft, ftf) PS2_VU0_INSN_T(t, "vsqrt Q, " #ft #ftf)
#define PS2_VU0_VWAITQ_T(t) PS2_VU0_INSN_T(t, "vwaitq")
#define PS2_VU0_QMFC2_I_T(t, gpr, vf) __asm__("qmfc2.i %0, " #vf : "=r"(gpr), "=r"(t) : "1"(t))
#define PS2_VU0_VCALLMS_T(t, addr) __asm__("vcallms " #addr : "=r"(t) : "0"(t))
/* Typed-memory non-volatile lqc2/sqc2: declare the exact 16-byte object touched instead of a
 * blanket "memory" clobber so non-aliasing loads/stores (e.g. $gp scalars) can schedule between them. */
#define PS2_VU0_LQC2_M(vf, off, base) \
    __asm__("lqc2 " #vf ", " #off "(%0)" \
            : : "r"(base), "m"(*(const ps2_u128 *)(const void *)((const u8 *)(base) + (off))))
#define PS2_VU0_SQC2_M(vf, off, base) \
    __asm__("sqc2 " #vf ", " #off "(%1)" \
            : "=m"(*(ps2_u128 *)(void *)((u8 *)(base) + (off))) : "r"(base))
#define PS2_VU0_LQC2_TM(t, vf, off, base) \
    __asm__("lqc2 " #vf ", " #off "(%1)" \
            : "=r"(t) \
            : "r"(base), "0"(t), "m"(*(const ps2_u128 *)(const void *)((const u8 *)(base) + (off))))
#define PS2_VU0_SQC2_TM(t, vf, off, base) \
    __asm__("sqc2 " #vf ", " #off "(%2)" \
            : "=m"(*(ps2_u128 *)(void *)((u8 *)(base) + (off))), "=r"(t) : "r"(base), "1"(t))
#else
#define PS2_VU0_TOK(t) s32 t = 0
#define PS2_VU0_LQC2_T(t, vf, off, base) do { (void)(t); PS2_VU0_LQC2(vf, off, base); } while (0)
#define PS2_VU0_SQC2_T(t, vf, off, base) do { (void)(t); PS2_VU0_SQC2(vf, off, base); } while (0)
#define PS2_VU0_QMTC2_T(t, vf, gpr) do { (void)(t); PS2_VU0_QMTC2(vf, gpr); } while (0)
#define PS2_VU0_QMFC2_T(t, gpr, vf) do { (void)(t); PS2_VU0_QMFC2(gpr, vf); } while (0)
#define PS2_VU0_V3_T(t, mn, dest, fd, fs, ft) do { (void)(t); PS2_VU0_V3(mn, dest, fd, fs, ft); } while (0)
#define PS2_VU0_VBC_T(t, mn, bc, dest, fd, fs, ft) \
    do { (void)(t); PS2_VU0_VBC(mn, bc, dest, fd, fs, ft); } while (0)
#define PS2_VU0_A3_T(t, mn, dest, fs, ft) do { (void)(t); PS2_VU0_A3(mn, dest, fs, ft); } while (0)
#define PS2_VU0_ABC_T(t, mn, bc, dest, fs, ft) do { (void)(t); PS2_VU0_ABC(mn, bc, dest, fs, ft); } while (0)
#define PS2_VU0_V2_T(t, mn, dest, ft, fs) do { (void)(t); PS2_VU0_V2(mn, dest, ft, fs); } while (0)
#define PS2_VU0_VQ_T(t, mn, dest, fd, fs) do { (void)(t); PS2_VU0_VQ(mn, dest, fd, fs); } while (0)
#define PS2_VU0_VDIV_T(t, fs, fsf, ft, ftf) do { (void)(t); PS2_VU0_VDIV(fs, fsf, ft, ftf); } while (0)
#define PS2_VU0_VSQRT_T(t, ft, ftf) do { (void)(t); PS2_VU0_VSQRT(ft, ftf); } while (0)
#define PS2_VU0_VWAITQ_T(t) do { (void)(t); PS2_VU0_VWAITQ(); } while (0)
#define PS2_VU0_QMFC2_I_T(t, gpr, vf) do { (void)(t); PS2_VU0_QMFC2_I(gpr, vf); } while (0)
#define PS2_VU0_VCALLMS_T(t, addr) do { (void)(t); PS2_VU0_VCALLMS(addr); } while (0)
#define PS2_VU0_LQC2_M(vf, off, base) PS2_VU0_LQC2(vf, off, base)
#define PS2_VU0_SQC2_M(vf, off, base) PS2_VU0_SQC2(vf, off, base)
#define PS2_VU0_LQC2_TM(t, vf, off, base) do { (void)(t); PS2_VU0_LQC2(vf, off, base); } while (0)
#define PS2_VU0_SQC2_TM(t, vf, off, base) do { (void)(t); PS2_VU0_SQC2(vf, off, base); } while (0)
#endif

/* Compiler-allocated VU0 registers and SN's MMI builtins (`PS2_VU0J_*`, `PS2_MMIB_*`).
 *
 * SN's cc1 (ee-gcc 2.95.3 build 136) under -mvu0-use-vf0-vf31 keeps 128-bit values (ps2_u128) in VU0
 * registers on request (asm constraint `j`) and emits lqc2/sqc2/qmtc2/qmfc2 itself as ordinary,
 * schedulable moves. It also knows the MMI instructions as builtins (`__builtin_pextlw` ...), which are
 * real instructions rather than asm. check_func builds any draft using these macros with that flag.
 * Operands are ps2_u128 values, never register names. `_K` forms keep the lanes of `out` outside the
 * dest mask (out is both input and output); plain forms leave those lanes undefined (zero on the host). */
#if defined(__mips__)
#define PS2_VU0J_V3(mn, dest, out, a, b) __asm__("v" #mn "." #dest " %0, %1, %2" : "=j"(out) : "j"(a), "j"(b))
#define PS2_VU0J_V3K(mn, dest, out, a, b) \
    __asm__("v" #mn "." #dest " %0, %1, %2" : "=j"(out) : "j"(a), "j"(b), "0"(out))
#define PS2_VU0J_VBC(mn, bc, dest, out, a, b) \
    __asm__("v" #mn #bc "." #dest " %0, %1, %2" #bc : "=j"(out) : "j"(a), "j"(b))
#define PS2_VU0J_VBCK(mn, bc, dest, out, a, b) \
    __asm__("v" #mn #bc "." #dest " %0, %1, %2" #bc : "=j"(out) : "j"(a), "j"(b), "0"(out))
#define PS2_VU0J_V2(mn, dest, out, a) __asm__("v" #mn "." #dest " %0, %1" : "=j"(out) : "j"(a))
#define PS2_VU0J_V2_VF0(mn, dest, out) __asm__("v" #mn "." #dest " %0, vf0" : "=j"(out))
#define PS2_VU0J_SQC2_VF0(off, base) \
    __asm__("sqc2 vf0, " #off "(%1)" \
            : "=m"(*(ps2_u128 *)(void *)((u8 *)(base) + (off))) : "r"(base))
#define PS2_VU0J_V3_VF0(mn, dest, out, b) __asm__("v" #mn "." #dest " %0, vf0, %1" : "=j"(out) : "j"(b))
/* vf0 = (0,0,0,1) as a source: broadcast forms (0 +/- lane), vf0 op vf0 (vsub gives a zero vector). */
#define PS2_VU0J_VBC_VF0(mn, bc, dest, out, b) \
    __asm__("v" #mn #bc "." #dest " %0, vf0, %1" #bc : "=j"(out) : "j"(b))
#define PS2_VU0J_VBCK_VF0(mn, bc, dest, out, b) \
    __asm__("v" #mn #bc "." #dest " %0, vf0, %1" #bc : "=j"(out) : "j"(b), "0"(out))
#define PS2_VU0J_VF0_VF0(mn, dest, out) __asm__("v" #mn "." #dest " %0, vf0, vf0" : "=j"(out))
#define PS2_VU0J_V2K(mn, dest, out, a) __asm__("v" #mn "." #dest " %0, %1" : "=j"(out) : "j"(a), "0"(out))
/* A VU0 microprogram called from C. The argument register (vf1) and the result registers are declared as outputs of
 * the call: the microprogram overwrites them, so gcc reloads vf1 for a second call and keeps no live value there.
 * vcallms and the interlocked qmfc2.i that waits for it stay one statement; the qmtc2 before it can be scheduled.
 * The clobbers are the scratch registers each program writes in retail's VU0 microcode
 * (decomp/tak1/vu1/vu1_data_003ec468.vsm). The programs also overwrite ACC, the I register and (all but 0x8) vi1.
 * MICRO1: vf1 in, vf2 out, lane by lane (0x88 sine, 0xb0 cosine).
 * MICRO_ROWS: vf1 in, vf1..vf4 out (0x8 unit quaternion to rotation matrix). */
#define PS2_VU0J_MICRO1(out, addr, in) __extension__ ({ \
    register ps2_u128 in_ __asm__("vf1"); \
    register ps2_u128 out_ __asm__("vf2"); \
    __asm__("qmtc2 %1, %0" : "=j"(in_) : "r"(in)); \
    __asm__("vcallms " #addr "\n\tqmfc2.i %0, vf2" : "=r"(out), "=j"(in_), "=j"(out_) : "1"(in_) \
            : "vf17", "vf18", "vf19", "vf20", "vf21", "vf22", "hi"); }) /* hi: the program overwrites ACC, see ADDAY_H */
/* The same call as a volatile statement: gcc moves nothing across it. */
#define PS2_VU0J_MICRO1_V(out, addr, in) __extension__ ({ \
    register ps2_u128 in_ __asm__("vf1"); \
    register ps2_u128 out_ __asm__("vf2"); \
    __asm__("qmtc2 %1, %0" : "=j"(in_) : "r"(in)); \
    __asm__ __volatile__("vcallms " #addr "\n\tqmfc2.i %0, vf2" : "=r"(out), "=j"(in_), "=j"(out_) : "1"(in_) \
            : "vf17", "vf18", "vf19", "vf20", "vf21", "vf22", "hi"); }) /* hi: the program overwrites ACC, see ADDAY_H */
/* vf1 in, vf2 and vf3 out (0xd0: sine of vf1.x in vf2.x, its cosine in every lane of vf3). */
#define PS2_VU0J_MICRO2(out, out2, addr, in) __extension__ ({ \
    register ps2_u128 in_ __asm__("vf1"); \
    register ps2_u128 out_ __asm__("vf2"); \
    register ps2_u128 out2_ __asm__("vf3"); \
    __asm__("qmtc2 %1, %0" : "=j"(in_) : "r"(in)); \
    __asm__("vcallms " #addr "\n\tqmfc2.i %0, vf2" : "=r"(out), "=j"(in_), "=j"(out_), "=j"(out2_) : "1"(in_) \
            : "vf16", "vf17", "vf18", "vf19", "vf20", "vf21", "vf22"); \
    PS2_VU0J_QMFC2(out2, out2_); })
#define PS2_VU0J_MICRO_ROWS(r0, r1, r2, r3, addr, in) __extension__ ({ \
    register ps2_u128 v1_ __asm__("vf1"); \
    register ps2_u128 v2_ __asm__("vf2"); \
    register ps2_u128 v3_ __asm__("vf3"); \
    register ps2_u128 v4_ __asm__("vf4"); \
    v1_ = (in); \
    __asm__("vcallms " #addr "\n\tqmfc2.i $0, vf2" : "=j"(v1_), "=j"(v2_), "=j"(v3_), "=j"(v4_) : "0"(v1_) \
            : "vf16", "vf17", "vf18", "vf19", "vf20"); \
    (r0) = v1_; (r1) = v2_; (r2) = v3_; (r3) = v4_; })
/* The view tests: VU0 microprograms that compare a shape with planes kept in VU0's data memory. PS2_VU0_VCALLMS(0x548) puts
 * them there, seven quadwords a call: x, y and z of four normals, the same three without sign, four distances.
 * A shape's side of a plane is negative inside. m1..m4 preset the sign flags, one bit a plane (0x80 x, 0x40 y, 0x20 z,
 * 0x10 w): a plane whose bit is set is not asked. All bits other than those four have to be set.
 * VIEW_SPHERE (0x8e8): centre and radius in vf18. VIEW_BOX (0x778): lowest and highest corner in vf16 and vf17; both are lost.
 *   r1 is 0 when the shape reaches inside every plane asked: m1 for planes 0 to 3 of the first view, m2 for 4 to 7.
 * VIEW_BOX_SPHERE (0x588) takes both shapes; r1 is 0 when each of them does. r2 is bit 0x10 of m2 or of plane 7's flags.
 *   r3 is 0 when for every plane asked of the second view (m3: 0 to 3, m4: 4 to 7) one of the shapes lies wholly inside;
 *   r4 is not 0 when that holds for plane 5 or m4 leaves it out.
 * gcc has no names for vi1..vi4, so the statements are volatile: that keeps the ctc2, the call and the cfc2 in order.
 * Declare the arguments with PS2_VU0J_ARG(centre, vf18) and assign to them: the qmtc2 can then be scheduled. */
#define PS2_VU0J_ARG(name, vf) register ps2_u128 name __asm__(#vf)
#define PS2_VU0J_VIEW_SPHERE(r1, sphere, m1, m2) __extension__ ({ \
    PS2_VU0_CTC2(m1, 1); PS2_VU0_CTC2(m2, 2); \
    __asm__ __volatile__("vcallms 0x8e8\n\tcfc2.i %0, $1" : "=r"(r1) : "j"(sphere) \
            : "vf16", "vf17", "vf19", "vf20", "vf21", "vf22", "vf23", "vf24", "vf25", "vf26"); })
#define PS2_VU0J_VIEW_BOX(r1, low, high, m1, m2) __extension__ ({ \
    PS2_VU0_CTC2(m1, 1); PS2_VU0_CTC2(m2, 2); \
    __asm__ __volatile__("vcallms 0x778\n\tcfc2.i %0, $1" : "=r"(r1), "=j"(low), "=j"(high) : "1"(low), "2"(high) \
            : "vf18", "vf19", "vf20", "vf21", "vf22", "vf23", "vf24", "vf25", "vf26"); })
#define PS2_VU0J_VIEW_BOX_SPHERE(r1, r2, r3, r4, low, high, sphere, m1, m2, m3, m4) __extension__ ({ \
    PS2_VU0_CTC2(m1, 1); PS2_VU0_CTC2(m2, 2); PS2_VU0_CTC2(m3, 3); PS2_VU0_CTC2(m4, 4); \
    __asm__ __volatile__("vcallms 0x588\n\tcfc2.i %0, $1" : "=r"(r1), "=j"(low), "=j"(high) \
            : "1"(low), "2"(high), "j"(sphere) \
            : "vf19", "vf20", "vf21", "vf22", "vf23", "vf24", "vf25", "vf26", "vf28"); \
    PS2_VU0_CFC2(r2, 2); PS2_VU0_CFC2(r3, 3); PS2_VU0_CFC2(r4, 4); })
/* v * v, naming the operand once. */
#define PS2_VU0J_SQR(out, v) __asm__("vmul.xyzw %0, %1, %1" : "=j"(out) : "j"(v))
/* a.x + a.y + a.z + a.w into a.x, with one.x == 1 (ACC stays inside the statement). */
#define PS2_VU0J_DOT4_TAIL(a, one) \
    __asm__("vadday.x ACC, %0, %0y\n\tvmaddaz.x ACC, %1, %0z\n\tvmaddw.x %0, %1, %0w" : "=j"(a) : "j"(one), "0"(a))
/* v / sqrt(sq.x); Q stays inside the statement. */
#define PS2_VU0J_MUL_RSQRT(out, v, sq) \
    __asm__("vrsqrt Q, vf0w, %2x\n\tvwaitq\n\tvmulq.xyzw %0, %1, Q" : "=j"(out) : "j"(v), "j"(sq))
/* GPR <-> VU0 register moves of a scalar (float or int) into lane x / out of the low word. */
#define PS2_VU0J_QMTC2(out, gpr) __asm__("qmtc2 %1, %0" : "=j"(out) : "r"(gpr))
#define PS2_VU0J_QMFC2(gpr, a) __asm__("qmfc2 %0, %1" : "=r"(gpr) : "j"(a))
#define PS2_VU0J_QMFC2_I(gpr, a) __asm__("qmfc2.i %0, %1" : "=r"(gpr) : "j"(a))
/* 4x4 matrix-row multiply: ACC kept atomic inside one non-volatile asm so gcc schedules surrounding
 * loads, stores, and FPU work freely. */
#define PS2_VU0J_MATMUL_ROW(out, row, m0, m1, m2, m3) \
    __asm__("vmulax.xyzw ACC, %2, %1x\n\t" \
            "vmadday.xyzw ACC, %3, %1y\n\t" \
            "vmaddaz.xyzw ACC, %4, %1z\n\t" \
            "vmaddw.xyzw %0, %5, %1w" \
            : "=&j"(out) : "j"(row), "j"(m0), "j"(m1), "j"(m2), "j"(m3))
#define PS2_VU0J_MATMUL_ROW_IP(row, m0, m1, m2, m3) \
    __asm__("vmulax.xyzw ACC, %1, %0x\n\t" \
            "vmadday.xyzw ACC, %2, %0y\n\t" \
            "vmaddaz.xyzw ACC, %3, %0z\n\t" \
            "vmaddw.xyzw %0, %4, %0w" \
            : "=j"(row) : "j"(m0), "j"(m1), "j"(m2), "j"(m3), "0"(row))
/* Volatile MATMUL_ROW_IP: gcc schedules nothing across it, so all matrix rows are loaded before the first
 * row's multiply and stored after the last one's. */
#define PS2_VU0J_MATMUL_ROW_IP_V(row, m0, m1, m2, m3) \
    __asm__ __volatile__("vmulax.xyzw ACC, %1, %0x\n\t" \
            "vmadday.xyzw ACC, %2, %0y\n\t" \
            "vmaddaz.xyzw ACC, %3, %0z\n\t" \
            "vmaddw.xyzw %0, %4, %0w" \
            : "=j"(row) : "j"(m0), "j"(m1), "j"(m2), "j"(m3), "0"(row))
/* Matrix times point: as MATMUL_ROW with the last lane taken from vf0.w, so row.w counts as 1. */
#define PS2_VU0J_MATMUL_POINT(out, row, m0, m1, m2, m3) \
    __asm__("vmulax.xyzw ACC, %2, %1x\n\t" \
            "vmadday.xyzw ACC, %3, %1y\n\t" \
            "vmaddaz.xyzw ACC, %4, %1z\n\t" \
            "vmaddw.xyzw %0, %5, vf0w" \
            : "=&j"(out) : "j"(row), "j"(m0), "j"(m1), "j"(m2), "j"(m3))
/* The same, with the accumulator listed as written (tracked as HI, like ADDAY_H). `out` may share a register with an input:
 * only the last instruction writes it. No integer divide or MULTU may be live across it. */
#define PS2_VU0J_MATMUL_POINT_H(out, row, m0, m1, m2, m3) __extension__ ({ \
    register s32 hi_ __asm__("hi"); \
    __asm__("vmulax.xyzw ACC, %2, %6x\n\t" \
            "vmadday.xyzw ACC, %3, %6y\n\t" \
            "vmaddaz.xyzw ACC, %4, %6z\n\t" \
            "vmaddw.xyzw %1, %5, vf0w" \
            : "=h"(hi_), "=j"(out) : "j"(m0), "j"(m1), "j"(m2), "j"(m3), "j"(row)); })
#define PS2_VU0J_MATMUL_POINT_IP(row, m0, m1, m2, m3) \
    __asm__("vmulax.xyzw ACC, %1, %0x\n\t" \
            "vmadday.xyzw ACC, %2, %0y\n\t" \
            "vmaddaz.xyzw ACC, %3, %0z\n\t" \
            "vmaddw.xyzw %0, %4, vf0w" \
            : "=j"(row) : "j"(m0), "j"(m1), "j"(m2), "j"(m3), "0"(row))
/* (1,1,1,1) built from vf0: vmaxw.xyzw out, vf0, vf0w. */
#define PS2_VU0J_ONE(out) __asm__("vmaxw.xyzw %0, vf0, vf0w" : "=j"(out))
/* The same value, with vf0 named as an input register. gcc then treats the result as computed from a register that
 * calls do not preserve, so inside a loop with a call it rebuilds it each time and keeps a vmove copy, as retail does. */
#define PS2_VU0J_ONE_IN(out) \
    __extension__ ({ register ps2_u128 ps2_zero_ __asm__("vf0"); \
                     __asm__("vmaxw.xyzw %0, %1, %1w" : "=j"(out) : "j"(ps2_zero_)); })
/* Dot-product tail, one statement because ACC is hidden state: ACC.x = a.x + a.y, then
 * out.x = ACC.x + out.x * a.z; out keeps its y, z and w lanes. With out = (1,1,1,1) and a = v*v this
 * leaves |v|^2 in lane x. */
#define PS2_VU0J_ADDAY_MADDZK(out, a) \
    __asm__("vadday.x ACC, %1, %1y\n\tvmaddz.x %0, %0, %1z" : "=j"(out) : "j"(a), "0"(out))
/* The same tail as two statements the compiler may schedule apart. `acc` is a ps2_u128 holding the
 * accumulator between them; on the PS2 it only orders the pair (its register is never read or written). */
#define PS2_VU0J_ADDAY(acc, a) __asm__("vadday.x ACC, %1, %1y" : "=j"(acc) : "j"(a))
#define PS2_VU0J_MADDZK(out, m, acc, a) \
    __asm__("vmaddz.x %0, %1, %2z" : "=j"(out) : "j"(m), "j"(a), "j"(acc), "0"(out))
/* The split tail without any register held for the accumulator: ADDAY_T passes `a` through unchanged, and
 * that alone keeps the pair in order. `a` must be a variable, and the MADDZK_T that follows must read the
 * same one. Declare `acc` with PS2_VU0J_ACC(acc): unused on the PS2, the accumulator's value on the host. */
#define PS2_VU0J_ACC(acc) s32 acc
#define PS2_VU0J_ADDAY_T(acc, a) __asm__("vadday.x ACC, %1, %1y" : "=j"(a) : "0"(a))
#define PS2_VU0J_MADDZK_T(out, m, acc, a) \
    __asm__("vmaddz.x %0, %1, %2z" : "=j"(out) : "j"(m), "j"(a), "0"(out))
/* The split tail with a result of its own: `out` is not tied to `m` (the ones), so gcc picks its register freely. The
 * accumulator is tracked as HI, which nothing else uses here (as MTSAB_SA does with $27): two pairs keep their order and
 * cannot overlap. Always use them as a pair, with PS2_VU0J_ACC(acc) as above. No integer divide or MULTU in between. */
#define PS2_VU0J_ADDAY_H(acc, a) __extension__ ({ \
    register s32 hi_ __asm__("hi"); \
    __asm__("vadday.x ACC, %1, %1y" : "=h"(hi_) : "j"(a)); })
#define PS2_VU0J_MADDZ_H(out, m, acc, a) __extension__ ({ \
    register s32 hi_ __asm__("hi"); \
    __asm__("vmaddz.x %0, %1, %2z" : "=j"(out) : "j"(m), "j"(a), "h"(hi_)); })
/* Matrix times direction in three statements gcc may schedule apart. The accumulator is tracked as HI like ADDAY_H / MADDZ_H.
 * Always use the three together and in this order, with PS2_VU0J_ACC(acc); no integer divide or MULTU in between. */
#define PS2_VU0J_ROW_MULAX_H(acc, m0, v) __extension__ ({ \
    register s32 hi_ __asm__("hi"); \
    __asm__("vmulax.xyzw ACC, %1, %2x" : "=h"(hi_) : "j"(m0), "j"(v)); })
#define PS2_VU0J_ROW_MADDAY_H(acc, m1, v) __extension__ ({ \
    register s32 hi_ __asm__("hi"); \
    __asm__("vmadday.xyzw ACC, %1, %2y" : "=h"(hi_) : "j"(m1), "j"(v), "0"(hi_)); })
#define PS2_VU0J_ROW_MADDZ_H(out, m2, v, acc) __extension__ ({ \
    register s32 hi_ __asm__("hi"); \
    __asm__("vmaddz.xyzw %0, %1, %2z" : "=j"(out) : "j"(m2), "j"(v), "h"(hi_)); })
/* Plain statements for -O0 code: the accumulator is no operand, so volatile alone keeps ADDAY_S before MADDZ_S.
 * Always use them as a pair, with nothing that writes ACC in between; `acc` is the PC side's accumulator. */
#define PS2_VU0J_ADDAY_S(acc, a) __asm__ __volatile__("vadday.x ACC, %0, %0y" : : "j"(a))
#define PS2_VU0J_MADDZ_S(out, m, acc, a) __asm__ __volatile__("vmaddz.x %0, %0, %2z" : "=j"(out) : "0"(m), "j"(a))
#define PS2_VU0J_OPMULA_S(acc, a, b) __asm__ __volatile__("vopmula.xyz ACC, %0, %1" : : "j"(a), "j"(b))
#define PS2_VU0J_OPMSUB_S(out, b, a, acc) __asm__ __volatile__("vopmsub.xyz %0, %2, %1" : "=j"(out) : "j"(a), "j"(b))
/* Cross product split the same way: OPMULA then OPMSUB, out = a x b. */
#define PS2_VU0J_OPMULA(acc, a, b) __asm__("vopmula.xyz ACC, %1, %2" : "=j"(acc) : "j"(a), "j"(b))
#define PS2_VU0J_OPMSUB(out, b, a, acc) \
    __asm__("vopmsub.xyz %0, %1, %2" : "=j"(out) : "j"(b), "j"(a), "j"(acc))
/* The split cross product without a register held for the accumulator, like ADDAY_T / MADDZK_T: OPMULA_T passes
 * `a` through unchanged, which alone keeps the pair in order. `a` must be a variable and OPMSUB_T must read the
 * same one; `out` may be that variable. Declare `acc` with PS2_VU0J_ACC(acc). */
#define PS2_VU0J_OPMULA_T(acc, a, b) __asm__("vopmula.xyz ACC, %0, %2" : "=j"(a) : "0"(a), "j"(b))
#define PS2_VU0J_OPMSUB_T(out, b, a, acc) __asm__("vopmsub.xyz %0, %1, %2" : "=j"(out) : "j"(b), "j"(a))
/* The split cross product with neither input tied, the accumulator tracked as HI like ADDAY_H / MADDZ_H: `a` can be used
 * again afterwards without a copy. Always use them as a pair, with PS2_VU0J_ACC(acc); no integer divide or MULTU between. */
#define PS2_VU0J_OPMULA_H(acc, a, b) __extension__ ({ \
    register s32 hi_ __asm__("hi"); \
    __asm__("vopmula.xyz ACC, %1, %2" : "=h"(hi_) : "j"(a), "j"(b)); })
#define PS2_VU0J_OPMSUB_H(out, b, a, acc) __extension__ ({ \
    register s32 hi_ __asm__("hi"); \
    __asm__("vopmsub.xyz %0, %2, %1" : "=j"(out) : "j"(a), "j"(b), "h"(hi_)); })
/* Load VU0 register I with a scalar GPR value and write lane x/y/z/w = 0 + I, keeping other lanes. */
#define PS2_VU0J_SETI_K(lane, out, gpr) \
    __asm__("ctc2 %1, $21\n\tvnop\n\tvaddi." #lane " %0, vf0, I" : "=j"(out) : "r"(gpr), "0"(out))
/* The same for lane w. vf0.w is 1, so retail multiplies there: w = 1 * I. */
#define PS2_VU0J_SETI_W(out, gpr) \
    __asm__("ctc2 %1, $21\n\tvnop\n\tvmuli.w %0, vf0, I" : "=j"(out) : "r"(gpr), "0"(out))
/* 3D cross product (a x b): ACC.xyz = a.yzx * b.zxy, out.xyz = ACC.xyz - b.yzx * a.zxy. */
#define PS2_VU0J_CROSS(out, a, b) \
    __asm__("vopmula.xyz ACC, %1, %2\n\tvopmsub.xyz %0, %2, %1" : "=j"(out) : "j"(a), "j"(b))
#define PS2_VU0J_SQC2(val, off, base) \
    __asm__("sqc2 %1, " #off "(%2)" \
            : "=m"(*(ps2_u128 *)(void *)((u8 *)(base) + (off))) : "j"(val), "r"(base))
#define PS2_MMIB_PABSH(rt) __builtin_pabsh((rt))
#define PS2_MMIB_PABSW(rt) __builtin_pabsw((rt))
#define PS2_MMIB_PADDB(rs, rt) __builtin_paddb((rs), (rt))
#define PS2_MMIB_PADDH(rs, rt) __builtin_paddh((rs), (rt))
#define PS2_MMIB_PADDSB(rs, rt) __builtin_paddsb((rs), (rt))
#define PS2_MMIB_PADDSH(rs, rt) __builtin_paddsh((rs), (rt))
#define PS2_MMIB_PADDSW(rs, rt) __builtin_paddsw((rs), (rt))
#define PS2_MMIB_PADDUB(rs, rt) __builtin_paddub((rs), (rt))
#define PS2_MMIB_PADDUH(rs, rt) __builtin_padduh((rs), (rt))
#define PS2_MMIB_PADDUW(rs, rt) __builtin_padduw((rs), (rt))
#define PS2_MMIB_PADDW(rs, rt) __builtin_paddw((rs), (rt))
#define PS2_MMIB_PADSBH(rs, rt) __builtin_padsbh((rs), (rt))
#define PS2_MMIB_PAND(rs, rt) __builtin_pand((rs), (rt))
#define PS2_MMIB_PCEQB(rs, rt) __builtin_pceqb((rs), (rt))
#define PS2_MMIB_PCEQH(rs, rt) __builtin_pceqh((rs), (rt))
#define PS2_MMIB_PCEQW(rs, rt) __builtin_pceqw((rs), (rt))
#define PS2_MMIB_PCGTB(rs, rt) __builtin_pcgtb((rs), (rt))
#define PS2_MMIB_PCGTH(rs, rt) __builtin_pcgth((rs), (rt))
#define PS2_MMIB_PCGTW(rs, rt) __builtin_pcgtw((rs), (rt))
#define PS2_MMIB_PCPYH(rt) __builtin_pcpyh((rt))
#define PS2_MMIB_PCPYLD(rs, rt) __builtin_pcpyld((rs), (rt))
#define PS2_MMIB_PCPYUD(rs, rt) __builtin_pcpyud((rs), (rt))
#define PS2_MMIB_PEXCH(rt) __builtin_pexch((rt))
#define PS2_MMIB_PEXCW(rt) __builtin_pexcw((rt))
#define PS2_MMIB_PEXEH(rt) __builtin_pexeh((rt))
#define PS2_MMIB_PEXEW(rt) __builtin_pexew((rt))
#define PS2_MMIB_PEXTLB(rs, rt) __builtin_pextlb((rs), (rt))
#define PS2_MMIB_PEXTLH(rs, rt) __builtin_pextlh((rs), (rt))
#define PS2_MMIB_PEXTLW(rs, rt) __builtin_pextlw((rs), (rt))
#define PS2_MMIB_PEXTUB(rs, rt) __builtin_pextub((rs), (rt))
#define PS2_MMIB_PEXTUH(rs, rt) __builtin_pextuh((rs), (rt))
#define PS2_MMIB_PEXTUW(rs, rt) __builtin_pextuw((rs), (rt))
#define PS2_MMIB_PINTEH(rs, rt) __builtin_pinteh((rs), (rt))
#define PS2_MMIB_PINTH(rs, rt) __builtin_pinth((rs), (rt))
#define PS2_MMIB_PLZCW(rs) __builtin_plzcw((rs))
#define PS2_MMIB_PMAXH(rs, rt) __builtin_pmaxh((rs), (rt))
#define PS2_MMIB_PMAXW(rs, rt) __builtin_pmaxw((rs), (rt))
#define PS2_MMIB_PMINH(rs, rt) __builtin_pminh((rs), (rt))
#define PS2_MMIB_PMINW(rs, rt) __builtin_pminw((rs), (rt))
#define PS2_MMIB_PNOR(rs, rt) __builtin_pnor((rs), (rt))
#define PS2_MMIB_POR(rs, rt) __builtin_por((rs), (rt))
#define PS2_MMIB_PPAC5(rt) __builtin_ppac5((rt))
#define PS2_MMIB_PPACB(rs, rt) __builtin_ppacb((rs), (rt))
#define PS2_MMIB_PPACH(rs, rt) __builtin_ppach((rs), (rt))
#define PS2_MMIB_PPACW(rs, rt) __builtin_ppacw((rs), (rt))
#define PS2_MMIB_PREVH(rt) __builtin_prevh((rt))
#define PS2_MMIB_PROT3W(rt) __builtin_prot3w((rt))
#define PS2_MMIB_PSLLH(rt, sa) (__extension__ ({ ps2_u128 _o; __asm__("psllh %0, %1, %2" : "=r"(_o) : "r"(rt), "i"(sa)); _o; }))
#define PS2_MMIB_PSLLVW(rs, rt) __builtin_psllvw((rs), (rt))
#define PS2_MMIB_PSLLW(rt, sa) (__extension__ ({ ps2_u128 _o; __asm__("psllw %0, %1, %2" : "=r"(_o) : "r"(rt), "i"(sa)); _o; }))
#define PS2_MMIB_PSRAH(rt, sa) (__extension__ ({ ps2_u128 _o; __asm__("psrah %0, %1, %2" : "=r"(_o) : "r"(rt), "i"(sa)); _o; }))
#define PS2_MMIB_PSRAVW(rs, rt) __builtin_psravw((rs), (rt))
#define PS2_MMIB_PSRAW(rt, sa) (__extension__ ({ ps2_u128 _o; __asm__("psraw %0, %1, %2" : "=r"(_o) : "r"(rt), "i"(sa)); _o; }))
#define PS2_MMIB_PSRLH(rt, sa) (__extension__ ({ ps2_u128 _o; __asm__("psrlh %0, %1, %2" : "=r"(_o) : "r"(rt), "i"(sa)); _o; }))
#define PS2_MMIB_PSRLVW(rs, rt) __builtin_psrlvw((rs), (rt))
#define PS2_MMIB_PSRLW(rt, sa) (__extension__ ({ ps2_u128 _o; __asm__("psrlw %0, %1, %2" : "=r"(_o) : "r"(rt), "i"(sa)); _o; }))
#define PS2_MMIB_PSUBB(rs, rt) __builtin_psubb((rs), (rt))
#define PS2_MMIB_PSUBH(rs, rt) __builtin_psubh((rs), (rt))
#define PS2_MMIB_PSUBSB(rs, rt) __builtin_psubsb((rs), (rt))
#define PS2_MMIB_PSUBSH(rs, rt) __builtin_psubsh((rs), (rt))
#define PS2_MMIB_PSUBSW(rs, rt) __builtin_psubsw((rs), (rt))
#define PS2_MMIB_PSUBUB(rs, rt) __builtin_psubub((rs), (rt))
#define PS2_MMIB_PSUBUH(rs, rt) __builtin_psubuh((rs), (rt))
#define PS2_MMIB_PSUBUW(rs, rt) __builtin_psubuw((rs), (rt))
#define PS2_MMIB_PSUBW(rs, rt) __builtin_psubw((rs), (rt))
#define PS2_MMIB_PXOR(rs, rt) __builtin_pxor((rs), (rt))
#else
/* Host: run each op on the shared VU0 model through scratch registers vf29-vf31, saved and restored, so
 * register-named VU0 macros in the same function see no change. */
static inline ps2_u128 ps2_vu0j_run(int unary, int k, unsigned dest, ps2_u128 keep, ps2_u128 a, ps2_u128 b,
                                    int bc) {
    u64 sv[3][2];
    ps2_u128 r;
    int i;
    for (i = 0; i < 3; i++) ps2_vu0_qmfc2_words(29 + i, &sv[i][0], &sv[i][1]);
    ps2_vu0_qmtc2_words(31, keep.lo, keep.hi);
    ps2_vu0_qmtc2_words(29, a.lo, a.hi);
    ps2_vu0_qmtc2_words(30, b.lo, b.hi);
    if (unary)
        ps2_vu0_unary(k, dest, 31, 29);
    else
        ps2_vu0_alu(k, 0, dest, 31, 29, 30, bc);
    ps2_vu0_qmfc2_words(31, &r.lo, &r.hi);
    for (i = 0; i < 3; i++) ps2_vu0_qmtc2_words(29 + i, sv[i][0], sv[i][1]);
    return r;
}
static inline ps2_u128 ps2_vu0j_zero(void) { ps2_u128 z; z.lo = 0U; z.hi = 0U; return z; }
static inline ps2_u128 ps2_vu0j_vf0(void) { ps2_u128 z; z.lo = 0U; z.hi = 0x3F80000000000000ULL; return z; }
#define PS2_VU0J_V3_VF0(mn, dest, out, b) \
    do { (out) = ps2_vu0j_run(0, PS2_VU_K_##mn, PS2_VU_D_##dest, ps2_vu0j_zero(), ps2_vu0j_vf0(), (b), PS2_VU_BC_VEC); } while (0)
#define PS2_VU0J_V3(mn, dest, out, a, b) \
    do { (out) = ps2_vu0j_run(0, PS2_VU_K_##mn, PS2_VU_D_##dest, ps2_vu0j_zero(), (a), (b), PS2_VU_BC_VEC); } while (0)
#define PS2_VU0J_V3K(mn, dest, out, a, b) \
    do { (out) = ps2_vu0j_run(0, PS2_VU_K_##mn, PS2_VU_D_##dest, (out), (a), (b), PS2_VU_BC_VEC); } while (0)
#define PS2_VU0J_VBC(mn, bc, dest, out, a, b) \
    do { (out) = ps2_vu0j_run(0, PS2_VU_K_##mn, PS2_VU_D_##dest, ps2_vu0j_zero(), (a), (b), PS2_VU_BCN_##bc); } while (0)
#define PS2_VU0J_VBCK(mn, bc, dest, out, a, b) \
    do { (out) = ps2_vu0j_run(0, PS2_VU_K_##mn, PS2_VU_D_##dest, (out), (a), (b), PS2_VU_BCN_##bc); } while (0)
#define PS2_VU0J_V2(mn, dest, out, a) \
    do { (out) = ps2_vu0j_run(1, PS2_VU_U_##mn, PS2_VU_D_##dest, ps2_vu0j_zero(), (a), (a), 0); } while (0)
#define PS2_VU0J_V2_VF0(mn, dest, out) \
    do { (out) = ps2_vu0j_run(1, PS2_VU_U_##mn, PS2_VU_D_##dest, ps2_vu0j_zero(), ps2_vu0j_vf0(), ps2_vu0j_vf0(), 0); } while (0)
#define PS2_VU0J_VBC_VF0(mn, bc, dest, out, b) \
    do { (out) = ps2_vu0j_run(0, PS2_VU_K_##mn, PS2_VU_D_##dest, ps2_vu0j_zero(), ps2_vu0j_vf0(), (b), PS2_VU_BCN_##bc); } while (0)
#define PS2_VU0J_VBCK_VF0(mn, bc, dest, out, b) \
    do { (out) = ps2_vu0j_run(0, PS2_VU_K_##mn, PS2_VU_D_##dest, (out), ps2_vu0j_vf0(), (b), PS2_VU_BCN_##bc); } while (0)
#define PS2_VU0J_VF0_VF0(mn, dest, out) \
    do { (out) = ps2_vu0j_run(0, PS2_VU_K_##mn, PS2_VU_D_##dest, ps2_vu0j_zero(), ps2_vu0j_vf0(), ps2_vu0j_vf0(), PS2_VU_BC_VEC); } while (0)
static inline void *ps2_host_base_ptr_i(s32 x) { return ps2_host_ptr((u32)x); }
static inline void *ps2_host_base_ptr_u(u32 x) { return ps2_host_ptr(x); }
static inline void *ps2_host_base_ptr_p(const void *p) { return (void *)(uintptr_t)p; }
#if defined(__cplusplus)
extern "C++" {
static inline void *ps2_host_base_ptr_any(s32 x) { return ps2_host_base_ptr_i(x); }
static inline void *ps2_host_base_ptr_any(u32 x) { return ps2_host_base_ptr_u(x); }
static inline void *ps2_host_base_ptr_any(const void *p) { return ps2_host_base_ptr_p(p); }
}
#define PS2_HOST_BASE_PTR(b) ps2_host_base_ptr_any(b)
#else
#define PS2_HOST_BASE_PTR(b) \
    _Generic((b), s32: ps2_host_base_ptr_i, u32: ps2_host_base_ptr_u, default: ps2_host_base_ptr_p)(b)
#endif
#define PS2_VU0J_SQC2_VF0(off, base) \
    do { ps2_sq_host((u8 *)PS2_HOST_BASE_PTR(base) + (off), ps2_vu0j_vf0()); } while (0)
#define PS2_VU0J_V2K(mn, dest, out, a) \
    do { (out) = ps2_vu0j_run(1, PS2_VU_U_##mn, PS2_VU_D_##dest, (out), (a), (a), 0); } while (0)
static inline ps2_u128 ps2_vu0j_matmul_row(ps2_u128 row, ps2_u128 m0, ps2_u128 m1, ps2_u128 m2, ps2_u128 m3) {
    float rx = ps2_bits_f32((u32)row.lo);
    float ry = ps2_bits_f32((u32)(row.lo >> 32));
    float rz = ps2_bits_f32((u32)row.hi);
    float rw = ps2_bits_f32((u32)(row.hi >> 32));
    u32 out_w[4];
    int l;
    for (l = 0; l < 4; l++) {
        float c0 = ps2_bits_f32((u32)(((l < 2 ? m0.lo : m0.hi) >> (32 * (l & 1))) & 0xFFFFFFFFULL));
        float c1 = ps2_bits_f32((u32)(((l < 2 ? m1.lo : m1.hi) >> (32 * (l & 1))) & 0xFFFFFFFFULL));
        float c2 = ps2_bits_f32((u32)(((l < 2 ? m2.lo : m2.hi) >> (32 * (l & 1))) & 0xFFFFFFFFULL));
        float c3 = ps2_bits_f32((u32)(((l < 2 ? m3.lo : m3.hi) >> (32 * (l & 1))) & 0xFFFFFFFFULL));
        float acc = ps2_vu_fix(c0 * rx);
        acc = ps2_vu_fix(acc + c1 * ry);
        acc = ps2_vu_fix(acc + c2 * rz);
        acc = ps2_vu_fix(acc + c3 * rw);
        memcpy(&out_w[l], &acc, sizeof(out_w[l]));
    }
    {
        ps2_u128 r;
        r.lo = (u64)out_w[0] | ((u64)out_w[1] << 32);
        r.hi = (u64)out_w[2] | ((u64)out_w[3] << 32);
        return r;
    }
}
#define PS2_VU0J_MATMUL_ROW(out, row, m0, m1, m2, m3) \
    do { (out) = ps2_vu0j_matmul_row((row), (m0), (m1), (m2), (m3)); } while (0)
#define PS2_VU0J_MATMUL_ROW_IP(row, m0, m1, m2, m3) \
    do { (row) = ps2_vu0j_matmul_row((row), (m0), (m1), (m2), (m3)); } while (0)
#define PS2_VU0J_MATMUL_ROW_IP_V(row, m0, m1, m2, m3) PS2_VU0J_MATMUL_ROW_IP(row, m0, m1, m2, m3)
/* The row's w lane replaced by vf0.w (1.0). */
static inline ps2_u128 ps2_vu0j_point(ps2_u128 row) {
    row.hi = (row.hi & 0xFFFFFFFFULL) | 0x3F80000000000000ULL;
    return row;
}
#define PS2_VU0J_MATMUL_POINT(out, row, m0, m1, m2, m3) \
    do { (out) = ps2_vu0j_matmul_row(ps2_vu0j_point(row), (m0), (m1), (m2), (m3)); } while (0)
#define PS2_VU0J_MATMUL_POINT_H(out, row, m0, m1, m2, m3) PS2_VU0J_MATMUL_POINT(out, row, m0, m1, m2, m3)
#define PS2_VU0J_MATMUL_POINT_IP(row, m0, m1, m2, m3) PS2_VU0J_MATMUL_POINT(row, row, m0, m1, m2, m3)
static inline ps2_u128 ps2_vu0j_from_i(s32 v) { ps2_u128 q; q.lo = (u64)(u32)v; q.hi = 0U; return q; }
static inline ps2_u128 ps2_vu0j_from_f(float v) { u32 b; memcpy(&b, &v, sizeof b); return ps2_vu0j_from_i((s32)b); }
static inline ps2_u128 ps2_vu0j_from_q(ps2_u128 v) { return v; }
static inline s32 ps2_vu0j_to_i(ps2_u128 q) { return (s32)(u32)q.lo; }
static inline float ps2_vu0j_to_f(ps2_u128 q) { return ps2_bits_f32((u32)q.lo); }
#define PS2_VU0J_ONE(out) \
    do { (out) = ps2_vu0j_run(0, PS2_VU_K_max, PS2_VU_D_xyzw, ps2_vu0j_zero(), ps2_vu0j_vf0(), ps2_vu0j_vf0(), PS2_VU_BCN_w); } while (0)
#define PS2_VU0J_ONE_IN(out) PS2_VU0J_ONE(out)
static inline ps2_u128 ps2_vu0j_adday_maddzk(ps2_u128 out, ps2_u128 a) {
    float r = (ps2_bits_f32((u32)a.lo) + ps2_bits_f32((u32)(a.lo >> 32))) + ps2_bits_f32((u32)out.lo) * ps2_bits_f32((u32)a.hi);
    u32 b;
    memcpy(&b, &r, sizeof b);
    out.lo = (out.lo & 0xFFFFFFFF00000000ULL) | (u64)b;
    return out;
}
static inline ps2_u128 ps2_vu0j_adday(ps2_u128 a) {
    float r = ps2_bits_f32((u32)a.lo) + ps2_bits_f32((u32)(a.lo >> 32));
    u32 b;
    memcpy(&b, &r, sizeof b);
    a.lo = (u64)b;
    a.hi = 0U;
    return a;
}
static inline ps2_u128 ps2_vu0j_maddzk(ps2_u128 out, ps2_u128 m, ps2_u128 acc, ps2_u128 a) {
    float r = ps2_bits_f32((u32)acc.lo) + ps2_bits_f32((u32)m.lo) * ps2_bits_f32((u32)a.hi);
    u32 b;
    memcpy(&b, &r, sizeof b);
    out.lo = (out.lo & 0xFFFFFFFF00000000ULL) | (u64)b;
    return out;
}
#define PS2_VU0J_ADDAY(acc, a) do { (acc) = ps2_vu0j_adday(a); } while (0)
#define PS2_VU0J_ACC(acc) ps2_u128 acc = PS2_U128_ZERO
#define PS2_VU0J_ADDAY_T(acc, a) PS2_VU0J_ADDAY(acc, a)
#define PS2_VU0J_MADDZK_T(out, m, acc, a) PS2_VU0J_MADDZK(out, m, acc, a)
#define PS2_VU0J_MADDZK(out, m, acc, a) do { (out) = ps2_vu0j_maddzk((out), (m), (acc), (a)); } while (0)
#define PS2_VU0J_ADDAY_S(acc, a) PS2_VU0J_ADDAY(acc, a)
#define PS2_VU0J_MADDZ_S(out, m, acc, a) do { (out) = ps2_vu0j_maddzk((m), (m), (acc), (a)); } while (0)
#define PS2_VU0J_ADDAY_H(acc, a) PS2_VU0J_ADDAY(acc, a)
/* Lane x only: the hardware leaves y, z and w of `out` as they were, which is no defined value here, so they are 0. */
#define PS2_VU0J_MADDZ_H(out, m, acc, a) do { (out) = ps2_vu0j_maddzk(PS2_U128_ZERO, (m), (acc), (a)); } while (0)
/* Matrix times direction, one row per statement (see the PS2 half). */
#define PS2_VU0J_ROW_MULAX_H(acc, m0, v) PS2_VU0J_VBC(mul, x, xyzw, acc, m0, v)
#define PS2_VU0J_ROW_MADDAY_H(acc, m1, v) do { \
    ps2_u128 term_; \
    PS2_VU0J_VBC(mul, y, xyzw, term_, m1, v); \
    PS2_VU0J_V3(add, xyzw, acc, acc, term_); } while (0)
#define PS2_VU0J_ROW_MADDZ_H(out, m2, v, acc) do { \
    ps2_u128 term_; \
    PS2_VU0J_VBC(mul, z, xyzw, term_, m2, v); \
    PS2_VU0J_V3(add, xyzw, out, acc, term_); } while (0)
#define PS2_VU0J_ADDAY_MADDZK(out, a) do { (out) = ps2_vu0j_adday_maddzk((out), (a)); } while (0)
static inline ps2_u128 ps2_vu0j_seti_k(ps2_u128 out, int lane, u32 bits) {
    if (lane == 0) out.lo = (out.lo & 0xFFFFFFFF00000000ULL) | (u64)bits;
    else if (lane == 1) out.lo = (out.lo & 0x00000000FFFFFFFFULL) | ((u64)bits << 32);
    else if (lane == 2) out.hi = (out.hi & 0xFFFFFFFF00000000ULL) | (u64)bits;
    else if (lane == 3) out.hi = (out.hi & 0x00000000FFFFFFFFULL) | ((u64)bits << 32);
    return out;
}
#if defined(__cplusplus)
extern "C++" {
static inline ps2_u128 ps2_vu0j_from_any(float v) { return ps2_vu0j_from_f(v); }
static inline ps2_u128 ps2_vu0j_from_any(ps2_u128 v) { return ps2_vu0j_from_q(v); }
template <class T> static inline ps2_u128 ps2_vu0j_from_any(T v) { return ps2_vu0j_from_i(static_cast<s32>(v)); }
}
#define PS2_VU0J_FROM_SCALAR(gpr) ps2_vu0j_from_any(gpr)
#else
#define PS2_VU0J_FROM_SCALAR(gpr) _Generic((gpr), float: ps2_vu0j_from_f, default: ps2_vu0j_from_i)(gpr)
#endif
#define PS2_VU0J_SETI_K(lane, out, gpr) \
    do { \
        const int _ps2_lane_x = 0, _ps2_lane_y = 1, _ps2_lane_z = 2, _ps2_lane_w = 3; \
        (void)_ps2_lane_x; (void)_ps2_lane_y; (void)_ps2_lane_z; (void)_ps2_lane_w; \
        (out) = ps2_vu0j_seti_k((out), _ps2_lane_##lane, \
            (u32)PS2_VU0J_FROM_SCALAR(gpr).lo); \
    } while (0)
#define PS2_VU0J_SETI_W(out, gpr) PS2_VU0J_SETI_K(w, out, gpr)
static inline ps2_u128 ps2_vu0j_cross(ps2_u128 a, ps2_u128 b) {
    f32 ax = ps2_bits_f32((u32)(a.lo & 0xFFFFFFFFULL));
    f32 ay = ps2_bits_f32((u32)(a.lo >> 32));
    f32 az = ps2_bits_f32((u32)(a.hi & 0xFFFFFFFFULL));
    f32 bx = ps2_bits_f32((u32)(b.lo & 0xFFFFFFFFULL));
    f32 by = ps2_bits_f32((u32)(b.lo >> 32));
    f32 bz = ps2_bits_f32((u32)(b.hi & 0xFFFFFFFFULL));
    ps2_u128 out;
    out.lo = (u64)(u32)ps2_vu0j_from_f(ay * bz - by * az).lo
           | ((u64)(u32)ps2_vu0j_from_f(az * bx - bz * ax).lo << 32);
    out.hi = (u64)(u32)ps2_vu0j_from_f(ax * by - bx * ay).lo
           | (a.hi & 0xFFFFFFFF00000000ULL);
    return out;
}
/* p.yzx * q.zxy per lane, w = 0: the product both OPMULA and OPMSUB form. */
static inline ps2_u128 ps2_vu0j_opm(ps2_u128 p, ps2_u128 q, int sub, ps2_u128 acc) {
    f32 pv[3], qv[3], av[3];
    u32 r[3];
    ps2_u128 out;
    int i;
    pv[0] = ps2_bits_f32((u32)p.lo); pv[1] = ps2_bits_f32((u32)(p.lo >> 32)); pv[2] = ps2_bits_f32((u32)p.hi);
    qv[0] = ps2_bits_f32((u32)q.lo); qv[1] = ps2_bits_f32((u32)(q.lo >> 32)); qv[2] = ps2_bits_f32((u32)q.hi);
    av[0] = ps2_bits_f32((u32)acc.lo); av[1] = ps2_bits_f32((u32)(acc.lo >> 32)); av[2] = ps2_bits_f32((u32)acc.hi);
    for (i = 0; i < 3; i++) {
        f32 m = pv[(i + 1) % 3] * qv[(i + 2) % 3];
        f32 v = sub ? av[i] - m : m;
        memcpy(&r[i], &v, sizeof r[i]);
    }
    out.lo = (u64)r[0] | ((u64)r[1] << 32);
    out.hi = (u64)r[2];
    return out;
}
#define PS2_VU0J_OPMULA(acc, a, b) do { (acc) = ps2_vu0j_opm((a), (b), 0, ps2_vu0j_zero()); } while (0)
#define PS2_VU0J_OPMSUB(out, b, a, acc) do { (out) = ps2_vu0j_opm((b), (a), 1, (acc)); } while (0)
#define PS2_VU0J_OPMULA_S(acc, a, b) PS2_VU0J_OPMULA(acc, a, b)
#define PS2_VU0J_OPMSUB_S(out, b, a, acc) PS2_VU0J_OPMSUB(out, b, a, acc)
#define PS2_VU0J_OPMULA_H(acc, a, b) PS2_VU0J_OPMULA(acc, a, b)
#define PS2_VU0J_OPMSUB_H(out, b, a, acc) PS2_VU0J_OPMSUB(out, b, a, acc)
#define PS2_VU0J_OPMULA_T(acc, a, b) PS2_VU0J_OPMULA(acc, a, b)
#define PS2_VU0J_OPMSUB_T(out, b, a, acc) PS2_VU0J_OPMSUB(out, b, a, acc)
#define PS2_VU0J_CROSS(out, a, b) do { (out) = ps2_vu0j_cross((a), (b)); } while (0)
#define PS2_VU0J_SQC2(val, off, base) \
    ps2_sq_host((u8 *)PS2_HOST_BASE_PTR(base) + (off), (val))
/* C models of the microprograms the MICRO macros call, written from retail's VU0 microcode
 * (decomp/tak1/vu1/vu1_data_003ec468.vsm). They set the result registers and vf1; the scratch registers (vf16 and
 * up), ACC, I and vi1 are not modelled. An installed ps2_vu0_microprogram_hook takes precedence.
 * The VU rounds toward zero. Sums and products are formed in double and truncated, as the microcode needs. */
static inline float ps2_vu0j_rtz(double v) {
    float f = (float)v;
    if (fabs((double)f) > fabs(v)) { f = nextafterf(f, 0.0f); }
    return ps2_vu_fix(f);
}
static inline float ps2_vu0j_madd(float acc, float a, float b) {
    return ps2_vu0j_rtz((double)acc + (double)ps2_vu0j_rtz((double)a * (double)b));
}
/* Subroutine 0x178: cos(x) for one lane. */
static inline float ps2_vu0j_micro_cos(float x) {
    const float minus_inv_two_pi = -0.15915493667125702f;
    const float whole = 12582912.0f; /* 1.5 * 2^23: adding and subtracting it drops the fraction */
    float a = fabsf(x);
    float turns = ps2_vu0j_madd(0.0f, a, minus_inv_two_pi);
    float t, t2, t4, t8, sum;
    t = ps2_vu0j_madd(turns, -whole, 1.0f);
    t = ps2_vu0j_madd(t, whole, 1.0f);
    t = ps2_vu0j_madd(t, -a, minus_inv_two_pi);    /* fraction of a turn, 0..1 */
    t = ps2_vu0j_madd(t, -0.5f, 1.0f);
    t = ps2_vu0j_rtz((double)fabsf(t) - 0.25);     /* cos(x) == sin(2 pi t), t in -1/4..1/4 */
    t2 = ps2_vu0j_madd(0.0f, t, t);
    t4 = ps2_vu0j_madd(0.0f, t2, t2);
    t8 = ps2_vu0j_madd(0.0f, t4, t4);
    sum = ps2_vu0j_madd(0.0f, ps2_vu0j_madd(0.0f, t, -41.3416748046875f), t2);
    sum = ps2_vu0j_madd(sum, ps2_vu0j_madd(0.0f, ps2_vu0j_madd(0.0f, t, -76.57495880126953f), t2), t4);
    sum = ps2_vu0j_madd(sum, ps2_vu0j_madd(0.0f, t, 81.60222625732422f), t4);
    sum = ps2_vu0j_madd(sum, t, 6.283185005187988f);
    return ps2_vu0j_madd(sum, ps2_vu0j_madd(0.0f, t, 39.71065902709961f), t8);
}
/* 0x8: rotation matrix of the unit quaternion in vf1, rows in vf1..vf4. */
static inline void ps2_vu0j_micro_rows(void) {
    const float root2 = 1.4142135381698608f;
    float v[3], twice_sq[3], root2_v[4], cross[3], diff[3], sum[3];
    int i;
    for (i = 0; i < 4; i++) { root2_v[i] = ps2_vu0j_madd(0.0f, ps2_vu_vf(1, i), root2); }
    for (i = 0; i < 3; i++) {
        v[i] = ps2_vu_vf(1, i);
        twice_sq[i] = ps2_vu0j_madd(ps2_vu0j_madd(0.0f, v[i], v[i]), v[i], v[i]);
    }
    for (i = 0; i < 3; i++) {
        cross[i] = ps2_vu0j_madd(0.0f, root2_v[(i + 1) % 3], root2_v[(i + 2) % 3]);
        diff[i] = ps2_vu0j_madd(cross[i], -root2_v[i], root2_v[3]);
        sum[i] = ps2_vu0j_madd(cross[i], root2_v[i], root2_v[3]);
    }
    ps2_vu_vf_put(1, 0, ps2_vu0j_madd(ps2_vu0j_madd(1.0f, -1.0f, twice_sq[1]), -1.0f, twice_sq[2]));
    ps2_vu_vf_put(1, 1, sum[2]);
    ps2_vu_vf_put(1, 2, diff[1]);
    ps2_vu_vf_put(2, 0, diff[2]);
    ps2_vu_vf_put(2, 1, ps2_vu0j_madd(ps2_vu0j_madd(1.0f, -1.0f, twice_sq[0]), -1.0f, twice_sq[2]));
    ps2_vu_vf_put(2, 2, sum[0]);
    ps2_vu_vf_put(3, 0, sum[1]);
    ps2_vu_vf_put(3, 1, diff[0]);
    ps2_vu_vf_put(3, 2, ps2_vu0j_madd(ps2_vu0j_madd(1.0f, -1.0f, twice_sq[0]), -1.0f, twice_sq[1]));
    for (i = 0; i < 3; i++) {
        ps2_vu_vf_put(1 + i, 3, 0.0f);
        ps2_vu_vf_put(4, i, 0.0f);
    }
    ps2_vu_vf_put(4, 3, 1.0f);
}
static inline void ps2_vu0j_micro(u32 addr) {
    const double half_pi = 1.5707963705062866;
    float x = ps2_vu_vf(1, 0), z = ps2_vu_vf(1, 2);
    int i;
    if (ps2_vu0_microprogram_hook != NULL) { ps2_vu0_callms(addr); return; }
    if (addr == 0x8U) { ps2_vu0j_micro_rows(); return; }
    if (addr == 0x88U) {            /* sin(v) == cos(v - pi/2) */
        for (i = 0; i < 4; i++) { ps2_vu_vf_put(1, i, ps2_vu0j_rtz((double)ps2_vu_vf(1, i) - half_pi)); }
    } else if (addr == 0xd0U) {     /* angles x - pi/2, z, z - pi/2, x */
        ps2_vu_vf_put(1, 0, ps2_vu0j_rtz((double)x - half_pi));
        ps2_vu_vf_put(1, 1, z);
        ps2_vu_vf_put(1, 2, ps2_vu0j_rtz((double)z - half_pi));
        ps2_vu_vf_put(1, 3, x);
    }
    for (i = 0; i < 4; i++) { ps2_vu_vf_put(2, i, ps2_vu0j_micro_cos(ps2_vu_vf(1, i))); }
    if (addr == 0xd0U) {
        for (i = 0; i < 4; i++) { ps2_vu_vf_put(3, i, ps2_vu_vf(2, 3)); }
    }
}
#define PS2_VU0J_MICRO1(out, addr, in) \
    do { PS2_STATIC_ASSERT((addr) == 0x88 || (addr) == 0xb0, "no host model for this microprogram"); \
         PS2_VU0_QMTC2(vf1, in); ps2_vu0j_micro(addr); PS2_VU0_QMFC2_I(out, vf2); } while (0)
#define PS2_VU0J_MICRO1_V(out, addr, in) PS2_VU0J_MICRO1(out, addr, in)
#define PS2_VU0J_MICRO2(out, out2, addr, in) \
    do { PS2_STATIC_ASSERT((addr) == 0xd0, "no host model for this microprogram"); \
         PS2_VU0_QMTC2(vf1, in); ps2_vu0j_micro(addr); PS2_VU0_QMFC2_I(out, vf2); PS2_VU0_QMFC2(out2, vf3); } while (0)
#define PS2_VU0J_MICRO_ROWS(r0, r1, r2, r3, addr, in) \
    do { PS2_STATIC_ASSERT((addr) == 0x8, "no host model for this microprogram"); \
         PS2_VU0_QMTC2(vf1, in); ps2_vu0j_micro(addr); PS2_VU0_QMFC2(r0, vf1); PS2_VU0_QMFC2(r1, vf2); \
         PS2_VU0_QMFC2(r2, vf3); PS2_VU0_QMFC2(r3, vf4); } while (0)
/* C models of the view tests (0x8e8 sphere, 0x778 box, 0x588 both), from the same microcode. The planes are read from
 * ps2_vu0_mem, where microprogram 0x548 stored them. Arguments and results pass through vf16..vf18 and vi1..vi4, so a hook
 * finds them where the hardware has them. Of the MAC flags only the signs are formed: the masks preset all others. */
static inline float ps2_vu0j_mul(float a, float b) { return ps2_vu0j_rtz((double)a * (double)b); }
static inline float ps2_vu0j_mem(int quad, int lane) { return ps2_vu_fix(ps2_vu0_mem[quad][lane].f); }
static inline float ps2_vu0j_in(int vf, int lane) { return ps2_vu_fix(ps2_vu_vf(vf, lane)); }
/* The sign flags of four planes, normals from quadword n on and distances in d: distance + normal . at + reach. */
static inline u32 ps2_vu0j_plane_signs(int n, int d, const float *at, const float *reach) {
    u32 flags = 0;
    int l;
    for (l = 0; l < 4; l++) {
        float side = ps2_vu0j_mul(ps2_vu0j_mem(d, l), 1.0f);
        side = ps2_vu0j_madd(side, ps2_vu0j_mem(n, l), at[0]);
        side = ps2_vu0j_madd(side, ps2_vu0j_mem(n + 1, l), at[1]);
        side = ps2_vu0j_madd(side, ps2_vu0j_mem(n + 2, l), at[2]);
        side = ps2_vu0j_madd(side, reach[l], 1.0f);
        if (signbit(side)) { flags |= 0x80U >> l; }
    }
    return flags;
}
/* A sphere against four planes: the side of its nearest (sign -1) or farthest (+1) point. */
static inline u32 ps2_vu0j_sphere_signs(int n, int d, float sign) {
    float at[3], reach[4];
    int l;
    for (l = 0; l < 3; l++) { at[l] = ps2_vu0j_in(18, l); }
    for (l = 0; l < 4; l++) { reach[l] = sign * ps2_vu0j_in(18, 3); }
    return ps2_vu0j_plane_signs(n, d, at, reach);
}
/* The same for a box; `a` is the first of the normals without sign. */
static inline u32 ps2_vu0j_box_signs(int n, int a, int d, float sign) {
    float at[3], half[3], reach[4];
    int l;
    for (l = 0; l < 3; l++) {
        float high = ps2_vu0j_mul(ps2_vu0j_in(17, l), 0.5f);
        half[l] = ps2_vu0j_madd(high, -ps2_vu0j_in(16, l), 0.5f);
        at[l] = ps2_vu0j_madd(high, ps2_vu0j_in(16, l), 0.5f);
    }
    for (l = 0; l < 4; l++) {
        reach[l] = ps2_vu0j_madd(ps2_vu0j_madd(ps2_vu0j_mul(ps2_vu0j_mem(a, l), half[0]), ps2_vu0j_mem(a + 1, l), half[1]),
                                 ps2_vu0j_mem(a + 2, l), half[2]);
        reach[l] *= sign;
    }
    return ps2_vu0j_plane_signs(n, d, at, reach);
}
static inline void ps2_vu0j_view_test(u32 addr) {
    u32 *vi = ps2_vu0.vi;
    int box = addr != 0x8e8U, sphere = addr != 0x778U;
    u32 in_first = 0xf0U, in_second = 0xf0U, behind_first = 0, behind_second = 0;
    if (ps2_vu0_microprogram_hook != NULL) { ps2_vu0_callms(addr); return; }
    if (box) {
        in_first &= ps2_vu0j_box_signs(0, 3, 6, -1.0f);
        in_second &= ps2_vu0j_box_signs(7, 10, 13, -1.0f);
        behind_first |= ps2_vu0j_box_signs(14, 17, 20, 1.0f);
        behind_second |= ps2_vu0j_box_signs(21, 24, 27, 1.0f);
    }
    if (sphere) {
        in_first &= ps2_vu0j_sphere_signs(0, 6, -1.0f);
        in_second &= ps2_vu0j_sphere_signs(7, 13, -1.0f);
        behind_first |= ps2_vu0j_sphere_signs(14, 20, 1.0f);
        behind_second |= ps2_vu0j_sphere_signs(21, 27, 1.0f);
    }
    vi[2] |= in_second;
    vi[1] = (((vi[1] | in_first) & vi[2]) + 1U) & 0xffffU;
    vi[2] &= 0x10U;
    behind_second |= vi[4];
    vi[4] = behind_second & 0x40U;
    vi[3] = (((vi[3] | behind_first) & behind_second) + 1U) & 0xffffU;
}
#define PS2_VU0J_ARG(name, vf) ps2_u128 name
#define PS2_VU0J_VIEW_SPHERE(r1, sphere, m1, m2) \
    do { PS2_VU0_QMTC2(vf18, sphere); PS2_VU0_CTC2(m1, 1); PS2_VU0_CTC2(m2, 2); \
         ps2_vu0j_view_test(0x8e8U); PS2_VU0_CFC2_I(r1, 1); } while (0)
#define PS2_VU0J_VIEW_BOX(r1, low, high, m1, m2) \
    do { PS2_VU0_QMTC2(vf16, low); PS2_VU0_QMTC2(vf17, high); PS2_VU0_CTC2(m1, 1); PS2_VU0_CTC2(m2, 2); \
         ps2_vu0j_view_test(0x778U); PS2_VU0_CFC2_I(r1, 1); } while (0)
#define PS2_VU0J_VIEW_BOX_SPHERE(r1, r2, r3, r4, low, high, sphere, m1, m2, m3, m4) \
    do { PS2_VU0_QMTC2(vf16, low); PS2_VU0_QMTC2(vf17, high); PS2_VU0_QMTC2(vf18, sphere); \
         PS2_VU0_CTC2(m1, 1); PS2_VU0_CTC2(m2, 2); PS2_VU0_CTC2(m3, 3); PS2_VU0_CTC2(m4, 4); \
         ps2_vu0j_view_test(0x588U); PS2_VU0_CFC2_I(r1, 1); PS2_VU0_CFC2(r2, 2); PS2_VU0_CFC2(r3, 3); PS2_VU0_CFC2(r4, 4); } while (0)
#define PS2_VU0J_SQR(out, v) PS2_VU0J_V3(mul, xyzw, out, v, v)
static inline ps2_u128 ps2_vu0j_dot4_tail(ps2_u128 a, ps2_u128 one) {
    float k = ps2_bits_f32((u32)one.lo);
    float r = ps2_vu_fix(ps2_bits_f32((u32)a.lo) + ps2_bits_f32((u32)(a.lo >> 32)));
    u32 b;
    r = ps2_vu_fix(r + k * ps2_bits_f32((u32)a.hi));
    r = ps2_vu_fix(r + k * ps2_bits_f32((u32)(a.hi >> 32)));
    memcpy(&b, &r, sizeof b);
    a.lo = (a.lo & 0xFFFFFFFF00000000ULL) | (u64)b;
    return a;
}
#define PS2_VU0J_DOT4_TAIL(a, one) do { (a) = ps2_vu0j_dot4_tail((a), (one)); } while (0)
/* Runs on the shared VU0 model so Q is left as on the PS2; vf30/vf31 are restored. */
static inline ps2_u128 ps2_vu0j_mul_rsqrt(ps2_u128 v, ps2_u128 sq) {
    u64 sv[2][2];
    ps2_u128 r;
    int i;
    for (i = 0; i < 2; i++) ps2_vu0_qmfc2_words(30 + i, &sv[i][0], &sv[i][1]);
    ps2_vu0_qmtc2_words(30, v.lo, v.hi);
    ps2_vu0_qmtc2_words(31, sq.lo, sq.hi);
    PS2_VU0_VRSQRT(vf0, w, vf31, x);
    PS2_VU0_VQ(mul, xyzw, vf30, vf30);
    ps2_vu0_qmfc2_words(30, &r.lo, &r.hi);
    for (i = 0; i < 2; i++) ps2_vu0_qmtc2_words(30 + i, sv[i][0], sv[i][1]);
    return r;
}
#define PS2_VU0J_MUL_RSQRT(out, v, sq) do { (out) = ps2_vu0j_mul_rsqrt((v), (sq)); } while (0)
#if defined(__cplusplus)
extern "C++" {
static inline void ps2_vu0j_to_any(float &out, ps2_u128 a) { out = ps2_vu0j_to_f(a); }
static inline void ps2_vu0j_to_any(ps2_u128 &out, ps2_u128 a) { out = ps2_vu0j_from_q(a); }
template <class T> static inline void ps2_vu0j_to_any(T &out, ps2_u128 a) { out = static_cast<T>(ps2_vu0j_to_i(a)); }
}
#define PS2_VU0J_QMTC2(out, gpr) do { (out) = ps2_vu0j_from_any(gpr); } while (0)
#define PS2_VU0J_QMFC2(gpr, a) ps2_vu0j_to_any((gpr), (a))
#define PS2_VU0J_QMFC2_I(gpr, a) ps2_vu0j_to_any((gpr), (a))
#else
#define PS2_VU0J_QMTC2(out, gpr) \
    do { (out) = _Generic((gpr), float: ps2_vu0j_from_f, ps2_u128: ps2_vu0j_from_q, default: ps2_vu0j_from_i)(gpr); } while (0)
#define PS2_VU0J_QMFC2(gpr, a) \
    do { (gpr) = _Generic((gpr), float: ps2_vu0j_to_f, ps2_u128: ps2_vu0j_from_q, default: ps2_vu0j_to_i)(a); } while (0)
#define PS2_VU0J_QMFC2_I(gpr, a) \
    do { (gpr) = _Generic((gpr), float: ps2_vu0j_to_f, ps2_u128: ps2_vu0j_from_q, default: ps2_vu0j_to_i)(a); } while (0)
#endif
static inline u8 ps2_mmib_b(ps2_u128 q, int i) {
    return (u8)(((i < 8 ? q.lo : q.hi) >> (8 * (i & 7))) & 0xFFULL);
}
static inline u16 ps2_mmib_h(ps2_u128 q, int i) {
    return (u16)(((i < 4 ? q.lo : q.hi) >> (16 * (i & 3))) & 0xFFFFULL);
}
static inline u64 ps2_mmib_w(ps2_u128 q, int i) {
    return ((i < 2 ? q.lo : q.hi) >> (32 * (i & 1))) & 0xFFFFFFFFULL;
}
static inline ps2_u128 ps2_mmib_bytes(const u8 b[16]) {
    ps2_u128 r;
    int i;
    r.lo = 0U;
    r.hi = 0U;
    for (i = 0; i < 8; i++) r.lo |= ((u64)b[i]) << (8 * i);
    for (i = 0; i < 8; i++) r.hi |= ((u64)b[8 + i]) << (8 * i);
    return r;
}
static inline ps2_u128 ps2_mmib_halfs(const u16 h[8]) {
    ps2_u128 r;
    int i;
    r.lo = 0U;
    r.hi = 0U;
    for (i = 0; i < 4; i++) r.lo |= ((u64)h[i]) << (16 * i);
    for (i = 0; i < 4; i++) r.hi |= ((u64)h[4 + i]) << (16 * i);
    return r;
}
static inline ps2_u128 ps2_mmib_words(u64 w0, u64 w1, u64 w2, u64 w3) {
    ps2_u128 r;
    r.lo = w0 | (w1 << 32);
    r.hi = w2 | (w3 << 32);
    return r;
}
static inline s8 ps2_mmib_sat_s8(s32 v) {
    return (s8)(v > 127 ? 127 : (v < -128 ? -128 : v));
}
static inline u8 ps2_mmib_sat_u8(s32 v) {
    return (u8)(v > 255 ? 255 : (v < 0 ? 0 : v));
}
static inline s16 ps2_mmib_sat_s16(s32 v) {
    return (s16)(v > 32767 ? 32767 : (v < -32768 ? -32768 : v));
}
static inline u16 ps2_mmib_sat_u16(s32 v) {
    return (u16)(v > 65535 ? 65535 : (v < 0 ? 0 : v));
}
static inline u32 ps2_mmib_sat_s32_add(s32 a, s32 b) {
    s64 s = (s64)a + (s64)b;
    if (s > 0x7FFFFFFFLL) return 0x7FFFFFFFU;
    if (s < -0x80000000LL) return 0x80000000U;
    return (u32)(s32)s;
}
static inline u32 ps2_mmib_sat_s32_sub(s32 a, s32 b) {
    s64 s = (s64)a - (s64)b;
    if (s > 0x7FFFFFFFLL) return 0x7FFFFFFFU;
    if (s < -0x80000000LL) return 0x80000000U;
    return (u32)(s32)s;
}
static inline u32 ps2_mmib_sat_u32_add(u32 a, u32 b) {
    u64 s = (u64)a + (u64)b;
    return s > 0xFFFFFFFFULL ? 0xFFFFFFFFU : (u32)s;
}
static inline u32 ps2_mmib_sat_u32_sub(u32 a, u32 b) {
    return a < b ? 0U : a - b;
}
static inline u32 ps2_mmib_lzc_word(u32 w) {
    u32 sign = (w >> 31) & 1U;
    u32 c = 0U;
    int bit;
    for (bit = 30; bit >= 0; bit--) {
        if (((w >> bit) & 1U) == sign) c++;
        else break;
    }
    return c;
}
static inline ps2_u128 PS2_MMIB_PABSH(ps2_u128 rt) {
    u16 h[8];
    int i;
    for (i = 0; i < 8; i++) {
        s16 v = (s16)ps2_mmib_h(rt, i);
        h[i] = (u16)(v == -32768 ? 32767 : (v < 0 ? -v : v));
    }
    return ps2_mmib_halfs(h);
}
static inline ps2_u128 PS2_MMIB_PABSW(ps2_u128 rt) {
    u32 w[4];
    int i;
    for (i = 0; i < 4; i++) {
        s32 v = (s32)(u32)ps2_mmib_w(rt, i);
        w[i] = (v == (-2147483647 - 1)) ? 0x7FFFFFFFU : (u32)(v < 0 ? -v : v);
    }
    return ps2_mmib_words(w[0], w[1], w[2], w[3]);
}
static inline ps2_u128 PS2_MMIB_PADDB(ps2_u128 rs, ps2_u128 rt) {
    u8 b[16]; int i;
    for (i = 0; i < 16; i++) b[i] = (u8)(ps2_mmib_b(rs, i) + ps2_mmib_b(rt, i));
    return ps2_mmib_bytes(b);
}
static inline ps2_u128 PS2_MMIB_PADDH(ps2_u128 rs, ps2_u128 rt) {
    u16 h[8]; int i;
    for (i = 0; i < 8; i++) h[i] = (u16)(ps2_mmib_h(rs, i) + ps2_mmib_h(rt, i));
    return ps2_mmib_halfs(h);
}
static inline ps2_u128 PS2_MMIB_PADDSB(ps2_u128 rs, ps2_u128 rt) {
    u8 b[16]; int i;
    for (i = 0; i < 16; i++) b[i] = (u8)ps2_mmib_sat_s8((s8)ps2_mmib_b(rs, i) + (s8)ps2_mmib_b(rt, i));
    return ps2_mmib_bytes(b);
}
static inline ps2_u128 PS2_MMIB_PADDSH(ps2_u128 rs, ps2_u128 rt) {
    u16 h[8]; int i;
    for (i = 0; i < 8; i++) h[i] = (u16)ps2_mmib_sat_s16((s16)ps2_mmib_h(rs, i) + (s16)ps2_mmib_h(rt, i));
    return ps2_mmib_halfs(h);
}
static inline ps2_u128 PS2_MMIB_PADDSW(ps2_u128 rs, ps2_u128 rt) {
    return ps2_mmib_words(
        ps2_mmib_sat_s32_add((s32)(u32)ps2_mmib_w(rs, 0), (s32)(u32)ps2_mmib_w(rt, 0)),
        ps2_mmib_sat_s32_add((s32)(u32)ps2_mmib_w(rs, 1), (s32)(u32)ps2_mmib_w(rt, 1)),
        ps2_mmib_sat_s32_add((s32)(u32)ps2_mmib_w(rs, 2), (s32)(u32)ps2_mmib_w(rt, 2)),
        ps2_mmib_sat_s32_add((s32)(u32)ps2_mmib_w(rs, 3), (s32)(u32)ps2_mmib_w(rt, 3)));
}
static inline ps2_u128 PS2_MMIB_PADDUB(ps2_u128 rs, ps2_u128 rt) {
    u8 b[16]; int i;
    for (i = 0; i < 16; i++) b[i] = ps2_mmib_sat_u8((s32)ps2_mmib_b(rs, i) + (s32)ps2_mmib_b(rt, i));
    return ps2_mmib_bytes(b);
}
static inline ps2_u128 PS2_MMIB_PADDUH(ps2_u128 rs, ps2_u128 rt) {
    u16 h[8]; int i;
    for (i = 0; i < 8; i++) h[i] = ps2_mmib_sat_u16((s32)ps2_mmib_h(rs, i) + (s32)ps2_mmib_h(rt, i));
    return ps2_mmib_halfs(h);
}
static inline ps2_u128 PS2_MMIB_PADDUW(ps2_u128 rs, ps2_u128 rt) {
    return ps2_mmib_words(
        ps2_mmib_sat_u32_add((u32)ps2_mmib_w(rs, 0), (u32)ps2_mmib_w(rt, 0)),
        ps2_mmib_sat_u32_add((u32)ps2_mmib_w(rs, 1), (u32)ps2_mmib_w(rt, 1)),
        ps2_mmib_sat_u32_add((u32)ps2_mmib_w(rs, 2), (u32)ps2_mmib_w(rt, 2)),
        ps2_mmib_sat_u32_add((u32)ps2_mmib_w(rs, 3), (u32)ps2_mmib_w(rt, 3)));
}
static inline ps2_u128 PS2_MMIB_PADDW(ps2_u128 rs, ps2_u128 rt) {
    return ps2_mmib_words(
        (u32)(ps2_mmib_w(rs, 0) + ps2_mmib_w(rt, 0)),
        (u32)(ps2_mmib_w(rs, 1) + ps2_mmib_w(rt, 1)),
        (u32)(ps2_mmib_w(rs, 2) + ps2_mmib_w(rt, 2)),
        (u32)(ps2_mmib_w(rs, 3) + ps2_mmib_w(rt, 3)));
}
static inline ps2_u128 PS2_MMIB_PADSBH(ps2_u128 rs, ps2_u128 rt) {
    u16 h[8]; int i;
    for (i = 0; i < 4; i++) h[i] = (u16)(ps2_mmib_h(rs, i) - ps2_mmib_h(rt, i));
    for (i = 4; i < 8; i++) h[i] = (u16)(ps2_mmib_h(rs, i) + ps2_mmib_h(rt, i));
    return ps2_mmib_halfs(h);
}
static inline ps2_u128 PS2_MMIB_PAND(ps2_u128 rs, ps2_u128 rt) { rs.lo &= rt.lo; rs.hi &= rt.hi; return rs; }
static inline ps2_u128 PS2_MMIB_PCEQB(ps2_u128 rs, ps2_u128 rt) {
    u8 b[16]; int i;
    for (i = 0; i < 16; i++) b[i] = ps2_mmib_b(rs, i) == ps2_mmib_b(rt, i) ? 0xFFU : 0U;
    return ps2_mmib_bytes(b);
}
static inline ps2_u128 PS2_MMIB_PCEQH(ps2_u128 rs, ps2_u128 rt) {
    u16 h[8]; int i;
    for (i = 0; i < 8; i++) h[i] = ps2_mmib_h(rs, i) == ps2_mmib_h(rt, i) ? 0xFFFFU : 0U;
    return ps2_mmib_halfs(h);
}
static inline ps2_u128 PS2_MMIB_PCEQW(ps2_u128 rs, ps2_u128 rt) {
    return ps2_mmib_words(
        ps2_mmib_w(rs, 0) == ps2_mmib_w(rt, 0) ? 0xFFFFFFFFU : 0U,
        ps2_mmib_w(rs, 1) == ps2_mmib_w(rt, 1) ? 0xFFFFFFFFU : 0U,
        ps2_mmib_w(rs, 2) == ps2_mmib_w(rt, 2) ? 0xFFFFFFFFU : 0U,
        ps2_mmib_w(rs, 3) == ps2_mmib_w(rt, 3) ? 0xFFFFFFFFU : 0U);
}
static inline ps2_u128 PS2_MMIB_PCGTB(ps2_u128 rs, ps2_u128 rt) {
    u8 b[16]; int i;
    for (i = 0; i < 16; i++) b[i] = (s8)ps2_mmib_b(rs, i) > (s8)ps2_mmib_b(rt, i) ? 0xFFU : 0U;
    return ps2_mmib_bytes(b);
}
static inline ps2_u128 PS2_MMIB_PCGTH(ps2_u128 rs, ps2_u128 rt) {
    u16 h[8]; int i;
    for (i = 0; i < 8; i++) h[i] = (s16)ps2_mmib_h(rs, i) > (s16)ps2_mmib_h(rt, i) ? 0xFFFFU : 0U;
    return ps2_mmib_halfs(h);
}
static inline ps2_u128 PS2_MMIB_PCGTW(ps2_u128 rs, ps2_u128 rt) {
    return ps2_mmib_words(
        (s32)(u32)ps2_mmib_w(rs, 0) > (s32)(u32)ps2_mmib_w(rt, 0) ? 0xFFFFFFFFU : 0U,
        (s32)(u32)ps2_mmib_w(rs, 1) > (s32)(u32)ps2_mmib_w(rt, 1) ? 0xFFFFFFFFU : 0U,
        (s32)(u32)ps2_mmib_w(rs, 2) > (s32)(u32)ps2_mmib_w(rt, 2) ? 0xFFFFFFFFU : 0U,
        (s32)(u32)ps2_mmib_w(rs, 3) > (s32)(u32)ps2_mmib_w(rt, 3) ? 0xFFFFFFFFU : 0U);
}
static inline ps2_u128 PS2_MMIB_PCPYH(ps2_u128 rt) {
    u16 h[8];
    u16 lo = ps2_mmib_h(rt, 0);
    u16 hi = ps2_mmib_h(rt, 4);
    int i;
    for (i = 0; i < 4; i++) { h[i] = lo; h[4 + i] = hi; }
    return ps2_mmib_halfs(h);
}
static inline ps2_u128 PS2_MMIB_PCPYLD(ps2_u128 rs, ps2_u128 rt) { ps2_u128 r; r.lo = rt.lo; r.hi = rs.lo; return r; }
static inline ps2_u128 PS2_MMIB_PCPYUD(ps2_u128 rs, ps2_u128 rt) { ps2_u128 r; r.lo = rs.hi; r.hi = rt.hi; return r; }
static inline ps2_u128 PS2_MMIB_PEXCH(ps2_u128 rt) {
    u16 h[8] = {
        ps2_mmib_h(rt, 0), ps2_mmib_h(rt, 2), ps2_mmib_h(rt, 1), ps2_mmib_h(rt, 3),
        ps2_mmib_h(rt, 4), ps2_mmib_h(rt, 6), ps2_mmib_h(rt, 5), ps2_mmib_h(rt, 7)
    };
    return ps2_mmib_halfs(h);
}
static inline ps2_u128 PS2_MMIB_PEXCW(ps2_u128 rt) {
    return ps2_mmib_words(ps2_mmib_w(rt, 0), ps2_mmib_w(rt, 2), ps2_mmib_w(rt, 1), ps2_mmib_w(rt, 3));
}
static inline ps2_u128 PS2_MMIB_PEXEH(ps2_u128 rt) {
    u16 h[8] = {
        ps2_mmib_h(rt, 2), ps2_mmib_h(rt, 1), ps2_mmib_h(rt, 0), ps2_mmib_h(rt, 3),
        ps2_mmib_h(rt, 6), ps2_mmib_h(rt, 5), ps2_mmib_h(rt, 4), ps2_mmib_h(rt, 7)
    };
    return ps2_mmib_halfs(h);
}
static inline ps2_u128 PS2_MMIB_PEXEW(ps2_u128 rt) {
    return ps2_mmib_words(ps2_mmib_w(rt, 2), ps2_mmib_w(rt, 1), ps2_mmib_w(rt, 0), ps2_mmib_w(rt, 3));
}
static inline ps2_u128 PS2_MMIB_PEXTLB(ps2_u128 rs, ps2_u128 rt) {
    u8 b[16]; int i;
    for (i = 0; i < 8; i++) { b[2 * i] = ps2_mmib_b(rt, i); b[2 * i + 1] = ps2_mmib_b(rs, i); }
    return ps2_mmib_bytes(b);
}
static inline ps2_u128 PS2_MMIB_PEXTLH(ps2_u128 rs, ps2_u128 rt) {
    u16 h[8]; int i;
    for (i = 0; i < 4; i++) { h[2 * i] = ps2_mmib_h(rt, i); h[2 * i + 1] = ps2_mmib_h(rs, i); }
    return ps2_mmib_halfs(h);
}
static inline ps2_u128 PS2_MMIB_PEXTLW(ps2_u128 rs, ps2_u128 rt) {
    return ps2_mmib_words(ps2_mmib_w(rt, 0), ps2_mmib_w(rs, 0), ps2_mmib_w(rt, 1), ps2_mmib_w(rs, 1));
}
static inline ps2_u128 PS2_MMIB_PEXTUB(ps2_u128 rs, ps2_u128 rt) {
    u8 b[16]; int i;
    for (i = 0; i < 8; i++) { b[2 * i] = ps2_mmib_b(rt, 8 + i); b[2 * i + 1] = ps2_mmib_b(rs, 8 + i); }
    return ps2_mmib_bytes(b);
}
static inline ps2_u128 PS2_MMIB_PEXTUH(ps2_u128 rs, ps2_u128 rt) {
    u16 h[8]; int i;
    for (i = 0; i < 4; i++) { h[2 * i] = ps2_mmib_h(rt, 4 + i); h[2 * i + 1] = ps2_mmib_h(rs, 4 + i); }
    return ps2_mmib_halfs(h);
}
static inline ps2_u128 PS2_MMIB_PEXTUW(ps2_u128 rs, ps2_u128 rt) {
    return ps2_mmib_words(ps2_mmib_w(rt, 2), ps2_mmib_w(rs, 2), ps2_mmib_w(rt, 3), ps2_mmib_w(rs, 3));
}
static inline ps2_u128 PS2_MMIB_PINTEH(ps2_u128 rs, ps2_u128 rt) {
    u16 h[8]; int i;
    for (i = 0; i < 4; i++) { h[2 * i] = ps2_mmib_h(rt, 2 * i); h[2 * i + 1] = ps2_mmib_h(rs, 2 * i); }
    return ps2_mmib_halfs(h);
}
static inline ps2_u128 PS2_MMIB_PINTH(ps2_u128 rs, ps2_u128 rt) {
    u16 h[8]; int i;
    for (i = 0; i < 4; i++) { h[2 * i] = ps2_mmib_h(rt, i); h[2 * i + 1] = ps2_mmib_h(rs, 4 + i); }
    return ps2_mmib_halfs(h);
}
static inline ps2_u128 PS2_MMIB_PLZCW(ps2_u128 rs) {
    return ps2_mmib_words(
        ps2_mmib_lzc_word((u32)ps2_mmib_w(rs, 0)),
        ps2_mmib_lzc_word((u32)ps2_mmib_w(rs, 1)),
        ps2_mmib_lzc_word((u32)ps2_mmib_w(rs, 2)),
        ps2_mmib_lzc_word((u32)ps2_mmib_w(rs, 3)));
}
static inline ps2_u128 PS2_MMIB_PMAXH(ps2_u128 rs, ps2_u128 rt) {
    u16 h[8]; int i;
    for (i = 0; i < 8; i++) {
        s16 a = (s16)ps2_mmib_h(rs, i), b = (s16)ps2_mmib_h(rt, i);
        h[i] = (u16)(a > b ? a : b);
    }
    return ps2_mmib_halfs(h);
}
static inline ps2_u128 PS2_MMIB_PMAXW(ps2_u128 rs, ps2_u128 rt) {
    u32 w[4]; int i;
    for (i = 0; i < 4; i++) {
        s32 a = (s32)(u32)ps2_mmib_w(rs, i), b = (s32)(u32)ps2_mmib_w(rt, i);
        w[i] = (u32)(a > b ? a : b);
    }
    return ps2_mmib_words(w[0], w[1], w[2], w[3]);
}
static inline ps2_u128 PS2_MMIB_PMINH(ps2_u128 rs, ps2_u128 rt) {
    u16 h[8]; int i;
    for (i = 0; i < 8; i++) {
        s16 a = (s16)ps2_mmib_h(rs, i), b = (s16)ps2_mmib_h(rt, i);
        h[i] = (u16)(a < b ? a : b);
    }
    return ps2_mmib_halfs(h);
}
static inline ps2_u128 PS2_MMIB_PMINW(ps2_u128 rs, ps2_u128 rt) {
    u32 w[4]; int i;
    for (i = 0; i < 4; i++) {
        s32 a = (s32)(u32)ps2_mmib_w(rs, i), b = (s32)(u32)ps2_mmib_w(rt, i);
        w[i] = (u32)(a < b ? a : b);
    }
    return ps2_mmib_words(w[0], w[1], w[2], w[3]);
}
static inline ps2_u128 PS2_MMIB_PNOR(ps2_u128 rs, ps2_u128 rt) {
    ps2_u128 r; r.lo = ~(rs.lo | rt.lo); r.hi = ~(rs.hi | rt.hi); return r;
}
static inline ps2_u128 PS2_MMIB_POR(ps2_u128 rs, ps2_u128 rt) { rs.lo |= rt.lo; rs.hi |= rt.hi; return rs; }
static inline ps2_u128 PS2_MMIB_PPAC5(ps2_u128 rt) {
    u32 w[4]; int i;
    for (i = 0; i < 4; i++) {
        u32 v = (u32)ps2_mmib_w(rt, i);
        w[i] = ((v >> 3) & 0x1FU) | ((v >> 6) & 0x3E0U) | ((v >> 9) & 0x7C00U) | ((v >> 16) & 0x8000U);
    }
    return ps2_mmib_words(w[0], w[1], w[2], w[3]);
}
static inline ps2_u128 PS2_MMIB_PPACB(ps2_u128 rs, ps2_u128 rt) {
    u8 b[16]; int i;
    for (i = 0; i < 8; i++) { b[i] = ps2_mmib_b(rt, 2 * i); b[8 + i] = ps2_mmib_b(rs, 2 * i); }
    return ps2_mmib_bytes(b);
}
static inline ps2_u128 PS2_MMIB_PPACH(ps2_u128 rs, ps2_u128 rt) {
    u16 h[8]; int i;
    for (i = 0; i < 4; i++) { h[i] = ps2_mmib_h(rt, 2 * i); h[4 + i] = ps2_mmib_h(rs, 2 * i); }
    return ps2_mmib_halfs(h);
}
static inline ps2_u128 PS2_MMIB_PPACW(ps2_u128 rs, ps2_u128 rt) {
    return ps2_mmib_words(ps2_mmib_w(rt, 0), ps2_mmib_w(rt, 2), ps2_mmib_w(rs, 0), ps2_mmib_w(rs, 2));
}
static inline ps2_u128 PS2_MMIB_PREVH(ps2_u128 rt) {
    u16 h[8] = {
        ps2_mmib_h(rt, 3), ps2_mmib_h(rt, 2), ps2_mmib_h(rt, 1), ps2_mmib_h(rt, 0),
        ps2_mmib_h(rt, 7), ps2_mmib_h(rt, 6), ps2_mmib_h(rt, 5), ps2_mmib_h(rt, 4)
    };
    return ps2_mmib_halfs(h);
}
static inline ps2_u128 PS2_MMIB_PROT3W(ps2_u128 rt) {
    return ps2_mmib_words(ps2_mmib_w(rt, 1), ps2_mmib_w(rt, 2), ps2_mmib_w(rt, 0), ps2_mmib_w(rt, 3));
}
static inline ps2_u128 PS2_MMIB_PSLLH(ps2_u128 rt, unsigned int sa) {
    u16 h[8]; int i; unsigned int s = sa & 0xFU;
    for (i = 0; i < 8; i++) h[i] = (u16)(ps2_mmib_h(rt, i) << s);
    return ps2_mmib_halfs(h);
}
static inline ps2_u128 PS2_MMIB_PSLLVW(ps2_u128 rs, ps2_u128 rt) {
    ps2_u128 r;
    s32 lo = (s32)((u32)ps2_mmib_w(rt, 0) << (ps2_mmib_w(rs, 0) & 0x1FU));
    s32 hi = (s32)((u32)ps2_mmib_w(rt, 2) << (ps2_mmib_w(rs, 2) & 0x1FU));
    r.lo = (u64)(s64)lo;
    r.hi = (u64)(s64)hi;
    return r;
}
static inline ps2_u128 PS2_MMIB_PSLLW(ps2_u128 rt, unsigned int sa) {
    u32 w[4]; int i; unsigned int s = sa & 0x1FU;
    for (i = 0; i < 4; i++) w[i] = (u32)ps2_mmib_w(rt, i) << s;
    return ps2_mmib_words(w[0], w[1], w[2], w[3]);
}
static inline ps2_u128 PS2_MMIB_PSRAH(ps2_u128 rt, unsigned int sa) {
    u16 h[8]; int i; unsigned int s = sa & 0xFU;
    for (i = 0; i < 8; i++) h[i] = (u16)((s16)ps2_mmib_h(rt, i) >> s);
    return ps2_mmib_halfs(h);
}
static inline ps2_u128 PS2_MMIB_PSRAVW(ps2_u128 rs, ps2_u128 rt) {
    ps2_u128 r;
    s32 lo = (s32)(u32)ps2_mmib_w(rt, 0) >> (ps2_mmib_w(rs, 0) & 0x1FU);
    s32 hi = (s32)(u32)ps2_mmib_w(rt, 2) >> (ps2_mmib_w(rs, 2) & 0x1FU);
    r.lo = (u64)(s64)lo;
    r.hi = (u64)(s64)hi;
    return r;
}
static inline ps2_u128 PS2_MMIB_PSRAW(ps2_u128 rt, unsigned int sa) {
    u32 w[4]; int i; unsigned int s = sa & 0x1FU;
    for (i = 0; i < 4; i++) w[i] = (u32)((s32)(u32)ps2_mmib_w(rt, i) >> s);
    return ps2_mmib_words(w[0], w[1], w[2], w[3]);
}
static inline ps2_u128 PS2_MMIB_PSRLH(ps2_u128 rt, unsigned int sa) {
    u16 h[8]; int i; unsigned int s = sa & 0xFU;
    for (i = 0; i < 8; i++) h[i] = (u16)(ps2_mmib_h(rt, i) >> s);
    return ps2_mmib_halfs(h);
}
static inline ps2_u128 PS2_MMIB_PSRLVW(ps2_u128 rs, ps2_u128 rt) {
    ps2_u128 r;
    s32 lo = (s32)((u32)ps2_mmib_w(rt, 0) >> (ps2_mmib_w(rs, 0) & 0x1FU));
    s32 hi = (s32)((u32)ps2_mmib_w(rt, 2) >> (ps2_mmib_w(rs, 2) & 0x1FU));
    r.lo = (u64)(s64)lo;
    r.hi = (u64)(s64)hi;
    return r;
}
static inline ps2_u128 PS2_MMIB_PSRLW(ps2_u128 rt, unsigned int sa) {
    u32 w[4]; int i; unsigned int s = sa & 0x1FU;
    for (i = 0; i < 4; i++) w[i] = (u32)ps2_mmib_w(rt, i) >> s;
    return ps2_mmib_words(w[0], w[1], w[2], w[3]);
}
static inline ps2_u128 PS2_MMIB_PSUBB(ps2_u128 rs, ps2_u128 rt) {
    u8 b[16]; int i;
    for (i = 0; i < 16; i++) b[i] = (u8)(ps2_mmib_b(rs, i) - ps2_mmib_b(rt, i));
    return ps2_mmib_bytes(b);
}
static inline ps2_u128 PS2_MMIB_PSUBH(ps2_u128 rs, ps2_u128 rt) {
    u16 h[8]; int i;
    for (i = 0; i < 8; i++) h[i] = (u16)(ps2_mmib_h(rs, i) - ps2_mmib_h(rt, i));
    return ps2_mmib_halfs(h);
}
static inline ps2_u128 PS2_MMIB_PSUBSB(ps2_u128 rs, ps2_u128 rt) {
    u8 b[16]; int i;
    for (i = 0; i < 16; i++) b[i] = (u8)ps2_mmib_sat_s8((s8)ps2_mmib_b(rs, i) - (s8)ps2_mmib_b(rt, i));
    return ps2_mmib_bytes(b);
}
static inline ps2_u128 PS2_MMIB_PSUBSH(ps2_u128 rs, ps2_u128 rt) {
    u16 h[8]; int i;
    for (i = 0; i < 8; i++) h[i] = (u16)ps2_mmib_sat_s16((s16)ps2_mmib_h(rs, i) - (s16)ps2_mmib_h(rt, i));
    return ps2_mmib_halfs(h);
}
static inline ps2_u128 PS2_MMIB_PSUBSW(ps2_u128 rs, ps2_u128 rt) {
    return ps2_mmib_words(
        ps2_mmib_sat_s32_sub((s32)(u32)ps2_mmib_w(rs, 0), (s32)(u32)ps2_mmib_w(rt, 0)),
        ps2_mmib_sat_s32_sub((s32)(u32)ps2_mmib_w(rs, 1), (s32)(u32)ps2_mmib_w(rt, 1)),
        ps2_mmib_sat_s32_sub((s32)(u32)ps2_mmib_w(rs, 2), (s32)(u32)ps2_mmib_w(rt, 2)),
        ps2_mmib_sat_s32_sub((s32)(u32)ps2_mmib_w(rs, 3), (s32)(u32)ps2_mmib_w(rt, 3)));
}
static inline ps2_u128 PS2_MMIB_PSUBUB(ps2_u128 rs, ps2_u128 rt) {
    u8 b[16]; int i;
    for (i = 0; i < 16; i++) b[i] = ps2_mmib_sat_u8((s32)ps2_mmib_b(rs, i) - (s32)ps2_mmib_b(rt, i));
    return ps2_mmib_bytes(b);
}
static inline ps2_u128 PS2_MMIB_PSUBUH(ps2_u128 rs, ps2_u128 rt) {
    u16 h[8]; int i;
    for (i = 0; i < 8; i++) h[i] = ps2_mmib_sat_u16((s32)ps2_mmib_h(rs, i) - (s32)ps2_mmib_h(rt, i));
    return ps2_mmib_halfs(h);
}
static inline ps2_u128 PS2_MMIB_PSUBUW(ps2_u128 rs, ps2_u128 rt) {
    return ps2_mmib_words(
        ps2_mmib_sat_u32_sub((u32)ps2_mmib_w(rs, 0), (u32)ps2_mmib_w(rt, 0)),
        ps2_mmib_sat_u32_sub((u32)ps2_mmib_w(rs, 1), (u32)ps2_mmib_w(rt, 1)),
        ps2_mmib_sat_u32_sub((u32)ps2_mmib_w(rs, 2), (u32)ps2_mmib_w(rt, 2)),
        ps2_mmib_sat_u32_sub((u32)ps2_mmib_w(rs, 3), (u32)ps2_mmib_w(rt, 3)));
}
static inline ps2_u128 PS2_MMIB_PSUBW(ps2_u128 rs, ps2_u128 rt) {
    return ps2_mmib_words(
        (u32)(ps2_mmib_w(rs, 0) - ps2_mmib_w(rt, 0)),
        (u32)(ps2_mmib_w(rs, 1) - ps2_mmib_w(rt, 1)),
        (u32)(ps2_mmib_w(rs, 2) - ps2_mmib_w(rt, 2)),
        (u32)(ps2_mmib_w(rs, 3) - ps2_mmib_w(rt, 3)));
}
static inline ps2_u128 PS2_MMIB_PXOR(ps2_u128 rs, ps2_u128 rt) { rs.lo ^= rt.lo; rs.hi ^= rt.hi; return rs; }
#endif

#endif /* OPENTAK_PS2_VU0_MMI_H */
