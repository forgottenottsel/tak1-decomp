#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_fn_00226b80(s32 list, s32 kind);
extern f32 av1_fn_001afe88(s32 camera);
extern void av1_fn_001afe90(s32 camera, f32 height, f32 time);
extern void av1_fn_002eea88(s32 player, s32 target);
extern void av1_fn_001f76e0(void *self);
extern void av1_fn_001f86e8(void *a0);
extern void av1_fn_001c7438(s32 carrier);
extern ps2_u128 av1_fn_001c7180(s32 carrier);
extern void av1_fn_001c48a8(s32 states, s32 a1);
extern void av1_fn_00124080(s32 sounds, s32 id, s32 a2, f32 a3);
extern s32 av1_gp_00421628; /* address of the game's global data */

#define S32_AT(p, o) (*(s32 *)PS2_PTR((p) + (o)))
/* Virtual call: the vtable is at `vt` in the object, the entry at `slot`. */
#define VCALL(ret, o, vt, slot) \
    PS2_CALLFN(ret, (s32), S32_AT(S32_AT(o, vt), (slot) + 4))((o) + *(s16 *)PS2_PTR(S32_AT(o, vt) + (slot)))
#define VCALL1(ret, o, vt, slot, a) \
    PS2_CALLFN(ret, (s32, s32), S32_AT(S32_AT(o, vt), (slot) + 4))((o) + *(s16 *)PS2_PTR(S32_AT(o, vt) + (slot)), (a))

typedef struct {
    s32 player;
    u8 pad004[0xa4];
    s32 next_target; /* 0x0a8 */
    s32 target;      /* 0x0ac */
    u8 pad0b0[8];
    f32 range;       /* 0x0b8 */
    f32 height;      /* 0x0bc */
    u8 pad0c0[0x60];
    u8 result[4];    /* 0x120 */
} State;

/* One record per player state, STATE_INFO_SIZE bytes each; the first word holds flags. */
#define STATE_INFO_SIZE 0xd0
#define DROPS_CARRIED 6
#define RELEASES_CARRIED 7

static __inline__ u64 has_flag(u64 flags, s32 bit) { return (flags >> bit) & 1; }

/* Kind of the current camera mode, 0 when there is none. */
static __inline__ s32 camera_kind(s32 camera) {
    s32 kind = 0;
    if (S32_AT(camera, 0x84) != 0) kind = VCALL(s32, S32_AT(camera, 0x84), 0xc, 0x28);
    return kind;
}

/* Enters the state: turns to the new target, stops the player and lets go of whatever is carried. */
s32 func_001F5F68(State *self) {
    s32 camera = S32_AT(self->player, 0x3e3c);
    ps2_u128 zero;
    s32 states;
    s32 info;
    s32 shape;

    if (camera_kind(camera) == 10) {
        s32 mode = av1_fn_00226b80(camera + 0x74, 10);
        self->height = av1_fn_001afe88(mode);
        av1_fn_001afe90(mode, -3.5f, 1.0f);
    }
    PS2_MMI_ZERO_NV(zero);
    self->target = self->next_target;
    av1_fn_002eea88(self->player, self->target);
    av1_fn_001f76e0(self);
    PS2_SQ(PS2_PTR(self->player + 0x90), zero);
    shape = self->target + 0x4a0;
    self->range = *(f32 *)PS2_PTR(shape + 0x58);
    if (self->range < 1500.0f) *(f32 *)PS2_PTR(shape + 0x58) = 1500.0f;
    av1_fn_001f86e8(self->result);
    S32_AT(self->player, 0x28) = self->target;
    states = S32_AT(self->player, 0x3e48);
    if (S32_AT(states, 0x318) != 0) {
        info = S32_AT(S32_AT(states, 0x318) * STATE_INFO_SIZE + S32_AT(states, 0x30c), 0);
        if (has_flag((u64)(s64)info, DROPS_CARRIED)) {
            PS2_SQ(PS2_PTR(self->player + 0x4090), zero);
            *(u8 *)PS2_PTR(self->player + 0x40a7) = 0;
            av1_fn_001c7438(self->player + 0x3e50);
        } else if (has_flag((u64)(s64)info, RELEASES_CARRIED)) {
            s32 carried = S32_AT(self->player, 0x4494);
            if (carried != 0) {
                PS2_SQ(PS2_PTR(carried + 0x40), av1_fn_001c7180(self->player + 0x3e50));
                VCALL1(void, S32_AT(self->player, 0x4494), 0x30, 0x60, 0);
            }
            av1_fn_001c48a8(S32_AT(self->player, 0x3e48), 0);
        }
    }
    if (*(u8 *)PS2_PTR(self->target + 0x6b1) != 0) {
        av1_fn_00124080(av1_gp_00421628 + 0x5114, 12, 0, 0.0f);
    } else {
        av1_fn_00124080(av1_gp_00421628 + 0x5114, 13, 0, 0.0f);
    }
    return PS2_ADDR(self->result);
}
