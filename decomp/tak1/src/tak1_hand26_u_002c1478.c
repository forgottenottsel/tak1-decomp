#include "ps2_vu0_mmi.h"

#include "ps2_types.h"

typedef struct {
    s32 time;         /* 0x00 */
    u8 pad04[0x10];
    s32 next;         /* 0x14 */
    u8 pad18[8];
    s16 active;       /* 0x20 */
    u8 pad22[2];
    u32 id;           /* 0x24 */
    s16 value;        /* 0x28 */
    u8 pad2a[2];
} Track;

typedef struct {
    u32 count;        /* 0x00 */
    u8 pad04[4];
    s32 tracks;       /* 0x08: Track[] */
} Tracks;

static __inline__ void start(Track *track, s16 value) {
    track->time = 0;
    track->active = 1;
    track->value = value;
    track->id = 0xffffffffU;
    track->next = 0;
}

/* Starts the tracks whose bit is set in the mask, all with the same value. */
void func_002C1478(Tracks *self, u32 mask, s16 value) {
    Track *tracks = (Track *)PS2_PTR(self->tracks);
    u32 i, bit = 1;

    for (i = 0; i < self->count; i++, bit <<= 1) {
        if (bit & mask) start(&tracks[i], value);
    }
}
