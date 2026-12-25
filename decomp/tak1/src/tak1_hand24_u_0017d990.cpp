#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern "C" {
extern s32 av1_fn_002be098(void *vm, s32 params);
extern f32 av1_fn_002be0f8(void *vm, s32 params);
extern f32 av1_fn_002d27d0(s32 path);
extern u8 *av1_gp_00421f38;
}

/* One entry of a method table: what to add to the object, and the code. */
typedef struct {
    s16 adjust;
    s16 index;
    s32 call;
} Method;

typedef struct {
    Method unk_00[15];
    Method set_top_speed; /* 0x78 */
    Method set_speed;     /* 0x80 */
} PathMoverMethods;

/* Moves an object along a path. */
typedef struct {
    u8 pad_00[0x20];
    f32 speed;            /* 0x20 */
    u8 pad_24[0x58];
    s32 methods;          /* 0x7c */
} PathMover;

typedef struct {
    u8 pad_00[0x80];
    ps2_u128 velocity;    /* 0x80 */
    u8 pad_90[0x410];
    PathMover mover;      /* 0x4a0 */
} Object;

typedef struct {
    u8 pad_00[0x24c];
    s32 player;           /* 0x24c */
    u8 pad_250[4];
    s32 has_player;       /* 0x254 */
} World;

typedef struct { u8 pad_00[0xc8]; s32 self; } Vm;

/* Length of a vector, as the bits of a float. */
static __inline__ s32 length_bits(ps2_u128 v) {
    ps2_u128 one, squares, sum;
    f32 length;
    s32 bits;
    PS2_VU0J_ACC(acc);
    PS2_VU0J_ONE(one);
    PS2_VU0J_V3(mul, xyzw, squares, v, v);
    PS2_VU0J_ADDAY_H(acc, squares);
    PS2_VU0J_MADDZ_H(sum, one, acc, squares);
    PS2_VU0J_QMFC2(length, sum);
    PS2_FPU_SQRT_S(length, length);
    PS2_FPU_MFC1(bits, length);
    return bits;
}
static __inline__ f32 vec_length(ps2_u128 v) {
    f32 length;
    PS2_FPU_MTC1(length, length_bits(v));
    return length;
}

/* Moves a speed toward `to` by at most 0.15. */
static __inline__ void approach(f32 *next, f32 from, f32 to) {
    if (to < from) {
        *next = from - 0.15f;
        if (*next < to) *next = to;
    } else if (from < to) {
        *next = from + 0.15f;
        if (to < *next) *next = to;
    } else {
        *next = to;
    }
}

static __inline__ const PathMoverMethods *mover_methods(const Object *self) { return (const PathMoverMethods *)PS2_PTR(self->mover.methods); }

static __inline__ void mover_set_speed(Object *self, f32 speed) {
    s32 mover = PS2_ADDR(&self->mover);
    PS2_CALLFN(void, (s32, f32), mover_methods(self)->set_speed.call)(mover + mover_methods(self)->set_speed.adjust, speed);
    PS2_CALLFN(void, (s32, f32), mover_methods(self)->set_top_speed.call)(mover + mover_methods(self)->set_top_speed.adjust, speed);
}

static __inline__ const Object *world_player(void) {
    const World *world = (const World *)(const void *)av1_gp_00421f38;
    return (const Object *)PS2_PTR(world->has_player != 0 ? world->player : 0);
}

/* Script op: eases an object's speed along its path to `speed`, or to match the player when the gap along the path is
 * under `min_gap` (-1 turns that off). */
extern "C" void func_0017D990(Vm *vm, s32 params) {
    Object *self = (Object *)PS2_PTR(vm->self);
    f32 speed = av1_fn_002be0f8(vm, params);
    f32 ahead = av1_fn_002be0f8(vm, params);
    f32 behind = av1_fn_002be0f8(vm, params);
    f32 min_gap = av1_fn_002be0f8(vm, params);
    s32 path = av1_fn_002be098(vm, params);
    f32 boost = av1_fn_002be0f8(vm, params);
    f32 path_length = av1_fn_002d27d0(path);
    f32 gap;
    f32 current;
    f32 next;

    behind *= path_length;
    ahead *= path_length;
    gap = ahead - behind;
    current = self->mover.speed;
    if (min_gap < gap || min_gap == -1.0f) {
        approach(&next, current, speed);
        mover_set_speed(self, next);
    } else if (gap < min_gap) {
        const Object *player = world_player();
        f32 target = speed * boost;
        f32 player_speed = vec_length(player->velocity) * 1.1f;
        if (target < player_speed) target = player_speed;
        approach(&next, current, target);
        if (target < speed) next = speed;
        mover_set_speed(self, next);
    }
}
