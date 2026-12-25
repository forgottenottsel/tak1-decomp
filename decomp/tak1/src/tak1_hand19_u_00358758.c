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

/* Frees a sound's place in the bank. */
void func_00358758(register SoundBank *self, s32 sound) {
    if (sound == NO_SOUND) return;
    self->sounds[sound].used = 0;
    self->count--;
}
