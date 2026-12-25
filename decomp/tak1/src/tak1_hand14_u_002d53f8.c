#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_fn_002d27d8(void *path);
extern void av1_fn_002855b0(ps2_u128 from, ps2_u128 to, s32 colour);
extern void av1_fn_002855e8(ps2_u128 at, s32 colour, f32 size);

typedef struct {
    u8 pad_00[0x18];
    s32 count;       /* 0x18 */
    s32 points;      /* 0x1c: ps2_u128[] */
} Path;

#define POINTS(path) ((const ps2_u128 *)PS2_PTR((path)->points))

static __inline__ s32 path_count(const Path *path) {
    return path->count;
}

/* Draws a path: a line and a marker for every point, with another marker on its first and last point. */
void func_002D53F8(Path *self) {
    s32 i;
    for (i = 0; i < path_count(self); i++) {
        ps2_u128 from = POINTS(self)[i];
        ps2_u128 to;
        if (i == path_count(self) - 1) {
            to = av1_fn_002d27d8(self) ? POINTS(self)[0] : from;
        } else {
            to = POINTS(self)[i + 1];
        }
        av1_fn_002855b0(from, to, 3);
        av1_fn_002855e8(from, 3, 0.025f);
        if (i == 0) {
            av1_fn_002855e8(from, 1, 0.025f);
        }
        if (i == path_count(self) - 1) {
            av1_fn_002855e8(to, 0, 0.025f);
        }
    }
}
