#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern void av1_fn_002bfd60(s32 owner);
extern void av1_fn_002c1700(void *state, s32 ticks);

#define RUNNING 1
#define CALLS_BACK 2
#define MARKED 4

typedef struct {
    s16 pad_00;
    s16 time;
    s32 pad_04;
    u32 flags;
    s32 pad_0c;
    s32 pad_10;
} State;

typedef struct {
    s32 callback;
    s32 argument;
    s32 target;
    State state;
    u16 flags;
    s16 ticks;
    s32 pad_24;
    s16 left;
} Track;

typedef struct {
    u32 count;
    s32 owner;
    s32 tracks;
} Player;

/* Advances every track: counts down its time, calls its callback, and hands its state to its target. */
void func_002C1110(Player *self) {
    s32 called = 0;
    Track *tracks = (Track *)PS2_PTR(self->tracks);
    u32 i;

    for (i = 0; i < self->count; i++) {
        State *state = &tracks[i].state;
        Track *track = &tracks[i];
        if (track->callback == 0) continue;
        if ((track->target == 0 || !(((State *)PS2_PTR(track->target))->flags & 0x20)) && (track->flags & RUNNING)) {
            if (!(track->state.flags & 2)) {
                if (track->left <= 0) {
                    track->flags &= ~RUNNING;
                    track->state.flags &= ~0xaU;
                } else {
                    track->state.flags |= 0xa;
                    track->state.time = track->left;
                    track->left -= track->ticks;
                }
            } else {
                track->flags &= ~RUNNING;
            }
        }
        if (track->flags & CALLS_BACK) {
            if (track->flags & MARKED) {
                track->state.flags |= 0x8000;
            } else {
                track->state.flags &= ~0x8000U;
            }
            PS2_CALLFN(void, (s32, s32, s32, void *, s32), track->callback)(track->argument, self->owner, (u8)i, state, track->ticks);
            called = 1;
        }
        if (track->target != 0 && !(track->flags & RUNNING)) {
            *(State *)PS2_PTR(track->target) = track->state;
        } else {
            av1_fn_002c1700(&tracks[i].state, track->ticks);
        }
    }
    if (called || *(u8 *)PS2_PTR(self->owner + 0x14)) {
        av1_fn_002bfd60(self->owner);
    }
}
