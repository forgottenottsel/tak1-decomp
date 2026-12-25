#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { f32 x, y, z, w; } Vec4;

extern f32 av1_fn_002be0f8(s32 thread, s32 stack);
extern s32 av1_fn_002be098(s32 thread, s32 stack);

static __inline__ ps2_u128 vector(f32 x, f32 y, f32 z, f32 w) {
    ps2_u128 xz, yw;
    PS2_MMI_PEXTLW_NV(xz, z, x);
    PS2_MMI_PEXTLW_NV(yw, w, y);
    PS2_MMI_PEXTLW_NV(xz, yw, xz);
    return xz;
}
static __inline__ f32 lane_y(ps2_u128 v) { f32 f; PS2_MMI_PROT3W_W1_NV(f, v); return f; }
static __inline__ f32 lane_z(ps2_u128 v) { f32 f; PS2_MMI_PEXTUW_Z_W2_NV(f, v); return f; }
static __inline__ f32 lane_w(ps2_u128 v) {
    ps2_u128 zw;
    f32 f;
    PS2_MMI_PEXTUW_Z_W2_NV(zw, v);
    PS2_MMI_PEXTUW_Z_W2_NV(f, zw);
    return f;
}

/* Stores a vector as four floats and gives back what was stored. */
static __inline__ Vec4 vec4_set(Vec4 *to, ps2_u128 from) {
    PS2_MMI_SW_W0(&to->x, from);
    to->y = lane_y(from);
    to->z = lane_z(from);
    to->w = lane_w(from);
    return *to;
}

/* Script call: takes x, y and z from the stack and puts them in the vector on it. */
void func_0016EE88(s32 thread, s32 stack) {
    f32 x = av1_fn_002be0f8(thread, stack);
    f32 y = av1_fn_002be0f8(thread, stack);
    f32 z = av1_fn_002be0f8(thread, stack);
    vec4_set((Vec4 *)PS2_PTR(av1_fn_002be098(thread, stack)), vector(x, y, z, 1.0f));
}
