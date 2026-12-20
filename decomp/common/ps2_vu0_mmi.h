#ifndef OPENTAK_PS2_VU0_MMI_H
#define OPENTAK_PS2_VU0_MMI_H

/* Clean-room EE MMI & VU0 macro-mode helpers for C89 (ee-gcc) and C11 (host). */

#include "ps2_types.h"

#if defined(__mips__)
__extension__ typedef unsigned int ps2_u128 __attribute__((mode(TI)));
__extension__ typedef int ps2_s128 __attribute__((mode(TI)));

#define PS2_LQ(ptr) (*(const ps2_u128 *)(const void *)(ptr))
#define PS2_SQ(ptr, val) (*(ps2_u128 *)(void *)(ptr) = (ps2_u128)(val))
#define PS2_ZERO_QWORD(ptr) do { *(ps2_u128 *)(void *)(ptr) = (ps2_u128)0; } while (0)
/* Value form of a zero quadword (por $x,$zero,$zero); use as `q = PS2_U128_ZERO;`. */
#define PS2_U128_ZERO ((ps2_u128)0)
#define PS2_COPY_QWORD(dst, src) do { *(ps2_u128 *)(void *)(dst) = *(const ps2_u128 *)(const void *)(src); } while (0)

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
#define PS2_MMI_PREVH(out, rt) \
    __asm__ __volatile__("prevh %0, %1" : "=r"(out) : "r"(rt))
/* PROT3W rotates the low three words left: {w0,w1,w2,w3} -> {w1,w2,w0,w3}. ee-gcc uses it to bring
 * word 1 of a quadword into the low word. */
#define PS2_MMI_PROT3W(out, rt) \
    __asm__ __volatile__("prot3w %0, %1" : "=r"(out) : "r"(rt))
/* Low 32 bits of a quadword held in a GPR; the truncation costs no instruction. */
#define PS2_U128_LO32(q) ((s32)(q))
#define PS2_U128_LO64(q) ((u64)(q))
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
/* Word 0 of a quadword moved straight into an FPU register (mtc1), leaving the quadword live. */
#define PS2_MMI_W0_F(out, q) __asm__("mtc1 %1, %0" : "=f"(out) : "r"(q))
/* Non-volatile forms of the pure GPR-only MMI ops: they read only their register operands and write only
 * their output, so gcc may schedule them like ordinary arithmetic (as retail's compiler did). VU0 ops
 * keep hidden VU register state and stay volatile. */
#define PS2_MMI_ZERO_NV(out) __asm__("por %0, $0, $0" : "=r"(out))
#define PS2_MMI_PMAXW_NV(out, a, b) __asm__("pmaxw %0, %1, %2" : "=r"(out) : "r"(a), "r"(b))
#define PS2_MMI_PMINW_NV(out, a, b) __asm__("pminw %0, %1, %2" : "=r"(out) : "r"(a), "r"(b))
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
/* R5900 FPU min.s / max.s. Pure, so not volatile: gcc may schedule around them like any FPU op. */
#define PS2_FPU_MIN_S(out, a, b) __asm__("min.s %0, %1, %2" : "=f"(out) : "f"(a), "f"(b))
#define PS2_FPU_MAX_S(out, a, b) __asm__("max.s %0, %1, %2" : "=f"(out) : "f"(a), "f"(b))
/* FPU sqrt.s without -ffast-math (which would also fuse 1/sqrt into rsqrt.s). Pure: not volatile. */
#define PS2_FPU_SQRT_S(out, a) __asm__("sqrt.s %0, %1" : "=f"(out) : "f"(a))
/* EE memory barriers and the COP0 Count register (cycle counter). */
#define PS2_EE_SYNC() __asm__ __volatile__("sync" : : : "memory")
#define PS2_EE_SYNC_P() __asm__ __volatile__("sync.p" : : : "memory")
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
#define PS2_BITS_TO(out, bits) \
    do { (out) = _Generic((out), float: ps2_bits_f32, default: ps2_bits_s32)((u32)(bits)); } while (0)

static inline ps2_u128 ps2_lq_host(const void *ptr) {
    ps2_u128 v;
    memcpy(&v, ptr, sizeof(v));
    return v;
}

static inline void ps2_sq_host(void *ptr, ps2_u128 val) {
    memcpy(ptr, &val, sizeof(val));
}

#define PS2_LQ(ptr) ps2_lq_host((const void *)(ptr))
#define PS2_SQ(ptr, val) ps2_sq_host((void *)(ptr), (val))
#define PS2_ZERO_QWORD(ptr) do { memset((void *)(ptr), 0, 16U); } while (0)
#define PS2_U128_ZERO ((ps2_u128){0U, 0U})
#define PS2_COPY_QWORD(dst, src) do { memcpy((void *)(dst), (const void *)(src), 16U); } while (0)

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
#define PS2_MMI_OP(x) _Generic((x), \
    float: ps2_mmi_op_f32, \
    ps2_u128: ps2_mmi_op_u128, \
    default: ps2_mmi_op_u64)(x)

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
#define PS2_VU0_QMTC2(vf, gpr) \
    _Generic((gpr), ps2_u128: ps2_vu0_qmtc2_q, float: ps2_vu0_qmtc2_f, \
             default: ps2_vu0_qmtc2_i)(PS2_VU_IDX_##vf, (gpr))
static inline float ps2_vu0_qmfc2_f(int idx) { return ps2_bits_f32((u32)ps2_vu0_qmfc2_i(idx)); }
#define PS2_VU0_QMFC2(gpr, vf) \
    do { (gpr) = _Generic((gpr), ps2_u128: ps2_vu0_qmfc2_q, float: ps2_vu0_qmfc2_f, \
                          default: ps2_vu0_qmfc2_i)(PS2_VU_IDX_##vf); } while (0)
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
#define PS2_MMI_PEXTUW_Z_W2(out, rt) \
    do { (out) = _Generic((out), ps2_u128: ps2_mmi_pextuw_z_q, float: ps2_mmi_pextuw_z_f, \
                          default: ps2_mmi_pextuw_z_i)(rt); } while (0)
#define PS2_MMI_W0(out, q) PS2_BITS_TO(out, (q).lo & 0xFFFFFFFFULL)
#define PS2_MMI_W0_F(out, q) PS2_BITS_TO(out, (q).lo & 0xFFFFFFFFULL)
#define PS2_MMI_ZERO_NV(out) do { (out).lo = 0U; (out).hi = 0U; } while (0)
#define PS2_MMI_PMAXW_NV(out, a, b) \
    do { s32 _pa = (s32)(a), _pb = (s32)(b); (out) = _pa > _pb ? _pa : _pb; } while (0)
#define PS2_MMI_PMINW_NV(out, a, b) \
    do { s32 _pa = (s32)(a), _pb = (s32)(b); (out) = _pa < _pb ? _pa : _pb; } while (0)
#define PS2_MMI_PEXTLW_NV(out, rs_hi, rt_lo) PS2_MMI_PEXTLW(out, rs_hi, rt_lo)
#define PS2_MMI_PEXTUW_NV(out, rs_hi, rt_lo) PS2_MMI_PEXTUW(out, rs_hi, rt_lo)
#define PS2_MMI_PCPYLD_NV(out, rs_hi, rt_lo) PS2_MMI_PCPYLD(out, rs_hi, rt_lo)
#define PS2_MMI_PCPYUD_NV(out, rs_hi, rt_lo) PS2_MMI_PCPYUD(out, rs_hi, rt_lo)
#define PS2_MMI_PROT3W_NV(out, rt) PS2_MMI_PROT3W(out, rt)
#define PS2_MMI_PROT3W_W1_NV(out, rt) PS2_MMI_PROT3W_W1(out, rt)
#define PS2_MMI_PEXTUW_Z_W2_NV(out, rt) PS2_MMI_PEXTUW_Z_W2(out, rt)
#define PS2_MMI_QFSRV_NV(out, rs_hi, rt_lo) PS2_MMI_QFSRV(out, rs_hi, rt_lo)
/* min.s / max.s on ordinary values; the R5900 FPU has no NaN or infinity encodings. */
#define PS2_FPU_MIN_S(out, a, b) do { float _m_a = (a), _m_b = (b); (out) = _m_a < _m_b ? _m_a : _m_b; } while (0)
#define PS2_FPU_MAX_S(out, a, b) do { float _m_a = (a), _m_b = (b); (out) = _m_a > _m_b ? _m_a : _m_b; } while (0)
/* sqrt.s of a non-negative value; the R5900 returns sqrt(|x|) for a negative input. */
#define PS2_FPU_SQRT_S(out, a) do { float _s_a = (a); (out) = sqrtf(_s_a < 0.0f ? -_s_a : _s_a); } while (0)
/* sync orders memory for other bus masters; the host model is a sequentially consistent fence. */
#define PS2_EE_SYNC() atomic_thread_fence(memory_order_seq_cst)
#define PS2_EE_SYNC_P() atomic_thread_fence(memory_order_seq_cst)
/* nop has no architectural effect; on the host it is a compiler-only barrier so delay loops stay in order. */
#define PS2_EE_NOP() atomic_signal_fence(memory_order_seq_cst)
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
#define PS2_VU0J_V3_VF0(mn, dest, out, b) __asm__("v" #mn "." #dest " %0, vf0, %1" : "=j"(out) : "j"(b))
#define PS2_VU0J_V2K(mn, dest, out, a) __asm__("v" #mn "." #dest " %0, %1" : "=j"(out) : "j"(a), "0"(out))
/* GPR <-> VU0 register moves of a scalar (float or int) into lane x / out of the low word. */
#define PS2_VU0J_QMTC2(out, gpr) __asm__("qmtc2 %1, %0" : "=j"(out) : "r"(gpr))
#define PS2_VU0J_QMFC2(gpr, a) __asm__("qmfc2 %0, %1" : "=r"(gpr) : "j"(a))
/* (1,1,1,1) built from vf0: vmaxw.xyzw out, vf0, vf0w. */
#define PS2_VU0J_ONE(out) __asm__("vmaxw.xyzw %0, vf0, vf0w" : "=j"(out))
/* Dot-product tail, one statement because ACC is hidden state: ACC.x = a.x + a.y, then
 * out.x = ACC.x + out.x * a.z; out keeps its y, z and w lanes. With out = (1,1,1,1) and a = v*v this
 * leaves |v|^2 in lane x. */
#define PS2_VU0J_ADDAY_MADDZK(out, a) \
    __asm__("vadday.x ACC, %1, %1y\n\tvmaddz.x %0, %0, %1z" : "=j"(out) : "j"(a), "0"(out))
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
#define PS2_MMIB_PSLLH(rt, sa) __builtin_psllh((rt), (sa))
#define PS2_MMIB_PSLLVW(rs, rt) __builtin_psllvw((rs), (rt))
#define PS2_MMIB_PSLLW(rt, sa) __builtin_psllw((rt), (sa))
#define PS2_MMIB_PSRAH(rt, sa) __builtin_psrah((rt), (sa))
#define PS2_MMIB_PSRAVW(rs, rt) __builtin_psravw((rs), (rt))
#define PS2_MMIB_PSRAW(rt, sa) __builtin_psraw((rt), (sa))
#define PS2_MMIB_PSRLH(rt, sa) __builtin_psrlh((rt), (sa))
#define PS2_MMIB_PSRLVW(rs, rt) __builtin_psrlvw((rs), (rt))
#define PS2_MMIB_PSRLW(rt, sa) __builtin_psrlw((rt), (sa))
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
#define PS2_VU0J_V2K(mn, dest, out, a) \
    do { (out) = ps2_vu0j_run(1, PS2_VU_U_##mn, PS2_VU_D_##dest, (out), (a), (a), 0); } while (0)
static inline ps2_u128 ps2_vu0j_from_i(s32 v) { ps2_u128 q; q.lo = (u64)(u32)v; q.hi = 0U; return q; }
static inline ps2_u128 ps2_vu0j_from_f(float v) { u32 b; memcpy(&b, &v, sizeof b); return ps2_vu0j_from_i((s32)b); }
static inline ps2_u128 ps2_vu0j_from_q(ps2_u128 v) { return v; }
static inline s32 ps2_vu0j_to_i(ps2_u128 q) { return (s32)(u32)q.lo; }
static inline float ps2_vu0j_to_f(ps2_u128 q) { return ps2_bits_f32((u32)q.lo); }
#define PS2_VU0J_ONE(out) \
    do { (out) = ps2_vu0j_run(0, PS2_VU_K_max, PS2_VU_D_xyzw, ps2_vu0j_zero(), ps2_vu0j_vf0(), ps2_vu0j_vf0(), PS2_VU_BCN_w); } while (0)
static inline ps2_u128 ps2_vu0j_adday_maddzk(ps2_u128 out, ps2_u128 a) {
    float r = (ps2_bits_f32((u32)a.lo) + ps2_bits_f32((u32)(a.lo >> 32))) + ps2_bits_f32((u32)out.lo) * ps2_bits_f32((u32)a.hi);
    u32 b;
    memcpy(&b, &r, sizeof b);
    out.lo = (out.lo & 0xFFFFFFFF00000000ULL) | (u64)b;
    return out;
}
#define PS2_VU0J_ADDAY_MADDZK(out, a) do { (out) = ps2_vu0j_adday_maddzk((out), (a)); } while (0)
#define PS2_VU0J_QMTC2(out, gpr) \
    do { (out) = _Generic((gpr), float: ps2_vu0j_from_f, ps2_u128: ps2_vu0j_from_q, default: ps2_vu0j_from_i)(gpr); } while (0)
#define PS2_VU0J_QMFC2(gpr, a) \
    do { (gpr) = _Generic((gpr), float: ps2_vu0j_to_f, ps2_u128: ps2_vu0j_from_q, default: ps2_vu0j_to_i)(a); } while (0)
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
