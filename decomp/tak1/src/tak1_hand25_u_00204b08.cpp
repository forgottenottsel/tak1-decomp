#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern "C" {
/* the game */
extern s32 av1_gp_00421628;
/* constructor */
extern s32 av1_fn_0010e108(s32 stick, s32 player);
extern void av1_fn_0010e218(s32 stick, f32 speed, f32 slowing);
extern void av1_fn_0010e920(s32 stick, const void *point);
extern void av1_fn_00124080(s32 hints, s32 hint, s32 mode, f32 time);
/* the level */
extern s32 av1_fn_00136bf0(void);
/* field of view */
extern void av1_fn_00138050(s32 level, f32 angle);
extern s32 av1_fn_001c19a0(s32 actor, s32 animation, s32 a2, s32 a3, s32 a4, s32 a5);
extern void av1_fn_001f4060(s32 slots, s32 pose);
extern void av1_fn_001f40b0(s32 slots, s32 look);
/* operator new */
extern s32 av1_fn_0021d158(s32 size);
/* shows a view */
extern s32 av1_fn_00226b30(void *views, s32 kind);
/* finds a view */
extern s32 av1_fn_00226b80(void *views, s32 kind);
extern void av1_fn_002271f8(void *camera, f32 seconds);
extern void av1_fn_00228e80(s32 view, const void *ahead);
/* atan2f */
extern f32 av1_fn_0037cdc8(f32 y, f32 x);
}

static __inline__ ps2_u128 vector(f32 x, f32 y, f32 z) {
    ps2_u128 v;
    PS2_MMI_PEXTLW_NV(v, z, x);
    PS2_MMI_PEXTLW_NV(v, y, v);
    return v;
}
static __inline__ f32 lane_x(ps2_u128 v) { f32 f; PS2_MMI_W0_F(f, v); return f; }
static __inline__ f32 lane_y(ps2_u128 v) { f32 f; PS2_MMI_PROT3W_W1_NV(f, v); return f; }
static __inline__ f32 lane_z(ps2_u128 v) { f32 f; PS2_MMI_PEXTUW_Z_W2_NV(f, v); return f; }
static __inline__ ps2_u128 with_y(ps2_u128 v, f32 to) { ps2_u128 r = v; PS2_VU0J_SETI_K(y, r, to); return r; }
static __inline__ ps2_u128 minus(ps2_u128 v) { ps2_u128 r; PS2_VU0J_V3_VF0(sub, xyzw, r, v); return r; }
static __inline__ ps2_u128 scaled(ps2_u128 v, f32 by) {
    ps2_u128 k, r;
    PS2_VU0J_QMTC2(k, by);
    PS2_VU0J_VBC(mul, x, xyzw, r, v, k);
    return r;
}

static __inline__ ps2_u128 ones(void) { ps2_u128 v; PS2_VU0J_ONE(v); return v; }

/* A number kept in a general register, as this compiler keeps the result of a vector function. */
typedef ps2_u128 Number;
static __inline__ Number number(f32 value) { Number n; PS2_FPU_MFC1_Q(n, value); return n; }
static __inline__ f32 value_of(Number n) { f32 r; PS2_MMI_W0_F(r, n); return r; }
/* The same through an integer register, where the exponent is looked at. */
static __inline__ f32 float_of(Number n) { f32 f; PS2_MMI_W0_MOVE_NV(f, n); return f; }
/* Length of a vector. */
static __inline__ Number length_of(ps2_u128 v) {
    ps2_u128 sum = ones(), squares;
    f32 length;
    PS2_VU0J_ACC(acc);
    PS2_VU0J_V3(mul, xyzw, squares, v, v);
    PS2_VU0J_ADDAY_H(acc, squares);
    PS2_VU0J_MADDZ_H(sum, sum, acc, squares);
    PS2_FPU_SQRT_S(length, lane_x(sum));
    return number(length);
}
static __inline__ u32 exponent(f32 x) {
    union { f32 f; u32 u; } b;
    b.f = x;
    return (b.u >> 23) & 0xff;
}
/* True when num / den could overflow, or den is zero or denormal. */
static __inline__ bool division_overflows(f32 num, Number den) {
    u32 e = exponent(float_of(den));
    if (e != 0) return !(exponent(num) < e + 0x7f);
    return true;
}

class Vector {
public:
    ps2_u128 v;

    void set_y(f32 to) { v = with_y(v, to); }
    /* Makes the vector one long; false when it is too short for that. */
    bool normalize() {
        Number length = length_of(v);
        if (division_overflows(1.0f, length)) return false;
        v = scaled(v, 1.0f / value_of(length));
        return true;
    }
};

class Matrix {
public:
    f32 side[3];
    f32 up[3];
    f32 ahead[3];

    Matrix &operator=(const Matrix &from) {
        side[0] = from.side[0];
        side[1] = from.side[1];
        side[2] = from.side[2];
        up[0] = from.up[0];
        up[1] = from.up[1];
        up[2] = from.up[2];
        ahead[0] = from.ahead[0];
        ahead[1] = from.ahead[1];
        ahead[2] = from.ahead[2];
        return *this;
    }
    ps2_u128 front() const { return vector(ahead[0], ahead[1], ahead[2]); }
    ps2_u128 above() const { return vector(up[0], up[1], up[2]); }
};

typedef struct { f32 x, y; } Point;

typedef struct { s16 delta; s16 index; s32 fn; } Method;
typedef struct {
    u8 pad_00[0x28];
    Method kind;        /* 0x28 */
} ViewTable;
typedef struct {
    u8 pad_00[0x0c];
    s32 table;          /* 0x0c: ViewTable */
} View;

typedef struct {
    u8 pad_00[0x40];
    Vector place;       /* 0x40 */
    Matrix axes;        /* 0x50 */
    u8 views[0x10];     /* 0x74 */
    s32 shown;          /* 0x84: View */
    u8 is_cut;          /* 0x88 */
    f32 view;           /* 0x8c */
    f32 last_view;      /* 0x90 */
    u8 pad_94[0x0c];
    Vector last_place;  /* 0xa0 */
    Matrix last_axes;   /* 0xb0 */

    void cut(bool to) { is_cut = to; }
    /* Stops the camera from gliding from where it was. */
    void settle() {
        last_view = view;
        last_place = place;
        last_axes = axes;
    }
} Camera;

typedef struct {
    u8 pad_0000[0x3e3c];
    s32 camera;         /* 0x3e3c: Camera */
} Actor;

typedef struct { u8 bytes[0x28]; } Stick;

typedef struct {
    u8 pad_000[0xe8];
    u8 slots[8];        /* 0x0e8 */
    u8 aim_pose[0x1b0]; /* 0x0f0 */
    u8 aim_look[1];     /* 0x2a0 */
} Mover;

typedef struct {
    s32 actor;          /* 0x000: Actor */
    u8 pad_004[0x98];
    s32 mover;          /* 0x09c: Mover */
    u8 pad_0a0[0x38];
    s32 stick;          /* 0x0d8 */
    u8 pad_0dc[0x24];
    s32 last_view;      /* 0x100: kind of the view before aiming */
    u8 is_restored;     /* 0x104 */
    u8 pad_105[0x0b];
    Vector eye;         /* 0x110: from the actor */
    f32 yaw;            /* 0x120 */
    f32 throw_yaw;      /* 0x124 */
    f32 right;          /* 0x128 */
    f32 up;             /* 0x12c */
    Point point;        /* 0x130 */
    f32 f138;           /* 0x138 */
    u8 pad_13c[0x88];
    u8 is_aiming;       /* 0x1c4 */
} ThrowState;

typedef struct {
    u8 pad_0000[0x5114];
    u8 hints[1];        /* 0x5114 */
} Game;

#define ACTOR(self) ((Actor *)PS2_PTR((self)->actor))
#define CAMERA(actor) ((Camera *)PS2_PTR((actor)->camera))
#define MOVER(self) ((Mover *)PS2_PTR((self)->mover))
#define GAME() ((Game *)PS2_PTR(av1_gp_00421628))

enum { OVER_THE_SHOULDER = 4 };

static __inline__ s32 view_kind(s32 shown) {
    const View *view = (const View *)PS2_PTR(shown);
    if (view == 0) return 0;
    const Method *kind = &((const ViewTable *)PS2_PTR(view->table))->kind;
    return PS2_CALLFN(s32, (s32), kind->fn)(shown + kind->delta);
}

static __inline__ f32 x_of(ps2_u128 v) { f32 x; PS2_VU0J_QMFC2(x, v); return x; }
static __inline__ ps2_u128 times_x(ps2_u128 a, ps2_u128 b) { ps2_u128 r; PS2_VU0J_VBC(mul, x, x, r, a, b); return r; }
static __inline__ ps2_u128 x_times_z(ps2_u128 a, ps2_u128 b) { ps2_u128 r; PS2_VU0J_VBC(mul, z, x, r, a, b); return r; }
static __inline__ ps2_u128 times_z(ps2_u128 a, ps2_u128 b) { ps2_u128 r; PS2_VU0J_VBC(mul, z, z, r, a, b); return r; }
/* A vector turned about y, so that what was ahead points in this level direction. */
static __inline__ ps2_u128 facing(ps2_u128 v, ps2_u128 ahead) {
    ps2_u128 zx = x_times_z(ahead, v);
    ps2_u128 xz = x_times_z(v, ahead);
    ps2_u128 zz = times_z(v, ahead);
    ps2_u128 xx = times_x(v, ahead);
    PS2_VU0J_VBC(add, x, x, zx, zx, xz);
    PS2_VU0J_VBC(sub, x, z, zz, zz, xx);
    return vector(x_of(zx), lane_y(v), lane_z(zz));
}

/* Puts the point that a stick moves somewhere, 0 to 1. */
static __inline__ void put_point(s32 stick, Point to) { av1_fn_0010e920(stick, &to); }

/* Starts to aim a throw: plays the pose, brings the camera over the actor's shoulder and sets up the point to aim with. */
extern "C" void func_00204B08(void *state) {
    ThrowState *self = (ThrowState *)state;
    av1_fn_001c19a0(self->actor, 0x400, 1, 1, 0, 1);
    Camera *camera = CAMERA(ACTOR(self));
    self->last_view = view_kind(camera->shown);
    self->is_restored = 0;

    Vector ahead;
    ahead.v = camera->axes.front();
    ahead.v = minus(ahead.v); /* a camera looks backwards along its axis */
    f32 height = lane_y(ahead.v);
    ahead.set_y(0.0f);
    if (!ahead.normalize()) { /* it looks straight up or down: take where its top points */
        ahead.v = camera->axes.above();
        ahead.set_y(0.0f);
        ahead.v = scaled(ahead.v, 1.0f / value_of(length_of(ahead.v)));
        if (height > 0.0f) ahead.v = minus(ahead.v);
    }
    self->yaw = av1_fn_0037cdc8(lane_x(ahead.v), lane_z(ahead.v));
    self->eye.v = facing(vector(-0.6f, 2.2f, -1.3f), ahead.v);
    av1_fn_00228e80(av1_fn_00226b80(camera->views, OVER_THE_SHOULDER), &ahead);
    av1_fn_002271f8(camera, 0.5f);
    if (av1_fn_00226b30(camera->views, OVER_THE_SHOULDER)) camera->settle();
    camera->cut(true);
    av1_fn_00138050(av1_fn_00136bf0(), 90.0f);

    self->right = 0.0f;
    self->up = 0.0f;
    self->stick = av1_fn_0010e108(av1_fn_0021d158(sizeof(Stick)), -1);
    av1_fn_0010e218(self->stick, 0.51f, 0.9f);
    Point across;
    across.x = 1.0f - self->point.x;
    across.y = 1.0f - self->point.y;
    put_point(self->stick, across);
    self->f138 = 0.5f;
    av1_fn_001f4060(PS2_ADDR(MOVER(self)->slots), PS2_ADDR(MOVER(self)->aim_pose));
    av1_fn_001f40b0(PS2_ADDR(MOVER(self)->slots), PS2_ADDR(MOVER(self)->aim_look));
    av1_fn_00124080(PS2_ADDR(GAME()->hints), 8, 0, 0.0f);
    self->is_aiming = 1;
}
