#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { f32 m[9]; } Matrix3;
typedef struct {
    s32 type;             /* 0x000 */
    u8 pad004[0xc];
    u32 flags;            /* 0x010 */
    u8 pad014[0x2c];
    ps2_u128 position;    /* 0x040 */
    Matrix3 matrix;       /* 0x050 */
    u8 pad074[0x30];
    s32 script;           /* 0x0a4: script variables */
    u8 pad0a8[0x158];
    u8 receiver[0x1d4];   /* 0x200 */
    s32 rider;            /* 0x3d4 */
    u8 pad3d8[0x18];
    ps2_u128 fling;       /* 0x3f0: direction riders are thrown in */
    f32 speed;            /* 0x400 */
    f32 height;           /* 0x404 */
} Actor;
typedef struct { u8 pad00[0xc8]; s32 actor; } Script;
typedef struct { u32 bits[4]; } FlagBits; /* only the first word is used here */
typedef struct { s32 id; s32 mask; } ActorType;

extern s32 av1_g_0042c850[2];
extern s32 av1_g_0042c860[2];
extern u32 av1_g_0042c6e8[1]; /* flag of an actor that carries a rider */
extern u8 av1_g_0042c9a0[8];
extern u8 av1_g_004442a8[];
extern const char av1_g_00423c78[]; /* "nRiderCount" */
extern const char av1_g_00423c88[]; /* "pRider0" */
extern const char av1_g_00423c90[]; /* "pRider%d" */
extern const char av1_g_00423ca0[]; /* "pCameraPoint" */
extern const char av1_g_003f9298[]; /* "nFlungRiderCount" */
extern s32 av1_fn_002be098(s32 script, s32 args);
extern s32 av1_fn_002be530(s32 object, s32 scope, const char *name);
extern void av1_fn_002be390(s32 object, s32 scope, const char *name, s32 value);
extern s32 av1_fn_003821d0(char *str, const char *fmt, ...);
extern void av1_fn_001b9598(s32 rider, ps2_u128 direction, f32 speed);
extern void av1_fn_001b9618(s32 rider, ps2_u128 direction, f32 height);
extern void av1_fn_001b9658(s32 rider, s32 carrier);
extern void av1_fn_001b9698(s32 rider, ps2_u128 position);
extern void av1_fn_002c3920(void *world, s32 event, s32 a2, s32 sender, s32 target);
extern void av1_fn_002eea88(s32 rider, s32 carrier);
extern void av1_fn_0031d1e0(s32 rider, s32 a1);
extern s32 av1_fn_0032bb68(s32 carrier, s32 rider);
extern s32 av1_fn_0032fa00(s32 carrier);

#define ACTOR(a) ((Actor *)PS2_PTR(a))
#define WORLD ((void *)av1_g_004442a8)

#define PLAYER ((const ActorType *)(const void *)av1_g_0042c860)
#define VEHICLE ((const ActorType *)(const void *)av1_g_0042c850)
#define RIDDEN av1_g_0042c6e8[0]

static __inline__ s32 is_a(s32 actor, const ActorType *t) { return (ACTOR(actor)->type & t->mask) == t->id; }
static __inline__ const ActorType *player_type(void) { return PLAYER; }
static __inline__ s32 is_player(s32 actor) { return is_a(actor, player_type()); }
static __inline__ s32 receiver_of(s32 actor) { return actor != 0 ? PS2_ADDR(ACTOR(actor)->receiver) : 0; }

static __inline__ ps2_u128 vec_make(f32 x, f32 y, f32 z) {
    ps2_u128 v;
    PS2_MMI_PEXTLW_NV(v, z, x);
    PS2_MMI_PEXTLW_NV(v, y, v);
    return v;
}
static __inline__ f32 lane_x(ps2_u128 v) { f32 f; PS2_MMI_W0_F(f, v); return f; }
static __inline__ f32 lane_y(ps2_u128 v) { f32 f; PS2_MMI_PROT3W_W1_NV(f, v); return f; }
static __inline__ f32 lane_z(ps2_u128 v) { f32 f; PS2_MMI_PEXTUW_Z_W2_NV(f, v); return f; }
static __inline__ ps2_u128 vec_add(ps2_u128 a, ps2_u128 b) { ps2_u128 r; PS2_VU0J_V3(add, xyzw, r, a, b); return r; }

static __inline__ ps2_u128 load_unaligned(const ps2_u128 *at) {
    ps2_u128 hi;
    ps2_u128 lo;
    hi = PS2_LQ_FLOOR(at + 1);
    PS2_MMI_MTSAB(PS2_ADDR(at), 0);
    lo = PS2_LQ_FLOOR(at);
    PS2_MMI_QFSRV_NV(lo, hi, lo);
    return lo;
}

/* Vector turned by a 3x3 matrix. */
static __inline__ ps2_u128 rotate(const Matrix3 *m, ps2_u128 v) {
    f32 x = lane_x(v);
    f32 y = lane_y(v);
    f32 z = lane_z(v);
    return vec_make(x * m->m[0] + y * m->m[3] + z * m->m[6], x * m->m[1] + y * m->m[4] + z * m->m[7],
                    x * m->m[2] + y * m->m[5] + z * m->m[8]);
}

/* The complement is built in a set of its own and then handed back, as an operator that returns a set does. */
static __inline__ void bits_not(FlagBits *out, u32 f) {
    FlagBits r;
    r.bits[0] = ~f;
    out->bits[0] = r.bits[0];
}
static __inline__ void flags_and(Actor *a, const FlagBits *f) { a->flags &= f->bits[0]; }

/* Whether riders are thrown to a height instead of with a speed. */
static __inline__ s32 throws_to_height(const Actor *self) {
    s32 r = 0;
    if (av1_fn_0032fa00(PS2_ADDR(self)) && self->height != 3.39e38f) r = 1;
    return r;
}

/* Script state of an actor that throws its riders: take the rider on, throw everyone off, turn the thrown ones to the camera point. */
void func_001673A8(s32 script, s32 scope) {
    char name[16];
    s32 event = av1_fn_002be098(script, scope);
    Actor *self = ACTOR(((const Script *)PS2_PTR(script))->actor);
    s32 count;
    s32 i;
    switch (event) {
    case 0: {
        if (self->rider != 0) {
            s32 rider = self->rider;
            if (is_player(rider)) {
                self->flags |= RIDDEN;
                av1_fn_002c3920(WORLD, 0x10018, av1_fn_0032bb68(PS2_ADDR(self), rider), 0, 0);
            } else if (is_a(rider, VEHICLE)) {
                break;
            } else {
                rider = 0;
            }
            if (rider != 0) {
                av1_fn_002eea88(rider, PS2_ADDR(self));
                av1_fn_002be390(self->script, scope, av1_g_00423c78, 1);
                av1_fn_002be390(self->script, scope, av1_g_00423c88, rider);
            }
        }
        break;
    }
    case 1:
        count = av1_fn_002be530(self->script, scope, av1_g_00423c78);
        for (i = 0; i < count; i++) {
            s32 rider;
            av1_fn_003821d0(name, av1_g_00423c90, i);
            rider = av1_fn_002be530(self->script, scope, name);
            if (is_player(rider)) {
                FlagBits others;
                u8 to_height;
                ACTOR(rider)->position = vec_add(self->position, rotate(&self->matrix, *(const ps2_u128 *)(const void *)av1_g_0042c9a0));
                bits_not(&others, RIDDEN);
                flags_and(self, &others);
                av1_fn_002c3920(WORLD, 0x10018, 0, 0, 0);
                to_height = throws_to_height(self);
                if (to_height) av1_fn_001b9618(rider, self->fling, self->height);
                else av1_fn_001b9598(rider, self->fling, self->speed);
                av1_fn_001b9658(rider, PS2_ADDR(self));
                av1_fn_002c3920(WORLD, 0x8003c, rider, PS2_ADDR(self), 0);
            } else if (is_a(rider, VEHICLE)) {
                av1_fn_0031d1e0(rider, 0);
                av1_fn_002c3920(WORLD, 0x2003c, 0, 0, receiver_of(rider));
                av1_fn_002c3920(WORLD, 0x8003c, rider, PS2_ADDR(self), 0);
            }
            av1_fn_002eea88(rider, 0);
        }
        av1_fn_002be390(self->script, scope, av1_g_003f9298, count);
        av1_fn_002be390(self->script, scope, av1_g_00423c78, 0);
        break;
    case 2:
        count = av1_fn_002be530(self->script, scope, av1_g_003f9298);
        for (i = 0; i < count; i++) {
            s32 rider;
            av1_fn_003821d0(name, av1_g_00423c90, i);
            rider = av1_fn_002be530(self->script, scope, name);
            if (is_player(rider)) av1_fn_001b9698(rider, load_unaligned((const ps2_u128 *)PS2_PTR(av1_fn_002be530(self->script, scope, av1_g_00423ca0))));
        }
        av1_fn_002be390(self->script, scope, av1_g_003f9298, 0);
        break;
    }
}
