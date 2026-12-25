#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern void av1_fn_0030ba40(void *cfg);
extern void av1_fn_0030ba48(void *cfg, const char *section);
extern f32 av1_fn_0030ba78(void *cfg, const char *key, const char *name);
extern u8 av1_g_0042cf10[];
extern const char av1_g_00425360[];
extern const char av1_g_00425400[];
extern const char av1_g_00425410[];
extern const char av1_g_00425420[];
extern const char av1_g_00425430[];

typedef struct Bounds_1a07f8 {
    s32 pad00[2];
    f32 bottom;           /* 0x08 */
    s32 pad0c[2];
    f32 top;              /* 0x14 */
} Bounds_1a07f8;

typedef struct Method_1a07f8 {
    s16 delta;
    s16 pad;
    s32 fn;
} Method_1a07f8;

typedef struct Trigger_1a07f8 {
    s32 pad000[16];
    ps2_u128 pos;         /* 0x040 */
    s32 pad050[104];
    s32 body;             /* 0x1f0, first word is the method table */
    u8 pad1f4[150];
    u8 enabled;           /* 0x28a */
    u8 pad28b[389];
    ps2_u128 size;        /* 0x410 */
    s32 pad420[48];
    f32 offset;           /* 0x4e0 */
    s32 pad4e4[4];
    f32 trigger_delay;    /* 0x4f4 */
    s32 state;            /* 0x4f8 */
    f32 max_rise_speed;   /* 0x4fc */
    f32 acceleration;     /* 0x500 */
    f32 active_time;      /* 0x504 */
    f32 depth;            /* 0x508 */
    f32 rest_y;           /* 0x50c */
    s32 unk510;
    s32 unk514;
} Trigger_1a07f8;

static __inline__ Bounds_1a07f8 *body_bounds(s32 *body) {
    Method_1a07f8 *m = (Method_1a07f8 *)PS2_PTR(*body) + 15;
    return (Bounds_1a07f8 *)PS2_PTR(PS2_CALLFN(s32, (s32), m->fn)(PS2_ADDR(body) + m->delta));
}

static __inline__ f32 cfg_float(void *cfg, const char *key) {
    return av1_fn_0030ba78(cfg, key, key);
}

/* s * v.y */
static __inline__ f32 mul_y(f32 s, ps2_u128 v) {
    ps2_u128 q;
    f32 r;
    PS2_VU0J_QMTC2(q, s);
    PS2_VU0J_VBC(mul, y, x, q, q, v);
    PS2_VU0J_QMFC2(r, q);
    return r;
}

/* Lowers v.y by d. */
static __inline__ ps2_u128 sub_y(ps2_u128 v, f32 d) {
    ps2_u128 q;
    PS2_VU0J_QMTC2(q, d);
    PS2_VU0J_VBC(sub, x, y, q, v, q);
    PS2_VU0J_VBC_VF0(add, y, x, q, q);
    PS2_VU0J_VBCK_VF0(add, x, y, v, q);
    return v;
}

/* Reads the "voltrigger_info" settings of a volume trigger and lowers it to its rest height. */
void func_001A07F8(Trigger_1a07f8 *self) {
    f32 top = body_bounds(&self->body)->top;
    f32 height = top - body_bounds(&self->body)->bottom;
    if (self->enabled != 0) {
        void *cfg = av1_g_0042cf10;
        f32 y;
        av1_fn_0030ba40(cfg);
        av1_fn_0030ba48(cfg, av1_g_00425360);
        self->trigger_delay = cfg_float(cfg, av1_g_00425400);
        self->max_rise_speed = cfg_float(cfg, av1_g_00425410);
        self->acceleration = cfg_float(cfg, av1_g_00425420);
        self->active_time = cfg_float(cfg, av1_g_00425430);
        PS2_MMI_PROT3W_W1_NV(y, self->pos);
        self->rest_y = y;
        self->depth = mul_y(2.0f, self->size);
        self->pos = sub_y(self->pos, self->depth);
        self->unk514 = 0;
        self->unk510 = 0;
        self->state = 0;
        if (height < 21.0f) self->offset = height - 21.0f;
    }
}
