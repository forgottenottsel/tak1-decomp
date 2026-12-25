#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_fn_002d27d8(const void *);
extern s32 av1_fn_00212798(f32);
extern void av1_fn_002174f0(const void *, ...);
extern const u8 av1_g_004126e8[]; /* message: time out of range */

typedef struct {
    u8 pad_00[0x20];
    f32 length;         /* 0x20 */
    f32 time;           /* 0x24 */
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

static __inline__ f32 track_end(const Track *self) {
    const Key *last = KEYS(self) + self->count;
    last--;
    return last->time + last->length;
}

/* Brings a time into the range of a track: held at both ends, or wrapped if the track repeats. */
f32 func_002D4E88(const Track *self, f32 time) {
    if (time < -1000000.0f || time > 1000000.0f) {
        av1_fn_002174f0(av1_g_004126e8, av1_fn_00212798(time));
        time = 0.0f;
    }
    if (KEYS(self)[0].time != 0.0f) {
        f32 start = KEYS(self)[0].time;
        f32 end = track_end(self);
        if (time < start) {
            time = start;
        } else if (time > end) {
            time = end;
        }
    } else if (av1_fn_002d27d8(self)) {
        while (time < 0.0f) {
            time += self->duration;
        }
        while (time > self->duration) {
            time -= self->duration;
        }
    } else if (time < 0.0f) {
        time = 0.0f;
    } else if (time > self->duration) {
        time = self->duration;
    }
    return time;
}
