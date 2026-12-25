#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern void av1_fn_00288bb0(void *player, s32 track);
extern u32 av1_fn_002c14e0(u32 mask);
extern void av1_fn_002c1a00(void *state);
extern s32 av1_fn_002c26f0(s32 scheduler, void *callback, s32 owner, s32 time, u32 mask, void *state, void *handle);
extern u8 av1_g_002c1500[];

enum { ANIM_MIRROR = 0x10, ANIM_SAME = 0x20, ANIM_KEEP_LAST = 0x80, ANIM_CHECK_SAME = 0x4000 };

typedef struct {
    u8 state[8];
    s32 flags;
    s32 last;
    s32 current;
} Track_2889f0;

typedef struct {
    u8 pad_000[0x108];
    Track_2889f0 tracks[4];
    s32 handles[7];
    s32 scheduler;
} Player_2889f0;

typedef struct {
    u8 pad_00[0x10];
    s32 mask;
} Anim_2889f0;

/* Starts an animation on one of a player's tracks and queues it with the scheduler. */
void func_002889F0(s32 owner, Player_2889f0 *player, Anim_2889f0 *anim, s32 flags, s32 use_all, s32 time, s32 track) {
    u32 mask;

    av1_fn_00288bb0(player, track);
    mask = use_all ? 0xffffffffU : (u32)anim->mask;
    player->tracks[track].current = PS2_ADDR(anim);
    if (flags & ANIM_CHECK_SAME) {
        if (player->tracks[track].last == PS2_ADDR(anim)) {
            flags |= ANIM_SAME;
        } else {
            flags &= 0xffffffdfU; /* ~ANIM_SAME */
        }
    }
    if (!(flags & ANIM_KEEP_LAST)) {
        player->tracks[track].last = PS2_ADDR(anim);
    }
    player->tracks[track].flags = flags;
    av1_fn_002c1a00(&player->tracks[track]);
    if (flags & ANIM_MIRROR) {
        mask = av1_fn_002c14e0(mask);
    }
    av1_fn_002c26f0(player->scheduler, av1_g_002c1500, owner, time, mask, &player->tracks[track],
                    &player->handles[track]);
}
