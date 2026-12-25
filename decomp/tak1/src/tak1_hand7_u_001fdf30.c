#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_fn_00136bf0(void);
extern f32 av1_fn_001c6670(s32 self);
extern void av1_fn_00204628(s32 from, s32 to, f32 r, f32 h, s32 tab, s32 *hit, s32 a, s32 b);
extern u8 av1_g_003e3908[];
extern u8 av1_g_003e39c8[];

#define W_1fdf30(p, o) (*(s32 *)PS2_PTR((p) + (o)))

/* Sweeps the player's radius between two points and returns what it hits; world 1 has its own table. */
s32 func_001FDF30(s32 self, ps2_u128 from, ps2_u128 to, s32 a, s32 b) {
    s32 hit = 0;
    s32 tab = PS2_ADDR(av1_g_003e3908);

    if (W_1fdf30(W_1fdf30(av1_fn_00136bf0(), 0x21c), 4) == 1) {
        tab = PS2_ADDR(av1_g_003e39c8);
    }
    av1_fn_00204628(PS2_ADDR(&from), PS2_ADDR(&to), av1_fn_001c6670(W_1fdf30(self, 0) + 0x3e50), 30.0f, tab, &hit, a, b);
    return hit;
}
