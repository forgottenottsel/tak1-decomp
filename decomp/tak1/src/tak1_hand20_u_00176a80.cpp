#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef union { ps2_u128 q; f32 f[4]; } Vector;
typedef struct { f32 m[9]; } Matrix3;
typedef struct { u8 pad00[0x104]; s32 flags; } Body;

/* A character, as far as it is used here. */
typedef struct {
    u8 pad00[0x40];
    Vector position;      /* 0x40 */
    Matrix3 turn;         /* 0x50 */
    u8 pad74[0xc];
    Vector velocity;    /* 0x80 */
    u8 pad90[0x14];
    s32 body;             /* 0xa4 */
    u8 pada8[0x158];
    u8 receiver[0x1f0];   /* 0x200: gets the messages */
    Vector landing;       /* 0x3f0 */
    f32 height_limit;     /* 0x400 */
    u8 pad404[0x164];
    u8 held;              /* 0x568 */
    u8 pad569[0x1f];
    f32 gravity;          /* 0x588 */
    u8 pad58c[4];
    u8 path[0x10];        /* 0x590 */
} Actor;

typedef struct { u8 pad00[0xc8]; s32 self; } Vm;

extern "C" {
extern ps2_u128 av1_gp_0042c4a0; /* where the hand is, seen from the orangutan */
}

extern "C" {
extern s32 av1_gp_0042c4b0;      /* set once the vector above is filled in */
extern const f32 av1_g_0042b840;       /* pi */
extern const f32 av1_g_0042b848;       /* half pi */
extern const f32 av1_g_00424034[]; /* a very high number */
extern const char av1_g_00423bf0[]; /* "pOrangutan" */
extern const char av1_g_00424028[]; /* "pBananaTree" */
extern const char av1_g_003f9500[]; /* "fMoverLaunchYVel" */
extern u8 av1_g_004442a8[]; /* message queue */
extern void av1_fn_003284a0(void *self, f32 yaw);
extern void av1_fn_00328af8(void *self, f32 a, f32 b, f32 c);
extern void av1_fn_00329d08(void *self, f32 yaw, f32 speed, f32 delay);
extern s32 av1_fn_002be530(s32 params, s32 kind, const char *name);
extern f32 av1_fn_002be570(s32 params, s32 kind, const char *name);
extern s32 av1_fn_002d15b8(void *path, ps2_u128 from, ps2_u128 to, f32 gravity, void *velocity, s32 a4, s32 a5);
extern s32 av1_fn_0030e338(void *self, const void *target, f32 speed);
extern void av1_fn_002eff58(void *self);
extern void av1_fn_002c3920(void *queue, u32 message, void *data, s32 sender, void *target);
}

#define ACTOR(address) ((Actor *)PS2_PTR(address))
#define BODY(actor) ((Body *)PS2_PTR((actor)->body))

static __inline__ ps2_u128 vec3(f32 x, f32 y, f32 z) {
    ps2_u128 v;
    PS2_MMI_PEXTLW_NV(v, z, x);
    PS2_MMI_PEXTLW_NV(v, y, v);
    return v;
}
static __inline__ f32 lane_x(ps2_u128 v) { f32 f; PS2_MMI_W0_F(f, v); return f; }
static __inline__ f32 lane_y(ps2_u128 v) { f32 f; PS2_MMI_PROT3W_W1_NV(f, v); return f; }
static __inline__ f32 lane_z(ps2_u128 v) { f32 f; PS2_MMI_PEXTUW_Z_W2_NV(f, v); return f; }
static __inline__ ps2_u128 vec_add(ps2_u128 a, ps2_u128 b) { ps2_u128 r; PS2_VU0J_V3(add, xyzw, r, a, b); return r; }
static __inline__ ps2_u128 rotate(const Matrix3 *m, ps2_u128 v) {
    f32 x = lane_x(v);
    f32 y = lane_y(v);
    f32 z = lane_z(v);
    return vec3(x * m->m[0] + y * m->m[3] + z * m->m[6], x * m->m[1] + y * m->m[4] + z * m->m[7],
                x * m->m[2] + y * m->m[5] + z * m->m[8]);
}
/* An amount plus the vector's y. */
static __inline__ f32 plus_y(f32 amount, ps2_u128 v) {
    ps2_u128 k;
    f32 f;
    PS2_VU0J_QMTC2(k, amount);
    PS2_VU0J_VBC(add, y, x, k, k, v);
    PS2_VU0J_QMFC2(f, k);
    return f;
}
static __inline__ f32 smaller(f32 a, f32 b) { f32 r; PS2_FPU_MIN_S(r, a, b); return r; }
static __inline__ ps2_u128 hand_offset(void) {
    if (av1_gp_0042c4b0 == 0) {
        av1_gp_0042c4a0 = vec3(0.2506f, 6.4291f, 0.6311f);
        av1_gp_0042c4b0 = 1;
    }
    return av1_gp_0042c4a0;
}

static __inline__ void let_go(Actor *actor) {
    Body *body = BODY(actor);
    actor->held = 0;
    body->flags &= ~0x1000000;
}

/* Script call: the banana leaves the orangutan's hand and jumps to its place at the banana tree. */
extern "C" void func_00176A80(Vm *vm) {
    Vector landing;
    Actor *self = ACTOR(vm->self);
    Actor *tree;
    f32 speed;
    s32 done;

    self->position.q = vec_add(self->position.q, rotate(&self->turn, hand_offset()));
    let_go(self);
    av1_fn_003284a0(self, av1_g_0042b840);
    av1_fn_00328af8(self, 0.0f, 0.5f, 0.0f);
    av1_fn_00329d08(self, av1_g_0042b848, 0.5f, 0.0f);
    tree = ACTOR(av1_fn_002be530(ACTOR(av1_fn_002be530(PS2_ADDR(vm), 3, av1_g_00423bf0))->body, 3, av1_g_00424028));
    landing = tree->landing;
    speed = av1_fn_002be570(tree->body, 3, av1_g_003f9500);
    if (speed < -100.0f) {
        s32 reached;
        self->velocity.q = vec3(23.0f, 0.0f, 0.0f);
        reached = av1_fn_002d15b8(self->path, self->position.q, landing.q, self->gravity, &self->velocity, 1, 0);
        speed = av1_g_00424034[0];
        if (reached) speed = plus_y(1.0f, self->velocity.q);
        speed = smaller(speed, tree->height_limit);
    }
    done = av1_fn_0030e338(self, &landing, speed);
    if (!done) {
        s32 tries;
        for (tries = 0; tries < 5 && !done; tries++) {
            speed += 1.0f;
            done = av1_fn_0030e338(self, &landing, speed);
        }
    }
    av1_fn_002eff58(self);
    BODY(self)->flags |= 0x4000;
    av1_fn_002c3920(av1_g_004442a8, 0x2003c, 0, 0, self != 0 ? self->receiver : 0);
    av1_fn_002c3920(av1_g_004442a8, 0x8003c, self, PS2_ADDR(tree), 0);
}
