#include "ps2_vu0_mmi.h"

#include "ps2_types.h"
extern void *av1_fn_0021d158(s32 size);
extern void *av1_fn_002d3200(void *a0, s32 a1, u32 a2, s32 a3);

struct Item_2d2c28 {
    s32 pad0;
    u32 flags;
};

struct Obj_2d2c28 {
    s32 pad0;
    s32 pad4;
    struct Item_2d2c28 *items[32];
};

s32 func_002D2C28(struct Obj_2d2c28 *self, s32 a1, u32 mask, s32 a3) {
    struct Item_2d2c28 **base = self->items;
    struct Item_2d2c28 **p = base;
    struct Item_2d2c28 **dst;
    void *mem;
    s32 slot = -1;
    s32 i = 0;

    do {
        i++;
        if (*p != 0 && ((*p)->flags & mask) != 0) {
            return 0;
        }
        p++;
    } while (i < 0x20);

    if (a3 == -1) {
        return 0;
    }
    i = 0;
    if (self->items[0] != 0) {
        while (++i < 0x20) {
            if (base[i] == 0) {
                slot = i;
                break;
            }
        }
    } else {
        slot = 0;
    }
    if (slot == -1) {
        return 0;
    }
    dst = &base[slot];
    mem = av1_fn_0021d158(0x10);
    *dst = av1_fn_002d3200(mem, a1, mask, a3);
    return 1;
}
