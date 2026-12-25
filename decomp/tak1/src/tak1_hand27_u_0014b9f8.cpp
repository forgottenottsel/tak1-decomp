#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { s32 value; s32 mask; } TypeTest;
typedef struct { s16 adjust; s16 pad; s32 fn; } Method;
typedef struct { s32 flags; u8 pad04[0xcc]; } State;
typedef struct { u8 pad000[0x30c]; s32 states; u8 pad310[8]; s32 current; } StateMachine;
typedef struct {
    s32 type;             /* 0x0000 */
    u8 pad0004[0x264];
    s32 team;             /* 0x0268 */
    u8 pad026c[0x3bdc];
    s32 states;           /* 0x3e48 */
    u8 pad3e4c[0x648];
    s32 held;             /* 0x4494 */
} Thrower;
typedef struct {
    s32 unk0;
    s32 model;            /* 0x004 */
    u8 pad008[0x50];
    s32 ammo;             /* 0x058 */
    u8 pad05c[0x54];
    u8 path_a[8];         /* 0x0b0 */
    u8 path_b[0x20];      /* 0x0b8 */
    s32 trail;            /* 0x0d8 */
    u8 pad0dc[8];
    s32 fire_sound;       /* 0x0e4 */
    s32 fly_sound;        /* 0x0e8 */
    u8 pad0ec[0x1c];
    s32 ammo_left;        /* 0x108 */
} Weapon;
typedef struct {
    u8 pad000[0x40];
    u8 position[0x40];    /* 0x040 */
    u8 heading[0x2c];     /* 0x080 */
    u8 active;            /* 0x0ac */
    u8 pad0ad[0xd3];
    s32 layer;            /* 0x180 */
    u8 pad184[0x2bc];
    s32 trail;            /* 0x440 */
    u8 pad444[0xc];
    u8 path[0x70];        /* 0x450 */
    s32 carried;          /* 0x4c0 */
    u8 pad4c4[0xac];
} Projectile;
typedef struct { s32 model; s32 bone; } ModelRef;

extern "C" {
extern s32 av1_g_0042ad48;
extern s32 av1_g_0042ad84;
extern s32 av1_g_0042c820;
extern s32 av1_g_0042c824;
extern s32 av1_g_0042c860[2];
extern u8 av1_g_0042ce90[16]; /* gravity, a vector */
extern u8 av1_g_004442a8[];
extern s32 av1_fn_0021d158(s32 size);
extern s32 av1_fn_00147090(s32 self, const void *model, const void *path_a, const void *path_b, s32 a4, s32 owner, const void *position);
extern ps2_bool8 av1_fn_002d13f0(s32 path, ps2_u128 from, ps2_u128 to, f32 gravity, void *velocity, s32 a4, s32 a5);
extern void av1_fn_0014f3b0(void *self, s32 facing, ps2_u128 position, ps2_u128 velocity, ps2_u128 spin);
extern void av1_fn_002f1938(s32 world, void *object);
extern void av1_fn_001c48a8(s32 states, s32 state);
extern void av1_fn_0018ee88(s32 object, s32 on);
extern void av1_fn_0014f6a8(void *self, s32 sound, f32 volume);
extern s32 av1_fn_002a2f48(s32 name, const void *pos, const void *speed, s32 a3, s32 a4, f32 delay, f32 volume, s32 a7, f32 pitch,
                           f32 range, s32 a10, s32 a11, s32 a12);
extern s32 av1_fn_002a8610(s32 kind, const void *position, const void *heading, s32 a3, s32 a4, s32 a5, s32 a6, s32 a7, s32 a8);
extern void av1_fn_002c3920(void *world, s32 event, void *sender, void *data, s32 target);
extern void av1_fn_002c3a80(void *world, s32 event, void *sender, void *data, s32 target);
}

static __inline__ const TypeTest *player_type(void) { return (const TypeTest *)(const void *)av1_g_0042c860; }

static __inline__ bool is_a(const Thrower *o, const TypeTest *t) { return (o->type & t->mask) == t->value; }
static __inline__ bool is_player(const Thrower *o) { return is_a(o, player_type()); }
static __inline__ f32 lane_y(ps2_u128 v) { f32 y; PS2_MMI_PROT3W_W1_NV(y, v); return y; }
static __inline__ f32 gravity_y(void) { return lane_y(*(const ps2_u128 *)(const void *)av1_g_0042ce90); }
/* Aims a throw; true when it cannot reach the target. */
static __inline__ bool falls_short(Projectile *self, ps2_u128 from, ps2_u128 to, ps2_u128 *velocity, s32 a4, s32 high) {
    return !av1_fn_002d13f0(PS2_ADDR(self->path), from, to, gravity_y(), velocity, a4, high);
}
static __inline__ void object_event(s32 object, s32 on) {
    const Method *m = (const Method *)PS2_PTR(*(s32 *)PS2_PTR(object + 0x30) + 0x60);
    PS2_CALLFN(void, (s32, s32), m->fn)(object + m->adjust, on);
}
static __inline__ u64 has_flag(u64 flags, s32 bit) { return (flags >> bit) & 1; }
static __inline__ u64 state_busy(const StateMachine *m) { return has_flag((u64)(s64)((const State *)PS2_PTR(m->states))[m->current].flags, 2); }

/* Fires a weapon: makes the projectile, aims it at the target when it can reach it, and starts its sounds and trail. */
extern "C" void func_0014B9F8(Weapon *self, s32 facing, ps2_u128 position, ps2_u128 velocity, ps2_u128 spin, Thrower *owner, s32 a6, const ps2_u128 *target,
                   s32 a8) {
    ModelRef model;
    ps2_u128 aimed;
    Projectile *shot;
    model.model = self->model;
    model.bone = 0;
    self->ammo_left = self->ammo;
    shot = (Projectile *)PS2_PTR(av1_fn_00147090(av1_fn_0021d158(sizeof(Projectile)), &model, self->path_a, self->path_b, a6, PS2_ADDR(owner), &position));
    if (shot != 0) {
        s32 high = 0;
        aimed = velocity;
        if ((owner->type & av1_g_0042c824) == av1_g_0042c820) high = owner->team == 2;
        shot->layer = av1_g_0042ad48;
        if (target != 0) {
            if (falls_short(shot, position, *target, &aimed, a8, high)) aimed = velocity;
        }
        av1_fn_0014f3b0(shot, facing, position, aimed, spin);
        av1_fn_002f1938(av1_g_0042ad84, shot);
        shot->active = 1;
        if (is_player(owner)) {
            if (owner->held != 0) {
                shot->carried = owner->held;
                av1_fn_001c48a8(owner->states, 0);
                object_event(shot->carried, 1);
                av1_fn_0018ee88(shot->carried, 1);
            } else if (state_busy((const StateMachine *)PS2_PTR(owner->states))) {
                av1_fn_001c48a8(owner->states, 0);
            }
        }
    }
    if (self->fly_sound != 0) av1_fn_0014f6a8(shot, self->fly_sound, 0.75f);
    if (self->fire_sound != 0) av1_fn_002a2f48(self->fire_sound, &position, 0, 0, 0, 0.0f, 1.0f, 0, 1.0f, 1.0f, 0, -1, 0);
    if (self->trail != 0 && shot->trail == 0) shot->trail = av1_fn_002a8610(self->trail, shot->position, shot->heading, 0, 0, 0, 0, 0, -1);
    if (is_player(owner)) av1_fn_002c3920(av1_g_004442a8, 0x2002a, shot, owner, 0);
    if (shot->carried != 0) av1_fn_002c3a80(av1_g_004442a8, 0x2008f, shot, owner, shot->carried);
}
