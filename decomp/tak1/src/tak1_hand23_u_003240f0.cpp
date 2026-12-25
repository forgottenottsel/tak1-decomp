#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef union { f32 f; u32 u; } FloatBits;
typedef struct { s16 delta; s16 index; s32 fn; } VEntry;
typedef struct { s32 vtable; } World;
typedef struct { u8 pad0[0xc]; s32 name; } Animation;
typedef struct { u8 pad0[0x94]; s32 animation; u8 pad98[0x64]; s32 shown; } Model;
typedef struct { u8 pad0[0x30]; ps2_u128 position; } Joint;
typedef struct { u8 pad0[0x20]; ps2_u128 last; ps2_u128 velocity; u8 pad40[0x50]; } JointMotion;
typedef struct { u8 pad0[8]; s32 count; s32 joints; u8 pad10[0x44]; s32 motions; u8 pad58[0x40]; FloatBits step; } Rope;
struct Flags {
    s32 bits;
    Flags() {}
    Flags(s32 b) { bits = b; }
    Flags(const Flags &from) { bits = from.bits; }
    Flags &operator=(const Flags &from) { bits = from.bits; return *this; }
};
typedef struct {
    u8 pad0[0x14]; Flags collides; u8 pad18[0x8c]; s32 model; u8 pada8[0x1dc]; u8 always_collides; u8 pad285[0x21b];
    Rope rope; u8 pad53c[0x154]; s32 options; s32 mode; u8 pad698[0x10]; f32 length; f32 start_length; u8 pad6b0[8];
    s32 rest; f32 rest_since;
} Swing;

enum { MOVING, SETTLING, AT_REST };

/* Virtual call: table entry at byte offset `off`, `this` adjusted by the entry's delta. */
#define ENTRY(w, off) ((const VEntry *)PS2_PTR((w)->vtable + (off)))
#define SELF(w, entry) (PS2_ADDR(w) + (entry)->delta)
#define VCALL(ret, types, w, off) PS2_CALLFN(ret, types, ENTRY(w, off)->fn)
#define JOINT(r, i) ((const Joint *)PS2_PTR((r)->joints) + (i))
#define MOTION(r, i) ((const JointMotion *)PS2_PTR((r)->motions) + (i))

extern "C" {
extern void av1_fn_002b88a8(s32 model, s32 slot, s32 amount);
extern s32 av1_fn_002eeae0(void *self);
extern void av1_fn_00323db8(void *self);
extern s32 av1_g_00429fc4;
extern s32 av1_g_0042c680;
extern s32 av1_g_0042c6d0;
extern s32 av1_g_0042c670;
extern f32 av1_g_0043f9bc[]; /* length of this frame */
extern f32 av1_g_0043f9c0[]; /* time now */
extern s32 av1_g_00440fa8[];

}

static __inline__ u32 exponent(const FloatBits &x) { return (x.u >> 23) & 0xff; }
static __inline__ u32 exponent_of(f32 x) { FloatBits b; b.f = x; return (b.u >> 23) & 0xff; }
/* True when n / d could overflow, or d is zero or denormal. */
static __inline__ bool bad_div(f32 n, FloatBits d) {
    u32 e = exponent(d);
    bool large = exponent_of(n) >= e + 0x7f;
    if (e != 0) return large;
    return true;
}
static __inline__ ps2_u128 sub(ps2_u128 a, ps2_u128 b) { ps2_u128 r; PS2_VU0J_V3(sub, xyzw, r, a, b); return r; }
static __inline__ ps2_u128 scaled(ps2_u128 v, f32 s) {
    ps2_u128 k, r;
    PS2_VU0J_QMTC2(k, s);
    PS2_VU0J_VBC(mul, x, xyzw, r, v, k);
    return r;
}
/* x * x + z * z */
static __inline__ f32 ground_length_squared(ps2_u128 v) {
    ps2_u128 x, z;
    f32 r;
    PS2_VU0J_VBC(mul, x, x, x, v, v);
    PS2_VU0J_VBC(mul, z, z, z, v, v);
    PS2_VU0J_VBC(add, z, x, x, x, z);
    PS2_VU0J_QMFC2(r, x);
    return r;
}
static __inline__ ps2_u128 joint_velocity(const Rope *r, s32 i) {
    if (bad_div(1.0f, r->step)) return MOTION(r, i)->velocity;
    f32 rate = 1.0f / r->step.f;
    ps2_u128 last = MOTION(r, i)->last;
    return scaled(sub(JOINT(r, i)->position, last), rate);
}
static __inline__ s32 is_joint(const Rope *r, s32 i) { return i < r->count; }
static __inline__ s32 playing(const Swing *self, s32 name) {
    return ((const Animation *)PS2_PTR(((const Model *)PS2_PTR(self->model))->animation))->name == name;
}
static __inline__ s32 players_near(World *w, ps2_u128 at) { return VCALL(s32, (s32, ps2_u128), w, 8)(SELF(w, ENTRY(w, 8)), at); }
static __inline__ Flags either(s32 a, s32 b) {
    Flags r;
    r.bits = a | b;
    return r;
}

/* Works out whether the rope hangs still (for a second), what its actor plays, and whether it still collides. */
extern "C" void func_003240F0(Swing *self) {
    if (((const Model *)PS2_PTR(self->model))->shown != 0) {
        av1_fn_002b88a8(self->model, 3, (u16)(s32)(av1_g_0043f9bc[0] * 300.0f + 0.5f));
    }
    if (!av1_fn_002eeae0(self) || self->mode == 1) {
        self->rest = MOVING;
    } else if (self->rest != AT_REST) {
        s32 i;

        for (i = 1; is_joint(&self->rope, i); i++) {
            if (ground_length_squared(joint_velocity(&self->rope, i)) > 0.01f) {
                self->rest = MOVING;
                break;
            }
        }
        if (!is_joint(&self->rope, i)) {
            if (self->rest == MOVING) {
                self->rest_since = av1_g_0043f9c0[0];
                self->rest = SETTLING;
            } else if (av1_g_0043f9c0[0] - self->rest_since > 1.0f) {
                self->rest = AT_REST;
            }
        }
    }
    if (self->options & 4) {
        if (self->mode == 3 && !playing(self, av1_g_00440fa8[0])) {
            if (self->options & 2) {
                self->mode = 4;
                self->start_length = self->length;
            } else {
                av1_fn_00323db8(self);
            }
        } else if (self->mode == 4 && playing(self, av1_g_00440fa8[0])) {
            self->mode = 3;
        }
    }
    if (self->always_collides || self->rest != AT_REST
        || players_near((World *)PS2_PTR(av1_g_00429fc4), JOINT(&self->rope, 0)->position) < 3) {
        self->collides = either(av1_g_0042c680, av1_g_0042c6d0);
    } else {
        self->collides.bits = av1_g_0042c670;
    }
}
