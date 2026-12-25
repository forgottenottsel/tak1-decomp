#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern "C" {
/* the methods of a view */
extern u8 av1_g_0040df70[];
}

typedef struct {
    s32 unk_00;
    s32 unk_04;
    s32 unk_08;
    s32 methods;        /* 0x0c */
    ps2_u128 position;  /* 0x10 */
    ps2_u128 forward;   /* 0x20 */
    ps2_u128 up;        /* 0x30 */
} View;

static __inline__ ps2_u128 vec_make(f32 x, f32 y, f32 z) {
    ps2_u128 v;
    PS2_MMI_PEXTLW_NV(v, z, x);
    PS2_MMI_PEXTLW_NV(v, y, v);
    return v;
}

/* Sets up a view at the origin that looks along -z. */
extern "C" View *func_00227DE0(View *self) {
    self->methods = PS2_ADDR(av1_g_0040df70);
    self->position = vec_make(0.0f, 0.0f, 0.0f);
    self->forward = vec_make(0.0f, 0.0f, -1.0f);
    self->up = vec_make(0.0f, 1.0f, 0.0f);
    self->unk_00 = 0;
    self->unk_04 = 0;
    self->unk_08 = 0;
    return self;
}
