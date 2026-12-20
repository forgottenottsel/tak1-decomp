#include "ps2_types.h"
extern u8 av1_g_00434b90[];
extern f32 av1_gp_00421540;
extern f32 av1_g_0043f9bc[];

struct Vt_11f270 {
    u8 pad0[0xc0];
    s16 dc0;
    s16 pc2;
    void (*fc4)(void *, f32, f32);
    u8 padc8[0x260 - 0xc8];
    s16 d260;
    s16 p262;
    f32 (*f264)(void *);
};

struct Obj_11f270 {
    u8 pad0[0x1a0];
    struct Vt_11f270 *vt;
};

void func_0011F270(s32 idx) {
    struct Obj_11f270 *o;
    f32 v;
    f32 target;
    f32 step;

    o = *(struct Obj_11f270 **)(av1_g_00434b90 + idx * 4);
    v = o->vt->f264((u8 *)o + o->vt->d260);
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
    o->vt->fc4((u8 *)o + o->vt->dc0, v, v);
}
