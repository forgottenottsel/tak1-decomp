#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern void av1_fn_00207090(s32 body);

#define W_1d73e8(p, o) (*(s32 *)PS2_PTR((p) + (o)))
#define F_1d73e8(p, o) (*(f32 *)PS2_PTR((p) + (o)))

/* The body's vertical (+0x2b8) and forward (+0x2b0) force pairs: coefficient and limit. */
static __inline__ void set_vertical_1d73e8(s32 body, f32 coeff, f32 limit) {
    F_1d73e8(body, 0x2b8) = coeff;
    F_1d73e8(body, 0x2bc) = limit;
}
static __inline__ void set_forward_1d73e8(s32 body, f32 coeff, f32 limit) {
    F_1d73e8(body, 0x2b0) = coeff;
    F_1d73e8(body, 0x2b4) = limit;
}

/* Sets a body's lift and drag coefficients from cubic curves of its angle of attack, below and above the stall angle. */
void func_001D73E8(s32 self) {
    f32 ctl[8];
    f32 angle = F_1d73e8(W_1d73e8(self, 0x9c), 0x284);
    f32 mag;
    f32 lift;
    f32 low;
    f32 k;
    s32 neg;
    s32 src;

    if (0.0f <= angle) {
        mag = angle;
        neg = 0;
    } else {
        mag = -angle;
        neg = 1;
    }
    src = W_1d73e8(W_1d73e8(self, 0), 0x420);
    PS2_CALLFN(void, (s32, f32 *), W_1d73e8(W_1d73e8(src, 4), 0x14))(src + *(s16 *)PS2_PTR(W_1d73e8(src, 4) + 0x10), ctl);
    k = F_1d73e8(self, 0xdc);
    lift = (F_1d73e8(self, 0x12c) * mag + F_1d73e8(self, 0x130)) * mag * mag + F_1d73e8(self, 0x134);
    lift = ctl[0] * lift - (1.0f - ctl[0]) * F_1d73e8(W_1d73e8(self, 0), 0x320) * k;
    low = F_1d73e8(self, 0x14c) * ctl[1] + F_1d73e8(self, 0xec);
    if (lift < low) lift = low;
    set_vertical_1d73e8(W_1d73e8(self, 0x9c), lift, k);
    if (angle <= F_1d73e8(self, 0x100)) {
        f32 drag = F_1d73e8(self, 0x138) * mag * angle + F_1d73e8(self, 0x154);
        set_forward_1d73e8(W_1d73e8(self, 0x9c), drag, F_1d73e8(self, 0xe4));
    } else {
        f32 drag = ((F_1d73e8(self, 0x13c) * mag + F_1d73e8(self, 0x140)) * mag + F_1d73e8(self, 0x144)) * mag
            + F_1d73e8(self, 0x148) + F_1d73e8(self, 0x154);
        if (neg) drag = -drag;
        set_forward_1d73e8(W_1d73e8(self, 0x9c), drag, F_1d73e8(self, 0xe4));
    }
    av1_fn_00207090(W_1d73e8(self, 0x9c));
}
