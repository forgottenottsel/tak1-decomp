#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_fn_002873b0(s32, s32);
extern s32 av1_fn_002873d0(s32);
extern s32 av1_fn_0028c110(s32, s32, s32);
extern s32 av1_fn_0028c380(s32, s32);
extern s32 av1_fn_0028d5c0(s32, s32, s32, s32);
extern void av1_fn_002b8230(s32, s32, s32);
extern u8 av1_g_00429a40[];

/* Bind `res` to slot `slot` of `self`, creating its object on first use; 0 when it cannot be created. */
s32 func_002B8128(s32 self, s32 slot, s32 res, s32 kind, s32 bind) {
    u16 k = kind;
    ps2_u128 info;
    s32 obj = av1_fn_002873d0(res);

    if (obj == 0) {
        s32 data = av1_fn_0028c110(res, 0, 0);
        if (data == 0) goto fail;
        obj = av1_fn_0028d5c0(k, PS2_ADDR(av1_g_00429a40), data, 0);
        av1_fn_002873b0(obj, res);
        if (obj == 0) return 0;
    }
    if (bind == 0) return 1;
    {
        s32 v;
        s32 entry;
        av1_fn_002b8230(self, slot, obj);
        v = av1_fn_0028c380(res, PS2_ADDR(&info));
        {
        s32 slots = self + 240;
        entry = slots + slot * 4;
        }
        *(s32 *)PS2_PTR(*(s32 *)PS2_PTR(entry) + 24) = v;
        if ((u32)slot < 3) {
            *(u8 *)PS2_PTR(*(s32 *)PS2_PTR(entry) + 4) |= 2;
        }
    }
    return 1;
fail:
    return 0;
}
