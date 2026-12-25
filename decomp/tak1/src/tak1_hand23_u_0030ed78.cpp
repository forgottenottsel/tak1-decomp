#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { s16 offset; s16 pad; s32 fn; } VEntry;
typedef struct { f32 m[3][3]; } Axes;
typedef struct { u8 pad0[0x1b0]; VEntry is_held; } VTable;
typedef struct {
    u8 pad0[0x30]; s32 vtable; u8 pad34[0xc]; ps2_u128 position; Axes axes; u8 pad74[0xc]; ps2_u128 velocity;
    u8 pad90[0x1f6]; u8 active; u8 pad287[6]; u8 fixed_target; u8 pad28e[0x12]; ps2_u128 target, target_offset;
    u8 pad2c0[0x184]; s32 rider; u8 pad448[0xf8]; ps2_u128 current; u8 pad550[0x14]; u8 slides, pad565, steered, pad567;
    u8 on_slope; u8 pad569[0xc]; u8 unk575; u8 pad576[0xe]; f32 friction, gravity; u8 pad58c[4]; u8 path[0x70]; s32 stuck;
} Rider;

#define IS_HELD(self) (&((const VTable *)PS2_PTR((self)->vtable))->is_held)

extern "C" {
extern ps2_u128 av1_fn_0030e530(void *self);
extern f32 av1_fn_0031cc10(void *self);
extern void av1_fn_0032a6e8(void *self, f32 dt);
extern void av1_fn_0031ea80(void *self);
extern void av1_fn_002d18c8(void *path, void *position, void *velocity, f32 a3, f32 dt);
extern void av1_fn_0030c580(void *self, f32 dt);
void func_0030ED78(Rider *self, f32 dt);
}

static __inline__ f32 lane_x(ps2_u128 v) { f32 x; PS2_MMI_W0_F(x, v); return x; }
static __inline__ f32 lane_y(ps2_u128 v) { f32 y; PS2_MMI_PROT3W_W1_NV(y, v); return y; }
static __inline__ f32 lane_z(ps2_u128 v) { f32 z; PS2_MMI_PEXTUW_Z_W2_NV(z, v); return z; }
static __inline__ ps2_u128 vector(f32 x, f32 y, f32 z) {
    ps2_u128 t;
    PS2_MMI_PEXTLW_NV(t, z, x);
    PS2_MMI_PEXTLW_NV(t, y, t);
    return t;
}
static __inline__ ps2_u128 zero(void) { ps2_u128 v; PS2_VU0J_VF0_VF0(sub, xyzw, v); return v; }
static __inline__ ps2_u128 plus(ps2_u128 a, ps2_u128 b) { PS2_VU0J_V3(add, xyzw, a, a, b); return a; }
static __inline__ ps2_u128 scaled(ps2_u128 v, f32 s) {
    ps2_u128 k, r;
    PS2_VU0J_QMTC2(k, s);
    PS2_VU0J_VBC(mul, x, xyzw, r, v, k);
    return r;
}
static __inline__ ps2_u128 rotated(const Axes *a, ps2_u128 v) {
    f32 x = lane_x(v), y = lane_y(v), z = lane_z(v);
    return vector(x * a->m[0][0] + y * a->m[1][0] + z * a->m[2][0], x * a->m[0][1] + y * a->m[1][1] + z * a->m[2][1],
                  x * a->m[0][2] + y * a->m[1][2] + z * a->m[2][2]);
}
/* v with its height raised by the amount */
static __inline__ ps2_u128 raised(ps2_u128 v, f32 amount) {
    ps2_u128 y;
    PS2_VU0J_QMTC2(y, amount);
    PS2_VU0J_VBC(add, y, x, y, y, v);
    PS2_VU0J_VBCK_VF0(add, x, y, v, y);
    return v;
}
static __inline__ ps2_u128 add_x(ps2_u128 v, ps2_u128 x) {
    PS2_VU0J_VBC(add, x, x, x, v, x);
    PS2_VU0J_VBCK_VF0(add, x, x, v, x);
    return v;
}
static __inline__ ps2_u128 add_z(ps2_u128 v, ps2_u128 z) {
    PS2_VU0J_VBC(add, z, x, z, z, v);
    PS2_VU0J_VBCK_VF0(add, x, z, v, z);
    return v;
}
static __inline__ ps2_u128 times_x(ps2_u128 k, ps2_u128 v) { ps2_u128 x; PS2_VU0J_VBC(mul, x, x, x, k, v); return x; }
static __inline__ ps2_u128 times_z(ps2_u128 k, ps2_u128 v) { ps2_u128 z; PS2_VU0J_VBC(mul, z, x, z, k, v); return z; }
static __inline__ ps2_u128 from_float(f32 f) { ps2_u128 k; PS2_VU0J_QMTC2(k, f); return k; }
static __inline__ ps2_u128 with_y(ps2_u128 v, f32 y) { PS2_VU0J_SETI_K(y, v, y); return v; }
static __inline__ s32 is_held(Rider *self) {
    const VEntry *e = IS_HELD(self);
    return PS2_CALLFN(s32, (s32), e->fn)(PS2_ADDR(self) + e->offset);
}
static __inline__ bool has_no_rider(const Rider *self) { return self->rider == 0; }
static __inline__ bool moves_freely(Rider *self) { return !is_held(self) && has_no_rider(self); }

/* Moves the rider for one frame: adds up steering, gravity, depth and slope, follows its path when it has one, then
   moves the target point along. */
void func_0030ED78(Rider *self, f32 dt) {
    ps2_u128 accel;
    f32 depth;
    u8 *path;

    if (!self->active) return;
    accel = zero();
    if (self->steered) accel = plus(accel, av1_fn_0030e530(self));
    accel = with_y(accel, self->gravity);
    depth = av1_fn_0031cc10(self);
    if (depth > 0.0f) {
        ps2_u128 current = self->current;
        accel = raised(accel, depth);
        if (lane_y(current) < 2.0f) accel = plus(accel, scaled(current, -3.0f));
    }
    path = self->path;
    av1_fn_0032a6e8(self, dt);
    if (path[0]) {
        if (self->unk575) av1_fn_0031ea80(self);
        av1_fn_002d18c8(path, &self->position, &self->velocity, 0.0f, dt);
    } else if (self->stuck == 0) {
        if (self->slides && self->on_slope) {
            ps2_u128 friction = from_float(-self->friction);
            ps2_u128 x = times_x(friction, self->current);
            ps2_u128 z = times_z(friction, self->current);
            accel = add_x(accel, x);
            accel = add_z(accel, z);
        }
        if (moves_freely(self)) self->velocity = plus(self->current, scaled(accel, dt));
        av1_fn_0030c580(self, dt);
    }
    if (!self->fixed_target) self->target = plus(rotated(&self->axes, self->target_offset), self->position);
}
