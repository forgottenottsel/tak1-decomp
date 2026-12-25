#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct {
    u8 pad00[0x30];
    s32 left;  /* 0x30 */
    s32 right; /* 0x34 */
    s32 size;  /* 0x38 */
} Reverb;

enum { MODE_ECHO = 7, MODE_DELAY = 8, WAIT = 1 };

extern s32 av1_fn_00361168(s32 mode);
extern void av1_fn_00358218(void *self, void *block);
extern s32 av1_fn_00358180(void *self, s32 mode);
extern s32 av1_fn_00360ec0(s32 left, s32 right);
extern s32 av1_fn_00357d80(s32 wait);

/* Gives the reverb the work memory a mode needs, one block for each side; returns whether it worked. */
ps2_bool8 func_00357A40(register Reverb *self, s32 mode) {
    s32 last;
    s32 result;
    if (av1_fn_00361168(mode) <= self->size) return PS2_BOOL8_TRUE;
    self->size = av1_fn_00361168(mode);
    av1_fn_00358218(self, &self->left);
    av1_fn_00358218(self, &self->right);
    self->left = av1_fn_00358180(self, mode);
    self->right = av1_fn_00358180(self, mode);
    if (self->left == 0 || self->right == 0) {
        av1_fn_00358218(self, &self->left);
        av1_fn_00358218(self, &self->right);
        self->size = 0;
        return PS2_BOOL8_FALSE;
    }
    if (mode == MODE_ECHO || mode == MODE_DELAY) {
        last = 0x1ffff;
    } else {
        last = 0xffff;
    }
    result = av1_fn_00360ec0(self->left | last, self->right | last);
    av1_fn_00357d80(WAIT);
    return result >= 0;
}
