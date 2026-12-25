#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern void *av1_fn_0021d158(s32 size);
extern void *av1_fn_00107fd8(void *p);
extern void av1_fn_00108088(void *p, s32 a1);

struct Item_10cf60 {
    u8 pad0[0xe4];
    s32 flags;
};

struct Obj_10cf60 {
    u8 pad0[0x90];
    s32 items[5]; /* struct Item_10cf60 * */
};

void *func_0010CF60(struct Obj_10cf60 *a0) {
    s32 i;
    for (i = 0; i < 5; i++) {
        if (*((u8 *)&((struct Item_10cf60 *)PS2_PTR(a0->items[i]))->flags + 1) & 1) {
            break;
        }
    }
    if (i != 5) {
        ((struct Item_10cf60 *)PS2_PTR(a0->items[i]))->flags &= ~0x100;
        av1_fn_00108088((struct Item_10cf60 *)PS2_PTR(a0->items[i]), 0);
        return (struct Item_10cf60 *)PS2_PTR(a0->items[i]);
    }
    return av1_fn_00107fd8(av1_fn_0021d158(0x1d0));
}
