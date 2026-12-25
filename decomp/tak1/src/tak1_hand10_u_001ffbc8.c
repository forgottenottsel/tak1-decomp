#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { u8 pad0[0x58]; f32 decay; } SwingSettings;
typedef struct {
    s32 actor;
    u8 pad4[0x98]; s32 settings; u8 muted;
    u8 pada1[0x8b]; f32 max; f32 middle; u8 pad134[8]; f32 slow; f32 fast; f32 margin;
    u8 pad148[0x28]; s32 choice; f32 position; f32 target; f32 speed; f32 low; f32 high; s32 pad188; f32 reach;
} Swinger;

extern f32 av1_fn_002c5f30(void *random);
extern f32 av1_fn_002c5f90(void *random, f32 low, f32 high);
extern f32 av1_fn_0037cef0(f32 x);
extern void av1_fn_001be1d8(s32 actor, void *name, s32 value, s32 a3);
extern u8 av1_g_00426520[];
extern s32 av1_g_0042cdf0;

static __inline__ f32 square_root(f32 x) { f32 r; PS2_FPU_SQRT_S(r, x); return r; }

/* Picks a new random speed; returns how much of the swing is left at that speed. */
#define PICK_SPEED(self) \
    ((self)->speed = (self)->slow + ((self)->fast - (self)->slow) * square_root(av1_fn_002c5f30(&av1_g_0042cdf0)))
#define SWING_LEFT(self) av1_fn_0037cef0(-(self)->speed * ((SwingSettings *)PS2_PTR((self)->settings))->decay)

/* Decides where the next swing goes (1 up, 2 down, 3 up past the middle, 0 none) and tells the actor's script. */
void func_001FFBC8(Swinger *self) {
    f32 end, left, from, limit;

    if (self->position > self->target) {
        self->low = self->target - self->margin;
        limit = self->max;
        self->high = limit;
        if (self->middle <= self->position) self->choice = 1;
        else {
            end = limit + (self->target - limit) * self->reach;
            if (end <= self->position) self->choice = 1;
            else {
                PICK_SPEED(self);
                from = self->middle + (self->target - self->middle) * SWING_LEFT(self);
                if (self->position <= from || self->position < av1_fn_002c5f90(&av1_g_0042cdf0, from, end)) {
                    self->choice = 3;
                    self->high = end;
                } else self->choice = 1;
            }
        }
        self->high += self->margin;
    } else {
        self->low = 0.0f;
        self->high = self->target + self->margin;
        PICK_SPEED(self);
        if (self->position <= self->middle) self->choice = 0;
        else {
            left = SWING_LEFT(self);
            end = self->target * left;
            if (self->position <= end) self->choice = 0;
            else {
                limit = self->middle + (self->target - self->middle) * left;
                if (limit <= self->position || av1_fn_002c5f90(&av1_g_0042cdf0, end, limit) < self->position) {
                    self->low = end;
                    self->choice = 2;
                } else self->choice = 0;
            }
        }
        self->low -= self->margin;
    }
    if (!self->muted) {
        if (self->choice & 2) av1_fn_001be1d8(self->actor, av1_g_00426520, 1, 0);
        else if (self->choice & 1) av1_fn_001be1d8(self->actor, av1_g_00426520, 2, 0);
        else av1_fn_001be1d8(self->actor, av1_g_00426520, 0, 0);
    }
}
