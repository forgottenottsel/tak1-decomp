#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct {
    f32 m[9];
} Mat3;

typedef struct {
    s16 offset;
    s16 pad;
    s32 call;
} Virtual;

typedef struct {
    u8 pad_00[0xa8];
    Virtual moved;       /* 0xa8 */
} ActorTable;

typedef struct {
    u8 pad_000[0x30];
    s32 table;           /* 0x030: ActorTable */
    u8 pad_034[0xc];
    ps2_u128 position;   /* 0x040 */
    Mat3 rotation;       /* 0x050 */
    u8 pad_074[0x2ec];
    ps2_u128 pivot;      /* 0x360 */
    ps2_u128 arm;        /* 0x370: from the actor to the pivot */
    u8 pad_380[4];
    f32 heading;         /* 0x384 */
} Actor;

typedef struct {
    s32 actor;           /* 0x000: Actor */
    u8 pad_004[0x54c];
    f32 tilt;            /* 0x550 */
} State;

#define ACTOR(state) ((Actor *)PS2_PTR((state)->actor))

typedef struct { f32 sine, cosine; } SineCosine;

/* VU0 micro program at 0xd0: sine in vf2.x and cosine in vf3.x of the angle in vf1.x. */
static __inline__ void sine_cosine(f32 angle, f32 *s, f32 *c) {
    SineCosine r;
    PS2_VU0J_MICRO2(r.sine, r.cosine, 0xd0, angle);
    *s = r.sine;
    *c = r.cosine;
}

static __inline__ void rotation_x(Mat3 *r, f32 angle) {
    f32 s;
    f32 c;
    sine_cosine(angle, &s, &c);
    r->m[0] = 1.0f; r->m[1] = 0.0f; r->m[2] = 0.0f;
    r->m[3] = 0.0f; r->m[4] = c; r->m[5] = s;
    r->m[6] = 0.0f; r->m[7] = -s; r->m[8] = c;
}

static __inline__ const Mat3 *rotation_y(Mat3 *r, f32 angle) {
    f32 s;
    f32 c;
    sine_cosine(angle, &s, &c);
    r->m[0] = c; r->m[1] = 0.0f; r->m[2] = -s;
    r->m[3] = 0.0f; r->m[4] = 1.0f; r->m[5] = 0.0f;
    r->m[6] = s; r->m[7] = 0.0f; r->m[8] = c;
    return r;
}

/* a = a * b; the first element leaves out a[1] * b[3], which is 0 for a turn about y */
static __inline__ void multiply(Mat3 *a, const Mat3 *b) {
    Mat3 r;
    r.m[0] = a->m[0] * b->m[0] + a->m[2] * b->m[6];
    r.m[1] = a->m[0] * b->m[1] + a->m[1] * b->m[4] + a->m[2] * b->m[7];
    r.m[2] = a->m[0] * b->m[2] + a->m[1] * b->m[5] + a->m[2] * b->m[8];
    r.m[3] = a->m[3] * b->m[0] + a->m[4] * b->m[3] + a->m[5] * b->m[6];
    r.m[4] = a->m[3] * b->m[1] + a->m[4] * b->m[4] + a->m[5] * b->m[7];
    r.m[5] = a->m[3] * b->m[2] + a->m[4] * b->m[5] + a->m[5] * b->m[8];
    r.m[6] = a->m[6] * b->m[0] + a->m[7] * b->m[3] + a->m[8] * b->m[6];
    r.m[7] = a->m[6] * b->m[1] + a->m[7] * b->m[4] + a->m[8] * b->m[7];
    r.m[8] = a->m[6] * b->m[2] + a->m[7] * b->m[5] + a->m[8] * b->m[8];
    a->m[0] = r.m[0]; a->m[1] = r.m[1]; a->m[2] = r.m[2];
    a->m[3] = r.m[3]; a->m[4] = r.m[4]; a->m[5] = r.m[5];
    a->m[6] = r.m[6]; a->m[7] = r.m[7]; a->m[8] = r.m[8];
}

static __inline__ void rotate_y(Mat3 *a, f32 angle) {
    Mat3 turn;
    multiply(a, rotation_y(&turn, angle));
}

static __inline__ ps2_u128 vec3(f32 x, f32 y, f32 z) {
    ps2_u128 v;
    PS2_MMI_PEXTLW_NV(v, z, x);
    PS2_MMI_PEXTLW_NV(v, y, v);
    return v;
}

/* v * m */
static __inline__ ps2_u128 rotate(ps2_u128 v, const Mat3 *m) {
    f32 x, y, z;
    PS2_MMI_W0_F(x, v);
    PS2_MMI_PROT3W_W1_NV(y, v);
    PS2_MMI_PEXTUW_Z_W2_NV(z, v);
    return vec3(x * m->m[0] + y * m->m[3] + z * m->m[6], x * m->m[1] + y * m->m[4] + z * m->m[7],
                x * m->m[2] + y * m->m[5] + z * m->m[8]);
}
static __inline__ ps2_u128 subtract(ps2_u128 a, ps2_u128 b) {
    ps2_u128 r;
    PS2_VU0J_V3(sub, xyzw, r, a, b);
    return r;
}

static __inline__ void actor_moved(Actor *actor) {
    const Virtual *v = &((const ActorTable *)PS2_PTR(actor->table))->moved;
    PS2_CALLFN(void, (s32), v->call)(PS2_ADDR(actor) + v->offset);
}

/* Tilts the actor about its pivot, which keeps its place. */
void func_002003A0(State *self, f32 tilt) {
    Actor *actor;
    self->tilt = tilt;
    rotation_x(&ACTOR(self)->rotation, tilt);
    rotate_y(&ACTOR(self)->rotation, ACTOR(self)->heading);
    actor = ACTOR(self);
    actor->position = subtract(actor->pivot, rotate(actor->arm, &actor->rotation));
    actor_moved(ACTOR(self));
}
