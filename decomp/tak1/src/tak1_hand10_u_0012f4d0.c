#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { u8 data[0x1b0]; } Picture;
typedef struct { u8 data[0x200]; } Text;
typedef struct {
    u8 pad0[0x1a0]; s32 vtable; u8 pad1a4[0xc]; u8 closing; u8 pad1b1[0xf];
    Text texts[9]; u8 list[0x43c0]; Picture background; Picture left[2]; Picture right[2]; Picture icons[7];
    Picture frame; Picture cursor; Picture arrow; Picture lock; Picture star; Picture levels[20]; Picture medals[6];
    s32 up_delay; s32 down_delay; s32 level; u8 state; u8 pada01d[3]; s32 blink; u8 enabled; u8 shown; u8 moved;
    u8 chapter; u8 done; u8 pada029[7]; Picture hint;
} Picker;

extern void av1_fn_00335de0(void *list);
extern void av1_fn_0033f410(void *picture);
extern void av1_fn_0033f5a8(void *parent, void *child);
extern void av1_fn_00343a58(void *text);
extern u8 av1_g_00405408[];

/* Constructs every element of an array member. */
#define CONSTRUCT_ARRAY(type, array, count, constructor) \
    { type *element = (array); s32 left = (count) - 1; \
      do { constructor(element); element++; left--; } while (left != -1); }

/* Constructor of the level picker: builds its texts and pictures, attaches them to itself and resets its state. */
void *func_0012F4D0(Picker *self) {
    s32 i;

    av1_fn_0033f410(self);
    self->vtable = PS2_ADDR(av1_g_00405408);
    CONSTRUCT_ARRAY(Text, self->texts, 9, av1_fn_00343a58)
    av1_fn_00335de0(self->list);
    av1_fn_0033f410(&self->background);
    CONSTRUCT_ARRAY(Picture, self->left, 2, av1_fn_0033f410)
    CONSTRUCT_ARRAY(Picture, self->right, 2, av1_fn_0033f410)
    CONSTRUCT_ARRAY(Picture, self->icons, 7, av1_fn_0033f410)
    av1_fn_0033f410(&self->frame);
    av1_fn_0033f410(&self->cursor);
    av1_fn_0033f410(&self->arrow);
    av1_fn_0033f410(&self->lock);
    av1_fn_0033f410(&self->star);
    CONSTRUCT_ARRAY(Picture, self->levels, 20, av1_fn_0033f410)
    CONSTRUCT_ARRAY(Picture, self->medals, 6, av1_fn_0033f410)
    av1_fn_0033f410(&self->hint);

    av1_fn_0033f5a8(self, &self->background);
    av1_fn_0033f5a8(self, &self->left[0]);
    av1_fn_0033f5a8(self, &self->right[0]);
    av1_fn_0033f5a8(self, &self->left[1]);
    av1_fn_0033f5a8(self, &self->right[1]);
    for (i = 0; i < 7; i++) av1_fn_0033f5a8(self, &self->icons[i]);
    av1_fn_0033f5a8(self, &self->frame);
    av1_fn_0033f5a8(self, self->list);
    av1_fn_0033f5a8(self, &self->cursor);
    av1_fn_0033f5a8(self, &self->arrow);
    av1_fn_0033f5a8(self, &self->lock);
    av1_fn_0033f5a8(self, &self->star);
    av1_fn_0033f5a8(self, &self->hint);
    for (i = 0; i < 9; i++) av1_fn_0033f5a8(self, &self->texts[i]);
    for (i = 0; i < 20; i++) av1_fn_0033f5a8(self, &self->levels[i]);
    for (i = 0; i < 6; i++) av1_fn_0033f5a8(self, &self->medals[i]);
    self->level = -1;
    self->up_delay = 0;
    self->down_delay = 0;
    self->state = 0;
    self->blink = 0;
    self->closing = 0;
    self->enabled = 1;
    self->shown = 0;
    self->moved = 0;
    self->done = 0;
    return self;
}
