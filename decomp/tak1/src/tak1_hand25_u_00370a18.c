#include "ps2_vu0_mmi.h"

#include "ps2_types.h"

extern void av1_fn_00376218(s32 queue);

typedef struct {
    u8 pad00[0x40];
    s32 decoder;
} Player;

/* Works on the queue at 0x4c of the player's decoder. */
void func_00370A18(const Player *self) {
    av1_fn_00376218(self->decoder + 0x4c);
}
