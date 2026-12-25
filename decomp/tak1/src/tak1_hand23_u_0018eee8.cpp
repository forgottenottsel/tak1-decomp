#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

/* An entry of a method table. */
typedef struct { s16 delta; s16 pad; s32 fn; } Method;

typedef struct {
    u8 pad000[0x60];
    Method allow_idle;  /* 0x060 */
    u8 pad068[0x148];
    Method is_busy;     /* 0x1b0 */
} MethodTable;

typedef struct {
    u8 pad00[8];
    s32 flags;          /* 0x08 */
    u8 pad0c[4];
    s32 effect_name;    /* 0x10 */
} PlayerInfo;

typedef struct { u8 pad00[0xc]; s32 kind; } Ground;

typedef struct {
    u8 pad00[2];
    u16 flags;          /* 0x02 */
    u8 pad04[0x90];
    s32 ground;         /* 0x94 */
} Actor;

typedef struct { u8 pad00[0x40]; ps2_u128 position; } Post;

typedef struct {
    u8 pad000[0x28];
    s32 target;         /* 0x028 */
    u8 pad02c[4];
    s32 methods;        /* 0x030 */
    u8 pad034[0xc];
    ps2_u128 position;  /* 0x040 */
    u8 pad050[0x30];
    ps2_u128 velocity;  /* 0x080 */
    u8 pad090[0x14];
    s32 actor;          /* 0x0a4 */
    u8 pad0a8[0x1de];
    u8 active;          /* 0x286 */
    u8 pad287[0x155];
    s32 rope;           /* 0x3dc */
    u8 pad3e0[0x188];
    u8 on_ground;       /* 0x568 */
    u8 pad569[0x8f];
    f32 depth;          /* 0x5f8: under water */
    u8 pad5fc[0x58];
    s32 state;          /* 0x654 */
    u8 pad658[4];
    s32 info;           /* 0x65c */
    u8 pad660[0x20];
    u8 stopped;         /* 0x680 */
    u8 pad681[8];
    u8 powered;         /* 0x689 */
    u8 pad68a[2];
    f32 power_time;     /* 0x68c */
    f32 ground_time;    /* 0x690 */
    f32 last_depth;     /* 0x694 */
    s32 tether;         /* 0x698 */
    f32 tether_length;  /* 0x69c */
    u8 pad6a0[0x20];
    f32 wait;           /* 0x6c0 */
    f32 respawn_time;   /* 0x6c4 */
    f32 blink_time;     /* 0x6c8 */
    u8 lost;            /* 0x6cc */
} Player;

#define INFO(self) ((const PlayerInfo *)PS2_PTR((self)->info))
#define ACTOR(self) ((const Actor *)PS2_PTR((self)->actor))
#define FRAME_TIME (av1_g_0043f9bc[0])
#define ZERO_VECTOR (*(const ps2_u128 *)PS2_PTR(PS2_ADDR(av1_g_700023c0))) /* in the scratchpad */

extern "C" {
extern void av1_fn_0030e4a0(void);
extern void av1_fn_002174f0(const char *name);
extern void av1_fn_002dc8b8(void *self, f32 time);
extern void av1_fn_002a2f48(s32 name, void *position, s32 a2, s32 a3, s32 a4, s32 a5, f32 f12, f32 f13, f32 f14, f32 f15,
                            s32 a6, s32 a7, s32 a8);
extern void av1_fn_00190370(void *self);
extern void av1_fn_0018fcc0(void *self, s32 a1);
extern f32 av1_fn_002c5f90(void *random, f32 low, f32 high);
extern void av1_fn_0030d218(void *self, s32 a1);
extern void av1_fn_0018f888(void *self);
extern void av1_fn_00288230(const char *sound, ps2_u128 position, s32 a2);
extern const char av1_g_003faae8[];
extern const char av1_g_003fab18[];
extern const char av1_g_00422d40[];
extern u8 av1_g_0042cdf0[8];
extern u8 av1_g_700023c0[];
extern f32 av1_g_0043f9bc[];
extern s32 av1_g_00440fa8[];
void func_0018EEE8(Player *self);
}

/* The square of a vector's length, in lane x. */
static __inline__ ps2_u128 length_squared(ps2_u128 v) {
    ps2_u128 one, squares;
    PS2_VU0J_ACC(acc);
    PS2_VU0J_ONE(one);
    PS2_VU0J_V3(mul, xyzw, squares, v, v);
    PS2_VU0J_ADDAY_T(acc, squares);
    PS2_VU0J_MADDZK_T(one, one, acc, squares);
    return one;
}
static __inline__ f32 lane_x(ps2_u128 v) { f32 f; PS2_VU0J_QMFC2(f, v); return f; }
static __inline__ f32 lane_y(ps2_u128 v) { f32 f; PS2_MMI_PROT3W_W1_NV(f, v); return f; }

static __inline__ ps2_u128 vec_sub(ps2_u128 a, ps2_u128 b) {
    ps2_u128 r;
    PS2_VU0J_V3(sub, xyzw, r, a, b);
    return r;
}
/* The length of a vector, as the bits of a float. */
static __inline__ s32 length_bits(ps2_u128 v) {
    s32 bits;
    PS2_FPU_MFC1(bits, __builtin_sqrtf(lane_x(length_squared(v))));
    return bits;
}
static __inline__ bool is_beyond(ps2_u128 a, ps2_u128 b, f32 limit) {
    f32 distance;
    PS2_FPU_MTC1(distance, length_bits(vec_sub(a, b)));
    return distance > limit;
}

static __inline__ void allow_idle(Player *self, s32 allow) {
    const Method *method = &((const MethodTable *)PS2_PTR(self->methods))->allow_idle;
    PS2_CALLFN(void, (s32, s32), method->fn)(PS2_ADDR(self) + method->delta, allow);
}
static __inline__ s32 is_busy(Player *self) {
    const Method *method = &((const MethodTable *)PS2_PTR(self->methods))->is_busy;
    return PS2_CALLFN(s32, (s32), method->fn)(PS2_ADDR(self) + method->delta);
}
/* Starts an effect at a player's position. */
#define SHOW_EFFECT(name, self) av1_fn_002a2f48(name, &(self)->position, 0, 0, 0, 0, 0.0f, 1.0f, 1.0f, 1.0f, 0, -1, 0)

/* A player's update for one frame: falling out of the level, timers, letting go of the tether, and effects. */
void func_0018EEE8(Player *self) {
    av1_fn_0030e4a0();
    if (lane_y(self->velocity) < -15.0f) {
        switch (self->state) {
        case 4: case 8: case 10: case 11: case 16: case 17: case 18:
            av1_fn_002174f0(av1_g_003faae8);
            av1_fn_002dc8b8(self, 0.0f);
            break;
        }
    }
    if (self->respawn_time > 0.0f) {
        self->respawn_time -= FRAME_TIME;
        if (self->respawn_time <= 0.0f) {
            const PlayerInfo *info = INFO(self);

            if (info && info->effect_name && *(const s8 *)PS2_PTR(info->effect_name)) SHOW_EFFECT(info->effect_name, self);
            if (self->lost) av1_fn_00190370(self);
            av1_fn_002dc8b8(self, 0.0f);
        }
    }
    if (!self->active) return;
    if (self->powered) {
        if (self->power_time <= 0.0f) av1_fn_0018fcc0(self, 0);
        else self->power_time -= FRAME_TIME;
    }
    if (self->wait > 0.0f) self->wait -= FRAME_TIME;
    if (self->blink_time > 0.0f) {
        self->blink_time -= FRAME_TIME;
        if (self->blink_time <= 0.0f) {
            if (ACTOR(self)->flags & 1) {
                self->blink_time = self->respawn_time * 0.25f;
                allow_idle(self, 0);
            } else {
                self->blink_time = av1_fn_002c5f90(av1_g_0042cdf0, 0.1f, 0.25f);
                allow_idle(self, 1);
            }
        }
    }
    if (self->tether) {
        if (is_beyond(self->position, ((const Post *)PS2_PTR(self->tether))->position, self->tether_length)) {
            self->rope = 0;
            self->target = 0;
            self->tether = 0;
        }
    }
    if (self->stopped || (self->on_ground && lane_x(length_squared(self->velocity)) == 0.0f)) {
        self->velocity = ZERO_VECTOR;
        if (!(INFO(self)->flags & 0x200)) av1_fn_0030d218(self, 1);
        if (!self->tether) {
            self->rope = 0;
            self->target = 0;
        }
    }
    if ((INFO(self)->flags & 0x2000) && !self->powered) {
        if (((const Ground *)PS2_PTR(ACTOR(self)->ground))->kind == av1_g_00440fa8[0]) {
            self->ground_time += FRAME_TIME;
            av1_fn_0018f888(self);
        }
    }
    if (is_busy(self)) return;
    if (INFO(self)->flags & 0x200000) return;
    if (self->depth > 0.0f && self->last_depth == 0.0f) {
        SHOW_EFFECT(PS2_ADDR(av1_g_003fab18), self);
        av1_fn_00288230(av1_g_00422d40, self->position, 0);
    }
    self->last_depth = self->depth;
}
