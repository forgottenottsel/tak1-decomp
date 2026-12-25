#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct {
    s32 type;
} Object;

typedef struct {
    u8 pad00[0x20];
    s32 kind;         /* 0x20 */
} Surface;

typedef struct {
    u8 pad00[0x28];
    s32 surface;      /* 0x28: address */
} Contact;

typedef struct {
    u8 pad00[0x28];
    s32 contact;      /* 0x28: address */
} Touch;

typedef struct {
    u8 pad000[0x40];
    ps2_u128 position; /* 0x040 */
    u8 pad050[0x239];
    u8 hit;            /* 0x289 */
} Shot;

#define PLANE 2

extern s32 av1_g_0042c804; /* the class that can be hit: mask */
extern s32 av1_g_0042c800; /* and number */
extern ps2_u128 av1_fn_00243a60(void *surface); /* its normal */
extern void av1_fn_0032ede8(void *shot, ps2_u128 position, ps2_u128 direction, s32 a3, void *victim);

/* A float in the low word of a register, and back. */
static __inline__ ps2_u128 number(f32 v) { ps2_u128 q; PS2_FPU_MFC1_Q(q, v); return q; }
static __inline__ f32 lane_x(ps2_u128 v) { f32 f; PS2_MMI_W0_F(f, v); return f; }
/* The same float, still in a general register: for looking at its bits. */
static __inline__ f32 word_x(ps2_u128 v) { f32 f; PS2_MMI_W0_MOVE_NV(f, v); return f; }
static __inline__ ps2_u128 vec_pack(f32 x, f32 y, f32 z) {
    ps2_u128 q;

    PS2_MMI_PEXTLW_NV(q, z, x);
    PS2_MMI_PEXTLW_NV(q, y, q);
    return q;
}

/* Length of a vector. */
static __inline__ ps2_u128 vec_length(ps2_u128 v) {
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

/* Gives v length 1 and returns 1, unless it is too short for that. */
static __inline__ u8 vec_normalize(ps2_u128 *v) {
    ps2_u128 length = vec_length(*v);
    if (!division_overflows(1.0f, word_x(length))) {
        vec_scale(v, 1.0f / lane_x(length));
        return 1;
    }
    return 0;
}

static __inline__ void vec_set(ps2_u128 *v, f32 x, f32 y, f32 z) {
    *v = vec_pack(x, y, z);
}

/* A shot has touched something: it bursts there, away from the surface when that is a plane. */
void func_0032EC58(Shot *shot, Object *object, Touch *touch) {
    ps2_u128 direction;
    ps2_u128 position;
    Object *victim;
    Contact *contact;

    victim = 0;
    if ((object->type & av1_g_0042c804) == av1_g_0042c800) victim = object;
    vec_set(&direction, 0.0f, 1.0f, 0.0f);
    position = shot->position;
    contact = (Contact *)PS2_PTR(touch->contact);
    if (contact && ((Surface *)PS2_PTR(contact->surface))->kind == PLANE) {
        direction = av1_fn_00243a60(PS2_PTR(contact->surface));
        if (!vec_normalize(&direction)) vec_set(&direction, 0.0f, 1.0f, 0.0f);
    }
    av1_fn_0032ede8(shot, position, direction, 0, victim);
    shot->hit = 1;
}
