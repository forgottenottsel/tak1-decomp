/* Built with -fno-regmove, judged from the code: retail copies the place of the feet before its height is set, as 0x1f58c8 does with its speed.
 * It matches only with that flag. The nearest functions known to break under it, 0x1f40b0 and 0x203a00, lie outside this file. */
#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

struct Mat3 { f32 m[9]; };
struct Method { s16 adjust, pad; s32 function; };
struct ActorClass { Method methods[19]; };
struct ShapeClass { Method methods[3]; };
struct MoverClass { Method methods[4]; };

struct Shape { u8 pad_00[4]; s32 class_; };
/* What is moved. */
struct Actor {
    u8 pad_000[0x30];
    s32 class_;         /* 0x030 */
    u8 pad_034[0x0c];
    ps2_u128 position;  /* 0x040 */
    Mat3 turn;          /* 0x050 */
    u8 pad_074[0x0c];
    ps2_u128 speed;     /* 0x080 */
    ps2_u128 spin;      /* 0x090 */
    u8 pad_0a0[0x2c0];
    ps2_u128 middle;    /* 0x360 */
    ps2_u128 to_middle; /* 0x370: from the position to the middle, before turning */
    u8 pad_380[4];
    f32 angle;          /* 0x384 */
    u8 pad_388[0x7c];
    s32 shape;          /* 0x404 */
};
struct Settings { u8 pad_00[8]; f32 below; };
/* One of the ways to move an actor. */
struct Mover { s32 mode; s32 class_; };
struct Control {
    s32 actor;          /* 0x000 */
    u8 pad_004[4];
    s32 settings;       /* 0x008 */
    u8 pad_00c[0x54];
    s32 mover;          /* 0x060 */
    u8 pad_064[0x19c];
    Mover standing;     /* 0x200 */
    u8 pad_208[0x37f];
    u8 is_moving;       /* 0x587 */
    u8 pad_588[0x28];
    ps2_u128 feet;      /* 0x5b0 */
    f32 height;         /* 0x5c0 */
};
#define ACTOR(self) ((Actor *)PS2_PTR((self)->actor))

extern "C" {
extern f32 av1_g_0042b840; /* pi */
extern f32 av1_g_0042b844; /* 2 pi */
}

static __inline__ f32 wrap_angle(f32 angle) {
    if (angle > 1000.0f || angle < -1000.0f) angle = 0.0f;
    while (angle < -av1_g_0042b840) angle += av1_g_0042b844;
    while (angle > av1_g_0042b840) angle -= av1_g_0042b844;
    return angle;
}

/* VU0 micro program at 0xd0: sine in vf2.x and cosine in vf3.x of the angle in vf1.x. */
struct SineCosine {
    f32 sine, cosine;
    SineCosine(f32 angle) {
        f32 s, c;
        PS2_VU0J_MICRO2(s, c, 0xd0, angle);
        sine = s;
        cosine = c;
    }
};
static __inline__ void rotation_y(Mat3 *r, f32 angle) {
    SineCosine of(angle);
    f32 s = of.sine;
    f32 c = of.cosine;
    r->m[0] = c; r->m[1] = 0.0f; r->m[2] = -s;
    r->m[3] = 0.0f; r->m[4] = 1.0f; r->m[5] = 0.0f;
    r->m[6] = s; r->m[7] = 0.0f; r->m[8] = c;
}
static __inline__ ps2_u128 vec3(f32 x, f32 y, f32 z) {
    ps2_u128 v;
    PS2_MMI_PEXTLW_NV(v, z, x);
    PS2_MMI_PEXTLW_NV(v, y, v);
    return v;
}
static __inline__ f32 lane_x(ps2_u128 v) { f32 f; PS2_MMI_W0_F(f, v); return f; }
static __inline__ f32 lane_y(ps2_u128 v) { f32 f; PS2_MMI_PROT3W_W1_NV(f, v); return f; }
static __inline__ f32 lane_z(ps2_u128 v) { f32 f; PS2_MMI_PEXTUW_Z_W2_NV(f, v); return f; }
static __inline__ void place_y(ps2_u128 *v, f32 y) {
    f32 x;
    PS2_MMI_W0_MOVE_NV(x, *v);
    *v = vec3(x, y, lane_z(*v));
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
static __inline__ ps2_u128 minus(ps2_u128 a, ps2_u128 b) { ps2_u128 r; PS2_VU0J_V3(sub, xyzw, r, a, b); return r; }
static __inline__ ps2_u128 none(void) { ps2_u128 v; PS2_MMI_ZERO_NV(v); return v; }

static __inline__ ps2_u128 with_y(ps2_u128 v, f32 y) { PS2_VU0J_SETI_K(y, v, y); return v; }

static __inline__ void place_changed(Actor *actor) {
    const Method *method = &((const ActorClass *)PS2_PTR(actor->class_))->methods[18];
    PS2_CALLFN(void, (s32), method->function)(PS2_ADDR(actor) + method->adjust);
}
static __inline__ void get_ground(Shape *shape, f32 *height) {
    const Method *method = &((const ShapeClass *)PS2_PTR(shape->class_))->methods[2];
    PS2_CALLFN(void, (s32, f32 *), method->function)(PS2_ADDR(shape) + method->adjust, height);
}
static __inline__ void start(Mover *mover, ps2_u128 middle, f32 angle) {
    const Method *method = &((const MoverClass *)PS2_PTR(mover->class_))->methods[3];
    PS2_CALLFN(void, (s32, ps2_u128, f32), method->function)(PS2_ADDR(mover) + method->adjust, middle, angle);
}

/* Puts the actor at a place, standing on the ground there and looking in a direction. */
extern "C" void func_00201308(Control *self, ps2_u128 place, f32 angle) {
    ACTOR(self)->angle = wrap_angle(angle);
    rotation_y(&ACTOR(self)->turn, ACTOR(self)->angle);
    ACTOR(self)->position = place;
    place_changed(ACTOR(self));
    f32 ground;
    get_ground((Shape *)PS2_PTR(ACTOR(self)->shape), &ground);
    ps2_u128 middle = place;
    place_y(&middle, ground - ((const Settings *)PS2_PTR(self->settings))->below);
    ACTOR(self)->middle = middle;
    ACTOR(self)->position = minus(ACTOR(self)->middle, rotate(ACTOR(self)->to_middle, &ACTOR(self)->turn));
    ACTOR(self)->speed = none();
    ACTOR(self)->spin = none();
    self->feet = ACTOR(self)->middle;
    self->feet = with_y(self->feet, ground - self->height);
    self->mover = PS2_ADDR(&self->standing);
    self->is_moving = 0;
    start(&self->standing, ACTOR(self)->middle, angle);
}
