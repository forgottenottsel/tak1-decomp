#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { u8 pad000[0x520]; ps2_u128 speed; } Body;
typedef struct {
    u8 pad000[0x9c];
    s32 body;            /* 0x09c */
    u8 pad0a0[0xb0];
    s32 phase;           /* 0x150 */
    s32 pad154;
    f32 time;            /* 0x158 */
    f32 end_time;        /* 0x15c */
    u8 pad160[0x14];
    f32 walk_speed;      /* 0x174 */
    f32 run_speed;       /* 0x178 */
    u8 pad17c[4];
    ps2_u128 direction;  /* 0x180 */
    f32 push;            /* 0x190 */
    f32 push_scale;      /* 0x194 */
} State;

#define BODY(self) ((Body *)PS2_PTR((self)->body))

extern void av1_fn_00202048(s32 body);

static __inline__ ps2_u128 vector(f32 x, f32 y, f32 z) { ps2_u128 v; PS2_MMI_PEXTLW_NV(v, z, x); PS2_MMI_PEXTLW_NV(v, y, v); return v; }
static __inline__ ps2_u128 vec_scaled(ps2_u128 v, f32 factor) { ps2_u128 k; PS2_VU0J_QMTC2(k, factor); PS2_VU0J_VBC(mul, x, xyzw, v, v, k); return v; }

static __inline__ ps2_u128 forward(f32 speed) { return vector(0.0f, 0.0f, speed); }

/* Gives the body the speed of the phase it is in, and updates it. */
void func_001DC0E0(State *self) {
    switch (self->phase) {
    case 0:
        BODY(self)->speed = vector(0.0f, 0.0f, 0.0f);
        break;
    case 1:
        BODY(self)->speed = forward(self->walk_speed);
        break;
    case 2:
        self->end_time = self->time;
        BODY(self)->speed = forward(self->run_speed);
        break;
    case 3:
        self->end_time = self->time;
        BODY(self)->speed = vec_scaled(self->direction, self->push * self->push_scale);
        break;
    }
    av1_fn_00202048(self->body);
}
