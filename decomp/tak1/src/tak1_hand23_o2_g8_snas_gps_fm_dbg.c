#include "ps2_types.h"

extern f32 av1_g_0042d2a0;
extern f32 av1_g_0042d2a4;
extern f32 av1_g_0042d2ac;
extern f32 av1_gp_0042d2a8;
extern s32 av1_g_0043f870[];
extern void av1_fn_00272998(void *m, f32 field_of_view, f32 aspect, f32 near_z, f32 far_z);

/* Remembers the camera's lens values and builds the projection matrix from them. */
s32 func_00272930(f32 field_of_view, f32 aspect, f32 near_z, f32 far_z) {
    av1_g_0042d2ac = aspect;
    av1_g_0042d2a4 = near_z;
    av1_g_0042d2a0 = far_z;
    av1_gp_0042d2a8 = 1.0f / (far_z - near_z);
    av1_fn_00272998(av1_g_0043f870, field_of_view, aspect, near_z, far_z);
    return 1;
}
