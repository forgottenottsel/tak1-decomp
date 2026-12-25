#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct {
    f32 m[9];
} Mat3;

typedef struct {
    u8 pad_000[0x40];
    ps2_u128 position;  /* 0x040 */
    Mat3 rotation;      /* 0x050 */
    u8 pad_074[0x0c];
    ps2_u128 velocity;  /* 0x080 */
    u8 pad_090[0x14];
    s32 animator;       /* 0x0a4 */
    u8 pad_0a8[0x1c];
    u8 sound[0x10];     /* 0x0c4 */
    u8 pad_0d4[0x6f4];
    s32 kind;           /* 0x7c8 */
    u8 pad_7cc[8];
    f32 life;           /* 0x7d4 */
    u8 pad_7d8[0x32];
    u8 armoured;        /* 0x80a */
    u8 lost[6];         /* 0x80b: by piece of armour */
    u8 pad_811[4];
    u8 unk_815;
} Gremlin;

typedef struct {
    u8 pad_000[0x1b0];
    u8 charged;         /* 0x1b0 */
} Weapon;

typedef struct {
    u8 pad_0000[0x40];
    ps2_u128 position;  /* 0x0040 */
    Mat3 rotation;      /* 0x0050 */
    u8 pad_0074[0x1f60];
    s32 weapon;         /* 0x1fd4 */
    u8 pad_1fd8[8];
    Weapon own_weapon;  /* 0x1fe0 */
} Actor;

typedef struct {
    s32 kind;           /* 0x00 */
} Attack;

typedef struct {
    s32 attack;         /* 0x00: Attack */
} Hit;

enum { FLYER = 2, STRONG = 3 };

extern f32 av1_gp_00424408;
extern f32 av1_gp_0042440c;
extern f32 av1_gp_00424410;
extern f32 av1_gp_00424414;
extern f32 av1_gp_00424418;
extern const char av1_g_003f9c40[]; /* "strong_armour_hit" */
extern const char av1_g_00424658[]; /* "stunTime" */
extern const char av1_g_004246a8[]; /* "flying_grem_die" */
extern const char av1_g_004246b8[]; /* "grem_die" */
extern const char av1_g_00424710[]; /* "fromBehind" */
extern const char av1_g_00424720[]; /* "strong_grem_hit" */
extern const char av1_g_00424730[]; /* "flying_grem_hit" */
extern const char av1_g_00424740[]; /* "grem_hit" */
extern void av1_fn_001847e8(s32 self, s32 state);
extern s32 av1_fn_00188f80(s32 self);
extern void av1_fn_00188fc0(s32 self, s32 piece);
extern void av1_fn_00189a38(s32 self);
extern void av1_fn_00189ad8(s32 self, s32 a);
extern void av1_fn_0018a2d0(s32 self);
extern s32 av1_fn_0018a918(s32 self);
extern void av1_fn_002be390(s32 animator, s32 layer, const char *name, s32 value);
extern void av1_fn_002be3e0(s32 animator, s32 layer, const char *name, f32 value);
extern s32 av1_fn_002dccf0(s32 self, s32 name, s32 a, s32 b, s32 c);
extern void av1_fn_002de9f0(void *sound, const char *name);
extern void av1_fn_0030c308(s32 self, s32 a);
extern void av1_fn_00329d50(s32 self, void *point, f32 a, f32 b);

static __inline__ ps2_u128 vector(f32 x, f32 y, f32 z) {
    ps2_u128 t;
    PS2_MMI_PEXTLW_NV(t, z, x);
    PS2_MMI_PEXTLW_NV(t, y, t);
    return t;
}

static __inline__ ps2_u128 add(ps2_u128 a, ps2_u128 b) { PS2_VU0J_V3(add, xyzw, a, a, b); return a; }
static __inline__ ps2_u128 subtract(ps2_u128 a, ps2_u128 b) { PS2_VU0J_V3(sub, xyzw, b, a, b); return b; }

static __inline__ ps2_u128 times(ps2_u128 v, f32 k) {
    ps2_u128 q;
    PS2_VU0J_QMTC2(q, k);
    PS2_VU0J_VBC(mul, x, xyzw, v, v, q);
    return v;
}

/* Where something faces: the third row of its rotation. */
static __inline__ ps2_u128 forward(const Mat3 *of) { return vector(of->m[6], of->m[7], of->m[8]); }

static __inline__ f32 dot(ps2_u128 a, ps2_u128 b) {
    ps2_u128 one, products, result;
    f32 sum;
    PS2_VU0J_ACC(acc);
    PS2_VU0J_ONE(one);
    PS2_VU0J_V3(mul, xyzw, products, a, b);
    PS2_VU0J_ADDAY_H(acc, products);
    PS2_VU0J_MADDZ_H(result, one, acc, products);
    PS2_VU0J_QMFC2(sum, result);
    return sum;
}

/* Length of a vector, as the bits of a float. */
static __inline__ s32 length(ps2_u128 v) {
    f32 root;
    s32 bits;
    root = dot(v, v);
    PS2_FPU_SQRT_S(root, root);
    PS2_FPU_MFC1(bits, root);
    return bits;
}

static __inline__ f32 as_float(s32 bits) { f32 f; PS2_BITS_F32(f, bits); return f; }

static __inline__ u32 exponent(f32 x) {
    union { f32 f; u32 u; } b;
    b.f = x;
    return (b.u >> 23) & 0xff;
}

/* True when n / d could overflow, or d is zero or denormal. */
static __inline__ u8 division_overflows(f32 n, f32 d) {
    u32 e = exponent(d);
    if (e != 0) return !(exponent(n) < e + 0x7f);
    return 1;
}

static __inline__ void scale(ps2_u128 *v, f32 k) {
    ps2_u128 q;
    PS2_VU0J_QMTC2(q, k);
    PS2_VU0J_VBC(mul, x, xyzw, *v, *v, q);
}

static __inline__ void normalize(ps2_u128 *v) {
    s32 size = length(*v);
    if (!division_overflows(1.0f, as_float(size))) scale(v, 1.0f / as_float(size));
}

/* The same, moved to a float register at once. */
static __inline__ f32 to_float(s32 bits) { f32 f; PS2_FPU_MTC1(f, bits); return f; }
/* The same way, one long. */
static __inline__ ps2_u128 direction(ps2_u128 v) { return times(v, 1.0f / to_float(length(v))); }

static __inline__ void set_x(ps2_u128 *v, f32 to) { ps2_u128 r = *v; PS2_VU0J_SETI_K(x, r, to); *v = r; }
static __inline__ void set_y(ps2_u128 *v, f32 to) { ps2_u128 r = *v; PS2_VU0J_SETI_K(y, r, to); *v = r; }
static __inline__ void set_z(ps2_u128 *v, f32 to) { ps2_u128 r = *v; PS2_VU0J_SETI_K(z, r, to); *v = r; }

/* A number in lane x. */
static __inline__ ps2_u128 number(f32 k) { ps2_u128 q; PS2_VU0J_QMTC2(q, k); return q; }
static __inline__ f32 lane(ps2_u128 v) { f32 f; PS2_VU0J_QMFC2(f, v); return f; }

/* One lane times a number, in lane x. */
static __inline__ ps2_u128 x_times(ps2_u128 v, ps2_u128 k) { ps2_u128 r; PS2_VU0J_VBC(mul, x, x, r, v, k); return r; }
static __inline__ ps2_u128 y_times(ps2_u128 v, ps2_u128 k) { ps2_u128 r; PS2_VU0J_VBC(mul, y, x, r, k, v); return r; }
static __inline__ ps2_u128 z_times(ps2_u128 v, ps2_u128 k) { ps2_u128 r; PS2_VU0J_VBC(mul, z, x, r, k, v); return r; }

static __inline__ void put_x(ps2_u128 *v, ps2_u128 from) { ps2_u128 r = *v; PS2_VU0J_VBCK_VF0(add, x, x, r, from); *v = r; }
static __inline__ void put_z(ps2_u128 *v, ps2_u128 from) { ps2_u128 r = *v; PS2_VU0J_VBCK_VF0(add, x, z, r, from); *v = r; }

/* Changes how far a push goes, not how high. */
static __inline__ void scale_flat(ps2_u128 *v, f32 k) {
    put_x(v, x_times(*v, number(k)));
    put_z(v, z_times(*v, number(k)));
}

/* Charge of the weapon the actor was built with; 0 when it holds another one. */
static __inline__ u8 own_charge(const Actor *actor) {
    if (((const Weapon *)PS2_PTR(actor->weapon)) == &actor->own_weapon) return ((const Weapon *)PS2_PTR(actor->weapon))->charged;
    return 0;
}

#define KIND(hit) (((const Attack *)PS2_PTR((hit)->attack))->kind)

/* Pushes a gremlin away from a hit, stuns it, takes life from it, and lets a strong one lose armour. Returns whether the hit came
 * from behind. */
s32 func_0018B3C8(s32 object, s32 attacker_object, s32 hit_address, ps2_u128 at, ps2_u128 way, f32 damage, f32 force, ps2_u128 impulse,
                  s32 flags) {
    Gremlin *self = (Gremlin *)PS2_PTR(object);
    const Actor *attacker = (const Actor *)PS2_PTR(attacker_object);
    const Hit *hit = (const Hit *)PS2_PTR(hit_address);
    ps2_u128 push, place;
    s32 behind; /* chooses the animation */
    s32 result;

    (void)at; (void)way; (void)force; (void)impulse; (void)flags;
    push = forward(&attacker->rotation);
    set_y(&push, 0.0f);
    normalize(&push);
    if (KIND(hit) == 0 || KIND(hit) == 0x16 || KIND(hit) == 0x18 || KIND(hit) == 0x17) {
        set_y(&push, 1.5f);
        scale_flat(&push, 1.5f);
    } else if (KIND(hit) == 0x1b) {
        set_y(&push, 3.0f);
        scale_flat(&push, 1.5f);
    } else if (KIND(hit) == 0x2c) {
        f32 left = self->life - damage;
        set_y(&push, 3.0f);
        scale_flat(&push, 0.75f);
        if (left <= 0.0f) scale(&push, 2.0f);
    } else if (KIND(hit) == 8 || KIND(hit) == 0x34 || KIND(hit) == 0x35) {
        set_y(&push, 4.0f);
        scale_flat(&push, 4.0f);
    } else if (KIND(hit) == 0x3b) {
        push = subtract(self->position, attacker->position);
        set_y(&push, 0.0f);
        normalize(&push);
        set_y(&push, 3.0f);
        scale_flat(&push, 4.0f);
    }
    if (self->kind == STRONG && (KIND(hit) == 0x34 || KIND(hit) == 0)) scale_flat(&push, 0.01f);
    if (self->kind == STRONG && !own_charge(attacker)) {
        set_x(&push, lane(x_times(push, number(1.0f))) * (1.0f / 3.0f));
        set_z(&push, lane(z_times(push, number(1.0f))) * (1.0f / 3.0f));
        set_y(&push, lane(y_times(push, number(2.0f))) * (1.0f / 3.0f));
    }
    av1_fn_0030c308(object, 0);

    /* The game keeps both the facing and, below, the middle of the hit in `place`: it writes the facing to the same slot. */
    place = forward(&self->rotation);
    if (dot(place, push) > 0.0f) {
        result = 1;
        behind = 1;
        place = add(self->position, direction(push));
        av1_fn_002be390(self->animator, 0, av1_g_00424710, 1);
    } else {
        result = 0;
        behind = 0;
        place = subtract(self->position, direction(push));
        av1_fn_002be390(self->animator, 0, av1_g_00424710, 0);
    }
    if (KIND(hit) != 0x1b) self->unk_815 = 0;

    switch (KIND(hit)) {
    case 0:
        damage = 0.0f;
        av1_fn_002be3e0(self->animator, 0, av1_g_00424658, av1_gp_00424410);
        av1_fn_002dccf0(object, 0xb00, 1, 0, 0);
        break;
    case 0x16:
    case 0x17:
    case 0x18:
    case 0x1b:
        av1_fn_001847e8(object, 3);
        av1_fn_002be3e0(self->animator, 0, av1_g_00424658, av1_gp_00424408);
        av1_fn_002dccf0(object, 0x900, 1, 0, 0);
        break;
    case 0x3b:
        damage = 0.0f;
        /* fall through */
    case 8:
    case 0x2c:
    case 0x34:
    case 0x35:
        if (self->kind == STRONG && own_charge(attacker)) {
            av1_fn_001847e8(object, 3);
            if (behind) {
                av1_fn_002dccf0(object, 0xd00, 0, 0, 0);
            } else {
                av1_fn_002dccf0(object, 0xf00, 0, 0, 0);
            }
            if (!av1_fn_00188f80(object)) av1_fn_00189a38(object);
        } else {
            av1_fn_001847e8(object, 3);
            if (self->kind == STRONG && KIND(hit) != 0x3b) {
                av1_fn_002be3e0(self->animator, 0, av1_g_00424658, 0.0f);
                av1_fn_002dccf0(object, 0xa00, 1, 0, 0);
            } else {
                if (KIND(hit) == 0x3b) {
                    av1_fn_002be3e0(self->animator, 0, av1_g_00424658, av1_gp_00424418);
                } else {
                    av1_fn_002be3e0(self->animator, 0, av1_g_00424658, av1_gp_0042440c);
                }
                av1_fn_002dccf0(object, 0xa00, 0, 0, 0);
            }
        }
        break;
    case 1:
    case 0x38:
    case 0x3a:
        if (self->kind == STRONG && !av1_fn_00188f80(object)) {
            av1_fn_002dccf0(object, 0xb00, 0, 0, 0);
        } else {
            av1_fn_0018a2d0(object);
        }
        break;
    case 4:
    case 5:
        if (self->kind == STRONG && !av1_fn_00188f80(object)) {
            av1_fn_002dccf0(object, 0xb00, 0, 0, 0);
        } else {
            av1_fn_002be3e0(self->animator, 0, av1_g_00424658, av1_gp_00424414);
            av1_fn_0018a918(object);
            av1_fn_002dccf0(object, 0xc00, 1, 0, 0);
        }
        break;
    default:
        damage = 0.0f;
        break;
    }

    self->velocity = push;
    av1_fn_00329d50(object, &place, 0.0f, 0.0f);
    if (self->kind == STRONG && !av1_fn_00188f80(object)) damage = 0.0f;
    self->life -= damage;
    if (self->life <= 0.0f) {
        av1_fn_00189ad8(object, 0);
    } else if (self->kind == STRONG && KIND(hit) != 0x3b) {
        av1_fn_00189ad8(object, 1);
    }

    if (self->kind == STRONG) {
        if (self->armoured && !av1_fn_00188f80(object)) av1_fn_002de9f0(self->sound, av1_g_003f9c40);
        av1_fn_002de9f0(self->sound, av1_g_00424720);
    } else if (self->kind == FLYER) {
        if (self->life <= 0.0f) {
            av1_fn_002de9f0(self->sound, av1_g_004246a8);
        } else {
            av1_fn_002de9f0(self->sound, av1_g_00424730);
        }
    } else {
        if (self->life <= 0.0f) {
            av1_fn_002de9f0(self->sound, av1_g_004246b8);
        } else {
            av1_fn_002de9f0(self->sound, av1_g_00424740);
        }
    }

    if (self->kind == STRONG && !av1_fn_00188f80(object) && (KIND(hit) == 0x2c || KIND(hit) == 8 || KIND(hit) == 0x35)) {
        if (!self->lost[2] || !self->lost[3] || !self->lost[4] || !self->lost[5]) {
            av1_fn_00188fc0(object, 2);
            av1_fn_00188fc0(object, 3);
            av1_fn_00188fc0(object, 4);
            av1_fn_00188fc0(object, 5);
        } else if (!self->lost[0]) {
            av1_fn_00188fc0(object, 0);
            av1_fn_00188fc0(object, 1);
        }
    }
    return result;
}
