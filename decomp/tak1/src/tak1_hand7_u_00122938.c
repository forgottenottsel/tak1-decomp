#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern f32 av1_fn_001231b8(s32 smooth, f32 target);
extern void av1_fn_00123158(s32 smooth);

typedef struct Button_122938 {
    u8 used;
    u8 down;
} Button_122938;

typedef struct Pad_122938 {
    Button_122938 button[20];  /* 0x00 */
    f32 axis[17];    /* 0x28 */
    u8 active;       /* 0x6c */
} Pad_122938;

typedef struct Input_122938 {
    s32 pad;         /* 0x00 */
    f32 x;           /* 0x04 */
    f32 y;           /* 0x08 */
    f32 len;         /* 0x0c */
    s32 axis_x;      /* 0x10 */
    s32 axis_y;      /* 0x14 */
    u8 analog;       /* 0x18 */
    u8 pad19[59];
    s32 remap;       /* 0x54 */
    u8 pad58[99];
    u8 down[21];     /* 0xbb */
    u8 smooth_x[12]; /* 0xd0 */
    u8 smooth_y[12]; /* 0xdc */
} Input_122938;

#define PAD(s) ((Pad_122938 *)PS2_PTR((s)->pad))

static __inline__ f32 pad_axis(Pad_122938 *p, s32 i) {
    if (p->active) return p->axis[i];
    return 0.0f;
}

/* One-byte boolean, returned by value. */
typedef struct Bool_122938 {
    u8 v;
} Bool_122938;

static __inline__ Bool_122938 pad_unused(Pad_122938 *p, s32 i) {
    Bool_122938 r;
    r.v = 0;
    if (p->button[i].used == 0) r.v = p->button[i].down == 1;
    return r;
}

/* Length of a vector, returned as float bits. */
static __inline__ s32 vec_len(ps2_u128 v) {
    ps2_u128 one;
    ps2_u128 d;
    PS2_VU0J_ACC(acc);
    s32 dot;
    f32 sq;
    PS2_VU0J_ONE(one);
    PS2_VU0J_V3(mul, xyzw, d, v, v);
    PS2_VU0J_ADDAY_T(acc, d);
    PS2_VU0J_MADDZK_T(one, one, acc, d);
    PS2_VU0J_QMFC2(dot, one);
    PS2_FPU_MTC1(sq, dot);
    return ((union { f32 f; s32 i; }){__builtin_sqrtf(sq)}).i;
}

static __inline__ ps2_u128 vec_make(f32 x, f32 y, f32 z) {
    ps2_u128 v;
    PS2_MMI_PEXTLW_NV(v, z, x);
    PS2_MMI_PEXTLW_NV(v, y, v);
    return v;
}

/* Reads the movement stick, or builds it from the direction buttons, and fills the unused buttons. */
void func_00122938(s32 a0) {
    Input_122938 *s = (Input_122938 *)PS2_PTR(a0);
    f32 ty;
    s32 i;
    u8 down;
#if !defined(__mips__)
    ty = 0.0f;
#endif
    if (s->pad == 0) return;
    s->x = pad_axis(PAD(s), s->axis_x);
    if (s->x != 0.0f) {
        av1_fn_00123158(PS2_ADDR(s->smooth_x));
    } else if (s->analog == 0) {
        f32 tx;
#if !defined(__mips__)
        tx = 0.0f;
#endif
        if (PAD(s)->button[1].down == PAD(s)->button[3].down) tx = 0.0f;
        else if (PAD(s)->button[1].down != 0 && s->x > -0.1f) tx = -1.0f;
        else if (s->x < 0.1f) tx = 1.0f;
        s->x = av1_fn_001231b8(PS2_ADDR(s->smooth_x), tx);
    }
    s->y = pad_axis(PAD(s), s->axis_y);
    if (s->y != 0.0f) {
        av1_fn_00123158(PS2_ADDR(s->smooth_y));
    } else if (s->analog == 0) {
        if (PAD(s)->button[4].down == PAD(s)->button[2].down) ty = 0.0f;
        else if (PAD(s)->button[2].down != 0 && s->y > -0.1f) ty = -1.0f;
        else if (s->y < 0.1f) ty = 1.0f;
        s->y = av1_fn_001231b8(PS2_ADDR(s->smooth_y), ty);
    }
    {
        f32 len;
        PS2_FPU_MTC1(len, vec_len(vec_make(s->x, s->y, 0.0f)));
        s->len = len;
    }
    if (s->len > 1.0f) s->len = 1.0f;
    down = PAD(s)->button[s->remap].down;
    for (i = 1; i < 19; i++) {
        if (pad_unused(PAD(s), i).v) s->down[i] = down;
    }
}
