#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

/* An actor takes hold of a path: puts its hands on it and turns to face along it, whichever way is nearer. */

typedef struct { f32 m[3][3]; } __attribute__((aligned(16))) Matrix3;

typedef struct {
    u8 pad000[0x560];
    ps2_u128 from;        /* 0x560 */
    ps2_u128 to;          /* 0x570 */
    u8 pad580[4];
    f32 heading;          /* 0x584 */
    u8 pad588[0x3c];
    u8 is_still : 1;      /* 0x5c4, goes nowhere */
} Path;

typedef struct {
    u8 pad000[0x40];
    ps2_u128 position;    /* 0x040 */
    Matrix3 matrix;       /* 0x050 */
    u8 pad080[0x304];
    f32 heading;          /* 0x384 */
} Actor;

typedef struct {
    s32 actor;            /* 0x00 */
    u8 pad04[4];
    u8 is_done : 1;       /* 0x08 */
    u8 is_forward : 1;
    u8 pad09[3];
    s32 path;             /* 0x0c */
    u8 pad10[0x10];
    ps2_u128 speed;       /* 0x20 */
} CarriedState;

extern "C" {
extern f32 av1_g_0042b840; /* pi */
extern f32 av1_g_0042b844; /* two pi */
extern u8 av1_g_0042ca50[]; /* from the middle of an actor to its hands */
extern s32 av1_fn_001a3bf8(void *path, ps2_u128 point, f32 radius);
extern const void *av1_fn_001a3c68(void *path, ps2_u128 point, f32 radius);
extern s32 av1_fn_002eea88(void *actor, s32 path);
}

static __inline__ f32 lane_x(ps2_u128 v) { f32 f; PS2_MMI_W0_F(f, v); return f; }
static __inline__ f32 lane_y(ps2_u128 v) { f32 f; PS2_MMI_PROT3W_W1_NV(f, v); return f; }
static __inline__ f32 lane_z(ps2_u128 v) { f32 f; PS2_MMI_PEXTUW_Z_W2_NV(f, v); return f; }
static __inline__ ps2_u128 vec_make(f32 x, f32 y, f32 z) {
    ps2_u128 v;
    PS2_MMI_PEXTLW_NV(v, z, x);
    PS2_MMI_PEXTLW_NV(v, y, v);
    return v;
}
static __inline__ ps2_u128 vec_add(ps2_u128 a, ps2_u128 b) { ps2_u128 r; PS2_VU0J_V3(add, xyzw, r, a, b); return r; }

static __inline__ void sine_cosine(f32 angle, f32 *sine, f32 *cosine) {
    PS2_VU0J_MICRO2(*sine, *cosine, 0xd0, angle);
}
static __inline__ void set_rotation_y(Matrix3 *r, f32 angle) {
    f32 s;
    f32 c;
    sine_cosine(angle, &s, &c);
    r->m[0][0] = c;    r->m[0][1] = 0.0f; r->m[0][2] = -s;
    r->m[1][0] = 0.0f; r->m[1][1] = 1.0f; r->m[1][2] = 0.0f;
    r->m[2][0] = s;    r->m[2][1] = 0.0f; r->m[2][2] = c;
}
static __inline__ ps2_u128 rotate(ps2_u128 v, const Matrix3 *by) {
    f32 x = lane_x(v);
    f32 y = lane_y(v);
    f32 z = lane_z(v);
    return vec_make(x * by->m[0][0] + y * by->m[1][0] + z * by->m[2][0],
                    x * by->m[0][1] + y * by->m[1][1] + z * by->m[2][1],
                    x * by->m[0][2] + y * by->m[1][2] + z * by->m[2][2]);
}

/* Angle wrapped to [-pi, pi]; anything absurdly large counts as 0. */
static __inline__ f32 wrap_angle(f32 a) {
    if (a > 1000.0f || a < -1000.0f) a = 0.0f;
    while (a < -av1_g_0042b840) a += av1_g_0042b844;
    while (a > av1_g_0042b840) a -= av1_g_0042b844;
    return a;
}
static __inline__ f32 magnitude(f32 a) { PS2_FPU_ABS_S(a, a); return a; }
static __inline__ f32 angle_between(f32 a, f32 b) { return magnitude(wrap_angle(a - b)); }

#define ACTOR(self) ((Actor *)PS2_PTR((self)->actor))
#define PATH(self) ((Path *)PS2_PTR((self)->path))
static __inline__ u8 is_still(const Path *path) { return path->is_still; }
static __inline__ void set_forward(CarriedState *self, u8 on) { self->is_forward = on; }
#define HANDS (*(const ps2_u128 *)(const void *)av1_g_0042ca50)

static __inline__ ps2_u128 hands_of(const Actor *actor) { return vec_add(rotate(HANDS, &actor->matrix), actor->position); }

extern "C" s32 func_002084D0(CarriedState *self, void *path) {
    f32 heading;
    if (!av1_fn_001a3bf8(path, hands_of(ACTOR(self)), 1.0f)) return 0;
    {
        Actor *actor = ACTOR(self);
        self->path = PS2_ADDR(path);
        actor->position = *(const ps2_u128 *)av1_fn_001a3c68(path, actor->position, 20.0f);
    }
    av1_fn_002eea88(ACTOR(self), self->path);
    heading = PATH(self)->heading;
    set_forward(self, 1);
    if (is_still(PATH(self))) {
        if (angle_between(ACTOR(self)->heading, heading + av1_g_0042b840) < angle_between(ACTOR(self)->heading, heading)) {
            heading = wrap_angle(heading + av1_g_0042b840);
            set_forward(self, 0);
        }
    }
    ACTOR(self)->heading = heading;
    set_rotation_y(&ACTOR(self)->matrix, ACTOR(self)->heading);
    return 1;
}
