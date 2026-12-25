#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct {
    u8 pad00[0x28];
    f32 unk28;
    u8 pad2c[0x88];
    s32 unkb4;
    s32 unkb8;
    u8 padbc[8];
} Shadow;

typedef struct {
    u8 pad000[0xc];
    s32 shadows;     /* 0x00c */
    u8 pad010[0x7c];
    s32 banks[0x40]; /* 0x08c */
    s32 next_unk;    /* 0x18c: both used by the next shadow only */
    s32 next_unk2;   /* 0x190 */
} ShadowManager;

extern u8 av1_g_00440d10[];
extern s32 av1_fn_002a2790(s32 name, void *bank, void *index);
extern s32 av1_fn_0028e020(s32 bank, s32 index);
extern s32 av1_fn_002a4560(s32 bank, s32 a1, s32 a2, s32 a3, s32 t0, s32 t1, f32 a, f32 b, f32 c, f32 d, f32 e, s32 image, s32 t3, s32 s0, s32 s1, s32 s2, s32 s3);

#define MANAGER ((ShadowManager *)(void *)av1_g_00440d10)

/* Adds a shadow that uses a named image. Returns its handle, or 0. */
s32 func_002A31D0(s32 name, s32 a1, s32 a2, s32 a3, s32 t0, s32 t1, s32 t2, f32 x, f32 y) {
    ShadowManager *manager = MANAGER;
    s32 bank;
    s32 index;
    s32 unk = manager->next_unk;
    s32 unk2 = manager->next_unk2;

    manager->next_unk = 0;
    manager->next_unk2 = 0;
    if (av1_fn_002a2790(name, &bank, &index)) {
        s32 handle = av1_fn_002a4560(bank, a1, a2, a3, t0, 0, 0.0f, x, y, 1.0f, 0.0f, av1_fn_0028e020(manager->banks[bank], index), -1, unk, unk2, 0, 0);

        if (handle) {
            Shadow *shadow = &((Shadow *)PS2_PTR(manager->shadows))[(u16)handle];

            shadow->unkb4 = t1;
            shadow->unkb8 = t2;
            shadow->unk28 = 0.0f;
            return handle;
        }
    }
    return 0;
}
