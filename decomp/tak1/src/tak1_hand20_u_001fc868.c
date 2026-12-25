#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { s16 delta; s16 index; s32 fn; } VEntry;
typedef struct { u8 pad0[0xc]; s32 vtable; } Ground;
/* Three axes of an orientation. */
typedef struct { f32 up[3]; f32 right[3]; f32 facing[3]; } Basis;
typedef struct {
    u8 pad0[0x40]; ps2_u128 position; Basis basis; u8 joints[0x10]; s32 ground;
    u8 pad88[4]; f32 heading; f32 last_heading; u8 pad94[0xc]; ps2_u128 last_position; Basis last_basis;
} Collider;
typedef struct { u8 pad0[0x298]; f32 speed; u8 pad29c[0x3ba0]; s32 collider; u8 pad3e40[0x10]; u8 sounds[0x463]; u8 player; } Actor;
typedef struct { u8 pad0[0xe8]; u8 slots[8]; u8 pose[0x1b0]; u8 look[4]; } Motion;
typedef struct {
    s32 actor; u8 pad4[4]; u8 area[0x94]; s32 motion;
    u8 pada0[0x38]; s32 light; s32 ground; f32 heading; s32 timer; s32 step; f32 angle; s32 count; f32 distance; s32 sound;
    u8 padfc[4]; u8 moving; u8 landed; u8 pad102[0x32]; f32 speed;
} Climber;

#define ACTOR(self) ((Actor *)PS2_PTR((self)->actor))
#define MOTION(self) ((Motion *)PS2_PTR((self)->motion))

extern s32 av1_gp_00421628;
extern s32 av1_fn_0010e108(s32 light, s32 owner);
extern void av1_fn_0010e218(s32 light, f32 near, f32 far);
extern void av1_fn_00124080(s32 hud, s32 icon, s32 slot, f32 seconds);
extern s32 av1_fn_00136bf0(void);
extern f32 av1_fn_00138050(s32 camera, f32 angle);
extern void av1_fn_001b9458(void *actor, void *area);
extern s32 av1_fn_001c19a0(void *actor, s32 flags, s32 a, s32 b, s32 c, s32 d);
extern void av1_fn_001c7378(void *sounds, s32 slot, s32 id);
extern void av1_fn_001f4060(void *slots, void *pose);
extern void av1_fn_001f40b0(void *slots, void *look);
extern s32 av1_fn_0021d158(s32 size);
extern s32 av1_fn_00226b30(void *joints, s32 joint);
extern void *av1_fn_00226b80(void *joints, s32 joint);
extern void av1_fn_002271f8(void *collider, f32 seconds);
extern void av1_fn_00228e80(void *joint, const void *direction);
extern void av1_fn_002bf9a0(s32 pad, f32 strength);
extern s32 av1_fn_002dcdb8(void *actor, s32 player);
extern f32 av1_fn_0037cdc8(f32 y, f32 x);

/* Id of the ground under the collider, 0 in the air. */
static __inline__ s32 ground_id(const Collider *collider) {
    s32 ground = collider->ground;
    const VEntry *method;
    s32 id;

    if (ground == 0) id = 0;
    else {
        method = (const VEntry *)PS2_PTR(((const Ground *)PS2_PTR(ground))->vtable + 0x28);
        id = PS2_CALLFN(s32, (s32), method->fn)(ground + method->delta);
    }
    return id;
}
static __inline__ ps2_u128 from_f32(f32 x, f32 y, f32 z) {
    ps2_u128 v;
    PS2_MMI_PEXTLW_NV(v, z, x);
    PS2_MMI_PEXTLW_NV(v, y, v);
    return v;
}
static __inline__ ps2_u128 facing(const Basis *b) { return from_f32(b->facing[0], b->facing[1], b->facing[2]); }
static __inline__ ps2_u128 right(const Basis *b) { return from_f32(b->right[0], b->right[1], b->right[2]); }
static __inline__ ps2_u128 negated(ps2_u128 v) {
    ps2_u128 r;
    PS2_VU0J_V3_VF0(sub, xyzw, r, v);
    return r;
}
static __inline__ f32 lane_x(ps2_u128 q) { f32 f; PS2_MMI_W0_F(f, q); return f; }
static __inline__ f32 lane_y(ps2_u128 q) { f32 f; PS2_MMI_PROT3W_W1_NV(f, q); return f; }
static __inline__ f32 lane_z(ps2_u128 q) { f32 f; PS2_MMI_PEXTUW_Z_W2_NV(f, q); return f; }
static __inline__ void set_y(ps2_u128 *v, f32 y) {
    ps2_u128 q = *v;
    PS2_VU0J_SETI_K(y, q, y);
    *v = q;
}
static __inline__ ps2_u128 ones(void) { ps2_u128 v; PS2_VU0J_ONE(v); return v; }

/* Length of a vector, as the bits of a float. */
static __inline__ s32 vec_length(ps2_u128 v) {
    ps2_u128 one, d;
    PS2_VU0J_ACC(acc);
    f32 length;
    s32 bits;
    one = ones();
    PS2_VU0J_V3(mul, xyzw, d, v, v);
    PS2_VU0J_ADDAY_H(acc, d);
    PS2_VU0J_MADDZ_H(one, one, acc, d);
    length = lane_x(one);
    PS2_FPU_SQRT_S(length, length);
    PS2_FPU_MFC1(bits, length);
    return bits;
}

/* The number those bits stand for: as_float leaves them in the main register, to_float moves them to the FPU. */
static __inline__ f32 as_float(s32 bits) {
    f32 f;
    PS2_BITS_F32(f, bits);
    return f;
}
static __inline__ f32 to_float(s32 bits) {
    f32 f;
    PS2_FPU_MTC1(f, bits);
    return f;
}

static __inline__ u32 exponent(f32 x) {
    union { f32 f; u32 u; } b;
    b.f = x;
    return (b.u >> 23) & 0xff;
}

/* True when num / den could overflow, or den is zero or denormal. */
static __inline__ u8 division_overflows(f32 num, f32 den) {
    u32 e = exponent(den);
    if (e != 0) return !(exponent(num) < e + 0x7f);
    return 1;
}
static __inline__ ps2_u128 scaled(ps2_u128 v, f32 factor) {
    ps2_u128 k, r;
    PS2_VU0J_QMTC2(k, factor);
    PS2_VU0J_VBC(mul, x, xyzw, r, v, k);
    return r;
}

/* Gives v length 1; returns 0 and leaves it alone if it is too short for that. */
static __inline__ u8 try_normalize(ps2_u128 *v) {
    s32 length = vec_length(*v);

    if (division_overflows(1.0f, as_float(length))) return 0;
    *v = scaled(*v, 1.0f / to_float(length));
    return 1;
}
static __inline__ ps2_u128 normalized(ps2_u128 v) {
    f32 length = to_float(vec_length(v));
    return scaled(v, 1.0f / length);
}
static __inline__ ps2_u128 flat(ps2_u128 v, f32 y) {
    PS2_VU0J_SETI_K(y, v, y);
    return v;
}

static __inline__ void copy_basis(Basis *to, const Basis *from) {
    to->up[0] = from->up[0];
    to->up[1] = from->up[1];
    to->up[2] = from->up[2];
    to->right[0] = from->right[0];
    to->right[1] = from->right[1];
    to->right[2] = from->right[2];
    to->facing[0] = from->facing[0];
    to->facing[1] = from->facing[1];
    to->facing[2] = from->facing[2];
}

/* Starts climbing: turns the actor to the wall, remembers where it was and prepares light, pose, sound and hint. */
void func_001FC868(Climber *self) {
    Collider *collider;
    ps2_u128 direction;
    f32 side;
    s32 camera;

    av1_fn_001b9458(ACTOR(self), self->area);
    av1_fn_001c19a0(ACTOR(self), 0x800, 1, 1, 0, 1);
    collider = (Collider *)PS2_PTR(ACTOR(self)->collider);
    self->ground = ground_id(collider);
    direction = facing(&collider->basis);
    direction = negated(direction);
    side = lane_y(direction);
    direction = flat(direction, 0.0f);
    if (!try_normalize(&direction)) {
        direction = right(&collider->basis);
        direction = flat(direction, 0.0f);
        direction = normalized(direction);
        if (side > 0.0f) direction = negated(direction);
    }
    self->heading = av1_fn_0037cdc8(lane_x(direction), lane_z(direction));
    av1_fn_00228e80(av1_fn_00226b80(collider->joints, 4), &direction);
    av1_fn_002271f8(collider, 0.5f);
    if (av1_fn_00226b30(collider->joints, 4)) {
        collider->last_heading = collider->heading;
        collider->last_position = collider->position;
        copy_basis(&collider->last_basis, &collider->basis);
    }
    camera = av1_fn_00136bf0();
    self->angle = 65.0f;
    self->distance = av1_fn_00138050(camera, self->angle);
    self->timer = 0;
    self->step = 0;
    self->count = 0;
    self->light = av1_fn_0010e108(av1_fn_0021d158(0x28), 0);
    av1_fn_0010e218(self->light, 0.51f, 0.51f);
    self->landed = 0;
    av1_fn_001f4060(MOTION(self)->slots, MOTION(self)->pose);
    av1_fn_001f40b0(MOTION(self)->slots, MOTION(self)->look);
    self->moving = 0;
    self->sound = 0;
    av1_fn_001c7378(ACTOR(self)->sounds, 0, 0xe);
    av1_fn_00124080(av1_gp_00421628 + 0x5114, 0x12, 0, 10.0f);
    av1_fn_002bf9a0(av1_fn_002dcdb8(ACTOR(self), ACTOR(self)->player), 0.1f);
    self->speed = ACTOR(self)->speed;
}
