#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { ps2_u128 rows[4]; } Matrix; /* the last row is the position */

typedef struct {
    s32 pad00[2];
    s32 count; /* 0x08 */
    s32 keys;  /* 0x0c: Matrix[] */
} Track;

extern ps2_u128 av1_gp_0042c540; /* the point handed out */
extern s32 av1_gp_0042c550;      /* it has been set up */

static __inline__ ps2_u128 plus(ps2_u128 a, ps2_u128 b) { ps2_u128 r; PS2_VU0J_V3(add, xyzw, r, a, b); return r; }
static __inline__ ps2_u128 minus(ps2_u128 a, ps2_u128 b) { ps2_u128 r; PS2_VU0J_V3(sub, xyzw, r, a, b); return r; }
static __inline__ ps2_u128 times(ps2_u128 v, f32 by) {
    ps2_u128 k, r;
    PS2_VU0J_QMTC2(k, by);
    PS2_VU0J_VBC(mul, x, xyzw, r, v, k);
    return r;
}
static __inline__ const ps2_u128 *key_position(const Track *track, s32 key) { return &((const Matrix *)PS2_PTR(track->keys))[key].rows[3]; }

/* The point of a track at a time between 0 and 1. */
const ps2_u128 *func_001A4E20(const Track *track, f32 time) {
    s32 key = (s32)((f32)track->count * time);
    f32 rest;
    if (key < 0) {
        key = 0;
        time = 0.0f;
    } else if (key > track->count - 1) {
        key = track->count - 1;
    }
    rest = 0.0f;
    if (key != track->count - 1) {
        rest = time - (f32)key / (f32)track->count;
        rest *= (f32)track->count;
    }
    if (!av1_gp_0042c550) av1_gp_0042c550 = 1;
    if (rest == 0.0f) {
        av1_gp_0042c540 = *key_position(track, key);
    } else {
        ps2_u128 from = *key_position(track, key);
        ps2_u128 to = *key_position(track, key + 1);
        av1_gp_0042c540 = plus(from, times(minus(to, from), rest));
    }
    return &av1_gp_0042c540;
}
