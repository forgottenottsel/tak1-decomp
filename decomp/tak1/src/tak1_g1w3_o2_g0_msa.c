#include "ps2_types.h"

extern s32 av1_fn_002eea88(void *self);
extern u32 av1_g_0042c820;
extern u32 av1_g_0042c824;

void func_001F0920(u8 *a0, u8 *a1) {
    if (a1 != *(u8 **)(a0 + 0xFF0)) {
        u8 *old_obj;
        av1_fn_002eea88(*(void **)a0);
        old_obj = *(u8 **)(a0 + 0xFF0);
        if (old_obj != 0 && (*(u32 *)old_obj & av1_g_0042c824) == av1_g_0042c820) {
            u8 *vt = *(u8 **)(old_obj + 0x30);
            (*(void (**)(void *, void *))(vt + 0x18C))(old_obj + *(s16 *)(vt + 0x188), *(void **)a0);
        }
        *(u8 **)(a0 + 0xFF0) = a1;
        if (a1 != 0 && (*(u32 *)a1 & av1_g_0042c824) == av1_g_0042c820) {
            u8 *vt = *(u8 **)(a1 + 0x30);
            (*(void (**)(void *, void *, f32))(vt + 0x184))(a1 + *(s16 *)(vt + 0x180), *(void **)a0, *(f32 *)(*(u8 **)(a0 + 0xE8) + 0x24));
        }
    }
}
