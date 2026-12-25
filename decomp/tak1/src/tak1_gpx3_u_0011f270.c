#include "ps2_types.h"
#include "ps2_vu0_mmi.h"
extern u8 av1_g_00434b90[];
extern f32 av1_gp_00421540;
extern f32 av1_g_0043f9bc[];

struct Vt_11f270 {
    u8 pad0[0xc0];
    s16 dc0;
    s16 pc2;
    s32 fc4;
    u8 padc8[0x260 - 0xc8];
    s16 d260;
    s16 p262;
    s32 f264;
};

struct Obj_11f270 {
    u8 pad0[0x1a0];
    s32 vt; /* struct Vt_11f270 * */
};

void func_0011F270(s32 idx) {
    struct Obj_11f270 *o;
    f32 v;
    f32 target;
    f32 step;

    o = *(struct Obj_11f270 **)(av1_g_00434b90 + idx * 4);
    v = PS2_CALLFN(f32, (void *), ((struct Vt_11f270 *)PS2_PTR(o->vt))->f264)((u8 *)o + ((struct Vt_11f270 *)PS2_PTR(o->vt))->d260);
    target = av1_gp_00421540 * 1.1f;
    step = av1_g_0043f9bc[0] * 0.4f;
    if (v > target) {
        v -= step;
        if (v < target) {
            v = target;
        }
    } else if (v < target) {
        v += step;
        if (v > target) {
            v = target;
        }
    }
    PS2_CALLFN(void, (void *, f32, f32), ((struct Vt_11f270 *)PS2_PTR(o->vt))->fc4)((u8 *)o + ((struct Vt_11f270 *)PS2_PTR(o->vt))->dc0, v, v);
}
