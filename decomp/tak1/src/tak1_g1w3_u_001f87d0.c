#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_fn_001c19a0(void *self, u16 ch, s32 a2, s32 a3, s32 t0, s32 useFilter);
extern void av1_fn_001f62c0(void *a0);

struct AnimInfo1F87D0 {
    u8 pad0[0xA];
    s16 state;
};

struct Sub1F87D0 {
    u8 pad0[0xF0];
    s32 anim; /* struct AnimInfo1F87D0 * */
};

struct Actor1F87D0 {
    u8 pad0[0xA4];
    s32 sub; /* struct Sub1F87D0 * */
    u8 padA8[0x1A8];
    u32 flags;
};

struct Obj1F87D0 {
    s32 actor; /* struct Actor1F87D0 * */
    u8 pad4[4];
    u8 f8;
    u8 pad9[3];
    s32 fC;
    u8 pad10[0xF4];
    u8 f104;
    u8 pad105[3];
    s32 f108;
};

void func_001F87D0(struct Obj1F87D0 *a0) {
    s32 st;
    av1_fn_001f62c0(PS2_PTR(a0->fC));
    st = ((struct AnimInfo1F87D0 *)PS2_PTR(((struct Sub1F87D0 *)PS2_PTR(((struct Actor1F87D0 *)PS2_PTR(a0->actor))->sub))->anim))->state;
    if (a0->f104 != 0) {
        ((struct Actor1F87D0 *)PS2_PTR(a0->actor))->flags |= 4;
        st = 0xC06;
    } else if (a0->f8 != 0) {
        st = 0xC05;
    }
    switch (st) {
    case 0xC01:
    case 0xC02:
    case 0xC03:
    case 0xC04:
    case 0xC07:
        if (a0->f108 == 0) {
            st = 0xC02;
        } else if (a0->f108 == 2) {
            st = 0xC03;
        } else if (st == 0xC03 || st == 0xC04) {
            st = 0xC04;
        } else {
            st = 0xC01;
        }
        break;
    case 0xC05:
        if (a0->f8 == 0) {
            st = 0xC07;
        }
        break;
    }
    if (st != ((struct AnimInfo1F87D0 *)PS2_PTR(((struct Sub1F87D0 *)PS2_PTR(((struct Actor1F87D0 *)PS2_PTR(a0->actor))->sub))->anim))->state) {
        av1_fn_001c19a0((struct Actor1F87D0 *)PS2_PTR(a0->actor), (u16)st, 1, 0, 0, 1);
    }
}
