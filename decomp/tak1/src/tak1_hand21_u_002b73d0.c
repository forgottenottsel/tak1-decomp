#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

static __inline__ ps2_u128 vec_sub(ps2_u128 a, ps2_u128 b) {
    ps2_u128 d;
    PS2_VU0J_V3(sub, xyzw, d, a, b);
    return d;
}

static __inline__ ps2_u128 vec_scale(ps2_u128 v, f32 s) {
    ps2_u128 q;
    PS2_VU0J_QMTC2(q, s);
    PS2_VU0J_VBC(mul, x, xyzw, v, v, q);
    return v;
}

/* a . b, in the x lane. */
static __inline__ ps2_u128 vec_dot(ps2_u128 a, ps2_u128 b) {
    ps2_u128 one;
    ps2_u128 d;
    ps2_u128 r;
    PS2_VU0J_ACC(acc);
    PS2_VU0J_ONE(one);
    PS2_VU0J_V3(mul, xyzw, d, a, b);
    PS2_VU0J_ADDAY_H(acc, d);
    PS2_VU0J_MADDZ_H(r, one, acc, d);
    return r;
}

static __inline__ f32 as_float(ps2_u128 x) {
    f32 f;
    PS2_VU0J_QMFC2(f, x);
    return f;
}

/* Length of a vector, returned as float bits. */
static __inline__ s32 vec_len(ps2_u128 v) {
    s32 bits;
    PS2_FPU_MFC1(bits, __builtin_sqrtf(as_float(vec_dot(v, v))));
    return bits;
}

static __inline__ f32 vec_length(ps2_u128 v) {
    f32 len;
    PS2_FPU_MTC1(len, vec_len(v));
    return len;
}

static __inline__ ps2_u128 vec_add(ps2_u128 a, ps2_u128 b) {
    ps2_u128 d;
    PS2_VU0J_V3(add, xyzw, d, a, b);
    return d;
}

extern f32 av1_g_00429d6c;
extern void av1_fn_002b7500(s32 t, s32 prev, s32 cur);

typedef struct {
    ps2_u128 pos;   /* 0x00 */
    ps2_u128 dir;   /* 0x10 */
    ps2_u128 tex;   /* 0x20 */
    f32 half;       /* 0x30 */
    f32 time;       /* 0x34 */
    u8 pad38[8];
} TrailPoint;

typedef struct {
    u8 pad00[52];
    s32 points;     /* 0x34 */
    s32 count;      /* 0x38 */
    s32 head;       /* 0x3c */
    f32 life;       /* 0x40 */
} Trail;

static __inline__ TrailPoint *trail_head(const Trail *t) { return &((TrailPoint *)PS2_PTR(t->points))[t->head]; }

static __inline__ ps2_u128 number(f32 x) {
    ps2_u128 q;
    PS2_FPU_MFC1_Q(q, x);
    return q;
}

static __inline__ ps2_u128 vec_over(ps2_u128 v, ps2_u128 by) {
    f32 f;
    PS2_MMI_W0_F(f, by);
    return vec_scale(v, 1.0f / f);
}

/* Adds the ribbon edge between ends[0] and ends[1] to a trail (ring buffer). */
void func_002B73D0(Trail *t, ps2_u128 *ends, f32 now) {
    TrailPoint *prev = trail_head(t);
    TrailPoint *p;
    ps2_u128 d;
    ps2_u128 v;
    if (++t->head >= t->count) t->head = 0;
    p = trail_head(t);
    p->pos = vec_scale(vec_add(ends[0], ends[1]), 0.5f);
    d = vec_sub(ends[0], p->pos);
    p->dir = d;
    p->half = vec_length(d);
    if (p->half != 0.0f) p->dir = vec_over(d, number(p->half));
    v = p->tex;
    p->time = t->life + now;
    PS2_VU0J_SETI_K(x, v, av1_g_00429d6c);
    p->tex = v;
    av1_fn_002b7500(PS2_ADDR(t), PS2_ADDR(prev), PS2_ADDR(p));
}
