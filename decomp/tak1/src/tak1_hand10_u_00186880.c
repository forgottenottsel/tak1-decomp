#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct {
    u8 pad000[0x40];
    ps2_u128 position; /* 0x040 */
    u8 pad050[0x270];
    ps2_u128 rotation; /* 0x2c0 */
    u8 pad2d0[0x270];
    ps2_u128 push; /* 0x540 */
    u8 pad550[0x340];
    ps2_u128 perch; /* 0x890 */
    f32 perchYaw; /* 0x8a0 */
} Gremlin_186880;

extern f32 av1_g_0042b840; /* pi */
extern f32 av1_g_0042b844; /* 2 pi */
extern f32 av1_fn_00184770(s32 self);
extern void av1_fn_001847e8(s32 self, s32 state);
extern void av1_fn_003290d8(s32 self, f32 yaw, f32 pitch, f32 roll);

static __inline__ f32 lane_y_186880(ps2_u128 q) { f32 f; PS2_MMI_PROT3W_W1_NV(f, q); return f; }

/* The same angle between -pi and pi; absurdly large ones become 0. */
static __inline__ f32 wrap_angle_186880(f32 angle) {
    if (angle > 1000.0f || angle < -1000.0f) angle = 0.0f;
    while (angle < -av1_g_0042b840) angle += av1_g_0042b844;
    while (angle > av1_g_0042b840) angle -= av1_g_0042b844;
    return angle;
}

static __inline__ ps2_u128 move_towards_186880(ps2_u128 from, ps2_u128 to, f32 part) {
    ps2_u128 way, k;
    PS2_VU0J_V3(sub, xyzw, way, to, from);
    PS2_VU0J_QMTC2(k, part);
    PS2_VU0J_VBC(mul, x, xyzw, way, way, k);
    PS2_VU0J_V3(add, xyzw, from, from, way);
    return from;
}

/* Glides back onto its perch, turning to face the right way; snaps onto it when the time is up. */
void func_00186880(s32 object, f32 seconds) {
    Gremlin_186880 *self = (Gremlin_186880 *)PS2_PTR(object);
    f32 yaw, diff, step;

    if (av1_fn_00184770(object) <= 0.0f) {
        ps2_u128 zero;
        PS2_MMI_ZERO_NV(zero);
        self->push = zero;
        self->position = self->perch;
        av1_fn_001847e8(object, -1);
        return;
    }
    yaw = lane_y_186880(self->rotation);
    /* The game wraps both angles as well, but only uses the wrapped difference. */
    wrap_angle_186880(yaw);
    wrap_angle_186880(self->perchYaw);
    diff = wrap_angle_186880(self->perchYaw - yaw);
    step = av1_g_0042b840 * seconds;
    if (__builtin_fabsf(diff) < step) step = __builtin_fabsf(diff);
    if (diff < 0.0f) step = -step;
    av1_fn_003290d8(object, yaw + step, 0.0f, 0.0f);
    self->position = move_towards_186880(self->position, self->perch, seconds + seconds);
}
