#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_fn_001b46e8(s32 self, f32 *speed, f32 *angle);
extern void av1_fn_001e72b8(s32 mover);

#define W_1b3f08(p, o) (*(s32 *)PS2_PTR((p) + (o)))
#define F_1b3f08(p, o) (*(f32 *)PS2_PTR((p) + (o)))

static __inline__ void go_1b3f08(s32 m, f32 rate, f32 max) {
    F_1b3f08(m, 0xfcc) = max;
    F_1b3f08(m, 0xfc8) = rate;
    W_1b3f08(m, 0xfd0) = 0;
    W_1b3f08(m, 0xfc4) = 1;
}

static __inline__ void steer_1b3f08(s32 m, f32 angle, f32 speed) {
    W_1b3f08(m, 0xfd4) = 1;
    F_1b3f08(m, 0xfd8) = angle;
    F_1b3f08(m, 0xfdc) = speed;
}

static __inline__ void coast_1b3f08(s32 m) {
    W_1b3f08(m, 0xfc4) = 3;
    W_1b3f08(m, 0xfd0) = 0;
}

static __inline__ void center_1b3f08(s32 m) {
    W_1b3f08(m, 0xfd4) = 0;
    W_1b3f08(m, 0xfd8) = 0;
}

/* Passes the stick input on to the mover, or tells it to coast when there is none. */
void func_001B3F08(s32 self) {
    f32 speed;
    f32 angle;

    if (av1_fn_001b46e8(self, &speed, &angle) != 0) {
        go_1b3f08(W_1b3f08(self, 0x9c), 1.0f, F_1b3f08(self, 0x114));
        steer_1b3f08(W_1b3f08(self, 0x9c), angle, speed);
    } else {
        coast_1b3f08(W_1b3f08(self, 0x9c));
        center_1b3f08(W_1b3f08(self, 0x9c));
    }
    av1_fn_001e72b8(W_1b3f08(self, 0x9c));
}
