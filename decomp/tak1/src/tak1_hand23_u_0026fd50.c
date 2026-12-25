#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct {
    u8 pad00[8];
    s32 methods;            /* 0x08 */
    s32 w0c;
    u8 b10;
    u8 pad11[0x1f];
    f32 f30;
    f32 f34;
    s32 w38;
    s32 w3c;
    u8 b40;
    u8 pad41[3];
    s32 w44;
    f32 f48;
    u8 b4c;
    u8 b4d;
    u8 pad4e[2];
    f32 f50;
    f32 f54;
    f32 f58;
    u8 pad5c[4];
    ps2_u128 q60;
    f32 f70;
} Camera;

extern f32 av1_g_0043f9c4[];
extern u8 av1_g_004100d8[];

static __inline__ ps2_u128 zero_vector(void) { ps2_u128 v; PS2_MMI_ZERO_NV(v); return v; }

/* Constructs the camera: first the fields of its base, then its own. */
s32 func_0026FD50(Camera *self) {
    self->w0c = 0;
    self->b10 = 0;
    self->w38 = 0;
    self->w3c = 0;
    self->w44 = 0;
    self->f30 = 1.1f;
    self->b4c = 0;
    self->b4d = 0;
    self->f50 = 25.0f;
    self->methods = PS2_ADDR(av1_g_004100d8);
    self->b40 = 1;
    self->f34 = 1.1f;
    self->f48 = 0.97f;
    self->f54 = 4.0f;
    self->f58 = 25.0f;
    self->q60 = zero_vector();
    self->f70 = av1_g_0043f9c4[0];
    return PS2_ADDR(self);
}
