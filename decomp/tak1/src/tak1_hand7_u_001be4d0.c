#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_fn_002c03d0(s32 a0);
extern s32 av1_fn_002dcdb8(s32 a0, s32 slot);
extern void av1_fn_002dd0b8(s32 a0, s32 slot, s32 on);

#define W_1be4d0(p, o) (*(s32 *)PS2_PTR((p) + (o)))
#define SLOT_1be4d0(p, o) (*(u8 *)PS2_PTR((p) + (o)))

/* 1 when the state's mode is outside its first two values (mode counts from -1 for kind 2). */
static __inline__ s32 past_first_modes_1be4d0(s32 state) {
    s32 mode = W_1be4d0(state, 0x30);
    s32 first;
    if (W_1be4d0(state, 0x318) == 2) first = (u32)(mode + 1) < 2U;
    else first = (u32)mode < 2U;
    return first ^ 1;
}

/* The state at +0x3e48 is not busy. */
static __inline__ s32 is_idle_1be4d0(s32 self) {
    return W_1be4d0(W_1be4d0(self, 0x3e48), 0x320) == 0;
}

/* Switches one of the two slots (+0x42b4, +0x42b5) to `on` and the other off, then refreshes both while idle. */
void func_001BE4D0(s32 self, s32 on) {
    if ((u8)past_first_modes_1be4d0(W_1be4d0(self, 0x3e48))) {
        av1_fn_002dd0b8(self, SLOT_1be4d0(self, 0x42b4), on);
        av1_fn_002dd0b8(self, SLOT_1be4d0(self, 0x42b5), 0);
    } else {
        av1_fn_002dd0b8(self, SLOT_1be4d0(self, 0x42b5), on);
        av1_fn_002dd0b8(self, SLOT_1be4d0(self, 0x42b4), 0);
    }
    if (W_1be4d0(W_1be4d0(self, 0x3e48), 0x320) == 0 && SLOT_1be4d0(self, 0x42b5) != 0xff)
        av1_fn_002c03d0(av1_fn_002dcdb8(self, SLOT_1be4d0(self, 0x42b5)));
    if (is_idle_1be4d0(self) && SLOT_1be4d0(self, 0x42b4) != 0xff)
        av1_fn_002c03d0(av1_fn_002dcdb8(self, SLOT_1be4d0(self, 0x42b4)));
}
