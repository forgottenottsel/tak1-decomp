#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { s32 v[5]; } Params;
typedef struct {
    s32 owner; s32 callback; s32 source; /* const Params * */ Params params; u16 flags; s16 checksum; u32 priority; s32 pad28;
} Channel;
typedef struct { u32 count; s32 pad4; s32 channels; } Mixer;

#define CHANNEL_LOCKED 2
#define CHANNEL_RESTART 4

extern s32 av1_fn_002c18a8(const void *params, s32 seed);

/* Assigns an owner to every channel in `mask` that is free or has no higher priority than the new one. */
void func_002C1318(Mixer *self, s32 mask, s32 owner, s32 callback, const Params *params, u32 priority, s16 seed,
                   s32 locked) {
    Channel *channels = (Channel *)PS2_PTR(self->channels);
    s32 checksum = params != 0 ? av1_fn_002c18a8(params, seed) : seed;
    s32 bit = 1;
    u32 i;

    for (i = 0; i < self->count; i++, bit <<= 1) {
        Channel *channel = &channels[i];

        if ((bit & mask) && (channel->owner == 0 || channel->priority >= priority)) {
            channel->owner = owner;
            channel->callback = callback;
            channel->priority = priority;
            channel->source = PS2_ADDR(params);
            channel->checksum = checksum;
            channel->flags &= ~CHANNEL_RESTART;
            if (locked) {
                if (!(channel->flags & CHANNEL_LOCKED)) channel->flags |= CHANNEL_RESTART;
                channel->flags |= CHANNEL_LOCKED;
            } else {
                channel->flags &= ~CHANNEL_LOCKED;
            }
            if (params != 0) channel->params = *params;
        }
    }
}
