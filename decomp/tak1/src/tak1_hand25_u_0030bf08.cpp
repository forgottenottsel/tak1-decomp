#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct {
    ps2_u128 from, to, unk20, unk30; s32 axes; f32 elapsed; f32 unk48; u8 pad4c[4]; f32 duration;
} Move;
typedef struct { u8 pad0[0x40]; ps2_u128 position; u8 pad50[0x30]; ps2_u128 velocity; u8 pad90[0x4c0]; s32 move; f32 speed; } Actor;

#define MOVE(self) ((Move *)PS2_PTR((self)->move))
#define AXIS_X 1
#define AXIS_Y 2
#define AXIS_Z 4

extern "C" {
extern s32 av1_fn_0021d158(s32 size);
extern void av1_fn_0030c308(void *self, s32 moving);
}

static __inline__ bool almost_zero(f32 v) { f32 size; PS2_FPU_ABS_S(size, v); return size < 1e-7f; }
static __inline__ ps2_u128 ones(void) { ps2_u128 v; PS2_VU0J_ONE(v); return v; }
static __inline__ ps2_u128 sub(ps2_u128 a, ps2_u128 b) { ps2_u128 r; PS2_VU0J_V3(sub, xyzw, r, a, b); return r; }
static __inline__ ps2_u128 scaled(ps2_u128 v, f32 s) {
    ps2_u128 k, r;
    PS2_VU0J_QMTC2(k, s);
    PS2_VU0J_VBC(mul, x, xyzw, r, v, k);
    return r;
}
static __inline__ ps2_u128 vector(f32 x, f32 y, f32 z) {
    ps2_u128 t;
    PS2_MMI_PEXTLW_NV(t, z, x);
    PS2_MMI_PEXTLW_NV(t, y, t);
    return t;
}
/* A float in the low word of a register, and back. */
static __inline__ ps2_u128 number(f32 v) { ps2_u128 q; PS2_FPU_MFC1_Q(q, v); return q; }
static __inline__ f32 lane_x(ps2_u128 v) { f32 f; PS2_MMI_W0_F(f, v); return f; }
static __inline__ f32 length(ps2_u128 v) {
    ps2_u128 one = ones(), sq;
    PS2_VU0J_ACC(acc);
    f32 r, root;
    PS2_VU0J_V3(mul, xyzw, sq, v, v);
    PS2_VU0J_ADDAY_T(acc, sq);
    PS2_VU0J_MADDZK_T(sq, one, acc, sq);
    PS2_VU0J_QMFC2(r, sq);
    PS2_FPU_SQRT_S(root, r);
    return lane_x(number(root));
}
typedef struct { ps2_u128 q; } Vector;

/* How far the actor goes in a second to make the move in `duration` seconds. */
static __inline__ Vector velocity_of(const Move *move, f32 duration) {
    Vector r;
    r.q = scaled(sub(move->to, move->from), 1.0f / lane_x(number(duration)));
    return r;
}
/* v with one lane taken from another vector. */
static __inline__ ps2_u128 with_x(ps2_u128 v, ps2_u128 from) { PS2_VU0J_VBCK_VF0(add, x, x, v, from); return v; }
static __inline__ ps2_u128 with_y(ps2_u128 v, ps2_u128 from) { PS2_VU0J_VBCK_VF0(add, y, y, v, from); return v; }
static __inline__ ps2_u128 with_z(ps2_u128 v, ps2_u128 from) { PS2_VU0J_VBCK_VF0(add, z, z, v, from); return v; }
static __inline__ void set_x(ps2_u128 *v, ps2_u128 from) { *v = with_x(*v, from); }
static __inline__ void set_y(ps2_u128 *v, ps2_u128 from) { *v = with_y(*v, from); }
static __inline__ void set_z(ps2_u128 *v, ps2_u128 from) { *v = with_z(*v, from); }
/* One lane of the difference of two points. */
static __inline__ ps2_u128 diff_x(ps2_u128 a, ps2_u128 b) { ps2_u128 r; PS2_VU0J_VBC(sub, x, x, r, a, b); return r; }
static __inline__ ps2_u128 diff_y(ps2_u128 a, ps2_u128 b) { ps2_u128 r; PS2_VU0J_VBC(sub, y, y, r, a, b); return r; }
static __inline__ ps2_u128 diff_z(ps2_u128 a, ps2_u128 b) { ps2_u128 r; PS2_VU0J_VBC(sub, z, z, r, a, b); return r; }

static __inline__ ps2_u128 zero(void) { ps2_u128 v; PS2_MMI_ZERO_NV(v); return v; }
/* Fills in the move from the actor's position; the end velocities are both zero. */
static __inline__ void set_move(Actor *self, const ps2_u128 *to, f32 duration) {
    MOVE(self)->from = self->position;
    MOVE(self)->to = *to;
    MOVE(self)->unk48 = 0.0f;
    MOVE(self)->duration = duration;
    MOVE(self)->unk20 = zero();
    MOVE(self)->unk30 = zero();
}
/* Starts moving the actor to a point along the chosen axes in `duration` seconds, or at its own speed when that is 0;
   snaps to the point when it is already within 1 cm. */
extern "C" void func_0030BF08(Actor *self, const ps2_u128 *to, s32 axes, f32 duration) {
    ps2_u128 moved;
    bool use_speed;

    if (self->move == 0) self->move = av1_fn_0021d158(0x60);
    MOVE(self)->elapsed = 0.0f;
    MOVE(self)->axes = axes;
    use_speed = almost_zero(duration);
    if (use_speed) {
        ps2_u128 from = self->position;
        ps2_u128 way;

        PS2_VU0J_VF0_VF0(sub, xyzw, moved);
        way = sub(*to, from);
        if (axes & AXIS_X) moved = with_x(moved, way);
        if (axes & AXIS_Y) moved = with_y(moved, way);
        if (axes & AXIS_Z) moved = with_z(moved, way);
        duration = length(moved) / self->speed;
    }
    moved = vector(0.0f, 0.0f, 0.0f);
    if (axes & AXIS_X) moved = with_x(moved, diff_x(self->position, *to));
    if (axes & AXIS_Y) moved = with_y(moved, diff_y(self->position, *to));
    if (axes & AXIS_Z) moved = with_z(moved, diff_z(self->position, *to));
    if (length(moved) < 0.01f) {
        if (axes & AXIS_X) set_x(&self->position, *to);
        if (axes & AXIS_Y) set_y(&self->position, *to);
        if (axes & AXIS_Z) set_z(&self->position, *to);
        av1_fn_0030c308(self, 0);
    } else {
        Vector way;

        set_move(self, to, duration);
        way = velocity_of(MOVE(self), duration);
        if (axes & AXIS_X) set_x(&self->velocity, way.q);
        if (axes & AXIS_Y) set_y(&self->velocity, way.q);
        if (axes & AXIS_Z) set_z(&self->velocity, way.q);
        av1_fn_0030c308(self, 1);
    }
}
