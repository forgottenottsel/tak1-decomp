#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern void av1_fn_002d51c8(s32 camera);
extern void av1_fn_003240a8(s32 self);

#define S32_AT(p, o) (*(s32 *)PS2_PTR((p) + (o)))
#define VEC_AT(p, o) (*(ps2_u128 *)PS2_PTR((p) + (o)))

typedef struct {
    ps2_u128 position;
    ps2_u128 height;
} Place;

typedef struct {
    ps2_u128 position;
    ps2_u128 above;
    ps2_u128 below;
    ps2_u128 pad_30[2];
    ps2_u128 opposite;
} Marks;

typedef struct {
    s32 pad_00;
    s32 object;
    s32 pad_08[2];
    f32 angle;
} Mover;

static __inline__ ps2_u128 vec_add(ps2_u128 a, ps2_u128 b) {
    ps2_u128 r;
    PS2_VU0J_V3(add, xyzw, r, a, b);
    return r;
}

static __inline__ ps2_u128 vec_sub(ps2_u128 a, ps2_u128 b) {
    ps2_u128 r;
    PS2_VU0J_V3(sub, xyzw, r, a, b);
    return r;
}

static __inline__ ps2_u128 vec_scale(ps2_u128 v, f32 f) {
    ps2_u128 s;
    ps2_u128 r;
    PS2_VU0J_QMTC2(s, f);
    PS2_VU0J_VBC(mul, x, xyzw, r, v, s);
    return r;
}

/* A vector with its y replaced by the other's y, lowered. */
static __inline__ ps2_u128 with_lowered_y(ps2_u128 from, f32 down, ps2_u128 v) {
    ps2_u128 s;
    ps2_u128 y;
    ps2_u128 low;
    PS2_VU0J_QMTC2(s, down);
    PS2_VU0J_VBC(sub, x, y, low, from, s);
    PS2_VU0J_VBC_VF0(add, y, x, y, low);
    PS2_VU0J_VBCK_VF0(add, x, y, v, y);
    return v;
}

static __inline__ ps2_u128 mover_direction(const Mover *mover) {
    s32 object = mover->object;
    s32 vtable = S32_AT(object, 0x14);
    return PS2_CALLFN(ps2_u128, (s32, f32), S32_AT(vtable, 0x1c))(object + *(s16 *)PS2_PTR(vtable + 0x18), mover->angle);
}

/* Moves the camera's two places to the object, four units apart along its direction. */
void func_00323FA8(s32 self, s32 object) {
    s32 camera = S32_AT(self, 0x6c0);
    const Mover *mover = (const Mover *)PS2_PTR(object + 0x4a0);
    Place *place = (Place *)PS2_PTR(S32_AT(camera, 0x1c));
    Marks *marks = (Marks *)PS2_PTR(S32_AT(camera, 0x64));
    ps2_u128 step;
    ps2_u128 rise;

    place->position = VEC_AT(object, 0x40);
    step = vec_scale(mover_direction(mover), 4.0f);
    marks->position = vec_add(place->position, step);
    marks->opposite = vec_sub(place->position, step);
    rise = vec_sub(marks->above, place->height);
    place->height = with_lowered_y(VEC_AT((S32_AT(self, 0x698) << 4) + S32_AT(self, 0x69c), 0), 1.0f, VEC_AT(S32_AT(self, 0x4ac), 0x30));
    marks->above = vec_add(place->height, rise);
    marks->below = vec_sub(place->height, rise);
    av1_fn_002d51c8(S32_AT(self, 0x6c0));
    av1_fn_003240a8(self);
}
