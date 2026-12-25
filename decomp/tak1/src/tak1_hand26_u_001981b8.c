#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

static __inline__ ps2_u128 vec_scale(ps2_u128 v, f32 s) { ps2_u128 q; PS2_VU0J_QMTC2(q, s); PS2_VU0J_VBC(mul, x, xyzw, v, v, q); return v; }
static __inline__ ps2_u128 vec_sub(ps2_u128 a, ps2_u128 b) { ps2_u128 d; PS2_VU0J_V3(sub, xyzw, d, a, b); return d; }
static __inline__ ps2_u128 vec_add(ps2_u128 a, ps2_u128 b) { ps2_u128 d; PS2_VU0J_V3(add, xyzw, d, a, b); return d; }
static __inline__ f32 vec_dot(ps2_u128 a, ps2_u128 b) {
    ps2_u128 one, products, sum;
    f32 f;
    PS2_VU0J_ACC(acc);
    PS2_VU0J_ONE(one);
    PS2_VU0J_V3(mul, xyzw, products, a, b);
    PS2_VU0J_ADDAY_H(acc, products);
    PS2_VU0J_MADDZ_H(sum, one, acc, products);
    PS2_VU0J_QMFC2(f, sum);
    return f;
}
/* Length of a vector, as the bits of a float. */
static __inline__ s32 vec_len(ps2_u128 v) { f32 f = vec_dot(v, v); s32 b; PS2_FPU_SQRT_S(f, f); PS2_FPU_MFC1(b, f); return b; }
/* Keeps a number between two others. */
static __inline__ void clamp(f32 *number, f32 low, f32 high) {
    PS2_FPU_MAX_S(*number, *number, low);
    PS2_FPU_MIN_S(*number, *number, high);
}

typedef struct Segment {
    u8 pad_000[0x4a0];
    f32 fraction;       /* 0x4a0 */
    u8 pad_4a4[0xc];
    ps2_u128 from;  /* 0x4b0 */
    ps2_u128 to;    /* 0x4c0 */
    ps2_u128 side;  /* 0x4d0 */
    u8 pad_4e0[8];
    f32 span;       /* 0x4e8 */
    u8 pad_4ec[0x344];
    u64 unk_830 : 34; /* 0x830 */
    u64 behind : 1;   /* the point lies on the back side */
    u64 unk_834 : 29;
} Segment;

extern ps2_u128 av1_g_0042c9c0[]; /* from the line to the point last looked at */

/* Projects a point on the segment: how far along it is (0 to 1), how far it is from the line, and on which side. */
void func_001981B8(Segment *segment, ps2_u128 at) {
    ps2_u128 dir = vec_sub(segment->to, segment->from);
    ps2_u128 near = vec_add(segment->from, vec_scale(dir, vec_dot(vec_sub(at, segment->from), dir) / vec_dot(dir, dir)));
    f32 len;
    PS2_FPU_MTC1(len, vec_len(vec_sub(near, segment->from)));
    segment->fraction = len / segment->span;
    clamp(&segment->fraction, 0.0f, 1.0f);
    av1_g_0042c9c0[0] = vec_sub(at, near);
    segment->behind = vec_dot(segment->side, av1_g_0042c9c0[0]) < 0.0f;
}
