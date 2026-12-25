#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

/* 0x14bda8: an attack reaches a target. The target is hit and pushed, or, when it is stronger than the attack, the
 * attack pops like a balloon. */

typedef struct {
    f32 unk_00[6];
    f32 normal[3];      /* 0x18 */
    f32 unk_24[3];
} Contact;              /* 0x30 */

typedef struct {
    s32 unk_00[12];
} Part;                 /* 0x30 */

typedef struct {
    s32 kind;           /* 0x00 */
    u8 pad_04[0x54];
    s32 flags;          /* 0x58 */
    u8 pad_5c[0x14];
    u32 strength;       /* 0x70 */
    u8 pad_74[0xc];
    ps2_u128 lift;      /* 0x80, added to the direction of the push */
    f32 push;           /* 0x90 */
    u8 adds_speed;      /* 0x94: the push includes the target's own speed */
} AttackType;

typedef struct {
    u8 pad_00[0x30];
    ps2_u128 position;  /* 0x30 */
} Bone;

typedef struct {
    s32 unk_00;
    s32 unk_04;
    s32 count;          /* 0x08 */
    s32 bones;          /* 0x0c */
} Skeleton;

typedef struct {
    s32 skeleton;       /* 0x00 */
} Model;

typedef struct {
    s32 type;           /* 0x00 */
    u8 pad_04[0x2c];
    s32 model;          /* 0x30 */
} Attack;

typedef struct {
    u8 pad_00[0x108];
    u16 toughness;      /* 0x108 */
} TargetType;

typedef struct {
    u8 pad_00[0x40];
    ps2_u128 position;  /* 0x40 */
    u8 pad_50[0x30];
    ps2_u128 speed;     /* 0x80 */
    u8 pad_90[0x14];
    s32 type;           /* 0xa4 */
} Target;

enum { FLAT_PUSH = 0x40, KIND_WAIST_HIGH = 15 };

extern "C" {
extern u8 av1_g_00422a70[];
extern u8 av1_g_00422dc0[];
extern s32 av1_fn_0014fe20(void *self, void *target, s32 a2, void *contact, void *part, void *point, s32 index, void *pops);
extern void av1_fn_0014b9f8(void *type, void *part, ps2_u128 point, ps2_u128 push, ps2_u128 spin, void *target, void *self, s32 t3,
                            s32 last);
extern void av1_fn_0014fbf8(void *self);
extern s32 av1_fn_002a2f48(const void *name, void *position, s32 a2, s32 a3, s32 t0, s32 t1, f32 delay, f32 r, f32 g, f32 b, s32 t2,
                            s32 t3, s32 last);
extern s32 av1_fn_00288230(const void *name, ps2_u128 position, s32 a2);
}

static __inline__ f32 as_float(s32 bits) { f32 f; PS2_BITS_F32(f, bits); return f; }
static __inline__ u32 exponent(f32 x) {
    union { f32 f; u32 u; } b;
    b.f = x;
    return (b.u >> 23) & 0xff;
}
/* True when num / den could overflow, or den is zero or denormal. */
static __inline__ bool division_overflows(f32 num, f32 den) {
    u32 e = exponent(den);
    if (e != 0) return !(exponent(num) < e + 0x7f);
    return true;
}
static __inline__ s32 vec_length(ps2_u128 v) {
    ps2_u128 one;
    ps2_u128 squares;
    f32 length;
    s32 bits;
    PS2_VU0J_ONE(one);
    PS2_VU0J_V3(mul, xyzw, squares, v, v);
    PS2_VU0J_ADDAY_MADDZK(one, squares);
    PS2_VU0J_QMFC2(length, one);
    PS2_FPU_SQRT_S(length, length);
    PS2_FPU_MFC1(bits, length);
    return bits;
}
static __inline__ void vec_scale(ps2_u128 *v, f32 s) {
    ps2_u128 k;
    ps2_u128 r = *v;
    PS2_VU0J_QMTC2(k, s);
    PS2_VU0J_VBC(mul, x, xyzw, r, r, k);
    *v = r;
}
static __inline__ void vec_normalize(ps2_u128 *v) {
    s32 length = vec_length(*v);
    if (!division_overflows(1.0f, as_float(length))) {
        vec_scale(v, 1.0f / as_float(length));
    }
}
static __inline__ const Bone *bone_at(const Skeleton *s, s32 i) { return (const Bone *)PS2_PTR(s->bones) + i; }
static __inline__ f32 lane_x(ps2_u128 v) { f32 x; PS2_MMI_W0_F(x, v); return x; }
static __inline__ f32 lane_y(ps2_u128 v) { f32 y; PS2_MMI_PROT3W_W1_NV(y, v); return y; }
static __inline__ f32 lane_z(ps2_u128 v) { f32 z; PS2_MMI_PEXTUW_Z_W2_NV(z, v); return z; }
static __inline__ ps2_u128 vec_make(f32 x, f32 y, f32 z) {
    ps2_u128 v;
    PS2_MMI_PEXTLW_NV(v, z, x);
    PS2_MMI_PEXTLW_NV(v, y, v);
    return v;
}
static __inline__ ps2_u128 contact_normal(const Contact *c) { return vec_make(c->normal[0], c->normal[1], c->normal[2]); }
static __inline__ void vec_add(ps2_u128 *v, ps2_u128 by) {
    ps2_u128 r = *v;
    PS2_VU0J_V3(add, xyzw, r, r, by);
    *v = r;
}
static __inline__ void vec_set_y(ps2_u128 *v, f32 y) {
    ps2_u128 r = *v;
    PS2_VU0J_SETI_K(y, r, y);
    *v = r;
}
static __inline__ f32 magnitude(f32 a) { f32 r; PS2_FPU_ABS_S(r, a); return r; }
static __inline__ bool nearly_zero(f32 v) { return magnitude(v) < 1e-7f; }
static __inline__ bool vec_is_zero(ps2_u128 v) {
    return nearly_zero(lane_x(v)) && nearly_zero(lane_y(v)) && nearly_zero(lane_z(v));
}
static __inline__ f32 vec_y_plus(ps2_u128 v, f32 by) {
    ps2_u128 k;
    ps2_u128 r;
    f32 y;
    PS2_VU0J_QMTC2(k, by);
    PS2_VU0J_VBC(add, y, x, r, k, v);
    PS2_VU0J_QMFC2(y, r);
    return y;
}
static __inline__ ps2_u128 vec_middle(ps2_u128 from, ps2_u128 to) {
    ps2_u128 r;
    PS2_VU0J_V3(add, xyzw, r, to, from);
    vec_scale(&r, 0.5f);
    return r;
}

extern "C" void func_0014BDA8(Attack *self, Target *target, s32 a2, s32 a3, const ps2_u128 *direction, s16 index, u8 *popped, s32 t3,
                   f32 force, s32 last) {
    Contact contact;
    Part part;
    u8 pops = 0;
    ps2_u128 point;
    ps2_u128 push;
    const TargetType *target_type;
    const AttackType *type;

    (void)a3;
    if (!av1_fn_0014fe20(self, target, a2, &contact, &part, &point, index, &pops)) return;
    target_type = (const TargetType *)PS2_PTR(target->type);
    type = (const AttackType *)PS2_PTR(self->type);
    if (type->strength < target_type->toughness || *popped) {
        if (direction == 0) {
            push = contact_normal(&contact);
            vec_normalize(&push);
        } else {
            ps2_u128 wanted = *direction;
            push = wanted; /* straight up when it has no length */
            if (vec_is_zero(wanted)) push = vec_make(0.0f, 1.0f, 0.0f);
        }
        if (type->flags & FLAT_PUSH) vec_set_y(&push, 0.0f);
        vec_add(&push, type->lift);
        vec_scale(&push, type->push * force);
        if (type->adds_speed) vec_add(&push, target->speed);
        if (type->kind == KIND_WAIST_HIGH) {
            vec_set_y(&point, vec_y_plus(target->position, 0.5f));
            vec_set_y(&push, 0.0f);
        }
        av1_fn_0014b9f8((void *)type, &part, point, push, vec_make(0.0f, 0.0f, 0.0f), target, self, t3, last);
        av1_fn_0014fbf8(self);
    } else if (pops) {
        const Skeleton *skeleton = (const Skeleton *)PS2_PTR(((Model *)PS2_PTR(self->model))->skeleton);
        const Bone *last = bone_at(skeleton, skeleton->count - 1);
        const Bone *before = bone_at(skeleton, skeleton->count - 2);
        ps2_u128 middle = vec_middle(before->position, last->position);
        av1_fn_002a2f48(av1_g_00422a70, &middle, 0, 0, 0, 0, 0.0f, 1.0f, 1.0f, 1.0f, 0, -1, 0);
        av1_fn_00288230(av1_g_00422dc0, middle, 0);
        *popped = 1;
        av1_fn_0014fbf8(self);
    }
}
