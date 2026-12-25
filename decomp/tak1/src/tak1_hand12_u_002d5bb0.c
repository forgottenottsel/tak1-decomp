#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_gp_0042a1ec;
extern void av1_fn_00220980(s32 lock);
extern void av1_fn_00220ae0(s32 lock);
extern s32 av1_fn_002d27d8(void *path);
extern f32 av1_fn_002d4e88(void *path, f32 time);
extern s32 av1_fn_002d5018(void *path, f32 time);

typedef struct {
    u8 pad_00[0x20];
    f32 length;          /* 0x20 */
    f32 start;           /* 0x24 */
    u8 pad_28[8];
} Piece;

typedef struct {
    u8 pad_00[0x18];
    s32 count;           /* 0x18 */
    s32 points;          /* 0x1c: ps2_u128[] */
    u8 pad_20[4];
    s32 pieces;          /* 0x24: Piece[] */
    u8 pad_28[0x3c];
    s32 handles;         /* 0x64: ps2_u128[], two for each piece */
    u8 pad_68[4];
    f32 time;            /* 0x6c */
    f32 t;               /* 0x70: place on the current piece, 0 to 1 */
    s32 point[4];        /* 0x74: the piece's control points */
} Curve;

static __inline__ ps2_u128 vec_add(ps2_u128 a, ps2_u128 b) {
    ps2_u128 r;
    PS2_VU0J_V3(add, xyzw, r, a, b);
    return r;
}

static __inline__ ps2_u128 vec_scaled(ps2_u128 v, f32 f) {
    ps2_u128 s;
    ps2_u128 r;
    PS2_VU0J_QMTC2(s, f);
    PS2_VU0J_VBC(mul, x, xyzw, r, v, s);
    return r;
}

/* Position on a cubic Bezier curve at a time. */
ps2_u128 func_002D5BB0(Curve *self, f32 time) {
    ps2_u128 position;
    const ps2_u128 *first;
    const ps2_u128 *last;
    const ps2_u128 *out;
    const ps2_u128 *in;
    s32 i;
    f32 t, u, w0, w1, w2, w3;

    av1_fn_00220980(av1_gp_0042a1ec);
    time = av1_fn_002d4e88(self, time);
    i = av1_fn_002d5018(self, time);
    t = (time - ((const Piece *)PS2_PTR(self->pieces))[i].start) / ((const Piece *)PS2_PTR(self->pieces))[i].length;
    u = 1.0f - t;
    w0 = u * (u * u);
    w1 = t * (u * u * 3.0f);
    w2 = t * t * (u * 3.0f);
    w3 = t * (t * t);
    first = (const ps2_u128 *)PS2_PTR(self->points) + i;
    out = &((const ps2_u128 *)PS2_PTR(self->handles))[i * 2];
    in = &((const ps2_u128 *)PS2_PTR(self->handles))[i * 2 + 1];
    last = &((const ps2_u128 *)PS2_PTR(self->points))[i + 1];
    if (av1_fn_002d27d8(self) && i == self->count - 1) {
        last = (const ps2_u128 *)PS2_PTR(self->points);
    }
    position = vec_add(vec_add(vec_add(vec_scaled(*first, w0), vec_scaled(*out, w1)),
                               vec_scaled(*in, w2)), vec_scaled(*last, w3));
    self->time = time;
    self->t = t;
    self->point[0] = PS2_ADDR(first);
    self->point[1] = PS2_ADDR(out);
    self->point[2] = PS2_ADDR(in);
    self->point[3] = PS2_ADDR(last);
    av1_fn_00220ae0(av1_gp_0042a1ec);
    return position;
}
