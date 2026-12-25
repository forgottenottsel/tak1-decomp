#include "ps2_vu0_mmi.h"

#include "ps2_types.h"

typedef struct {
    u16 time;
    u8 pad02[6];
    u32 flags;          /* 0x08 */
    s32 animation;      /* 0x0c */
} Player;

enum { ENDLESS = 0x802 };

extern u32 av1_fn_002c1580(s32 animation);

/* Tells whether the animation is over; without one it always is. */
s32 func_002C18E8(const Player *self) {
    if (!self || self->animation) {
        u32 length;
        if (self->flags & ENDLESS) return 0;
        if (self->animation) {
            length = av1_fn_002c1580(self->animation);
            if (self->time < length) return 0;
        } else {
            return 0;
        }
    }
    return 1;
}
