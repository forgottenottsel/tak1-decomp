#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 func_002c1950(u8 *a0);

struct Obj {
    u8 pad0[8];
    s8 idx;
    u8 pad9[0x13];
    s32 info; /* u8 * */
    u8 pad20[0x10];
    s32 vals; /* u32 * */
};

struct Self {
    u8 pad0[0xf0];
    s32 objs[6]; /* struct Obj * */
    u16 cur;
};

s32 func_002BA178(struct Self *a0, s32 a1, s32 *a2) {
    struct Obj *obj = (struct Obj *)PS2_PTR(a0->objs[a1]);
    s32 pushed = 0;
    u32 val;

    if (obj != 0 && *(s32 *)(((u8 *)PS2_PTR(obj->info)) + 0x38) != 0) {
        pushed = 1;
        *a2 += 4;
    }

    val = ((u32 *)PS2_PTR(obj->vals))[obj->idx];
    if (func_002c1950((u8 *)&a0->cur) != 0) {
        if ((f32)a0->cur >= (f32)val * 10.000001f) {
            obj->idx--;
            return 0;
        }
    }

    *a2 -= 4;
    if (pushed) {
        *a2 -= 4;
    }
    return 1;
}
