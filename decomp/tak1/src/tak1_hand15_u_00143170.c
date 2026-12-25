#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern void av1_fn_00140518(void *self); /* gives other work a turn */
extern s32 av1_fn_00141678(void *self);
extern s32 av1_fn_00141878(void *self);

typedef struct {
    u8 pad_0000[0x24];
    s32 offset;
    u8 pad_0028[0x4];
    s32 is_ready;
} Entry;

typedef struct {
    u8 pad_0000[0xc];
    s32 word_c;
    u8 pad_0010[0x8];
    s32 buffer;
    u8 pad_001c[0x4];
    s32 entry;
    s32 cursor;
} Loader;

/* Starts reading the current entry; gives where its data begins, or 0 when it cannot be read. */
s32 func_00143170(Loader *self) {
    av1_fn_00140518(self);
    if (!av1_fn_00141678(self) && !av1_fn_00141878(self)) {
        const Entry *entry = (const Entry *)PS2_PTR(self->entry);
        if (entry->is_ready) {
            self->cursor = self->buffer + entry->offset;
            self->word_c = 0;
            return self->cursor;
        }
    }
    av1_fn_00140518(self);
    return 0;
}
