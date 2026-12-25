#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct {
    u8 pad_00[0x24];
    f32 time;
    u8 pad_28[8];
} Key;

typedef struct {
    u8 pad_00[8];
    f32 duration;
    u8 pad_0c[0x14];
    s32 count;          /* 0x20 */
    s32 keys;           /* 0x24: Key[count] */
} Track;

#define KEYS(self) ((const Key *)PS2_PTR((self)->keys))

extern f32 av1_fn_002d4e88(const void *);

/* Index of the key that starts the current piece of a track: guessed from the time, then corrected step by step. */
s32 func_002D5018(const Track *self) {
    f32 time = av1_fn_002d4e88(self);
    f32 offset = time - KEYS(self)[0].time;
    s32 i = (s32)(offset * (f32)(self->count - 1) / self->duration);

    if (time < KEYS(self)[i].time) {
        while (i > 0 && time < KEYS(self)[i].time) {
            i--;
        }
    } else {
        while (i < self->count - 1 && time > KEYS(self)[i + 1].time) {
            i++;
        }
    }
    return i;
}
