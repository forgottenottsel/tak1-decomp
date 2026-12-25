#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

enum { NO_SOUND = 0xffff };

extern s32 av1_fn_00360af8(s16 sound, s16 left, s16 right);
extern s32 av1_fn_0035bb58(s32 sound, s32 left, s32 right);

/* Sets a sound's volume, at once or with the next batch of commands; returns whether it worked. */
ps2_bool8 func_003589D8(register void *self, s32 sound, s32 left, s32 right, ps2_bool8 at_once) {
    s32 result;
    (void)self;
    if (sound == NO_SOUND) return 0;
    if (at_once) {
        result = av1_fn_00360af8(sound, left, right);
    } else {
        result = av1_fn_0035bb58(sound, left, right);
    }
    return result >= 0;
}
