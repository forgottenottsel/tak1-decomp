#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern void av1_fn_003215f0(void *self);
extern void av1_fn_0031f720(s32 self);
extern void av1_fn_00380e38(void *dst, s32 val, u32 len);

typedef struct { ps2_u128 v; } Vector;

typedef struct {
    u8 pad_000[0x40];
    Vector position;     /* 0x040 */
    u8 pad_050[0x504];
    f32 speed;           /* 0x554 */
} Actor;

typedef struct {
    s32 actor;           /* 0x00: Actor */
    s32 state;           /* 0x04 */
    s32 unk_08, unk_0c;
    Vector place;        /* 0x10 */
    ps2_u128 goal;       /* 0x20 */
    f32 radius;          /* 0x30 */
    f32 radius_squared;  /* 0x34 */
    u8 history[8];       /* 0x38 */
    u8 pad_40[0xc];
    f32 speed;           /* 0x4c */
    f32 unk_50;
    u8 pad_54[4];
    s32 unk_58, unk_5c, unk_60;
    u8 pad_64[0x1c];
    u8 unk_80, unk_81, unk_82, pad_83, unk_84;
    u8 pad_85[3];
    u8 unk_88;
} Walk;

#define ACTOR(walk) ((Actor *)PS2_PTR((walk)->actor))

static __inline__ f32 vec_x(ps2_u128 v) {
    f32 f;
    PS2_MMI_W0_F(f, v);
    return f;
}

static __inline__ f32 vec_z(ps2_u128 v) {
    f32 f;
    PS2_MMI_PEXTUW_Z_W2_NV(f, v);
    return f;
}

static __inline__ ps2_u128 vec_make(f32 x, f32 y, f32 z) {
    ps2_u128 v;
    PS2_MMI_PEXTLW_NV(v, z, x);
    PS2_MMI_PEXTLW_NV(v, y, v);
    return v;
}

static __inline__ f32 magnitude(f32 x) {
    f32 r;
    PS2_FPU_ABS_S(r, x);
    return r;
}

typedef struct { u8 v; } Flag;

static __inline__ u8 is_near(f32 a, f32 b) {
    return magnitude(a - b) < 0.05f;
}

static __inline__ Flag is_at(ps2_u128 a, ps2_u128 b) {
    Flag at;
    at.v = is_near(vec_x(a), vec_x(b)) && is_near(vec_z(a), vec_z(b));
    return at;
}

static __inline__ void vec_copy_x(Vector *v, const Vector *from) {
    PS2_VU0J_VBCK_VF0(add, x, x, v->v, from->v);
}

static __inline__ void vec_copy_z(Vector *v, const Vector *from) {
    PS2_VU0J_VBCK_VF0(add, z, z, v->v, from->v);
}

/* Sets up a walk to a goal; an actor that is already at the place is put exactly on it. */
void func_0031ECA8(Walk *self, s32 a, s32 b, s32 c, s32 d, s32 e, s32 g, s32 h, u8 i, f32 x, f32 z, f32 speed, f32 k, f32 radius) {
    self->goal = vec_make(x, 0.0f, z);
    self->unk_08 = 0;
    self->unk_0c = 0;
    av1_fn_003215f0(self);
    av1_fn_0031f720(PS2_ADDR(self));
    ACTOR(self)->speed = speed;
    self->speed = ACTOR(self)->speed;
    self->unk_50 = k;
    self->unk_58 = a;
    self->unk_5c = b;
    self->unk_60 = c;
    self->unk_80 = d;
    self->unk_81 = e;
    self->unk_82 = g;
    self->unk_84 = h;
    self->unk_88 = i;
    self->radius = radius;
    self->radius_squared = radius * radius;
    av1_fn_00380e38(self->history, 0, 8);
    self->state = 0;
    if (is_at(ACTOR(self)->position.v, self->place.v).v) {
        vec_copy_x(&ACTOR(self)->position, &self->place);
        vec_copy_z(&ACTOR(self)->position, &self->place);
        self->state = 5;
    }
}
