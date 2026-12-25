#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct {
    u8 pad000[0x30];
    f32 height;            /* 0x030 */
    u8 pad034[0x8c];
    ps2_u128 lowerNormal;  /* 0x0c0 */
    f32 lowerDistance;     /* 0x0d0 */
    u8 pad0d4[0xc];
    ps2_u128 upperNormal;  /* 0x0e0 */
    f32 upperDistance;     /* 0x0f0 */
    u8 pad0f4[0x1fc];
    u8 lowerOn;            /* 0x2f0 */
    u8 upperOn;            /* 0x2f1 */
} Clipper_28a3b8;

/* (x, y, z) */
static __inline__ ps2_u128 vec_28a3b8(f32 x, f32 y, f32 z) {
    ps2_u128 v;
    PS2_MMI_PEXTLW_NV(v, z, x);
    PS2_MMI_PEXTLW_NV(v, y, v);
    return v;
}

/* Turns the two clip planes across the view direction on or off; the lower one only when it lies past the camera. */
void func_0028A3B8(Clipper_28a3b8 *self, s32 on, f32 upper, f32 lower) {
    if (on) {
        if (lower < -self->height) {
            self->lowerOn = 1;
            self->lowerNormal = vec_28a3b8(0.0f, 0.0f, -1.0f);
            self->lowerDistance = -lower;
        } else {
            self->lowerOn = 0;
        }
        self->upperOn = 1;
        self->upperDistance = upper;
        self->upperNormal = vec_28a3b8(0.0f, 0.0f, 1.0f);
    } else {
        self->lowerOn = 0;
        self->upperOn = 0;
    }
}
