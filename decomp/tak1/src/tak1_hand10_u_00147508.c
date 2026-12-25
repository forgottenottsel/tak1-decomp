#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { s16 adjust; s16 pad; s32 fn; } Method;
typedef struct { u8 pad0[0x30]; Method owner; } BodyTable;
typedef struct { s32 vt; } Body;
typedef struct { u8 pad0[0x28]; Method power; Method range; } WeaponTable;
typedef struct { s32 kind; } WeaponType;
typedef struct { s32 type; u8 pad4[0x50]; s32 vt; } Weapon;
typedef struct { u8 pad0[0x118]; Method hit; } ActorTable;
typedef struct { u8 pad0[0x48]; Method velocity; } MotionTable;
typedef struct { u8 pad0[4]; f32 min_speed; u8 pad8[0x2c]; s32 sound; u8 pad38[0x18]; s32 flags; } Setup;
typedef struct { u8 pad0[0x650]; s32 emitter; } Trail;
typedef struct { s32 vt; } Motion;
typedef struct {
    s32 type; u8 pad4[0x2c]; s32 vt; u8 pad34[0x4c]; ps2_u128 velocity; u8 pad90[0x160]; Motion motion; u8 pad1f4[0x230];
    s32 weapon; u8 pad428[0x14]; s32 setup; u8 pad440[4]; s32 owner; u8 pad448[0x78]; s32 trail; u8 pad4c4[0x74]; u8 stuck;
    u8 pad539[7]; ps2_u128 hit_pos; ps2_u128 hit_normal; s32 hit_actor; u8 disabled; u8 touched; u8 pad566[0x7e]; s32 creator;
} Actor;

extern void av1_fn_0014b388(void *self);
extern void av1_fn_0014f6a8(void *self, s32 sound, f32 volume);
extern void av1_fn_002c3a80(void *mgr, s32 a1, s32 a2, void *a3, s32 t0);
extern s32 av1_g_0042c850;
extern s32 av1_g_0042c854;
extern s32 av1_g_0042c860;
extern s32 av1_g_0042c864;
extern s32 av1_gp_0042c970;
extern s32 av1_g_0042c970;
extern u8 av1_g_004442a8[];

typedef struct { s32 value; s32 mask; } TypeTest;
#define TEST ((const TypeTest *)PS2_PTR(PS2_ADDR(&av1_g_0042c970)))
#define SETUP(a) ((Setup *)PS2_PTR((a)->setup))
#define WEAPON(a) ((Weapon *)PS2_PTR((a)->weapon))
#define WEAPON_KIND(a) (((WeaponType *)PS2_PTR(WEAPON(a)->type))->kind)

static __inline__ s32 body_owner(Body *b) {
    BodyTable *vt = PS2_PTR(b->vt);
    return PS2_CALLFN(s32, (s32), vt->owner.fn)(PS2_ADDR(b) + vt->owner.adjust);
}
static __inline__ f32 weapon_power(Weapon *w) {
    WeaponTable *vt = PS2_PTR(w->vt);
    return PS2_CALLFN(f32, (s32), vt->power.fn)(PS2_ADDR(w) + vt->power.adjust);
}
static __inline__ f32 weapon_range(Weapon *w) {
    WeaponTable *vt = PS2_PTR(w->vt);
    return PS2_CALLFN(f32, (s32), vt->range.fn)(PS2_ADDR(w) + vt->range.adjust);
}
static __inline__ ps2_u128 motion_velocity(Motion *m, ps2_u128 at) {
    MotionTable *vt = PS2_PTR(m->vt);
    return PS2_CALLFN(ps2_u128, (s32, ps2_u128), vt->velocity.fn)(PS2_ADDR(m) + vt->velocity.adjust, at);
}
static __inline__ ps2_u128 vec_sub(ps2_u128 a, ps2_u128 b) {
    ps2_u128 d;
    PS2_VU0J_V3(sub, xyzw, d, a, b);
    return d;
}
static __inline__ f32 vec_dot(ps2_u128 a, ps2_u128 b) {
    ps2_u128 one;
    ps2_u128 d;
    PS2_VU0J_ACC(acc);
    f32 r;
    PS2_VU0J_ONE(one);
    PS2_VU0J_V3(mul, xyzw, d, a, b);
    PS2_VU0J_ADDAY_T(acc, d);
    PS2_VU0J_MADDZK_T(one, one, acc, d);
    PS2_VU0J_QMFC2(r, one);
    return r;
}
static __inline__ f32 abs_f(f32 x) { f32 r; PS2_FPU_ABS_S(r, x); return r; }

static __inline__ void stick(Actor *a, s32 other, ps2_u128 at, ps2_u128 normal) {
    a->hit_actor = other;
    a->hit_pos = at;
    a->hit_normal = normal;
    a->stuck = 1;
}

static __inline__ void set_touched(Actor *a, s32 on) { a->touched = on; }

/* A thrown object touches something at `at`. It hits an actor and may be used up, or it sticks to what it hit. */
void func_00147508(Actor *self, Body *body, ps2_u128 at, ps2_u128 normal, s32 unk) {
    Actor *other;

    if (SETUP(self)->flags & 0x400) return;
    other = 0;
    if (self->disabled) return;
    if (body != 0) other = PS2_PTR(body_owner(body));
    if (other != 0) {
        s32 flags;
        Method *hit;
        s32 target;
        f32 power;
        f32 range;

        if (PS2_ADDR(other) == self->owner) return;
        if (WEAPON_KIND(self) == 15 && (other->type & av1_g_0042c864) != av1_g_0042c860 &&
            (other->type & TEST->mask) != av1_gp_0042c970) return;
        if ((other->type & av1_g_0042c854) == av1_g_0042c850 && other->creator == self->owner) return;
        set_touched(self, 1);
        flags = 0;
        hit = &((ActorTable *)PS2_PTR(other->vt))->hit;
        target = PS2_ADDR(other) + hit->adjust;
        power = weapon_power(WEAPON(self));
        range = weapon_range(WEAPON(self));
        PS2_CALLFN(void, (s32, s32, f32, s32, f32, ps2_u128, ps2_u128, ps2_u128, s32 *, s32), hit->fn)
        (target, self->owner, power, self->weapon, range, at, normal, self->velocity, &flags, unk);
        if (flags & 2) return;
        if (flags & 1) {
            Trail *trail = PS2_PTR(self->trail);
            self->stuck = 0;
            if (trail != 0 && trail->emitter != 0) av1_fn_002c3a80(av1_g_004442a8, 0x5f, 0, trail, trail->emitter);
            av1_fn_0014b388(self);
        } else if (WEAPON_KIND(self) != 0x19) {
            stick(self, PS2_ADDR(other), at, normal);
        }
    } else {
        set_touched(self, 1);
        if (SETUP(self)->min_speed == 0.0f) {
            stick(self, 0, at, normal);
        } else {
            f32 speed = abs_f(vec_dot(normal, vec_sub(motion_velocity(&self->motion, at), self->velocity)));
            f32 limit = 1.5f;
            if (speed > 0.2f) {
                if (speed > limit) speed = limit;
                av1_fn_0014f6a8(self, SETUP(self)->sound, speed / limit);
            }
            if (speed >= SETUP(self)->min_speed) {
                stick(self, PS2_ADDR(other), at, normal);
            }
        }
    }
}
