#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

struct Vector {
    ps2_u128 v;
    Vector() {}
    void set(f32 x, f32 y, f32 z);
};
struct Uv {
    f32 u, v;
    Uv() {}
};

extern "C" {
extern const u8 av1_g_00437738[]; /* texture corners: four (u, v) pairs */
extern s32 av1_fn_002b2640(s32 mode, s32 type, s32 group, s32 flags, const void *corners, const void *texture, const void *colour, u32 mask);
extern void av1_fn_002b2cd8(s32 mesh);
void func_0026C598(s32 *out, s32 mode);
}

static __inline__ ps2_u128 vector(f32 x, f32 y, f32 z) {
    ps2_u128 v;
    PS2_MMI_PEXTLW_NV(v, z, x);
    PS2_MMI_PEXTLW_NV(v, y, v);
    return v;
}

inline void Vector::set(f32 x, f32 y, f32 z) { v = vector(x, y, z); }
/* Creates a white quad with all corners at the origin. */
void func_0026C598(s32 *out, s32 mode) {
    u8 colour[4];
    colour[0] = 0xff;
    colour[1] = 0xff;
    colour[2] = 0xff;
    colour[3] = 0xff;
    Vector corners[4];
    Uv texture[4];
    for (u32 i = 0; i < 4; i++) {
        corners[i].set(0.0f, 0.0f, 0.0f);
        texture[i] = ((const Uv *)(const void *)av1_g_00437738)[i];
    }
    *out = av1_fn_002b2640(mode, 0x45, 0x8000, 0x120, corners, texture, colour, 0xffffffffU);
    av1_fn_002b2cd8(*out);
}
