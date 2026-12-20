#include "ps2_types.h"

extern u32 av1_s9w9s4_fn_0034f9b8(u8 *a0);
extern void av1_s9w9s4_fn_00359c98(void *a0, u8 *a1);

struct s9w9s4_357fe0_vtbl_slot {
    s16 delta;
    s16 index;
    s32 (*fn)(void *);
};

struct s9w9s4_357fe0_obj {
    u8 pad0[0x20];
    u8 *vtbl;
    u8 pad24[0x24];
    u8 f48[0x10];
    u32 f58;
};

void av1_s9w9s4_00357fe0(register struct s9w9s4_357fe0_obj *arg0, u8 *arg1) {
    u32 sp4;
    register struct s9w9s4_357fe0_vtbl_slot *slot;
    register s32 res;

    av1_s9w9s4_fn_00359c98(arg0->f48, arg1);
    slot = (struct s9w9s4_357fe0_vtbl_slot *)(arg0->vtbl + 0x48);
    res = slot->fn((u8 *)arg0 + slot->delta);
    sp4 = (u32)res + av1_s9w9s4_fn_0034f9b8(arg1);
    if (sp4 < arg0->f58) {
        arg0->f58 = sp4;
    }
}
