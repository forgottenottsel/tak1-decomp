#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern f32 av1_fn_0037cdc8(f32 x, f32 z);
extern u8 av1_g_00424528[]; /* "fromStance" */
extern u8 av1_g_00424538[]; /* "leapVelX" */
extern u8 av1_g_00424548[]; /* "leapVelY" */
extern u8 av1_g_00424558[]; /* "leapVelZ" */
extern s32 av1_fn_002d13f0(s32 path, ps2_u128 from, ps2_u128 to, const void *velocity, s32 a4, s32 a5, f32 gravity);
extern ps2_u128 av1_fn_001584f8(s32 obj);
extern s32 av1_fn_00182390(s32 kind, ps2_u128 position, s32 owner, f32 heading);
extern void av1_fn_001847e8(s32 obj, s32 state);
extern void av1_fn_002be390(s32 body, s32 a1, const char *name, s32 value);
extern void av1_fn_002be3e0(s32 body, s32 a1, const char *name, f32 value);
extern void av1_fn_0032f820(s32 obj);

typedef struct { u8 pad0[0x8fc]; s32 children[3]; } Spawner;

#define SPAWNER(p) ((Spawner *)PS2_PTR(p))
#define S32AT(p, o) (*(s32 *)PS2_PTR((p) + (o)))
#define F32AT(p, o) (*(f32 *)PS2_PTR((p) + (o)))
#define U16AT(p, o) (*(u16 *)PS2_PTR((p) + (o)))
#define QAT(p, o) (*(ps2_u128 *)PS2_PTR((p) + (o)))

static __inline__ f32 vec_x(ps2_u128 v) { f32 f; PS2_MMI_W0_F(f, v); return f; }
static __inline__ f32 vec_z(ps2_u128 v) { f32 f; PS2_MMI_PEXTUW_Z_W2_NV(f, v); return f; }
static __inline__ f32 vec_y(ps2_u128 v) { f32 f; PS2_MMI_PROT3W_W1_NV(f, v); return f; }
static __inline__ ps2_u128 vec_sub(ps2_u128 a, ps2_u128 b) { ps2_u128 r; PS2_VU0J_V3(sub, xyzw, r, a, b); return r; }

/* Length of a vector, as the bits of a float. */
static __inline__ s32 vec_length(ps2_u128 v) {
    ps2_u128 sum;
    ps2_u128 squares;
    f32 length;
    s32 bits;
    PS2_VU0J_ONE(sum);
    PS2_VU0J_V3(mul, xyzw, squares, v, v);
    PS2_VU0J_ADDAY_MADDZK(sum, squares);
    PS2_VU0J_QMFC2(length, sum);
    PS2_FPU_SQRT_S(length, length);
    PS2_FPU_MFC1(bits, length);
    return bits;
}

static __inline__ f32 as_float(s32 bits) {
    f32 f;
    PS2_BITS_F32(f, bits);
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

static __inline__ void vec_scale(ps2_u128 *v, f32 factor) {
    ps2_u128 k;
    PS2_VU0J_QMTC2(k, factor);
    PS2_VU0J_VBC(mul, x, xyzw, *v, *v, k);
}

/* Gives v length 1, unless it is too short for that. */
static __inline__ void vec_normalize(ps2_u128 *v) {
    s32 length = vec_length(*v);
    if (!division_overflows(1.0f, as_float(length))) {
        vec_scale(v, 1.0f / as_float(length));
    }
}

/* Spawns a gremlin from this object and makes it leap to `target` at `speed`, if a child slot is free. */
void func_00183E30(s32 self, ps2_u128 target, f32 speed) {
    ps2_u128 velocity;
    s32 slot = -1;
    s32 child;
    s32 i;

    for (i = 0; i < 3; i++) {
        if (SPAWNER(self)->children[i] == 0) {
            slot = i;
            break;
        }
    }
    if (slot != -1) {
        ps2_u128 from = av1_fn_001584f8(self);
        s32 rot = self + 0x50;
        child = av1_fn_00182390(0, from, S32AT(self, 0x498), av1_fn_0037cdc8(F32AT(rot, 0x18), F32AT(rot, 0x20)));
        av1_fn_0032f820(child);
        U16AT(S32AT(child, 0xa4), 0x9a) |= U16AT(S32AT(self, 0xa4), 0x9a);
        velocity = vec_sub(target, QAT(self, 0x40));
        vec_normalize(&velocity);
        vec_scale(&velocity, speed);
        av1_fn_002d13f0(child + 0x590, av1_fn_001584f8(self), target, &velocity, 1, 0, -9.8f);
        *(u8 *)PS2_PTR(child + 0x590) = 0;
        QAT(child, 0x80) = velocity;
        av1_fn_002be390(S32AT(child, 0xa4), 0, (const char *)av1_g_00424528, 2);
        av1_fn_001847e8(child, 2);
        av1_fn_002be3e0(S32AT(child, 0xa4), 0, (const char *)av1_g_00424538, vec_x(velocity));
        av1_fn_002be3e0(S32AT(child, 0xa4), 0, (const char *)av1_g_00424548, vec_y(velocity));
        av1_fn_002be3e0(S32AT(child, 0xa4), 0, (const char *)av1_g_00424558, vec_z(velocity));
        S32AT(child, 0x908) = self;
        SPAWNER(self)->children[slot] = child;
    }
}
