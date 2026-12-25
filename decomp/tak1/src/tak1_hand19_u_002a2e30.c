#include "ps2_vu0_mmi.h"

#include "ps2_types.h"

typedef struct {
    u8 pad000[0x134];
    u8 enabled;         /* 0x134 */
    u8 busy;            /* 0x135 */
} EffectManager;

extern u8 av1_g_00440d10[];
extern s32 av1_fn_002a2740(s32 name, void *bank, void *index);
extern void av1_fn_002a2f68(s32 bank, s32 index, s32 a1, s32 a2, s32 a3, s32 t0, f32 x, f32 y, s32 t1, f32 z, f32 w, s32 t2, s32 t3, s32 last, s32 unk);

#define MANAGER ((const EffectManager *)(const void *)av1_g_00440d10)

/* Starts a named effect. Returns 0 only when there is no effect of that name; when effects are off that is not noticed. */
s32 func_002A2E30(s32 name, s32 a1, s32 a2, s32 a3, s32 t0, s32 t1, s32 t2, s32 t3, f32 x, f32 y, f32 z, f32 w, s32 last) {
    s32 bank;
    s32 index;

    if (!MANAGER->enabled || MANAGER->busy) return 1;
    if (!av1_fn_002a2740(name, &bank, &index)) return 0;
    av1_fn_002a2f68(bank, index, a1, a2, a3, t0, x, y, t1, z, w, t2, t3, last, 0);
    return 1;
}
