#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct {
    char name[32]; /* 0x00 */
    s32 unknown20;
    u8 used;         /* 0x24 */
    u8 pad25[3];
} Sound;             /* 0x28 bytes */

typedef struct {
    u8 pad000[0x51c];
    Sound sounds[48]; /* 0x51c */
    s32 count;        /* 0xc9c */
    s32 most;         /* 0xca0 */
} SoundBank;

enum { NO_SOUND = 0xffff };

extern s32 av1_fn_00360a60(u32 voice);
extern void av1_fn_00381908(void *to, const char *from, s32 length); /* strncpy */
extern void av1_fn_003593b8(void *self); /* lists the sounds in the bank */

/* Takes a free place in the bank for a sound and names it; returns its number, or NO_SOUND when the bank is full. */
s32 func_00358620(register SoundBank *self, const char *name) {
    s32 i;
    for (i = 0; i < 48; i++) {
        s32 state = av1_fn_00360a60(i);
        if (state == 1 && !self->sounds[i].used) {
            self->sounds[i].used = 1;
            av1_fn_00381908(self->sounds[i].name, name, sizeof(self->sounds[i].name) - 1);
            if (++self->count > self->most) self->most = self->count;
            return i;
        }
    }
    av1_fn_003593b8(self);
    return NO_SOUND;
}
