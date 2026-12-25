#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_gp_00428b10; /* the textures, 0x80 bytes each */
extern u8 av1_g_003e5918[];
extern s64 av1_fn_00391408(f32 value);

#define STEPS 11

typedef struct {
    f32 level;
    f32 distance;
} Step;

typedef struct {
    u8 pad_00[0x30];
    u64 lod;
    u8 pad_38[0x48];
} Texture;

#define TABLE ((const Step *)(const void *)av1_g_003e5918)

/* Mip level past the first step: looked up in the table, one level more for each doubling past its end. */
static __inline__ f32 far_level(f32 wanted) {
    f32 reach = TABLE[STEPS - 1].distance;
    f32 level = TABLE[0].level;
    f32 scale = 1.0f;
    f32 before;
    s32 i;

    while (reach < wanted) {
        reach += reach;
        level += 1.0f;
        scale += scale;
    }
    before = reach;
    for (i = 1; i < STEPS; i++) {
        reach = TABLE[i].distance * scale;
        if (wanted <= reach) break;
        level += 0.1f;
        before = reach;
    }
    return level + (wanted - before) / (reach - before) * 0.1f;
}

/* Sets a mip bias: 12 bits, 4 of them fraction. */
static __inline__ void set_bias(Texture *t, f32 level) {
    t->lod |= (u64)(av1_fn_00391408(-level * 16.0f) & 0xfff) << 32;
}

/* Sets a texture's mip bias for a distance. */
void func_0025CD50(u16 texture, u16 distance) {
    f32 wanted = distance;
    f32 level;

    if (wanted < TABLE[0].distance) {
        level = TABLE[0].level;
    } else {
        level = far_level(wanted);
    }
    set_bias(&((Texture *)PS2_PTR(av1_gp_00428b10))[texture], level);
}
