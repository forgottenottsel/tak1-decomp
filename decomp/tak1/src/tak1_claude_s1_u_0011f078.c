#include "ps2_types.h"
#include "ps2_vu0_mmi.h"
struct Vt_11f078 {
    u8 pad0[0x38];
    s16 d38;
    s16 p3a;
    s32 f3c;
    u8 pad40[0xa0 - 0x40];
    s16 da0;
    s16 pa2;
    s32 fa4;
};

struct Obj_11f078 {
    u8 pad[0x1a0];
    s32 vt; /* struct Vt_11f078 * */
};

extern u8 av1_g_00434b50[];
extern u8 av1_g_003da3a0[];

void func_0011F078(void) {
    s32 i;

    for (i = 0; i < 7; i++) {
        struct Obj_11f078 *o = ((struct Obj_11f078 **)av1_g_00434b50)[i];
        PS2_CALLFN(void, (void *, f32, f32), ((struct Vt_11f078 *)PS2_PTR(o->vt))->fa4)((u8 *)o + ((struct Vt_11f078 *)PS2_PTR(o->vt))->da0, ((f32 *)av1_g_003da3a0)[i * 2], ((f32 *)av1_g_003da3a0)[i * 2 + 1] - 10.0f);
        o = ((struct Obj_11f078 **)av1_g_00434b50)[i];
        PS2_CALLFN(void, (void *), ((struct Vt_11f078 *)PS2_PTR(o->vt))->f3c)((u8 *)o + ((struct Vt_11f078 *)PS2_PTR(o->vt))->d38);
    }
}
