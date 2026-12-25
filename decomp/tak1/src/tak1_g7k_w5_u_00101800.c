#include "ps2_types.h"

extern s32 av1_fn_001c2978(u8 *a0, s32 a1);
extern s32 av1_g_003da100[];

typedef struct {
    u8 pad0[0x68];
    s32 idx;
    struct {
        s32 a;
        s32 b;
    } entries[32];
} Obj_00101800;

void func_00101800(register Obj_00101800 *a0, u8 *a1) {
    s32 i;

    for (i = 0; i < 32; i++) {
        a0->entries[i].a = 0x13;
        a0->entries[i].b = 0;
    }
    a0->idx = 0;
    if (a1 != 0) {
        for (i = 0; av1_g_003da100[i] != 0x13; i++) {
            s32 val = av1_g_003da100[i];
            if (av1_fn_001c2978(a1, val) != 0) {
                a0->entries[a0->idx].a = val;
                a0->entries[a0->idx].b = 1;
                a0->idx++;
                if (a0->idx >= 32) {
                    a0->idx = 0;
                }
            }
        }
    }
}
