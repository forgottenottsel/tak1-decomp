#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { u8 pad0[0xa]; s16 type; } SurfaceInfo;
typedef struct { u8 pad0[0xf0]; s32 info; } Surface;
typedef struct {
    u8 pad0[0x80]; ps2_u128 velocity; u8 pad90[0x14]; s32 surface; u8 pada8[0x1a8]; s32 flags; u8 pad254[0x40]; s32 state;
} Body;
typedef struct { u8 pad0[0x20]; f32 speed; } Tuning;
typedef struct {
    s32 body; u8 pad4[0xe4]; s32 tuning; u8 padec[0xef8]; s32 timer; u8 padfe8[1]; u8 slow; u8 padfea[2]; u8 forced;
    u8 padfed[7]; s32 target; s32 count; u8 padffc[4]; ps2_u128 normal; u8 pad1010[0xb3]; u8 active; u8 started;
    u8 pad10c5[0x13]; f32 fall_speed;
} Slide;

#define BODY(self) ((Body *)PS2_PTR((self)->body))
#define SURFACE_TYPE(body) \
    (((SurfaceInfo *)PS2_PTR(((Surface *)PS2_PTR((body)->surface))->info))->type)

extern void av1_fn_001be168(s32 body, s32 mode, s32 arg);
extern void av1_fn_001f0920(void *self, s32 arg);
extern void av1_fn_001f4370(void *tuning, s32 target, void *out_a, void *out_b);

typedef union { f32 f; u32 u; } FloatBits;

static __inline__ u32 float_exponent(f32 x) {
    FloatBits b;
    b.f = x;
    return (b.u >> 23) & 0xff;
}

/* True when num / den could overflow, or den is zero or denormal. */
static __inline__ u8 division_overflows(f32 num, f32 den) {
    u32 e = float_exponent(den);
    if (e != 0) return !(float_exponent(num) < e + 0x7f);
    return 1;
}

static __inline__ s32 body_is_busy(const Body *body) { return !(body->state < 3); }

static __inline__ void set_y(ps2_u128 *v, f32 y) {
    ps2_u128 q = *v;
    PS2_VU0J_SETI_K(y, q, y);
    *v = q;
}

static __inline__ f32 lane_y(ps2_u128 q) { f32 y; PS2_MMI_PROT3W_W1_NV(y, q); return y; }

static __inline__ ps2_u128 from_f32(f32 f) { ps2_u128 q; PS2_VU0J_QMTC2(q, f); return q; }
static __inline__ f32 lane_x(ps2_u128 q) { f32 x; PS2_VU0J_QMFC2(x, q); return x; }
static __inline__ f32 square_root(f32 x) { f32 r; PS2_FPU_SQRT_S(r, x); return r; }
static __inline__ ps2_u128 square_y(ps2_u128 a) { ps2_u128 r = a; PS2_VU0J_VBCK(mul, y, y, r, a, a); return r; }
static __inline__ ps2_u128 sub_y(ps2_u128 a, ps2_u128 b) { PS2_VU0J_VBCK(sub, y, x, a, a, b); return a; }

/* sqrt(1 - y * y): the horizontal length of a unit vector. */
static __inline__ f32 horizontal_length(ps2_u128 n) { return square_root(lane_x(sub_y(from_f32(1.0f), square_y(n)))); }

/* Starts a slide down the current slope, with a speed chosen from the surface type. */
void func_001ED860(Slide *self) {
    f32 slope[2];

    if (!body_is_busy(BODY(self))) {
        ps2_u128 normal;
        f32 speed, slope_y;
        s32 type;
        const Body *body;

        set_y(&BODY(self)->velocity, self->fall_speed);
        self->slow = 0;
        body = BODY(self);
        speed = ((Tuning *)PS2_PTR(self->tuning))->speed;
        type = SURFACE_TYPE(body);
        if (type == 0x700) {
            speed *= 1.43f;
        } else if (type == 0x701) {
            speed *= 1.43f;
        } else if (type == 0x303) {
            speed *= 1.43f;
        } else if (self->forced == 0) {
            self->slow = 1;
            if (body->flags & 2) speed *= 1.43f;
            else speed *= 0.75f;
        }
        normal = self->normal;
        slope_y = lane_y(normal);
        if (division_overflows(horizontal_length(normal), slope_y)) {
            av1_fn_001be168(self->body, 0, 0);
            return;
        }
        av1_fn_001f4370(&self->tuning, self->target, &slope[0], &slope[1]);
        set_y(&BODY(self)->velocity, speed);
        av1_fn_001be168(self->body, 1, 0);
        av1_fn_001f0920(self, 0);
        self->count = 0;
        self->forced = 0;
        self->active = 1;
        self->started = 1;
    } else {
        av1_fn_001be168(self->body, 0, 0);
    }
    self->timer = 0;
}
