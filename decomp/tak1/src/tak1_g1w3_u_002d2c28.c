#include "ps2_types.h"

extern void *av1_fn_0021d158(s32 size);
extern void *av1_fn_002d3200(void *obj, s32 a1, s32 a2, s32 a3);

struct Entry2D2C28 {
    u8 pad0[4];
    u32 mask;
};

struct Obj2D2C28 {
    u8 pad0[8];
    struct Entry2D2C28 *entries[32];
};

s32 func_002D2C28(struct Obj2D2C28 *a0, s32 a1, u32 a2, s32 a3) {
    s32 i;
    s32 slot = -1;
    for (i = 0; i < 32; i++) {
        if (a0->entries[i] != 0 && (a0->entries[i]->mask & a2) != 0) {
            return 0;
        }
    }
    if (a3 == -1) {
        return 0;
    }
    for (i = 0; i < 32; i++) {
        if (a0->entries[i] == 0) {
            slot = i;
            break;
        }
    }
    if (slot == -1) {
        return 0;
    }
    {
        struct Entry2D2C28 **arr = a0->entries;
        struct Entry2D2C28 **p = &arr[slot];
        *p = (struct Entry2D2C28 *)av1_fn_002d3200(av1_fn_0021d158(0x10), a1, (s32)a2, a3);
    }
    return 1;
}
