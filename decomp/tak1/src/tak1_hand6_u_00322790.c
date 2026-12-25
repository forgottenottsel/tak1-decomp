#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

/* A value that moves towards a target at a given speed. */
typedef struct {
    u8 pad00[0x1c];
    f32 target;   /* 0x1c */
    f32 current;  /* 0x20 */
    f32 speed;    /* 0x24 */
    u8 pad28[0x51];
    u8 snap;      /* 0x79: jump straight to the target */
} Approach;

static __inline__ s32 is_near_zero(f32 v) {
    f32 mag;
    PS2_FPU_ABS_S(mag, v);
    return mag < 1e-7f;
}

/* Returns the value after dt seconds: one step from current towards target, never past it. */
f32 func_00322790(Approach *a, f32 dt) {
    f32 cur;
    f32 step;
    if (a->snap) {
        return a->target;
    }
    if ((u8)is_near_zero(a->speed)) {
        return a->current;
    }
    cur = a->current;
    step = a->speed * dt;
    if (cur != a->target) {
        if (cur < a->target) {
            cur += step;
            if (cur > a->target) {
                return a->target;
            }
        } else if (cur > a->target) {
            cur -= step;
            if (cur < a->target) {
                cur = a->target;
            }
        }
    }
    return cur;
}
