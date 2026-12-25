#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { f32 v[3]; } Vec3;
typedef struct { f32 m[9]; } Mat3;
typedef struct { char c[8]; } Name;

/* What the collision shape reports about its box. */
typedef struct {
    s32 pad00;
    Vec3 low;               /* 0x04 */
    Vec3 high;              /* 0x10 */
    s32 pad1c[2];
    s32 center;             /* 0x24 */
} Box;

/* The drawn effect. */
typedef struct {
    u8 pad00[0x50];
    Vec3 center;            /* 0x50 */
    f32 size;               /* 0x5c */
    Vec3 low;               /* 0x60 */
    Vec3 high;              /* 0x6c */
    u8 pad78[0x1c];
    s32 emitter;            /* 0x94 */
} Model;

typedef struct {
    u8 pad000[0x40];
    ps2_u128 position;      /* 0x040 */
    Mat3 basis;             /* 0x050 */
    u8 pad074[0x30];
    s32 model;              /* 0x0a4 */
    u8 pad0a8[0x148];
    s32 shape_methods;      /* 0x1f0: the collision shape embedded here */
    u8 pad1f4[0xac];
    ps2_u128 middle;        /* 0x2a0 */
    ps2_u128 middle_offset; /* 0x2b0 */
    u8 pad2c0[0x1e4];
    s32 mode;               /* 0x4a4 */
    s32 effect;             /* 0x4a8 */
    u8 pad4ac[0x3c];
    f32 radius_squared;     /* 0x4e8 */
    f32 power;              /* 0x4ec */
    f32 power_rate;         /* 0x4f0 */
} Projectile;

extern void av1_fn_0019fc88(void *);
extern void av1_fn_00327f48(void *, f32);
extern void av1_fn_00328098(void *, f32);
extern void av1_fn_003281e8(void *, f32);
extern const char av1_g_004253c0[];
extern const f32 av1_g_004253c8[]; /* what a division by zero gives */

#define S32_AT(p, o) (*(s32 *)PS2_PTR((p) + (o)))
#define S16_AT(p, o) (*(s16 *)PS2_PTR((p) + (o)))
#define MODEL(self) ((Model *)PS2_PTR((self)->model))

static __inline__ u32 exponent(f32 x) {
    union { f32 f; u32 u; } b;
    b.f = x;
    return (b.u >> 23) & 0xff;
}

/* True when n / d would overflow, or d is zero. */
static __inline__ u8 bad_div(f32 n, f32 d) {
    u32 e = exponent(d);
    if (e != 0) return !(exponent(n) < e + 0x7f);
    return 1;
}

static __inline__ f32 lane_x(ps2_u128 v) {
    f32 x;
    PS2_MMI_W0_F(x, v);
    return x;
}
static __inline__ f32 lane_y(ps2_u128 v) {
    f32 y;
    PS2_MMI_PROT3W_W1_NV(y, v);
    return y;
}
static __inline__ f32 lane_z(ps2_u128 v) {
    f32 z;
    PS2_MMI_PEXTUW_Z_W2_NV(z, v);
    return z;
}
static __inline__ ps2_u128 vector(f32 x, f32 y, f32 z) {
    ps2_u128 v;
    PS2_MMI_PEXTLW_NV(v, z, x);
    PS2_MMI_PEXTLW_NV(v, y, v);
    return v;
}
static __inline__ ps2_u128 rotate(ps2_u128 v, const Mat3 *by) {
    f32 x = lane_x(v), y = lane_y(v), z = lane_z(v);
    return vector(x * by->m[0] + y * by->m[3] + z * by->m[6],
                  x * by->m[1] + y * by->m[4] + z * by->m[7],
                  x * by->m[2] + y * by->m[5] + z * by->m[8]);
}
static __inline__ ps2_u128 add(ps2_u128 a, ps2_u128 b) {
    PS2_VU0J_V3(add, xyzw, a, a, b);
    return a;
}

static __inline__ void set(Vec3 *to, f32 x, f32 y, f32 z) {
    to->v[0] = x;
    to->v[1] = y;
    to->v[2] = z;
}
static __inline__ const Vec3 *times(Vec3 *to, const Vec3 *a, const Vec3 *b) {
    set(to, a->v[0] * b->v[0], a->v[1] * b->v[1], a->v[2] * b->v[2]);
    return to;
}
static __inline__ f32 total(const Vec3 *a) { return a->v[0] + a->v[1] + a->v[2]; }
static __inline__ f32 length(const Vec3 *a) {
    Vec3 squares;
    f32 len;
    PS2_FPU_SQRT_S(len, total(times(&squares, a, a)));
    return len;
}

static __inline__ const Box *box_of(Projectile *self) {
    s32 shape = PS2_ADDR(&self->shape_methods);
    s32 methods = self->shape_methods;
    return (const Box *)PS2_PTR(PS2_CALLFN(s32, (s32), S32_AT(methods, 0x7c))(shape + S16_AT(methods, 0x78)));
}
static __inline__ const Vec3 *center_of(Projectile *self) { return (const Vec3 *)PS2_PTR(box_of(self)->center); }

/* Turns the projectile into a blast of the given radius and height that loses its power over `time`. */
void func_0019F570(Projectile *self, f32 radius, f32 height, f32 power, f32 time) {
    Vec3 corner;
    ps2_u128 offset;
    f32 diameter;

    self->effect = 1;
    self->mode = 0;
    *(Name *)PS2_PTR(MODEL(self)->emitter + 0x20) = *(const Name *)av1_g_004253c0;
    av1_fn_0019fc88(self);
    self->power = power;
    if (bad_div(power, time)) self->power_rate = av1_g_004253c8[0];
    else self->power_rate = self->power / time;
    diameter = radius + radius;
    av1_fn_00327f48(self, diameter);
    av1_fn_00328098(self, height);
    av1_fn_003281e8(self, diameter);
    offset = vector(0.0f, height * 0.5f, 0.0f);
    self->middle_offset = offset;
    self->middle = add(rotate(offset, &self->basis), self->position);
    {
        Model *model = MODEL(self);
        const Vec3 *center = center_of(self);
        const Vec3 *low = &box_of(self)->low;
        set(&corner, center->v[0] + low->v[0], center->v[1] + low->v[1], center->v[2] + low->v[2]);
        model->low = corner;
    }
    {
        Model *model = MODEL(self);
        const Vec3 *center = center_of(self);
        const Vec3 *high = &box_of(self)->high;
        set(&corner, center->v[0] + high->v[0], center->v[1] + high->v[1], center->v[2] + high->v[2]);
        model->high = corner;
    }
    {
        Model *model = MODEL(self);
        model->center = *center_of(self);
    }
    {
        Model *model = MODEL(self);
        model->size = length(&box_of(self)->high);
    }
    self->radius_squared = radius * radius;
}
