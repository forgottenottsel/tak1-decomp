#ifndef OPENTAK_AVALANCHE_VU0_MATH_H
#define OPENTAK_AVALANCHE_VU0_MATH_H

/* Clean-room Avalanche Engine VU0 macro-mode math & vector helpers (C89 / C11 / C++). */

#include "ps2_vu0_mmi.h"

typedef struct OPENTAK_ALIGNED(16) AvVec4 {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} AvVec4;

typedef struct OPENTAK_ALIGNED(16) AvMat4 {
    AvVec4 row[4];
} AvMat4;

static inline f32 av_bits_to_f32(u32 bits) {
    union {
        u32 u;
        f32 f;
    } cvt;
    cvt.u = bits;
    return cvt.f;
}

static inline u32 av_f32_to_bits(f32 val) {
    union {
        u32 u;
        f32 f;
    } cvt;
    cvt.f = val;
    return cvt.u;
}

#if defined(__mips__)

#define AV_VU0_LQC2(vf, off, base) \
    __asm__ __volatile__("lqc2 " #vf ", " #off "(%0)" : : "r"(base) : "memory")

#define AV_VU0_SQC2(vf, off, base) \
    __asm__ __volatile__("sqc2 " #vf ", " #off "(%0)" : : "r"(base) : "memory")

#define AV_VU0_QMTC2(gpr, vf) \
    __asm__ __volatile__("qmtc2 %0, " #vf : : "r"(gpr))

#define AV_VU0_QMFC2(gpr, vf) \
    __asm__ __volatile__("qmfc2 %0, " #vf : "=r"(gpr))

#define AV_VU0_CTC2_I(gpr) \
    __asm__ __volatile__("ctc2 %0, $21\n\tvnop" : : "r"(gpr))

#define AV_VU0_OP(insn_str) \
    __asm__ __volatile__(insn_str)

#define AV_EE_SQRTF(out_f, in_f) \
    __asm__("sqrt.s %0, %1" : "=f"(out_f) : "f"(in_f))

/* |vec|^2 (x^2 + y^2 + z^2) returned as raw IEEE-754 u32 bits in `out_bits`. */
#define AV_VU0_LEN_SQ_XYZ(out_bits, vec_ptr, off) \
    __asm__ __volatile__(                         \
        "lqc2 vf1, " #off "(%1)\n\t"              \
        "vmaxw.xyzw vf2, vf0, vf0w\n\t"           \
        "vmul.xyzw vf1, vf1, vf1\n\t"             \
        "vadday.x ACC, vf1, vf1y\n\t"             \
        "vmaddz.x vf2, vf2, vf1z\n\t"             \
        "qmfc2 %0, vf2"                           \
        : "=r"(out_bits)                          \
        : "r"(vec_ptr)                            \
        : "memory")

/* |b - a|^2 (x^2 + y^2 + z^2) returned as raw IEEE-754 u32 bits in `out_bits`. */
#define AV_VU0_DIST_SQ_XYZ(out_bits, a_ptr, b_ptr) \
    __asm__ __volatile__(                          \
        "lqc2 vf3, 0(%1)\n\t"                      \
        "vmaxw.xyzw vf2, vf0, vf0w\n\t"            \
        "lqc2 vf1, 0(%2)\n\t"                      \
        "vsub.xyzw vf1, vf1, vf3\n\t"              \
        "vmul.xyzw vf1, vf1, vf1\n\t"              \
        "vadday.x ACC, vf1, vf1y\n\t"              \
        "vmaddz.x vf2, vf2, vf1z\n\t"              \
        "qmfc2 %0, vf2"                            \
        : "=r"(out_bits)                           \
        : "r"(a_ptr), "r"(b_ptr)                   \
        : "memory")

/* VU0 sign negation on scalar .x bits: vf1.x = 0.0 - in.x. */
#define AV_VU0_NEG_F32_BITS(out_bits, in_bits) \
    __asm__ __volatile__(                      \
        "qmtc2 %1, vf1\n\t"                    \
        "vsubx.x vf1, vf0, vf1x\n\t"           \
        "qmfc2 %0, vf1"                        \
        : "=r"(out_bits)                       \
        : "r"(in_bits))

/* Vector element-wise add: *dst = *a + *b (4 lanes). */
#define AV_VU0_ADD_XYZW(dst_ptr, a_ptr, b_ptr) \
    __asm__ __volatile__(                      \
        "lqc2 vf1, 0(%1)\n\t"                  \
        "lqc2 vf2, 0(%2)\n\t"                  \
        "vadd.xyzw vf3, vf1, vf2\n\t"          \
        "sqc2 vf3, 0(%0)"                      \
        :                                      \
        : "r"(dst_ptr), "r"(a_ptr), "r"(b_ptr) \
        : "memory")

/* Vector element-wise subtract: *dst = *a - *b (4 lanes). */
#define AV_VU0_SUB_XYZW(dst_ptr, a_ptr, b_ptr) \
    __asm__ __volatile__(                      \
        "lqc2 vf1, 0(%1)\n\t"                  \
        "lqc2 vf2, 0(%2)\n\t"                  \
        "vsub.xyzw vf3, vf1, vf2\n\t"          \
        "sqc2 vf3, 0(%0)"                      \
        :                                      \
        : "r"(dst_ptr), "r"(a_ptr), "r"(b_ptr) \
        : "memory")

/* Vector scale by scalar f32 bits via VU0 I register: *dst = *src * s. */
#define AV_VU0_SCALE_XYZW(dst_ptr, src_ptr, s_bits) \
    __asm__ __volatile__(                           \
        "lqc2 vf1, 0(%1)\n\t"                       \
        "ctc2 %2, $21\n\t"                          \
        "vnop\n\t"                                  \
        "vmuli.xyzw vf2, vf1, I\n\t"                \
        "sqc2 vf2, 0(%0)"                           \
        :                                           \
        : "r"(dst_ptr), "r"(src_ptr), "r"(s_bits)   \
        : "memory")

/* 3D outer/cross product (dst.xyz = a.xyz x b.xyz; w untouched in dst? overwrites w via sqc2). */
#define AV_VU0_CROSS_XYZ(dst_ptr, a_ptr, b_ptr) \
    __asm__ __volatile__(                       \
        "lqc2 vf1, 0(%1)\n\t"                   \
        "lqc2 vf2, 0(%2)\n\t"                   \
        "vopmula.xyz ACC, vf1, vf2\n\t"         \
        "vopmsub.xyz vf3, vf2, vf1\n\t"         \
        "sqc2 vf3, 0(%0)"                       \
        :                                       \
        : "r"(dst_ptr), "r"(a_ptr), "r"(b_ptr)  \
        : "memory")

/* Scale vector `*src` by IEEE-754 f32 bits and store at `dst + off`. */
#define AV_VU0_MULX_OFF(dst_ptr, dst_off, src_ptr, s_bits) \
    __asm__ __volatile__(                                  \
        "lqc2 vf1, 0(%1)\n\t"                              \
        "qmtc2 %2, vf2\n\t"                                \
        "vmulx.xyzw vf1, vf1, vf2x\n\t"                    \
        "sqc2 vf1, " #dst_off "(%0)"                       \
        :                                                  \
        : "r"(dst_ptr), "r"(src_ptr), "r"(s_bits)          \
        : "memory")

/* Copy y-component from `base + src_off` into `base + dst_off` while preserving x/z/w? (vf0 + src.y -> vf1.y). */
#define AV_VU0_COPY_Y_OFF(base_ptr, dst_off, src_off) \
    __asm__ __volatile__(                             \
        "lqc2 vf1, " #dst_off "(%0)\n\t"              \
        "lqc2 vf2, " #src_off "(%0)\n\t"              \
        "vaddy.y vf1, vf0, vf2y\n\t"                  \
        "sqc2 vf1, " #dst_off "(%0)"                  \
        :                                             \
        : "r"(base_ptr)                               \
        : "memory")

/* Set y-component of `base + off` to scalar f32 `val` via VU0 I register. */
#define AV_VU0_SET_Y_F32_OFF(base_ptr, off, fval) \
    do {                                          \
        AV_VU0_LQC2(vf1, off, (base_ptr));        \
        __asm__ __volatile__(                     \
            "ctc2 %1, $21\n\t"                    \
            "vnop\n\t"                            \
            "vaddi.y vf1, vf0, I\n\t"             \
            "sqc2 vf1, " #off "(%0)"              \
            :                                     \
            : "r"(base_ptr), "r"(av_f32_to_bits(fval)) \
            : "memory");                          \
    } while (0)

/* 4x4 row-major matrix * column vector transform: *dst = mat * *vec. */
#define AV_VU0_MAT4_MUL_VEC4(dst_ptr, mat_ptr, vec_ptr) \
    __asm__ __volatile__(                               \
        "lqc2 vf1, 0(%1)\n\t"                           \
        "lqc2 vf2, 0x10(%1)\n\t"                        \
        "lqc2 vf3, 0x20(%1)\n\t"                        \
        "lqc2 vf4, 0x30(%1)\n\t"                        \
        "lqc2 vf5, 0(%2)\n\t"                           \
        "vmulax.xyzw ACC, vf1, vf5x\n\t"                \
        "vmadday.xyzw ACC, vf2, vf5y\n\t"               \
        "vmaddaz.xyzw ACC, vf3, vf5z\n\t"               \
        "vmaddw.xyzw vf6, vf4, vf5w\n\t"                \
        "sqc2 vf6, 0(%0)"                               \
        :                                               \
        : "r"(dst_ptr), "r"(mat_ptr), "r"(vec_ptr)      \
        : "memory")

#else /* Host C11 / C++ fallback */

#include <math.h>
#include <string.h>

#define AV_VU0_LQC2(vf, off, base) do { (void)(base); (void)(off); } while (0)
#define AV_VU0_SQC2(vf, off, base) do { (void)(base); (void)(off); } while (0)
#define AV_VU0_QMTC2(gpr, vf) do { (void)(gpr); } while (0)
#define AV_VU0_QMFC2(gpr, vf) do { memset(&(gpr), 0, sizeof(gpr)); } while (0)
#define AV_VU0_CTC2_I(gpr) do { (void)(gpr); } while (0)
#define AV_VU0_OP(insn_str) do { (void)(insn_str); } while (0)
#define AV_EE_SQRTF(out_f, in_f) do { (out_f) = sqrtf((f32)(in_f)); } while (0)

static inline u32 av_vu0_len_sq_xyz_host(const void *vec_ptr, s32 off) {
    AvVec4 v;
    memcpy(&v, (const u8 *)vec_ptr + off, sizeof(v));
    return av_f32_to_bits((v.x * v.x) + (v.y * v.y) + (v.z * v.z));
}

static inline u32 av_vu0_dist_sq_xyz_host(const void *a_ptr, const void *b_ptr) {
    AvVec4 a;
    AvVec4 b;
    f32 dx;
    f32 dy;
    f32 dz;
    memcpy(&a, a_ptr, sizeof(a));
    memcpy(&b, b_ptr, sizeof(b));
    dx = b.x - a.x;
    dy = b.y - a.y;
    dz = b.z - a.z;
    return av_f32_to_bits((dx * dx) + (dy * dy) + (dz * dz));
}

static inline void av_vu0_add_xyzw_host(void *dst_ptr, const void *a_ptr, const void *b_ptr) {
    AvVec4 a;
    AvVec4 b;
    AvVec4 out;
    memcpy(&a, a_ptr, sizeof(a));
    memcpy(&b, b_ptr, sizeof(b));
    out.x = a.x + b.x;
    out.y = a.y + b.y;
    out.z = a.z + b.z;
    out.w = a.w + b.w;
    memcpy(dst_ptr, &out, sizeof(out));
}

static inline void av_vu0_sub_xyzw_host(void *dst_ptr, const void *a_ptr, const void *b_ptr) {
    AvVec4 a;
    AvVec4 b;
    AvVec4 out;
    memcpy(&a, a_ptr, sizeof(a));
    memcpy(&b, b_ptr, sizeof(b));
    out.x = a.x - b.x;
    out.y = a.y - b.y;
    out.z = a.z - b.z;
    out.w = a.w - b.w;
    memcpy(dst_ptr, &out, sizeof(out));
}

static inline void av_vu0_scale_xyzw_host(void *dst_ptr, const void *src_ptr, u32 s_bits) {
    AvVec4 svec;
    AvVec4 out;
    f32 s = av_bits_to_f32(s_bits);
    memcpy(&svec, src_ptr, sizeof(svec));
    out.x = svec.x * s;
    out.y = svec.y * s;
    out.z = svec.z * s;
    out.w = svec.w * s;
    memcpy(dst_ptr, &out, sizeof(out));
}

static inline void av_vu0_cross_xyz_host(void *dst_ptr, const void *a_ptr, const void *b_ptr) {
    AvVec4 a;
    AvVec4 b;
    AvVec4 out;
    memcpy(&a, a_ptr, sizeof(a));
    memcpy(&b, b_ptr, sizeof(b));
    out.x = (a.y * b.z) - (a.z * b.y);
    out.y = (a.z * b.x) - (a.x * b.z);
    out.z = (a.x * b.y) - (a.y * b.x);
    out.w = 0.0f;
    memcpy(dst_ptr, &out, sizeof(out));
}

static inline void av_vu0_mat4_mul_vec4_host(void *dst_ptr, const void *mat_ptr, const void *vec_ptr) {
    AvMat4 m;
    AvVec4 v;
    AvVec4 out;
    memcpy(&m, mat_ptr, sizeof(m));
    memcpy(&v, vec_ptr, sizeof(v));
    out.x = m.row[0].x * v.x + m.row[1].x * v.y + m.row[2].x * v.z + m.row[3].x * v.w;
    out.y = m.row[0].y * v.x + m.row[1].y * v.y + m.row[2].y * v.z + m.row[3].y * v.w;
    out.z = m.row[0].z * v.x + m.row[1].z * v.y + m.row[2].z * v.z + m.row[3].z * v.w;
    out.w = m.row[0].w * v.x + m.row[1].w * v.y + m.row[2].w * v.z + m.row[3].w * v.w;
    memcpy(dst_ptr, &out, sizeof(out));
}

static inline void av_vu0_mulx_off_host(void *dst_ptr, s32 dst_off, const void *src_ptr, u32 s_bits) {
    AvVec4 v;
    AvVec4 out;
    f32 s = av_bits_to_f32(s_bits);
    memcpy(&v, src_ptr, sizeof(v));
    out.x = v.x * s;
    out.y = v.y * s;
    out.z = v.z * s;
    out.w = v.w * s;
    memcpy((u8 *)dst_ptr + dst_off, &out, sizeof(out));
}

static inline void av_vu0_copy_y_off_host(void *base_ptr, s32 dst_off, s32 src_off) {
    AvVec4 dst_v;
    AvVec4 src_v;
    memcpy(&dst_v, (const u8 *)base_ptr + dst_off, sizeof(dst_v));
    memcpy(&src_v, (const u8 *)base_ptr + src_off, sizeof(src_v));
    dst_v.y = src_v.y;
    memcpy((u8 *)base_ptr + dst_off, &dst_v, sizeof(dst_v));
}

static inline void av_vu0_set_y_f32_off_host(void *base_ptr, s32 off, f32 val) {
    AvVec4 v;
    memcpy(&v, (const u8 *)base_ptr + off, sizeof(v));
    v.y = val;
    memcpy((u8 *)base_ptr + off, &v, sizeof(v));
}

#define AV_VU0_LEN_SQ_XYZ(out_bits, vec_ptr, off) \
    do { (out_bits) = av_vu0_len_sq_xyz_host((vec_ptr), (off)); } while (0)
#define AV_VU0_DIST_SQ_XYZ(out_bits, a_ptr, b_ptr) \
    do { (out_bits) = av_vu0_dist_sq_xyz_host((a_ptr), (b_ptr)); } while (0)
#define AV_VU0_NEG_F32_BITS(out_bits, in_bits) \
    do { (out_bits) = av_f32_to_bits(-av_bits_to_f32((u32)(in_bits))); } while (0)
#define AV_VU0_ADD_XYZW(dst_ptr, a_ptr, b_ptr) \
    av_vu0_add_xyzw_host((dst_ptr), (a_ptr), (b_ptr))
#define AV_VU0_SUB_XYZW(dst_ptr, a_ptr, b_ptr) \
    av_vu0_sub_xyzw_host((dst_ptr), (a_ptr), (b_ptr))
#define AV_VU0_SCALE_XYZW(dst_ptr, src_ptr, s_bits) \
    av_vu0_scale_xyzw_host((dst_ptr), (src_ptr), (s_bits))
#define AV_VU0_CROSS_XYZ(dst_ptr, a_ptr, b_ptr) \
    av_vu0_cross_xyz_host((dst_ptr), (a_ptr), (b_ptr))
#define AV_VU0_MAT4_MUL_VEC4(dst_ptr, mat_ptr, vec_ptr) \
    av_vu0_mat4_mul_vec4_host((dst_ptr), (mat_ptr), (vec_ptr))
#define AV_VU0_MULX_OFF(dst_ptr, dst_off, src_ptr, s_bits) \
    av_vu0_mulx_off_host((dst_ptr), (dst_off), (src_ptr), (s_bits))
#define AV_VU0_COPY_Y_OFF(base_ptr, dst_off, src_off) \
    av_vu0_copy_y_off_host((base_ptr), (dst_off), (src_off))
#define AV_VU0_SET_Y_F32_OFF(base_ptr, off, fval) \
    av_vu0_set_y_f32_off_host((base_ptr), (off), (fval))

#endif /* __mips__ */

#endif /* OPENTAK_AVALANCHE_VU0_MATH_H */
