#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct {
    u8 pad000[0x40];
    ps2_u128 position;  /* 0x040 */
    u8 pad050[0x30];
    ps2_u128 velocity;  /* 0x080 */
    u8 pad090[0x14];
    s32 model;          /* 0x0a4 */
    u8 pad0a8[0x218];
    ps2_u128 angles;    /* 0x2c0 */
    u8 pad2d0[0x1c8];
    s32 owner;          /* 0x498 */
    u8 pad49c[0xb8];
    f32 animTime;       /* 0x554 */
    u8 pad558[0x260];
    f32 homeRange;      /* 0x7b8 */
    u8 pad7bc[0x8];
    s32 skin;           /* 0x7c4 */
    s32 kind;           /* 0x7c8 */
    f32 playerDistance; /* 0x7cc */
    u8 pad7d0[0x10];
    s32 nextState;      /* 0x7e0 */
    u8 returning;       /* 0x7e4 */
    u8 pad7e5[0x3];
    s32 blendEvent;     /* 0x7e8 */
    f32 attackDelay;    /* 0x7ec */
    u8 pad7f0[0x4];
    f32 throwDelay;     /* 0x7f4 */
    u8 pad7f8[0x11];
    u8 armed;           /* 0x809 */
    u8 pad80a[0x1a];
    f32 chargeTime;     /* 0x824 */
    f32 walkTime;       /* 0x828 */
    u8 pad82c[0x54];
    s32 steps;          /* 0x880 */
    u8 pad884[0x4];
    s32 maxSteps;       /* 0x888 */
    u8 pad88c[0x64];
    u8 leashed;         /* 0x8f0 */
    u8 pad8f1[0x2b];
    u8 walking;         /* 0x91c */
} Gremlin;

typedef struct {
    u8 pad00[0x30];
    s32 methods; /* 0x30 */
    u8 pad34[0x70];
    s32 model;   /* 0xa4 */
} Thrown;

typedef struct {
    u8 pad000[0x170];
    s16 launchDelta; /* 0x170 */
    u8 pad172[0x2];
    s32 launch;      /* 0x174 */
} ThrownMethods;

typedef struct {
    u8 pad00[0x8c];
    f32 scale; /* 0x8c */
} Model;

typedef struct {
    u8 pad0000[0x40];
    ps2_u128 position; /* 0x0040 */
    u8 pad0050[0x3df8];
    s32 status;        /* 0x3e48 */
} Player;

typedef struct {
    u8 pad000[0x270];
    s32 target; /* 0x270 */
} Status;

extern s32 av1_g_003e2890[][2]; /* per kind; [1] is nonzero when it can attack */
extern const char av1_g_003f9968[];
extern const char av1_g_003f9990[];
extern const char av1_g_003f99a8[];
extern const char av1_g_00421b80[];
extern const char av1_g_00424398[];
extern const char av1_g_00424528[];
extern const char av1_g_004245f0[];
extern const char av1_g_00424600[];
extern const char av1_g_00424608[];
extern const char av1_g_00424618[];
extern const char av1_g_00424628[];
extern const char av1_g_00424638[];
extern const char av1_g_00424648[];
extern const char av1_g_00424658[];
extern s32 av1_g_0042cdf0[2]; /* random generator */
extern f32 av1_g_0042b840;    /* pi */
extern f32 av1_g_0042b844;    /* 2 * pi */
extern f32 av1_g_0042b864;    /* degrees in a radian */
extern void av1_fn_00158448(s32 self, s32 on);
extern f32 av1_fn_00184770(s32 self);
extern void av1_fn_00184798(s32 self, f32 delay);
extern s32 av1_fn_001847c0(s32 self);
extern void av1_fn_001847e8(s32 self, s32 state);
extern void av1_fn_00185ed8(s32 self);
extern void av1_fn_00185ef8(s32 self);
extern void av1_fn_00189ad8(s32 self, s32 a);
extern void av1_fn_00189b80(s32 self);
extern void av1_fn_00189e88(s32 self);
extern s32 av1_fn_0018dfb0(const char *name, const char *model, const char *type, const ps2_u128 *position, s32 owner, f32 speed);
extern s32 av1_fn_001c1950(ps2_u128 position);
extern void av1_fn_002be390(s32 model, s32 args, const char *name, s32 value);
extern void av1_fn_002be3e0(s32 model, s32 args, const char *name, f32 value);
extern f32 av1_fn_002be570(s32 model, s32 args, const char *name);
extern s32 av1_fn_002be8c8(s32 model, s32 args);
extern f32 av1_fn_002c5f30(void *random);
extern f32 av1_fn_002c5f90(void *random, f32 low, f32 high);
extern s32 av1_fn_002dccf0(s32 self, s32 event, s32 a, s32 b, s32 c);
extern void av1_fn_002fece0(s32 model);
extern void av1_fn_0030c308(s32 self, s32 a);
extern f32 av1_fn_0037cdc8(f32 x, f32 z);

static __inline__ ps2_u128 vector(f32 x, f32 y, f32 z) {
    ps2_u128 v;
    PS2_MMI_PEXTLW_NV(v, z, x);
    PS2_MMI_PEXTLW_NV(v, y, v);
    return v;
}

static __inline__ f32 x_to(const ps2_u128 *to, const ps2_u128 *from) {
    ps2_u128 r;
    f32 f;
    PS2_VU0J_VBC(sub, x, x, r, *to, *from);
    PS2_VU0J_QMFC2(f, r);
    return f;
}
static __inline__ f32 z_to(const ps2_u128 *to, const ps2_u128 *from) {
    ps2_u128 r;
    f32 f;
    PS2_VU0J_VBC(sub, z, z, r, *to, *from);
    PS2_MMI_PEXTUW_Z_W2_NV(f, r);
    return f;
}
static __inline__ f32 lane_y(ps2_u128 v) { f32 f; PS2_MMI_PROT3W_W1_NV(f, v); return f; }

/* Angle wrapped to [-pi, pi]; anything absurdly large counts as 0. */
static __inline__ f32 wrap_angle(f32 angle) {
    if (angle > 1000.0f || angle < -1000.0f) angle = 0.0f;
    while (angle < -av1_g_0042b840) angle += av1_g_0042b844;
    while (angle > av1_g_0042b840) angle -= av1_g_0042b844;
    return angle;
}

static __inline__ f32 heading_to(const ps2_u128 *to, const ps2_u128 *from) {
    return av1_fn_0037cdc8(x_to(to, from), z_to(to, from));
}


/* Sets a parameter of the model's animation script. */
static __inline__ void set_whole(s32 model, const char *name, s32 value) { av1_fn_002be390(model, 0, name, value); }
static __inline__ void set_number(s32 model, const char *name, f32 value) { av1_fn_002be3e0(model, 0, name, value); }

/* Somewhere in the animation, but not in its last half second. */
static __inline__ f32 random_start(const Gremlin *self) {
    f32 first = self->animTime;
    f32 last = av1_fn_00184770(PS2_ADDR(self)) - 0.5f;
    return av1_fn_002c5f90(av1_g_0042cdf0, first, last);
}

static __inline__ s32 can_attack(const Gremlin *self) { return av1_g_003e2890[self->kind][1]; }

/* Throws what this kind of gremlin carries. */
static __inline__ s32 throw_from(const Gremlin *self, s32 owner) {
    if (self->kind == 3) return av1_fn_0018dfb0(av1_g_00424618, av1_g_00424398, av1_g_003f9968, &self->position, owner, 0.0f);
    return av1_fn_0018dfb0(av1_g_00424618, av1_g_00421b80, av1_g_003f9968, &self->position, owner, 0.0f);
}

static __inline__ const Player *player_near(const ps2_u128 *position) { return (const Player *)PS2_PTR(av1_fn_001c1950(*position)); }

static __inline__ void stop_attack(Gremlin *self) {
    if (can_attack(self)) av1_fn_002dccf0(PS2_ADDR(self), 0, 1, 0, 1);
    if (self->kind != 3) av1_fn_00158448(PS2_ADDR(self), 0);
}

/* Whether the change from one state to another is blended over a few frames. */
static __inline__ s32 blends(const Gremlin *self, s32 from, s32 to) {
    s32 blend = 1;
    if (to == 3 || to == 13) blend = 0;
    if (to == 1 && self->kind != 2) blend = 0;
    if (to == 14) blend = 0;
    if (from == 1 && self->chargeTime < 0.01f) blend = 0;
    else if (from == 4 && self->walkTime < 0.01f) blend = 0;
    return blend;
}

/* Puts a gremlin into a new state: leaves the old one and starts the animation of the new one. */
void func_001847E8(s32 object, s32 state) {
    Gremlin *self = (Gremlin *)PS2_PTR(object);
    s32 old = av1_fn_001847c0(object);

    if (old == 13 && state != 9) return;
    switch (old) {
    case 2:
        stop_attack(self);
        if (self->leashed) av1_fn_00189e88(object);
        break;
    case 1:
    case 4:
    case 12:
        if (old == 1) {
            av1_fn_00189e88(object);
            stop_attack(self);
        }
        if (blends(self, old, state)) {
            self->nextState = state;
            set_whole(self->model, av1_g_00424600, 1);
            state = 8;
            set_whole(self->model, av1_g_00424608, self->nextState);
            if (old == 4) self->blendEvent = 0x600;
            else if (old == 1) self->blendEvent = 0x700;
            set_whole(self->model, av1_g_004245f0, 8);
            self->animTime = 0.0f;
        }
        self->velocity = vector(0.0f, 0.0f, 0.0f);
        av1_fn_0030c308(object, 0);
        break;
    case 11:
        self->returning = 0;
        break;
    case 10:
        av1_fn_00185ed8(object);
        if (self->kind == 3) av1_fn_00189ad8(object, 1);
        break;
    }

    av1_fn_00184798(object, 0.0f);
    set_whole(self->model, av1_g_004245f0, state);
    switch (state) {
    case 15:
        av1_fn_002dccf0(object, 0x1800, 0, 0, 0);
        av1_fn_001847e8(object, 6);
        break;
    case 13: {
        const Player *player = player_near(&self->position);
        if (((const Status *)PS2_PTR(player->status))->target) {
            s32 address = throw_from(self, self->owner);
            const Thrown *thrown = (const Thrown *)PS2_PTR(address);
            const ThrownMethods *methods;
            av1_fn_002fece0(thrown->model);
            methods = (const ThrownMethods *)PS2_PTR(thrown->methods);
            PS2_CALLFN(void, (s32), methods->launch)(address + methods->launchDelta);
            ((Model *)PS2_PTR(thrown->model))->scale = 0.4f;
        }
        break;
    }
    case 0:
        av1_fn_00184798(object, av1_fn_002c5f90(av1_g_0042cdf0, 0.5f, 5.0f));
        av1_fn_0030c308(object, 0);
        self->animTime = 0.0f;
        if (self->playerDistance < self->homeRange) {
            ps2_u128 here = self->position;
            const Player *player = player_near(&here);
            f32 turn = wrap_angle(heading_to(&player->position, &here) - lane_y(self->angles));
            set_number(self->model, av1_g_00424628, turn * av1_g_0042b864);
            av1_fn_002dccf0(object, 0x500, 0, 0, 0);
        } else {
            f32 start = random_start(self);
            set_number(self->model, av1_g_00424638, start);
            av1_fn_002dccf0(object, 0x400, 0, 0, 0);
        }
        break;
    case 11:
        self->returning = 1;
        av1_fn_002dccf0(object, 0x1700, 0, 0, 0);
        break;
    case 1: {
        s32 charge = 0;
        set_whole(self->model, av1_g_00424600, 0);
        if (self->kind != 1 && !self->armed) av1_fn_00158448(object, 1);
        if (self->kind == 0 && !self->armed && av1_fn_002c5f30(av1_g_0042cdf0) < 0.25f) charge = 1;
        if (charge) {
            av1_fn_001847e8(object, 2);
            av1_fn_00185ef8(object);
            set_whole(self->model, av1_g_00424600, 0);
        } else {
            self->animTime = self->chargeTime;
            av1_fn_002dccf0(object, 0x700, 1, 0, 0);
        }
        break;
    }
    case 4:
        set_whole(self->model, av1_g_00424600, 0);
        self->steps = 0;
        self->maxSteps = 10;
        self->animTime = self->walkTime;
        av1_fn_00184798(object, av1_fn_002c5f90(av1_g_0042cdf0, 5.0f, 20.0f));
        if (self->walkTime != 0.0f) av1_fn_002dccf0(object, 0x600, 1, 0, 0);
        self->walking = 1;
        break;
    case 2:
        if (self->armed) {
            av1_fn_0030c308(object, 0);
            self->animTime = 0.0f;
            if (self->kind == 3) {
                set_whole(self->model, av1_g_00424648, 0x39);
                set_number(self->model, av1_g_003f9990, 8.0f);
                set_whole(self->model, av1_g_003f99a8, self->skin);
            } else {
                set_whole(self->model, av1_g_00424648, 0x3a);
                set_number(self->model, av1_g_003f9990, 8.0f);
                set_whole(self->model, av1_g_003f99a8, self->skin);
            }
            av1_fn_002dccf0(object, 0x1a00, 0, 0, 0);
        } else if (self->kind == 3) {
            av1_fn_00189b80(object);
            self->animTime = 0.0f;
            av1_fn_002dccf0(object, 0x800, 0, 0, 0);
        } else {
            if (self->kind == 1) self->attackDelay = 0.0f;
            else self->attackDelay = 2.5f;
            av1_fn_00184798(object, self->attackDelay);
            if (self->kind != 1 && !self->armed) av1_fn_00158448(object, 1);
            if (av1_fn_002be570(self->model, 0, av1_g_00424528) != 2.0f) {
                if ((s16)av1_fn_002be8c8(self->model, 0) == 0x300) set_whole(self->model, av1_g_00424528, 1);
                else set_whole(self->model, av1_g_00424528, 0);
            }
            av1_fn_002dccf0(object, 0x800, 0, 0, 0);
            if (can_attack(self)) av1_fn_002dccf0(object, 0x100, 0, 0, 1);
        }
        break;
    case 12:
        set_whole(self->model, av1_g_00424600, 0);
        self->animTime = self->walkTime;
        av1_fn_002dccf0(object, 0x600, 1, 0, 0);
        break;
    case 5:
        av1_fn_002dccf0(object, 0x100, 0, 0, 0);
        break;
    case 10:
        if (self->kind == 3) {
            av1_fn_00189ad8(object, 0);
            self->throwDelay = av1_fn_002be570(self->model, 0, av1_g_00424658);
        }
        break;
    }
}
