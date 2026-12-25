#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { f32 sine, cosine; } SinCos;
/* Three axes, one after the other. */
typedef struct { f32 m[3][3]; } Rotation;
typedef struct {
    u8 pad000[0x40];
    ps2_u128 angles;     /* 0x040 */
    Rotation rotation;   /* 0x050 */
    u8 pad074[0xc];
    ps2_u128 velocity;   /* 0x080 */
    ps2_u128 spin;       /* 0x090 */
    u8 pad0a0[0x2e4];
    f32 heading;         /* 0x384 */
} Actor;
typedef struct {
    s32 actor;           /* 0x0000: Actor */
    u8 pad0004[0x133c];
    s32 unk1340;
} Board;

#define ACTOR(self) ((Actor *)PS2_PTR((self)->actor))

static __inline__ f32 lane_x(ps2_u128 v) { f32 f; PS2_MMI_W0_MOVE_NV(f, v); return f; }
static __inline__ f32 lane_y(ps2_u128 v) { f32 f; PS2_MMI_PROT3W_W1_NV(f, v); return f; }
static __inline__ f32 lane_z(ps2_u128 v) { f32 f; PS2_MMI_PEXTUW_Z_W2_NV(f, v); return f; }

static __inline__ void sine_cosine(f32 angle, f32 *sine, f32 *cosine) {
    SinCos r;
    PS2_VU0J_MICRO2(r.sine, r.cosine, 0xd0, angle);
    *sine = r.sine;
    *cosine = r.cosine;
}

/* The rotation about x, then y, then z. */
static __inline__ void rotation_set(Rotation *to, f32 x, f32 y, f32 z) {
    f32 sx, cx, sy, cy, sz, cz;
    sine_cosine(x, &sx, &cx);
    sine_cosine(y, &sy, &cy);
    sine_cosine(z, &sz, &cz);
    to->m[0][0] = cy * cz;
    to->m[0][1] = sz;
    to->m[0][2] = -sy * cz;
    to->m[1][0] = -cx * cy * sz + sx * sy;
    to->m[1][1] = cx * cz;
    to->m[1][2] = cx * sy * sz + sx * cy;
    to->m[2][0] = sx * cy * sz + cx * sy;
    to->m[2][1] = -sx * cz;
    to->m[2][2] = -sx * sy * sz + cx * cy;
}
static __inline__ void rotation_set_angles(Rotation *to, ps2_u128 angles) { rotation_set(to, lane_x(angles), lane_y(angles), lane_z(angles)); }

/* Puts the board level and at rest. */
void func_001C94E0(Board *self) {
    ps2_u128 zero;
    PS2_MMI_ZERO_NV(zero);
    ACTOR(self)->angles = zero;
    rotation_set_angles(&ACTOR(self)->rotation, ACTOR(self)->angles);
    ACTOR(self)->velocity = zero;
    ACTOR(self)->spin = zero;
    ACTOR(self)->heading = 0.0f;
    self->unk1340 = 0;
}
