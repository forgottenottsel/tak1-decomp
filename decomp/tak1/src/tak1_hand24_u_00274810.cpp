#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

struct Voice {
    u8 pad00[0x74];
    u32 priority;  /* 0x74 */
    u8 is_stopping; /* 0x78 */
    u8 is_released; /* 0x79 */
    u8 pad7a[2];
    s32 next;      /* 0x7c */
};

struct Channel {
    u8 pad00[0x40];
    s32 voices; /* 0x40 */
};

/* A growing array of pointers. */
struct PtrList {
    s32 items;
    s32 count;
    s32 capacity;
    s32 grow;

    s32 size() const { return count; }
    /* Address of an entry; a negative index means the last one. 0 when out of range. */
    s32 *at(s32 index) const {
        if (index < 0) index = count - 1;
        else if (index >= count) return 0;
        return (s32 *)PS2_PTR(items + index * 4);
    }
};

struct Mixer {
    u8 pad00[0x1c];
    s32 channels; /* 0x1c, PtrList */
    const PtrList *list() const { return (const PtrList *)PS2_PTR(channels); }
};

extern "C" {
extern void av1_fn_002739e8(void *channel, void *voice);
}

/* The first voice in a chain that is not stopping. */
static __inline__ Voice *playing_voice(Voice *voice) {
    while (voice) {
        if (!voice->is_stopping) {
            if (!voice->is_released) return voice;
        }
        voice = (Voice *)PS2_PTR(voice->next);
    }
    return voice;
}

/* Up to four times: stops the voice with the lowest priority among those the channels are playing. */
extern "C" void func_00274810(Mixer *self) {
    Channel *channel;
    s32 pass;
    for (pass = 3; pass >= 0; pass--) {
                Voice *lowest = 0;
        s32 i;
        for (i = 0; i < self->list()->size(); i++) {
            Channel *candidate = (Channel *)PS2_PTR(*self->list()->at(i));
            Voice *voice = playing_voice((Voice *)PS2_PTR(candidate->voices));
            if (voice) {
                if (!lowest || voice->priority < lowest->priority) {
                    lowest = voice;
                    channel = candidate;
                }
            }
        }
        if (!lowest) break;
        if (!lowest->is_stopping) av1_fn_002739e8(channel, lowest);
    }
}
