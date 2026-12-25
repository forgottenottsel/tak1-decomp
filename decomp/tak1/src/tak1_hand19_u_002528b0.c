#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern f32 av1_fn_0037cb40(f32 x); /* tangent */
extern f32 av1_fn_0037c878(f32 x); /* arc tangent */
extern void av1_fn_0028a0a8(void *lens, s32 is_ortho, f32 near_z, f32 far_z, f32 x, f32 y, f32 fov, f32 aspect);
extern f32 av1_g_0042b860; /* degrees to radians */
extern f32 av1_g_0042b864; /* radians to degrees */

typedef struct {
    f32 near_z;
    f32 far_z;
    f32 fov; /* degrees */
    f32 aspect;
    f32 x;
    f32 y;
    u8 is_ortho;
    u8 pad_19[0x6f];
    s32 width;
    s32 height;
    u8 is_changed;
    u8 pad_91[0xf];
    u8 lens[0x3e0];
    u8 guard_lens[4];
} Camera;

/* Rebuilds the lens of a camera, and the wider one that covers the whole guard band. */
void func_002528B0(Camera *camera) {
    f32 half;
    f32 wide;
    f32 high;
    f32 fov;

    camera->is_changed = 0;
    av1_fn_0028a0a8(camera->lens, camera->is_ortho, camera->near_z, camera->far_z * 0.99f, camera->x, camera->y, camera->fov,
                    camera->aspect);
    half = camera->fov * 0.5f * av1_g_0042b860;
    wide = av1_fn_0037cb40(av1_fn_0037c878(av1_fn_0037cb40(half) * camera->aspect)) * 1020.0f / ((f32)camera->width * 0.5f);
    high = av1_fn_0037cb40(half) * 1020.0f / ((f32)camera->height * 0.5f);
    fov = av1_fn_0037c878(high) * av1_g_0042b864;
    av1_fn_0028a0a8(camera->guard_lens, 0, camera->near_z, camera->far_z, 0.0f, 0.0f,
                    fov * 2.0f, wide / high);
}
