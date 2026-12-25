#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct {
    u8 pad00[0x14];
    s32 mode;           /* 0x14 */
    u8 pad18[8];
    ps2_u128 target;    /* 0x20 */
    ps2_u128 position;  /* 0x30 */
    u8 pad40[0xb0];
    ps2_u128 up;        /* 0xf0 */
} CameraState;

extern s32 av1_g_0042820c; /* the camera */
extern void av1_fn_001b2a98(void *self);
extern void av1_fn_001b2b80(void *self);
extern void av1_fn_001b2ca0(void *self);
extern void av1_fn_001b2e58(void *self);
extern void av1_fn_001b2fe8(void *self);
extern void av1_fn_001b3348(void *self, s32 message);
extern void av1_fn_001b3418(void *self);
extern void av1_fn_001b34f0(void *self);
extern void av1_fn_001b3940(void *self);
extern void av1_fn_001b3a28(void *self);
extern void av1_fn_001b3b20(void *self);
extern void av1_fn_002269d0(void *position, const void *target, const void *up, s32 message);
extern void av1_fn_00227200(s32 camera, void *position);

static __inline__ ps2_u128 vector(f32 x, f32 y, f32 z) {
    ps2_u128 v;
    PS2_MMI_PEXTLW_NV(v, z, x);
    PS2_MMI_PEXTLW_NV(v, y, v);
    return v;
}

/* Moves the camera the way its mode asks for, with the world's up direction, and builds the view from the result. */
void func_001B2948(CameraState *self, s32 message) {
    self->up = vector(0.0f, 1.0f, 0.0f);
    switch (self->mode) {
    case 1: av1_fn_001b2fe8(self); break;
    case 2: av1_fn_001b3348(self, message); break;
    case 3: av1_fn_001b2ca0(self); break;
    case 9: av1_fn_001b2e58(self); break;
    case 4: av1_fn_001b2b80(self); break;
    case 5: av1_fn_001b3418(self); break;
    case 6: av1_fn_001b3940(self); break;
    case 10: av1_fn_001b3a28(self); break;
    case 7: av1_fn_001b3b20(self); break;
    case 8: av1_fn_001b34f0(self); break;
    case 0:
    default: av1_fn_001b2a98(self); break;
    }
    av1_fn_00227200(av1_g_0042820c, &self->position);
    av1_fn_002269d0(&self->position, &self->target, &self->up, message);
}
