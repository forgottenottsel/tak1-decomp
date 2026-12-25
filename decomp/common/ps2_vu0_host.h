#ifndef OPENTAK_PS2_VU0_HOST_H
#define OPENTAK_PS2_VU0_HOST_H

/*
 * Host (64-bit, C11) model of the PS2 EE's VU0 macro mode.
 *
 * On the PS2 the VU0 register file (vf0-vf31, ACC, I, Q, P, R, vi0-vi31) is CPU state that C
 * cannot name, so decompiled code reaches it through the PS2_VU0_* macros in ps2_vu0_mmi.h, which
 * expand to inline asm on MIPS. On a host build those same macros expand to the functions below,
 * which operate on one shared register file, ps2_vu0 (a weak definition, so every translation unit
 * that includes this header links to a single instance).
 *
 * Fidelity notes (what is modelled, and what is not):
 *  - Per-lane destination masks, X/Y/Z/W broadcast, Q and I operands, ACC forms: modelled exactly.
 *  - Floats: VU arithmetic is not IEEE. Denormals flush to zero and Inf/NaN clamp to +-FLT_MAX;
 *    ps2_vu_fix() applies that after every operation.
 *  - MAC/status/clip flags: only the clip register is updated (vclipw); MAC and status flags are
 *    not tracked, so code that branches on them via cfc2 reads zero.
 *  - vcallms/vcallmsr run microprograms that are not part of the EE binary. They dispatch to
 *    ps2_vu0_microprogram_hook if the runtime installs one. Otherwise only 0x548, which fills ps2_vu0_mem with
 *    the planes of a view, does something here; the PS2_VU0J_MICRO and PS2_VU0J_VIEW macros have C models of their own.
 */

#include "ps2_types.h"
#include <math.h>
#include <stddef.h>
#include <stdint.h>
#include <string.h>

typedef union ps2_vu_word {
    float f;
    u32 u;
    s32 s;
} ps2_vu_word;

typedef struct ps2_vu0_state {
    ps2_vu_word vf[32][4];
    ps2_vu_word acc[4];
    float I;
    float Q;
    float P;
    u32 R;
    u32 vi[32]; /* integer / control registers; vi16 status, vi17 mac, vi18 clip */
} ps2_vu0_state;

extern ps2_vu0_state ps2_vu0;
__attribute__((weak)) ps2_vu0_state ps2_vu0;

/* VU0's data memory: 256 quadwords. Microprogram 0x548 writes the planes of the view tests into it. */
extern ps2_vu_word ps2_vu0_mem[256][4];
__attribute__((weak)) ps2_vu_word ps2_vu0_mem[256][4];

/* Optional runtime hook for vcallms/vcallmsr. */
extern void (*ps2_vu0_microprogram_hook)(u32 addr);
__attribute__((weak)) void (*ps2_vu0_microprogram_hook)(u32 addr);

enum {
    PS2_VU_ALU_ADD, PS2_VU_ALU_SUB, PS2_VU_ALU_MUL,
    PS2_VU_ALU_MADD, PS2_VU_ALU_MSUB, PS2_VU_ALU_MAX, PS2_VU_ALU_MINI
};
enum { PS2_VU_BC_X = 0, PS2_VU_BC_Y = 1, PS2_VU_BC_Z = 2, PS2_VU_BC_W = 3, PS2_VU_BC_Q = 4,
       PS2_VU_BC_I = 5, PS2_VU_BC_VEC = 6 };
enum {
    PS2_VU_UN_MOVE, PS2_VU_UN_MR32, PS2_VU_UN_ABS,
    PS2_VU_UN_FTOI0, PS2_VU_UN_FTOI4, PS2_VU_UN_FTOI12, PS2_VU_UN_FTOI15,
    PS2_VU_UN_ITOF0, PS2_VU_UN_ITOF4, PS2_VU_UN_ITOF12, PS2_VU_UN_ITOF15
};

static inline float ps2_vu_fix(float v) {
    u32 b;
    u32 e;
    memcpy(&b, &v, sizeof(b));
    e = (b >> 23) & 0xFFU;
    if (e == 0U) { b &= 0x80000000U; }
    else if (e == 0xFFU) { b = (b & 0x80000000U) | 0x7F7FFFFFU; }
    memcpy(&v, &b, sizeof(v));
    return v;
}

static inline float ps2_vu_vf(int r, int lane) {
    if (r == 0) { return lane == 3 ? 1.0f : 0.0f; }
    return ps2_vu0.vf[r][lane].f;
}

static inline void ps2_vu_vf_put(int r, int lane, float v) {
    if (r != 0) { ps2_vu0.vf[r][lane].f = ps2_vu_fix(v); }
}

static inline void ps2_vu_vf_put_bits(int r, int lane, u32 bits) {
    if (r != 0) { ps2_vu0.vf[r][lane].u = bits; }
}

/* dest mask bits: x=1 y=2 z=4 w=8. acc_dst != 0 writes ACC instead of vf[fd]. */
static inline void ps2_vu0_alu(int op, int acc_dst, unsigned dest, int fd, int fs, int ft, int bc) {
    int l;
    for (l = 0; l < 4; l++) {
        float a;
        float b;
        float r;
        float acc;
        if (((dest >> l) & 1U) == 0U) { continue; }
        a = ps2_vu_vf(fs, l);
        b = bc < 4 ? ps2_vu_vf(ft, bc) : bc == PS2_VU_BC_Q ? ps2_vu0.Q : bc == PS2_VU_BC_I ? ps2_vu0.I
                                                                                          : ps2_vu_vf(ft, l);
        acc = ps2_vu0.acc[l].f;
        switch (op) {
        case PS2_VU_ALU_ADD: r = a + b; break;
        case PS2_VU_ALU_SUB: r = a - b; break;
        case PS2_VU_ALU_MUL: r = a * b; break;
        case PS2_VU_ALU_MADD: r = acc + a * b; break;
        case PS2_VU_ALU_MSUB: r = acc - a * b; break;
        case PS2_VU_ALU_MAX: r = a > b ? a : b; break;
        default: r = a < b ? a : b; break;
        }
        r = ps2_vu_fix(r);
        if (acc_dst) { ps2_vu0.acc[l].f = r; } else { ps2_vu_vf_put(fd, l, r); }
    }
}

/* vopmula: ACC.xyz = cross-product partials; vopmsub: vf[fd].xyz = ACC.xyz - partials. */
static inline void ps2_vu0_opmula(int fs, int ft) {
    ps2_vu0.acc[0].f = ps2_vu_fix(ps2_vu_vf(fs, 1) * ps2_vu_vf(ft, 2));
    ps2_vu0.acc[1].f = ps2_vu_fix(ps2_vu_vf(fs, 2) * ps2_vu_vf(ft, 0));
    ps2_vu0.acc[2].f = ps2_vu_fix(ps2_vu_vf(fs, 0) * ps2_vu_vf(ft, 1));
}

static inline void ps2_vu0_opmsub(int fd, int fs, int ft) {
    float x = ps2_vu0.acc[0].f - ps2_vu_vf(fs, 1) * ps2_vu_vf(ft, 2);
    float y = ps2_vu0.acc[1].f - ps2_vu_vf(fs, 2) * ps2_vu_vf(ft, 0);
    float z = ps2_vu0.acc[2].f - ps2_vu_vf(fs, 0) * ps2_vu_vf(ft, 1);
    ps2_vu_vf_put(fd, 0, x);
    ps2_vu_vf_put(fd, 1, y);
    ps2_vu_vf_put(fd, 2, z);
}

/* Two-operand ops: vf[ft] (destination) <- f(vf[fs]) on the lanes in dest. */
static inline void ps2_vu0_unary(int kind, unsigned dest, int ft, int fs) {
    float src[4];
    u32 sbits[4];
    int l;
    for (l = 0; l < 4; l++) {
        src[l] = ps2_vu_vf(fs, l);
        memcpy(&sbits[l], &src[l], sizeof(u32));
        if (fs != 0) { sbits[l] = ps2_vu0.vf[fs][l].u; src[l] = ps2_vu0.vf[fs][l].f; }
    }
    for (l = 0; l < 4; l++) {
        int s = l;
        if (((dest >> l) & 1U) == 0U) { continue; }
        switch (kind) {
        case PS2_VU_UN_MOVE: ps2_vu_vf_put_bits(ft, l, sbits[l]); break;
        case PS2_VU_UN_MR32: s = (l + 1) & 3; ps2_vu_vf_put_bits(ft, l, sbits[s]); break;
        case PS2_VU_UN_ABS: ps2_vu_vf_put_bits(ft, l, sbits[l] & 0x7FFFFFFFU); break;
        case PS2_VU_UN_FTOI0: case PS2_VU_UN_FTOI4: case PS2_VU_UN_FTOI12: case PS2_VU_UN_FTOI15: {
            int sh = kind == PS2_VU_UN_FTOI0 ? 0 : kind == PS2_VU_UN_FTOI4 ? 4 : kind == PS2_VU_UN_FTOI12 ? 12 : 15;
            double v = (double)src[l] * (double)(1 << sh);
            s32 iv = v >= 2147483647.0 ? 2147483647 : v <= -2147483648.0 ? (-2147483647 - 1) : (s32)v;
            ps2_vu_vf_put_bits(ft, l, (u32)iv);
            break;
        }
        default: {
            int sh = kind == PS2_VU_UN_ITOF0 ? 0 : kind == PS2_VU_UN_ITOF4 ? 4 : kind == PS2_VU_UN_ITOF12 ? 12 : 15;
            ps2_vu_vf_put(ft, l, (float)(s32)sbits[l] / (float)(1 << sh));
            break;
        }
        }
    }
}

static inline void ps2_vu0_div(int fs, int fsf, int ft, int ftf, int kind) {
    float a = ps2_vu_vf(fs, fsf);
    float b = ps2_vu_vf(ft, ftf);
    float r;
    if (kind == 0) { r = b == 0.0f ? (a < 0.0f ? -3.4028234663852886e38f : 3.4028234663852886e38f) : a / b; }
    else if (kind == 1) { r = b <= 0.0f ? 0.0f : sqrtf(b); }
    else { r = b <= 0.0f ? 3.4028234663852886e38f : a / sqrtf(b); }
    ps2_vu0.Q = ps2_vu_fix(r);
}

static inline void ps2_vu0_clipw(int fs, int ft) {
    float w = fabsf(ps2_vu_vf(ft, 3));
    u32 bits = 0;
    if (ps2_vu_vf(fs, 0) > w) { bits |= 0x01U; }
    if (ps2_vu_vf(fs, 0) < -w) { bits |= 0x02U; }
    if (ps2_vu_vf(fs, 1) > w) { bits |= 0x04U; }
    if (ps2_vu_vf(fs, 1) < -w) { bits |= 0x08U; }
    if (ps2_vu_vf(fs, 2) > w) { bits |= 0x10U; }
    if (ps2_vu_vf(fs, 2) < -w) { bits |= 0x20U; }
    ps2_vu0.vi[18] = ((ps2_vu0.vi[18] << 6) | bits) & 0xFFFFFFU;
}

static inline void ps2_vu0_lqc2(int vf, const void *p) {
    u32 w[4];
    int l;
    memcpy(w, p, sizeof(w));
    for (l = 0; l < 4; l++) { ps2_vu_vf_put_bits(vf, l, w[l]); }
}

static inline void ps2_vu0_sqc2(int vf, void *p) {
    u32 w[4];
    int l;
    for (l = 0; l < 4; l++) { w[l] = vf == 0 ? (l == 3 ? 0x3F800000U : 0U) : ps2_vu0.vf[vf][l].u; }
    memcpy(p, w, sizeof(w));
}

static inline void ps2_vu0_qmtc2_words(int vf, u64 lo, u64 hi) {
    ps2_vu_vf_put_bits(vf, 0, (u32)lo);
    ps2_vu_vf_put_bits(vf, 1, (u32)(lo >> 32));
    ps2_vu_vf_put_bits(vf, 2, (u32)hi);
    ps2_vu_vf_put_bits(vf, 3, (u32)(hi >> 32));
}

static inline void ps2_vu0_qmfc2_words(int vf, u64 *lo, u64 *hi) {
    u32 w[4];
    int l;
    for (l = 0; l < 4; l++) { w[l] = vf == 0 ? (l == 3 ? 0x3F800000U : 0U) : ps2_vu0.vf[vf][l].u; }
    *lo = (u64)w[0] | ((u64)w[1] << 32);
    *hi = (u64)w[2] | ((u64)w[3] << 32);
}

/* ctc2/cfc2: control registers. 20 = R, 21 = I, 22 = Q, 23 = P; others plain integer storage. */
static inline void ps2_vu0_ctc2(int idx, u32 v) {
    if (idx == 21) { memcpy(&ps2_vu0.I, &v, sizeof(v)); }
    else if (idx == 22) { memcpy(&ps2_vu0.Q, &v, sizeof(v)); }
    else if (idx == 23) { memcpy(&ps2_vu0.P, &v, sizeof(v)); }
    else if (idx == 20) { ps2_vu0.R = v; }
    else if (idx > 0 && idx < 32) { ps2_vu0.vi[idx] = v; }
}

static inline s32 ps2_vu0_cfc2(int idx) {
    u32 v = 0;
    if (idx == 21) { memcpy(&v, &ps2_vu0.I, sizeof(v)); }
    else if (idx == 22) { memcpy(&v, &ps2_vu0.Q, sizeof(v)); }
    else if (idx == 23) { memcpy(&v, &ps2_vu0.P, sizeof(v)); }
    else if (idx == 20) { v = ps2_vu0.R; }
    else if (idx > 0 && idx < 32) { v = ps2_vu0.vi[idx]; }
    return (s32)v;
}

/* Microprogram 0x548: vf16..vf22 into the seven quadwords of data memory from vi1 on. */
static inline void ps2_vu0_store_planes(void) {
    u32 i;
    for (i = 0; i < 7U; i++) { memcpy(ps2_vu0_mem[(ps2_vu0.vi[1] + i) & 0xffU], ps2_vu0.vf[16U + i], sizeof(ps2_vu0_mem[0])); }
}

static inline void ps2_vu0_callms(u32 addr) {
    if (ps2_vu0_microprogram_hook != NULL) { ps2_vu0_microprogram_hook(addr); }
    else if (addr == 0x548U) { ps2_vu0_store_planes(); }
}

/* Address / operand adapters so the same macro text works with pointers and 32-bit registers. */
static inline const void *ps2_vu0_ptr_i(s32 v) { return (const void *)(uintptr_t)(u32)v; }
static inline const void *ps2_vu0_ptr_u(u32 v) { return (const void *)(uintptr_t)v; }
static inline const void *ps2_vu0_ptr_p(const void *v) { return v; }
#define PS2_VU0_PTR(b) _Generic((b), s32: ps2_vu0_ptr_i, u32: ps2_vu0_ptr_u, default: ps2_vu0_ptr_p)(b)

#endif /* OPENTAK_PS2_VU0_HOST_H */
