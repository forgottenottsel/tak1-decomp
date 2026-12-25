/* 0x1ae280: turns to face the target. */
#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { u8 pad00[0x40]; ps2_u128 position; } Target;
typedef struct {
    u8 pad00[0x10];
    s32 target;        /* 0x10, Target */
    u8 pad14[0x1c];
    ps2_u128 angles;   /* 0x30, degrees */
    ps2_u128 position; /* 0x40 */
} Watcher;

extern void av1_fn_001a91e8(const void *from, f32 *angle, f32 x, f32 z);
extern f32 av1_g_0042b860;  /* radians in a degree */
extern f32 av1_g_0042b864; /* degrees in a radian */
extern f32 av1_gp_0042b840; /* half a turn */
extern f32 av1_gp_0042b844; /* a whole turn */

static __inline__ f32 lane_x(ps2_u128 v) { f32 f; PS2_MMI_W0_F(f, v); return f; }
static __inline__ f32 lane_z(ps2_u128 v) { f32 f; PS2_MMI_PEXTUW_Z_W2_NV(f, v); return f; }
static __inline__ void set_y(ps2_u128 *v, f32 y) {
    ps2_u128 r = *v;
    PS2_VU0J_SETI_K(y, r, y);
    *v = r;
}
static __inline__ f32 degrees(f32 radians) { return radians * av1_g_0042b864; }

/* The same angle within half a turn of 0; 0 for one that is far out. */
static __inline__ f32 wrap(f32 a) {
    if (a > 1000.0f || a < -1000.0f) a = 0.0f;
    while (a < -av1_gp_0042b840) a += av1_gp_0042b844;
    while (a > av1_gp_0042b840) a -= av1_gp_0042b844;
    return a;
}

void func_001AE280(Watcher *self) {
    const Target *target = (const Target *)PS2_PTR(self->target);
    f32 angle;

    av1_fn_001a91e8(&self->position, &angle, lane_x(target->position), lane_z(target->position));
    set_y(&self->angles, degrees(wrap(angle * av1_g_0042b860)));
}
