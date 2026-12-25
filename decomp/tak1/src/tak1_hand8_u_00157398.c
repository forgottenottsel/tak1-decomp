#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern f32 av1_g_0043f9bc[]; /* frame time */
extern s32 av1_fn_00157548(void *self);
extern void av1_fn_002eff58(void *self);
extern void av1_fn_0032ee80(void *self);
extern void av1_fn_0032a160(void *self, const void *scale);
extern void av1_fn_0032a5e0(void *self, const void *scale, f32 time, f32 accel, s32 mode);
extern s32 av1_fn_002a2f48(void *a0, const void *pos, s32 a2, s32 a3, s32 t0, s32 t1, f32 f12, f32 f13, f32 f14, f32 f15,
                           s32 t2, s32 t3, s32 stack);
extern void av1_fn_002880b0(void *a0, const void *pos, s32 a2, s32 a3);

typedef struct {
    u8 pad000[0x40];
    ps2_u128 pos;      /* 0x040 */
    u8 pad050[0x518];
    u8 sound[0x32];    /* 0x568 */
    u8 effect[0x4e];   /* 0x59a */
    u8 hidden;         /* 0x5e8 */
    u8 pad5e9[0x13];
    u8 enabled;        /* 0x5fc */
    u8 ready;          /* 0x5fd */
    u8 pad5fe[6];
    f32 delay;         /* 0x604 */
    s32 owner;         /* 0x608 */
    u8 pad60c[4];
    u8 spawned;        /* 0x610 */
} Spawner;

static __inline__ ps2_u128 vec3(f32 x, f32 y, f32 z) {
    ps2_u128 q;
    PS2_MMI_PEXTLW_NV(q, z, x);
    PS2_MMI_PEXTLW_NV(q, y, q);
    return q;
}

/* Moves *value towards zero by `step`. */
static __inline__ void approach_zero(f32 *value, f32 step) {
    if (*value > 0.0f) {
        *value -= step;
        if (*value < 0.0f) *value = 0.0f;
    } else if (*value < 0.0f) {
        *value += step;
        if (*value > 0.0f) *value = 0.0f;
    }
}

/* Counts the delay down, then makes the object appear: it grows from nothing to full size, with an effect and a sound. */
void func_00157398(Spawner *self) {
    ps2_u128 scale;

    if (!self->enabled) return;
    if (self->delay > 0.0f) {
        approach_zero(&self->delay, av1_g_0043f9bc[0]);
        if (self->delay == 0.0f) self->ready = 1;
    }
    if (self->ready && self->owner == 0 && !av1_fn_00157548(self)) {
        self->ready = 0;
        self->hidden = 0;
        self->spawned = 1;
        av1_fn_002eff58(self);
        av1_fn_0032ee80(self);
        scale = vec3(0.001f, 0.001f, 0.001f);
        av1_fn_0032a160(self, &scale);
        scale = vec3(1.0f, 1.0f, 1.0f);
        av1_fn_0032a5e0(self, &scale, 1.5f, 0.0f, 0);
        av1_fn_002a2f48(self->effect, &self->pos, 0, 0, 0, 0, 0.0f, 1.0f, 1.0f, 1.0f, 0, -1, 0);
        av1_fn_002880b0(self->sound, &self->pos, 0, 0);
    }
}
