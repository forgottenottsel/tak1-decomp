#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct {
    u8 pad000[0x40];
    ps2_u128 position; /* 0x040 */
    u8 pad050[0x54];
    s32 animator; /* 0x0a4 */
    u8 pad0a8[0x1c];
    u8 sound[0x10]; /* 0x0c4 */
    u8 pad0d4[0x4b4];
    f32 gravity; /* 0x588 */
    u8 pad58c[0x23c];
    s32 kind; /* 0x7c8 */
    u8 pad7cc[0x54];
    f32 attackTime; /* 0x820 */
    f32 lookAhead; /* 0x824 */
    f32 patrolSpeed; /* 0x828 */
    u8 pad82c[0xc5];
    u8 shielded; /* 0x8f1 */
} Gremlin_1877d8;

typedef struct {
    u8 pad00[0xf0];
    s32 layers[4]; /* 0xf0 */
} Animator_1877d8;

typedef struct {
    s16 adjust;
    s16 index;
    s32 call;
} Method_1877d8;

typedef struct {
    u8 pad00[0x10];
    Method_1877d8 is_weak; /* 0x10 */
} AttackMethods_1877d8;

typedef struct {
    s32 kind; /* 0x00 */
    u8 pad04[0x5c];
    s32 methods; /* 0x60 */
} Attack_1877d8;

typedef struct {
    u8 pad000[0x168];
    Method_1877d8 hit; /* 0x168 */
} ActorMethods_1877d8;

typedef struct {
    u8 pad000[0x1b0];
    u8 charged; /* 0x1b0 */
} Weapon_1877d8;

typedef struct {
    s32 type;                      /* 0x0000 */
    u8 pad0004[0x2c];
    s32 methods; /* 0x0030 */
    u8 pad0034[0xc];
    ps2_u128 position;             /* 0x0040 */
    u8 pad0050[0x1f84];
    s32 weapon;        /* 0x1fd4 */
    u8 pad1fd8[8];
    Weapon_1877d8 ownWeapon;            /* 0x1fe0 */
} Actor_1877d8;

typedef struct {
    u8 pad000[0x24c];
    s32 player;    /* 0x24c */
    u8 pad250[4];
    s32 hasPlayer; /* 0x254 */
} World_1877d8;

extern s32 av1_g_0042c860[2]; /* type tag and mask of the player class */
extern s32 av1_gp_00421f38;
extern s32 av1_g_003e2878[];
extern s32 av1_g_003e2890[][2];
extern s32 av1_g_003e28b8[];
extern const char av1_g_00422860[]; /* "strong_zap" */
extern const char av1_g_00424490[]; /* "patrolSpeed" */
extern const char av1_g_004244a0[]; /* "attackSpeed" */
extern const char av1_g_004244b0[]; /* "pursueSpeed" */
extern const char av1_g_004244c0[]; /* "wing1left" */
extern const char av1_g_004244d0[]; /* "wing1right" */
extern void av1_fn_00158448(s32 self, s32 a);
extern s32 av1_fn_001847c0(s32 self);
extern s32 av1_fn_001877a0(s32 self, s32 attackKind);
extern void av1_fn_0018a2d0(s32 self);
extern s32 av1_fn_0018b3c8(s32 self, s32 attacker, s32 hit, ps2_u128 at, ps2_u128 way, f32 damage, f32 force, ps2_u128 push, s32 flags);
extern void av1_fn_001c23e8(s32 player);
extern void av1_fn_00288b60(s32 animator);
extern void av1_fn_002b8610(s32 animator, s32 layer);
extern void av1_fn_002be3e0(s32 animator, s32 layer, const char *name, f32 value);
extern s32 av1_fn_002dcb50(s32 self, s32 name, s32 a, s32 b, s32 c, s32 d, s32 e);
extern s32 av1_fn_002dcd88(s32 self, const char *part, u8 *index);
extern void av1_fn_002dd0b8(s32 self, s32 part, s32 shown);
extern void av1_fn_002de9f0(void *sound, const char *name);
extern void av1_fn_0030c308(s32 self, s32 a);

static __inline__ ps2_u128 from_to_1877d8(ps2_u128 from, ps2_u128 to) {
    ps2_u128 r;
    PS2_VU0J_V3(sub, xyzw, r, to, from);
    return r;
}

/* Length of a vector, as the bits of a float. */
static __inline__ s32 length_1877d8(ps2_u128 v) {
    ps2_u128 one, squares;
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

static __inline__ f32 as_float_1877d8(s32 bits) { f32 f; PS2_BITS_F32(f, bits); return f; }

static __inline__ u32 exponent_1877d8(f32 x) {
    union { f32 f; u32 u; } b;
    b.f = x;
    return (b.u >> 23) & 0xff;
}

/* True when n / d could overflow, or d is zero or denormal. */
static __inline__ u8 division_overflows_1877d8(f32 n, f32 d) {
    u32 e = exponent_1877d8(d);
    if (e != 0) return !(exponent_1877d8(n) < e + 0x7f);
    return 1;
}

static __inline__ void scale_1877d8(ps2_u128 *v, f32 k) {
    ps2_u128 q;
    PS2_VU0J_QMTC2(q, k);
    PS2_VU0J_VBC(mul, x, xyzw, *v, *v, q);
}

static __inline__ void normalize_1877d8(ps2_u128 *v) {
    s32 length = length_1877d8(*v);
    if (!division_overflows_1877d8(1.0f, as_float_1877d8(length))) scale_1877d8(v, 1.0f / as_float_1877d8(length));
}

static __inline__ ps2_u128 times_1877d8(ps2_u128 v, f32 k) {
    ps2_u128 q;
    PS2_VU0J_QMTC2(q, k);
    PS2_VU0J_VBC(mul, x, xyzw, v, v, q);
    return v;
}

static __inline__ s32 is_player_1877d8(const Actor_1877d8 *actor) {
    return (actor->type & av1_g_0042c860[1]) == av1_g_0042c860[0];
}

/* Charge of the weapon the actor was built with; 0 when it holds another one. */
static __inline__ u8 own_charge_1877d8(const Actor_1877d8 *actor) {
    if (((const Weapon_1877d8 *)PS2_PTR(actor->weapon)) == &actor->ownWeapon) return ((const Weapon_1877d8 *)PS2_PTR(actor->weapon))->charged;
    return 0;
}

static __inline__ s32 current_player_1877d8(void) {
    const World_1877d8 *world = (const World_1877d8 *)PS2_PTR(av1_gp_00421f38);
    return world->hasPlayer ? world->player : 0;
}

static __inline__ void show_part_1877d8(s32 object, const char *name, s32 shown) {
    u8 part;
    av1_fn_002dcd88(object, name, &part);
    av1_fn_002dd0b8(object, part, shown);
}

/* A hit on a gremlin: shielded ones zap the attacker, flying ones lose their wings and become walkers. */
s32 func_001877D8(s32 object, s32 attackerObject, s32 hit, ps2_u128 at, ps2_u128 way, f32 damage, f32 force, ps2_u128 impulse, s32 flags) {
    Gremlin_1877d8 *self = (Gremlin_1877d8 *)PS2_PTR(object);
    const Actor_1877d8 *attacker = (const Actor_1877d8 *)PS2_PTR(attackerObject);
    const s32 *attackOf = (const s32 *)PS2_PTR(hit);
    s32 blocked, i;

    if (av1_fn_001847c0(object) == 9) return 1;
    blocked = 0;
    if (self->kind == 3 && is_player_1877d8(attacker)) {
        if (self->shielded) {
            const Attack_1877d8 *attack = (const Attack_1877d8 *)PS2_PTR(attackOf[0]);
            const Method_1877d8 *m = &((const AttackMethods_1877d8 *)PS2_PTR(attack->methods))->is_weak;
            blocked = PS2_CALLFN(s32, (s32), m->call)(attackOf[0] + m->adjust) != 1;
        }
        if (own_charge_1877d8(attacker)) blocked = 0;
        if (((const Attack_1877d8 *)PS2_PTR(attackOf[0]))->kind == 0x35) blocked = 0;
        if (((const Attack_1877d8 *)PS2_PTR(attackOf[0]))->kind == 0x3b) blocked = 0;
    }
    if (self->shielded && blocked) {
        ps2_u128 away = from_to_1877d8(attacker->position, self->position);
        const ActorMethods_1877d8 *methods;
        s32 none;
        normalize_1877d8(&away);
        none = 0;
        methods = (const ActorMethods_1877d8 *)PS2_PTR(attacker->methods);
        PS2_CALLFN(s32, (s32, s32, s32, ps2_u128, ps2_u128, ps2_u128, s32 *, s32, f32, f32), methods->hit.call)
            (attackerObject + methods->hit.adjust, object, 0x29, self->position, away, times_1877d8(away, -4.0f), &none, 0, 0.2f, 8.0f);
        av1_fn_002de9f0(self->sound, av1_g_00422860);
    }
    if (av1_fn_001877a0(object, ((const Attack_1877d8 *)PS2_PTR(attackOf[0]))->kind)) {
        av1_fn_0030c308(object, 0);
        if (self->kind == 2) {
            self->kind = 0;
            av1_fn_00288b60(self->animator);
            for (i = 0; i < 4; i++) {
                if (((const Animator_1877d8 *)PS2_PTR(self->animator))->layers[i]) av1_fn_002b8610(self->animator, i);
            }
            av1_fn_002dcb50(object, av1_g_003e28b8[self->kind], av1_g_003e2878[self->kind], av1_g_003e2890[self->kind][0], 0,
                            av1_g_003e2890[self->kind][1], 0xffff);
            av1_fn_002be3e0(self->animator, 0, av1_g_00424490, self->patrolSpeed);
            av1_fn_002be3e0(self->animator, 0, av1_g_004244a0, self->attackTime);
            av1_fn_002be3e0(self->animator, 0, av1_g_004244b0, self->lookAhead);
            self->gravity = -9.8f;
            show_part_1877d8(object, av1_g_004244c0, 0);
            show_part_1877d8(object, av1_g_004244d0, 0);
        }
        if (self->kind == 1) {
            av1_fn_0018a2d0(object);
            return 1;
        }
        if (self->kind != 3 || !blocked) {
            av1_fn_0018b3c8(object, attackerObject, hit, at, way, damage, force, impulse, flags);
            if (self->kind != 3) av1_fn_00158448(object, 0);
            if (is_player_1877d8(attacker)) av1_fn_001c23e8(current_player_1877d8());
        }
    }
    return 1;
}
