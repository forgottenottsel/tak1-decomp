#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern "C" {
extern void av1_fn_0014fc30(s32 weapon);
extern s32 av1_fn_00151690(s32 list, s32 index);
extern ps2_u128 av1_fn_001584f8(s32 self);
extern void av1_fn_0030f138(void);
extern f32 av1_g_0043f9bc[];   /* seconds since the last frame */
}

typedef struct { s16 delta; s16 index; s32 fn; } Method;
typedef struct { u8 pad00[0x10]; Method fire; } WeaponTable;          /* 0x10 */
typedef struct { u8 pad00[0x54]; f32 spread; } WeaponType;            /* 0x54 */
typedef struct { s32 type; u8 pad04[0x50]; s32 table; } Weapon;       /* 0x54 */
typedef struct {
    u8 pad000[0x650];
    u8 weapons[0x100];     /* 0x650 */
    s32 state;             /* 0x750 */
    s32 target;            /* 0x754 */
    u8 slot;               /* 0x758 */
    u8 pad759[3];
    f32 power;             /* 0x75c */
    u8 straight_up;        /* 0x760 */
    u8 firing;             /* 0x761 */
    u8 pad762[0xe];
    ps2_u128 muzzle;       /* 0x770 */
    u8 aimed;              /* 0x780 */
} Shooter;

static __inline__ u32 float_exponent(f32 x) {
    union { f32 f; u32 u; } b;
    b.f = x;
    return (b.u >> 23) & 0xff;
}

/* A number kept in a general register, as this compiler keeps the result of a vector function. */
typedef ps2_u128 Number;
static __inline__ Number number(f32 value) { Number n; PS2_FPU_MFC1_Q(n, value); return n; }
static __inline__ f32 value_of(Number n) { f32 r; PS2_MMI_W0_F(r, n); return r; }
/* The same through an integer register, where the exponent is looked at. */
static __inline__ f32 float_of(Number n) { f32 f; PS2_MMI_W0_MOVE_NV(f, n); return f; }

/* True when num / den could overflow, or den is zero or denormal. */
static __inline__ bool div_is_unsafe(f32 num, Number den) {
    u32 e = float_exponent(float_of(den));
    if (e != 0) return !(float_exponent(num) < e + 0x7f);
    return true;
}

/* Length of a vector. */
static __inline__ Number vec_length(ps2_u128 v) {
    ps2_u128 sum;
    ps2_u128 squares;
    f32 length;
    PS2_VU0J_ACC(acc);
    PS2_VU0J_V3(mul, xyzw, squares, v, v);
    PS2_VU0J_ONE(sum);
    PS2_VU0J_ADDAY_H(acc, squares);
    PS2_VU0J_MADDZ_H(sum, sum, acc, squares);
    PS2_VU0J_QMFC2(length, sum);
    PS2_FPU_SQRT_S(length, length);
    return number(length);
}

static __inline__ void vec_scale(ps2_u128 *v, f32 k) {
    ps2_u128 s;
    ps2_u128 r;
    PS2_VU0J_QMTC2(s, k);
    PS2_VU0J_VBC(mul, x, xyzw, r, *v, s);
    *v = r;
}

static __inline__ void vec_normalize(ps2_u128 *v) {
    Number length = vec_length(*v);
    if (!div_is_unsafe(1.0f, length)) vec_scale(v, 1.0f / value_of(length));
}

static __inline__ ps2_u128 vec_sub(ps2_u128 a, ps2_u128 b) {
    ps2_u128 d;
    PS2_VU0J_V3(sub, xyzw, d, a, b);
    return d;
}

static __inline__ bool near_zero(f32 x) { f32 size; PS2_FPU_ABS_S(size, x); return size < 1e-7f; }

static __inline__ ps2_u128 vec_make(f32 x, f32 y, f32 z) {
    ps2_u128 v;
    PS2_MMI_PEXTLW_NV(v, z, x);
    PS2_MMI_PEXTLW_NV(v, y, v);
    return v;
}

/* Fires the current weapon at its target, passing the aim direction and origin when they are fixed. */
extern "C" void func_00157E58(Shooter *self) {
    s32 found;

    av1_fn_0030f138();
    found = av1_fn_00151690(PS2_ADDR(self->weapons), 1);
    if (found != 0) {
        Weapon *weapon = (Weapon *)PS2_PTR(found);
        const Method *fire;
        ps2_u128 *origin = 0;
        ps2_u128 *aim = 0;
        ps2_u128 direction;
        if (self->firing) {
            av1_fn_0014fc30(found);
            if (self->aimed) {
                ps2_u128 muzzle = self->muzzle;
                direction = vec_sub(muzzle, av1_fn_001584f8(PS2_ADDR(self)));
                vec_normalize(&direction);
                aim = &direction;
                if (self->straight_up) direction = vec_make(0.0f, 1.0f, 0.0f);
                if (!near_zero(((const WeaponType *)PS2_PTR(weapon->type))->spread)) origin = &self->muzzle;
            }
        }
        fire = &((const WeaponTable *)PS2_PTR(weapon->table))->fire;
        PS2_CALLFN(void, (s32, Shooter *, s32, s32, ps2_u128 *, s32, u8 *, ps2_u128 *, bool, f32), fire->fn)(
            found + fire->delta, self, self->target, self->slot, aim, (s16)(av1_g_0043f9bc[0] * 300.0f), &self->firing, origin,
            !self->straight_up, self->power);
        if (self->firing) {
            self->firing = 0;
            self->state = 0x3f;
        }
    }
}
