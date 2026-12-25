#include "ps2_types.h"
#include "ps2_vu0_mmi.h"
extern u8 *av1_fn_00151690(s32 a0, s32 a1);
extern void av1_fn_0014fbf8(u8 *a0);

struct Vt_1c7128 {
    u8 pad0[0x10];
    s16 d10;
    s16 p12;
    s32 f14;
};

struct Cls_1c7128 {
    u8 pad0[0x60];
    s32 vt; /* struct Vt_1c7128 * */
};

struct Obj_1c7128 {
    s32 cls; /* struct Cls_1c7128 * */
};

void func_001C7128(s32 arg0) {
    struct Obj_1c7128 *o = (struct Obj_1c7128 *)av1_fn_00151690(arg0 + 0x40, 1);

    if (o != 0) {
        struct Cls_1c7128 *c = (struct Cls_1c7128 *)PS2_PTR(o->cls);
        PS2_CALLFN(s32, (void *), ((struct Vt_1c7128 *)PS2_PTR(c->vt))->f14)((u8 *)c + ((struct Vt_1c7128 *)PS2_PTR(c->vt))->d10);
        av1_fn_0014fbf8((u8 *)o);
    }
}
