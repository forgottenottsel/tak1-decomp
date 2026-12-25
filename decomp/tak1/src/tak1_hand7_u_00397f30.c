#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern void av1_fn_002dd8f8(void *self);
extern f32 av1_fn_002dd8e0(void *self);

typedef struct {
    f32 x, y, z;
} Vec3;

typedef struct {
    u8 pad000[0x120];
    f32 value;        /* 0x120 */
    f32 value_target; /* 0x124 */
    u8 value_done;    /* 0x128 */
    u8 pad129[3];
    f32 value_step;   /* 0x12c */
    u8 pad130[0x10];
    Vec3 pos;         /* 0x140 */
    Vec3 pos_target;  /* 0x14c */
    u8 pos_done;      /* 0x158 */
    u8 pad159[3];
    f32 pos_step;     /* 0x15c */
} Mover;

static __inline__ f32 fabs_(f32 v) {
    f32 r;
    PS2_FPU_ABS_S(r, v);
    return r;
}

/* Moves the position and the scalar value one step towards their targets, snapping to them when close enough. */
void func_00397F30(Mover *m) {
    if (!m->pos_done) {
        f32 dx = m->pos_target.x - m->pos.x;
        f32 dy = m->pos_target.y - m->pos.y;
        f32 dz = m->pos_target.z - m->pos.z;
        f32 ax = fabs_(dx);
        f32 ay = fabs_(dy);
        f32 az;
        f32 dist = ax > ay ? ax : ay;
        az = fabs_(dz);
        dist = az >= dist ? az : dist;
        if (dist <= m->pos_step) {
            av1_fn_002dd8f8(m);
        } else {
            f32 k = m->pos_step / dist;
            m->pos.x += dx * k;
            m->pos.y += dy * k;
            m->pos.z += dz * k;
        }
    }
    if (!m->value_done) {
        f32 d = m->value_target - m->value;
        if (d < -m->value_step) {
            m->value -= m->value_step;
        } else if (d > m->value_step) {
            m->value += m->value_step;
        } else {
            av1_fn_002dd8e0(m);
        }
    }
}
