#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern u8 av1_g_00413730[]; /* error text */
extern void av1_fn_002174f0(const void *text, ...);
extern s32 av1_fn_002dcd88(s32 table, s32 name, void *index);
extern ps2_u128 av1_fn_002dce70(s32 table, u8 index);
extern void av1_fn_002dea20(void *self, s32 name, const void *value);

static __inline__ ps2_u128 vec_make(f32 x, f32 y, f32 z) {
    ps2_u128 v;
    PS2_MMI_PEXTLW_NV(v, z, x);
    PS2_MMI_PEXTLW_NV(v, y, v);
    return v;
}

/* Gives a variable the vector stored in the table under another name. */
void func_002DEAC0(s32 *self, s32 name, s32 source) {
    u8 index;
    ps2_u128 value = vec_make(0.0f, 0.0f, 0.0f);
    if (av1_fn_002dcd88(*self, source, &index)) {
        value = av1_fn_002dce70(*self, index);
    } else {
        av1_fn_002174f0(av1_g_00413730, source);
    }
    av1_fn_002dea20(self, name, &value);
}
