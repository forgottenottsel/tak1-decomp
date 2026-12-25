#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_gp_00421f38; /* Level */
extern s32 av1_g_0042a8fc;  /* Input */
extern f32 av1_g_0042b860;  /* degrees to radians */
extern f32 av1_g_0042b864;  /* radians to degrees */
extern s32 av1_fn_00136bf0(void); /* the Level that is played */
extern s32 av1_fn_00136f00(s32 level);
extern void av1_fn_001a90b8(void *self, const void *target, f32 speed, f32 seconds);
extern void av1_fn_001a91e8(const void *from, f32 *angle, f32 x, f32 z);
extern void av1_fn_001ae588(void *vector);
extern void av1_fn_001b00e0(void *camera, f32 distance);
extern void av1_fn_001b0100(void *camera, f32 seconds, s32 how, const void *place, const void *target);

typedef struct {
    f32 m[4][4];
} Matrix;

typedef struct { ps2_u128 v; } Vector;

typedef struct { f32 sine, cosine; } SineCosine;

typedef struct {
    s16 adjust;          /* 0x00 */
    s16 index;           /* 0x02 */
    s32 call;            /* 0x04 */
} Virtual;

typedef struct {
    u8 pad_00[4];
    s32 kind;            /* 0x04 */
} LevelInfo;

typedef struct {
    u8 pad_000[0x21c];
    s32 info;            /* 0x21c: LevelInfo */
} Level;

/* The state of one controller. */
typedef struct {
    u8 pad_00[0x21];
    u8 looks_around;     /* 0x21 */
    u8 pad_22[0x12];
    f32 turn;            /* 0x34: right stick, -1 to 1 */
    f32 tilt;            /* 0x38 */
    u8 pad_3c[0x30];
    u8 is_connected;     /* 0x6c */
} Pad;

typedef struct {
    u8 pad_00[0x28];
    Virtual pad;         /* 0x28 */
} InputTable;

typedef struct { s32 table; } Input;

typedef struct {
    u8 pad_00[0xc0];
    Virtual is_still;    /* 0xc0 */
} GroundTable;

typedef struct {
    s32 unk_00;
    s32 table;           /* 0x04: GroundTable */
} Ground;

typedef struct {
    u8 pad_000[0x18c];
    s32 rider;           /* 0x18c */
    u8 pad_190[0x188];
    s32 last_kind;       /* 0x318 */
    s32 unk_31c;
    s32 kind;            /* 0x320 */
} Mount;

typedef struct {
    u8 pad_000[0x80];
    Vector velocity;     /* 0x0080 */
    u8 pad_090[0x29c];
    s32 state;           /* 0x032c */
    u8 pad_330[0xf8];
    s32 ground;          /* 0x0428: Ground */
    u8 pad_42c[0x3a1c];
    s32 mount;           /* 0x3e48: Mount */
} Player;

typedef struct {
    u8 pad_000[0x10];
    s32 player;          /* 0x010: Player */
    u32 flags;           /* 0x014 */
    u8 pad_018[0x78];
    Vector offset;       /* 0x090 */
    u8 pad_0a0[0x58];
    s32 mode;            /* 0x0f8 */
    u8 pad_0fc[0x14];
    f32 blocked_for;     /* 0x110 */
    u8 pad_114[0xc];
    f32 pitch;           /* 0x120: radians */
    f32 heading;         /* 0x124: degrees */
    f32 lift;            /* 0x128 */
    u8 pad_12c[0x1c];
    f32 time;            /* 0x148 */
    u8 pad_14c[0xf];
    u8 riding;           /* 0x15b */
    f32 block_limit;     /* 0x15c */
    u8 pad_160[0x1c];
    f32 moved_at;        /* 0x17c */
    u8 pad_180[0x3c];
    s32 tilt_steps;      /* 0x1bc */
    u8 pad_1c0[0xd8];
    s32 blocked;         /* 0x298 */
} Camera;

enum { MOUNT_31 = 31, STATE_3 = 3, STATE_5 = 5, LEVEL_1 = 1, LEVEL_13 = 13, LEVEL_17 = 17 };
enum { MODE_SLOW = 4, MODE_MOVING = 8 };
#define DEAD_ZONE 0.2f
#define TILT_STEPS 20
#define TILT_STEP (DEAD_ZONE * DEAD_ZONE) /* of the stick */
#define MOST_STEPS 25
#define MOST_PITCH 35.0f                  /* degrees */
#define FLAG_FIRST 0x1U
#define FLAGS_TURNS 0xcU
#define FLAG_WATCHED 0x40U
#define FLAG_TURNED 0x200U
#define FLAG_TURN_LEFT 0x2000U
#define FLAG_TURN_RIGHT 0x4000U
#define FLAG_FREE 0x1000000U
#define FLAG_STILL 0x4000000U

static __inline__ f32 lane_x(ps2_u128 v) { f32 f; PS2_MMI_W0_F(f, v); return f; }
static __inline__ f32 vec_x(ps2_u128 v) { f32 f; PS2_MMI_W0_MOVE_NV(f, v); return f; }
static __inline__ f32 vec_y(ps2_u128 v) { f32 f; PS2_MMI_PROT3W_W1_NV(f, v); return f; }
static __inline__ f32 vec_z(ps2_u128 v) { f32 f; PS2_MMI_PEXTUW_Z_W2_NV(f, v); return f; }

static __inline__ void sine_cosine(f32 angle, f32 *sine, f32 *cosine) {
    SineCosine r;
    PS2_VU0J_MICRO2(r.sine, r.cosine, 0xd0, angle);
    *sine = r.sine;
    *cosine = r.cosine;
}

/* a * b */
static __inline__ void multiply(Matrix *r, const Matrix *a, const Matrix *b) {
    const ps2_u128 *p = (const ps2_u128 *)(const void *)a;
    const ps2_u128 *q = (const ps2_u128 *)(const void *)b;
    ps2_u128 *out = (ps2_u128 *)(void *)r;
    ps2_u128 a0 = p[0], a1 = p[1], a2 = p[2], a3 = p[3];
    ps2_u128 b0 = q[0], b1 = q[1], b2 = q[2], b3 = q[3];
    PS2_VU0J_MATMUL_ROW_IP_V(a0, b0, b1, b2, b3);
    PS2_VU0J_MATMUL_ROW_IP_V(a1, b0, b1, b2, b3);
    PS2_VU0J_MATMUL_ROW_IP_V(a2, b0, b1, b2, b3);
    PS2_VU0J_MATMUL_ROW_IP_V(a3, b0, b1, b2, b3);
    out[0] = a0;
    out[1] = a1;
    out[2] = a2;
    out[3] = a3;
}

static __inline__ void set_rotation_x(Matrix *r, f32 angle) {
    f32 s;
    f32 c;
    sine_cosine(angle, &s, &c);
    r->m[0][0] = 1.0f; r->m[0][1] = 0.0f; r->m[0][2] = 0.0f; r->m[0][3] = 0.0f;
    r->m[1][0] = 0.0f; r->m[1][1] = c;    r->m[1][2] = s;    r->m[1][3] = 0.0f;
    r->m[2][0] = 0.0f; r->m[2][1] = -s;   r->m[2][2] = c;    r->m[2][3] = 0.0f;
    r->m[3][0] = 0.0f; r->m[3][1] = 0.0f; r->m[3][2] = 0.0f; r->m[3][3] = 1.0f;
}

static __inline__ void set_rotation_y(Matrix *r, f32 angle) {
    f32 s;
    f32 c;
    sine_cosine(angle, &s, &c);
    r->m[0][0] = c;    r->m[0][1] = 0.0f; r->m[0][2] = -s;   r->m[0][3] = 0.0f;
    r->m[1][0] = 0.0f; r->m[1][1] = 1.0f; r->m[1][2] = 0.0f; r->m[1][3] = 0.0f;
    r->m[2][0] = s;    r->m[2][1] = 0.0f; r->m[2][2] = c;    r->m[2][3] = 0.0f;
    r->m[3][0] = 0.0f; r->m[3][1] = 0.0f; r->m[3][2] = 0.0f; r->m[3][3] = 1.0f;
}

static __inline__ void set_rotation_z(Matrix *r, f32 angle) {
    f32 s;
    f32 c;
    sine_cosine(angle, &s, &c);
    r->m[0][0] = c;    r->m[0][1] = s;    r->m[0][2] = 0.0f; r->m[0][3] = 0.0f;
    r->m[1][0] = -s;   r->m[1][1] = c;    r->m[1][2] = 0.0f; r->m[1][3] = 0.0f;
    r->m[2][0] = 0.0f; r->m[2][1] = 0.0f; r->m[2][2] = 1.0f; r->m[2][3] = 0.0f;
    r->m[3][0] = 0.0f; r->m[3][1] = 0.0f; r->m[3][2] = 0.0f; r->m[3][3] = 1.0f;
}

/* Rotation about z, then x, then y. */
static __inline__ void set_rotation(Matrix *r, const Vector *angles) {
    Matrix x, y, z, tilt;
    set_rotation_x(&x, vec_x(angles->v));
    set_rotation_y(&y, vec_y(angles->v));
    set_rotation_z(&z, vec_z(angles->v));
    multiply(&tilt, &x, &z);
    multiply(r, &y, &tilt);
}

static __inline__ ps2_u128 vec_add(ps2_u128 a, ps2_u128 b) {
    ps2_u128 r;
    PS2_VU0J_V3(add, xyzw, r, a, b);
    return r;
}

/* The way from a to b. */
static __inline__ ps2_u128 vec_from(ps2_u128 a, ps2_u128 b) {
    ps2_u128 r;
    PS2_VU0J_V3(sub, xyzw, r, b, a);
    return r;
}

static __inline__ ps2_u128 transform(const Matrix *m, ps2_u128 v) {
    const ps2_u128 *q = (const ps2_u128 *)(const void *)m;
    ps2_u128 r;
    PS2_VU0J_MATMUL_POINT_H(r, v, q[0], q[1], q[2], q[3]);
    return r;
}

static __inline__ Player *player_of(const Camera *self) { return (Player *)PS2_PTR(self->player); }
static __inline__ s32 level_kind(s32 level) { return ((const LevelInfo *)PS2_PTR(((const Level *)PS2_PTR(level))->info))->kind; }
static __inline__ f32 radians(f32 degrees) { return degrees * av1_g_0042b860; }
static __inline__ s32 whole(s32 a) { s32 r; PS2_MMI_PABSW_S32(r, a); return r; }
static __inline__ f32 absolute(f32 a) { f32 r; PS2_FPU_ABS_S(r, a); return r; }

static __inline__ ps2_bool8 is_31(s32 kind) { return kind == MOUNT_31; }
/* Whether the player rides something that has its own camera. */
static __inline__ ps2_bool8 is_mounted(const Mount *mount) { return is_31(mount->last_kind) || is_31(mount->kind) || mount->rider != 0; }
static __inline__ ps2_bool8 vec_is_set(ps2_u128 v) { return lane_x(v) != 0.0f || vec_y(v) != 0.0f || vec_z(v) != 0.0f; }
static __inline__ ps2_bool8 is_not_first(const Camera *self) { return (self->flags & FLAG_FIRST) == 0; }
static __inline__ void vec_set(Vector *v, f32 x, f32 y, f32 z) {
    ps2_u128 r = v->v;
    PS2_VU0J_SETI_K(x, r, x);
    PS2_VU0J_SETI_K(y, r, y);
    PS2_VU0J_SETI_K(z, r, z);
    v->v = r;
}
static __inline__ ps2_u128 vec_zero(void) { ps2_u128 v; PS2_MMI_ZERO_NV(v); return v; }

static __inline__ const Pad *input_pad(s32 input, s32 number) {
    const Virtual *v = &((const InputTable *)PS2_PTR(((const Input *)PS2_PTR(input))->table))->pad;
    return (const Pad *)PS2_PTR(PS2_CALLFN(s32, (s32, s32), v->call)(input + v->adjust, number));
}
static __inline__ s32 ground_is_still(s32 ground) {
    const Virtual *v = &((const GroundTable *)PS2_PTR(((const Ground *)PS2_PTR(ground))->table))->is_still;
    return PS2_CALLFN(s32, (s32), v->call)(ground + v->adjust);
}

/* Whether the player moves over the ground, or the camera is being turned. */
static __inline__ ps2_bool8 moves(const Camera *self, ps2_u128 v) { return lane_x(v) != 0.0f || vec_z(v) != 0.0f || (self->flags & FLAGS_TURNS) != 0; }

/* Turns and tilts the camera around the player with the right stick. The tilt goes in steps: the stick asks for one, and
 * `pitch` follows it. */
void func_001ACEC8(Camera *self, const Vector *target, f32 seconds, const Vector *place) {
    Matrix turned;
    Vector velocity;
    Vector arm;
    f32 slope;
    Vector angles;
    const Pad *pad;
    f32 turn, tilt, speed, part, rate, size;
    s32 steps, now, change, off, still;
#if !defined(__mips__)
    /* The first change of `angles` keeps the lanes it does not set. */
    angles.v = vec_zero();
#endif
    self->offset.v = vec_zero();
    self->flags &= ~FLAG_TURNED;
    if (is_mounted((const Mount *)PS2_PTR(player_of(self)->mount))) return;
    if (player_of(self)->state == STATE_5) return;
    if (level_kind(av1_gp_00421f38) != LEVEL_1 && !av1_fn_00136f00(av1_fn_00136bf0())) return;
    if (self->riding) return;
    pad = input_pad(av1_g_0042a8fc, 0);
    turn = pad->is_connected ? pad->turn : 0.0f;
    tilt = pad->is_connected ? pad->tilt : 0.0f;
    speed = 100.0f;
    if (self->mode & MODE_SLOW) speed = 90.0f;
    still = 1;
    velocity = player_of(self)->velocity;
    av1_fn_001ae588(&velocity);
    if (vec_is_set(velocity.v)) still = 0;
    if (ground_is_still(player_of(self)->ground)) still = 1;
    if (self->time - self->moved_at > 1.0f) still = 0;
    if (!still) tilt = 0.0f;
    part = absolute(turn * turn * turn);
    if (part > 1.0f) part = 1.0f;
    rate = speed * part;
    if (turn < -0.3f || (self->flags & FLAG_TURN_LEFT)) {
        av1_fn_001a90b8(self, target, -rate, seconds);
    } else if (turn > 0.3f || (self->flags & FLAG_TURN_RIGHT)) {
        av1_fn_001a90b8(self, target, rate, seconds);
    } else {
        s32 kind = level_kind(av1_fn_00136bf0());
        if (kind != LEVEL_13 && kind != LEVEL_17) {
            if (moves(self, velocity.v)) av1_fn_001a90b8(self, target, 0.0f, seconds);
        }
    }

    vec_set(&angles, 0.0f, radians(self->heading), 0.0f);
    arm.v = vec_from(target->v, place->v);
    set_rotation(&turned, &angles);
    arm.v = transform(&turned, arm.v);
    PS2_VU0J_SETI_K(x, angles.v, 0.0f);
    av1_fn_001a91e8(&arm, &slope, 0.0f, 0.0f);
    slope = radians(slope);
    PS2_VU0J_SETI_K(y, angles.v, -slope);
    PS2_VU0J_SETI_K(z, angles.v, 0.0f);
    set_rotation(&turned, &angles);
    arm.v = transform(&turned, arm.v);

    size = absolute(tilt);
    steps = 0;
    if (!(size < DEAD_ZONE)) {
        for (steps = 0; steps <= TILT_STEPS; steps++) {
            if (size < steps * TILT_STEP + DEAD_ZONE) break;
        }
    }
    if (steps >= 19) steps = MOST_STEPS;
    if (tilt < 0.0f) steps = -steps;
    for (now = 0; now <= TILT_STEPS; now++) {
        if (absolute(self->pitch) * av1_g_0042b864 < now * (MOST_PITCH / TILT_STEPS)) break;
    }
    if (self->pitch < 0.0f) now = -now;
    self->tilt_steps = steps;
    change = steps - now;
    off = whole(change);
    if (off >= 2) {
        if (size > DEAD_ZONE) {
            self->flags |= FLAG_TURNED;
            self->pitch += seconds * (change * 0.07f);
        } else {
            f32 step = seconds * (off * 0.07f);
            if (absolute(self->pitch) < step) self->pitch = 0.0f;
            else if (self->pitch > 0.0f) self->pitch -= step;
            else if (self->pitch < 0.0f) self->pitch += step;
        }
    }
    if (self->pitch > radians(MOST_PITCH)) self->pitch = radians(MOST_PITCH);
    if (self->pitch < 0.0f) {
        if (self->pitch < radians(-MOST_PITCH)) self->pitch = radians(-MOST_PITCH);
        self->lift = self->pitch / radians(-60.0f) * 1.5f;
    }

    vec_set(&angles, self->pitch, 0.0f, 0.0f);
    set_rotation(&turned, &angles);
    arm.v = transform(&turned, arm.v);
    vec_set(&angles, 0.0f, slope, 0.0f);
    set_rotation(&turned, &angles);
    arm.v = transform(&turned, arm.v);
    arm.v = vec_add(arm.v, target->v);
    self->offset.v = vec_from(place->v, arm.v);

    if (!(self->flags & FLAG_STILL)) self->flags &= ~FLAG_FREE;
    if ((self->mode & MODE_MOVING) && player_of(self)->state != STATE_3) self->flags &= ~FLAG_STILL;
    if (!(self->flags & FLAG_TURNED)) {
        if (pad->looks_around || (self->flags & FLAG_STILL)) {
            self->flags |= FLAG_STILL | FLAG_FREE;
            if (is_not_first(self)) av1_fn_001b00e0(self, 10.0f);
        }
    } else if (is_not_first(self)) {
        av1_fn_001b00e0(self, 10.0f);
    }
    if ((self->flags & FLAG_WATCHED) && whole(steps) < MOST_STEPS) {
        if ((self->flags & (FLAG_FREE | FLAG_TURNED)) || self->blocked) {
            av1_fn_001b0100(self, seconds, 1, place, target);
        } else if (self->blocked_for > self->block_limit) {
            av1_fn_001b0100(self, seconds, 0, place, target);
        }
    } else if (self->blocked_for > self->block_limit) {
        av1_fn_001b0100(self, seconds, 0, place, target);
    }
}
