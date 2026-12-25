#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { u8 pad00[0x40]; ps2_u128 position; } Actor;
typedef struct {
    s32 actor;           /* 0x0000 */
    u8 pad0004[0x133c];
    f32 screech_time;    /* 0x1340 */
    u8 pad1344[0xc];
    ps2_u128 position;   /* 0x1350 */
    ps2_u128 direction;  /* 0x1360 */
} Rider;

extern u8 av1_g_004261b0[]; /* "Hawk_screech" */
extern u8 av1_g_0042cdf0[8];
extern f32 av1_fn_002c5f90(void *random, f32 low, f32 high);
extern s32 av1_fn_002880d8(const void *sound, void *position, void *direction, s32 a3, f32 volume, f32 delay);

#define RANDOM av1_g_0042cdf0
#define PLACE(self) (((const Actor *)PS2_PTR((self)->actor))->position)

static __inline__ ps2_u128 vector(f32 x, f32 y, f32 z) {
    ps2_u128 v;
    PS2_MMI_PEXTLW_NV(v, z, x);
    PS2_MMI_PEXTLW_NV(v, y, v);
    return v;
}
/* A number plus one part of a vector. */
static __inline__ f32 plus_x(f32 value, ps2_u128 v) { ps2_u128 k; f32 r; PS2_VU0J_QMTC2(k, value); PS2_VU0J_VBC(add, x, x, v, v, k); PS2_VU0J_QMFC2(r, v); return r; }
static __inline__ f32 plus_y(f32 value, ps2_u128 v) { ps2_u128 k; f32 r; PS2_VU0J_QMTC2(k, value); PS2_VU0J_VBC(add, y, x, k, k, v); PS2_VU0J_QMFC2(r, k); return r; }
static __inline__ f32 plus_z(f32 value, ps2_u128 v) { ps2_u128 k; f32 r; PS2_VU0J_QMTC2(k, value); PS2_VU0J_VBC(add, z, x, k, k, v); PS2_VU0J_QMFC2(r, k); return r; }
typedef struct { ps2_u128 q; } Number;
static __inline__ Number number(f32 value) { Number n; PS2_FPU_MFC1_Q(n.q, value); return n; }
static __inline__ f32 value_of(Number n) { f32 r; PS2_MMI_W0_F(r, n.q); return r; }
/* Length of a vector, as the bits of a float. */
static __inline__ Number vec_length(ps2_u128 v) {
    ps2_u128 sum;
    ps2_u128 squares;
    f32 length;
    PS2_VU0J_ONE(sum);
    PS2_VU0J_V3(mul, xyzw, squares, v, v);
    PS2_VU0J_ADDAY_MADDZK(sum, squares);
    PS2_VU0J_QMFC2(length, sum);
    PS2_FPU_SQRT_S(length, length);
    return number(length);
}


/* The same through an integer register, where the exponent is looked at. */
static __inline__ f32 float_of(Number n) { f32 f; PS2_MMI_W0_MOVE_NV(f, n.q); return f; }
static __inline__ u32 exponent(f32 x) {
    union { f32 f; u32 u; } b;
    b.f = x;
    return (b.u >> 23) & 0xff;
}

/* True when num / den could overflow, or den is zero or denormal. */
static __inline__ u8 division_overflows(f32 num, Number den) {
    u32 e = exponent(float_of(den));
    if (e != 0) return !(exponent(num) < e + 0x7f);
    return 1;
}

static __inline__ void vec_scale(ps2_u128 *v, f32 factor) {
    ps2_u128 k;
    PS2_VU0J_QMTC2(k, factor);
    PS2_VU0J_VBC(mul, x, xyzw, *v, *v, k);
}
static __inline__ void vec_normalize(ps2_u128 *v) {
    Number length = vec_length(*v);
    if (!division_overflows(1.0f, length)) vec_scale(v, 1.0f / value_of(length));
}

/* Every minute or two a hawk screeches somewhere above the rider. */
void func_001CC900(Rider *self, f32 step) {
    self->screech_time -= step;
    if (self->screech_time <= 0.0f) {
        f32 x, y, z;

        self->screech_time = av1_fn_002c5f90(RANDOM, 60.0f, 120.0f);
        x = plus_x(av1_fn_002c5f90(RANDOM, -30.0f, 30.0f), PLACE(self));
        y = plus_y(av1_fn_002c5f90(RANDOM, 0.0f, 30.0f), PLACE(self));
        z = plus_z(av1_fn_002c5f90(RANDOM, -30.0f, 30.0f), PLACE(self));
        self->position = vector(x, y, z);
        x = av1_fn_002c5f90(RANDOM, -1.0f, 1.0f);
        y = av1_fn_002c5f90(RANDOM, -1.0f, 1.0f);
        z = av1_fn_002c5f90(RANDOM, -1.0f, 1.0f);
        self->direction = vector(x, y, z);
        vec_normalize(&self->direction);
        av1_fn_002880d8(av1_g_004261b0, &self->position, &self->direction, 0, 1.0f, 0.0f);
    }
}
