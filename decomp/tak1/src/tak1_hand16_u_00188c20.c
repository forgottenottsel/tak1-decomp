#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { ps2_u128 position; f32 radius; } Waypoint;
typedef struct { f32 m[3][3]; } Matrix3;
typedef struct {
    u8 pad000[0x40];
    ps2_u128 position; /* 0x040 */
    Matrix3 rotation;  /* 0x050 */
    u8 pad074[0xc];
    ps2_u128 velocity; /* 0x080 */
    u8 pad090[0x738];
    s32 state;         /* 0x7c8 */
    u8 pad7cc[0x45];
    u8 is_jumping;     /* 0x811 */
    u8 pad812[3];
    u8 is_waiting;     /* 0x815 */
} Walker;

extern s32 av1_fn_001847c0(void *self);
extern s32 av1_fn_00188f80(void *self);
extern void av1_fn_0030c308(void *self, s32 flag);
extern void av1_fn_001847e8(void *self, s32 state);
extern s32 av1_fn_002dccf0(void *self, s32 animation, s32 a2, s32 a3, s32 t0);
extern void av1_fn_0018a2d0(void *self);

static __inline__ void set_minus(ps2_u128 *r, const ps2_u128 *a, const ps2_u128 *b) { PS2_VU0J_V3(sub, xyzw, *r, *a, *b); }

static __inline__ f32 dot(ps2_u128 a, ps2_u128 b) {
    ps2_u128 one, products, sum;
    PS2_VU0J_ACC(acc);
    f32 r;
    PS2_VU0J_ONE(one);
    PS2_VU0J_V3(mul, xyzw, products, b, a);
    PS2_VU0J_ADDAY_H(acc, products);
    PS2_VU0J_MADDZ_H(sum, one, acc, products);
    PS2_VU0J_QMFC2(r, sum);
    return r;
}
static __inline__ s32 vec_length(ps2_u128 v) {
    f32 length;
    s32 bits;
    PS2_FPU_SQRT_S(length, dot(v, v));
    PS2_FPU_MFC1(bits, length);
    return bits;
}
static __inline__ f32 as_float(s32 bits) { f32 f; PS2_BITS_F32(f, bits); return f; }
static __inline__ u32 exponent(f32 x) { union { f32 f; u32 u; } b; b.f = x; return (b.u >> 23) & 0xff; }

/* Would n / d overflow? */
static __inline__ u8 bad_div(f32 n, f32 d) { u32 e = exponent(d); if (e != 0) return !(exponent(n) < e + 0x7f); return 1; }

static __inline__ void scale(ps2_u128 *v, f32 by) {
    ps2_u128 q;
    PS2_VU0J_QMTC2(q, by);
    PS2_VU0J_VBC(mul, x, xyzw, *v, *v, q);
}
/* Gives the vector length 1, unless it is too short for that. */
static __inline__ void normalize(ps2_u128 *v) {
    s32 length = vec_length(*v);
    if (!bad_div(1.0f, as_float(length))) scale(v, 1.0f / as_float(length));
}
static __inline__ f32 lane_y(const ps2_u128 *v) { f32 f; PS2_MMI_PROT3W_W1_NV(f, *v); return f; }
/* Single numbers in the x lane of a vector register. */
static __inline__ ps2_u128 minus_y(ps2_u128 v) { ps2_u128 x; PS2_VU0J_VBC_VF0(sub, y, x, x, v); return x; }
static __inline__ ps2_u128 plus_y(f32 f, ps2_u128 v) {
    ps2_u128 x;
    PS2_VU0J_QMTC2(x, f);
    PS2_VU0J_VBCK(add, y, x, x, x, v);
    return x;
}
static __inline__ void set_y(ps2_u128 *v, ps2_u128 x) { PS2_VU0J_VBCK_VF0(add, x, y, *v, x); }

static __inline__ ps2_u128 vector(f32 x, f32 y, f32 z) {
    ps2_u128 v;
    PS2_MMI_PEXTLW_NV(v, z, x);
    PS2_MMI_PEXTLW_NV(v, y, v);
    return v;
}

static __inline__ ps2_u128 row_z(const Matrix3 *m) { f32 x = m->m[2][0], y = m->m[2][1], z = m->m[2][2]; return vector(x, y, z); }

/* Once the walker is close to the waypoint it jumps away from it, tilted upwards. */
void func_00188C20(Walker *self, const Waypoint *to) {
    ps2_u128 away;
    f32 distance;

    if (av1_fn_001847c0(self) == 9) return;
    self->is_waiting = 0;
    set_minus(&away, &self->position, &to->position);
    PS2_FPU_MTC1(distance, vec_length(away));
    if (distance < to->radius || (distance < 2.0f && self->state == 3 && av1_fn_00188f80(self) == 0)) {
        normalize(&away);
        if (lane_y(&away) < 0.0f) set_y(&away, minus_y(away));
        set_y(&away, plus_y(1.0f, away));
        normalize(&away);
        if (self->state == 3 && av1_fn_00188f80(self) == 0) {
            av1_fn_0030c308(self, 0);
            self->is_jumping = 1;
            av1_fn_001847e8(self, 3);
            if (dot(away, row_z(&self->rotation)) > 0.0f) {
                av1_fn_002dccf0(self, 0xd00, 0, 0, 0);
            } else {
                av1_fn_002dccf0(self, 0xf00, 0, 0, 0);
            }
            scale(&away, 6.0f);
            self->velocity = away;
        } else {
            av1_fn_0018a2d0(self);
        }
    }
}
