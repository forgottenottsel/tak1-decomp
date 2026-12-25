#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

/* Distance between two points, returned as float bits. */
static __inline__ s32 vec_dist(const ps2_u128 *a, const ps2_u128 *b) {
    ps2_u128 one;
    ps2_u128 d;
    ps2_u128 vb;
    PS2_VU0J_ACC(acc);
    s32 dot;
    f32 sq;
    vb = *b;
    PS2_VU0J_ONE(one);
    PS2_VU0J_V3(sub, xyzw, d, *a, vb);
    PS2_VU0J_V3(mul, xyzw, d, d, d);
    PS2_VU0J_ADDAY_T(acc, d);
    PS2_VU0J_MADDZK_T(one, one, acc, d);
    PS2_VU0J_QMFC2(dot, one);
    PS2_FPU_MTC1(sq, dot);
    return ((union { f32 f; s32 i; }){__builtin_sqrtf(sq)}).i;
}

extern s32 av1_fn_0021d158(s32 size);
extern void av1_fn_0030c308(void *o, s32 on);

typedef struct Tween_30c1d8 {
    ps2_u128 from;  /* 0x00 */
    ps2_u128 to;    /* 0x10 */
    ps2_u128 a;     /* 0x20 */
    ps2_u128 b;     /* 0x30 */
    s32 mode;       /* 0x40 */
    s32 kind;       /* 0x44 */
    s32 t;          /* 0x48 */
    s32 pad4c;
    f32 time;       /* 0x50 */
} Tween_30c1d8;

typedef struct Obj_30c1d8 {
    u8 pad00[64];
    ps2_u128 pos;     /* 0x40 */
    u8 pad50[1280];
    s32 tween;        /* 0x550 */
} Obj_30c1d8;

#define TWEEN(o) ((Tween_30c1d8 *)PS2_PTR((o)->tween))

/* Moves the object to `to` over `time`, or snaps it there when it is already close. */
void func_0030C1D8(Obj_30c1d8 *o, ps2_u128 *to, ps2_u128 *a, ps2_u128 *b, f32 time) {
    f32 d;
    if (o->tween == 0) o->tween = av1_fn_0021d158(96);
    PS2_FPU_MTC1(d, vec_dist(&o->pos, to));
    if (d < 0.01f) {
        o->pos = *to;
        av1_fn_0030c308(o, 0);
    } else {
        TWEEN(o)->kind = 1;
        TWEEN(o)->mode = 7;
        TWEEN(o)->from = o->pos;
        TWEEN(o)->to = *to;
        TWEEN(o)->t = 0;
        TWEEN(o)->time = time;
        TWEEN(o)->a = *a;
        TWEEN(o)->b = *b;
        av1_fn_0030c308(o, 1);
    }
}
