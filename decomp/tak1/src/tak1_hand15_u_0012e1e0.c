#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_fn_0033f410(void *sprite); /* sets up a sprite */
extern s32 av1_fn_00343a58(void *label); /* sets up a text */
extern s32 av1_gp_00421ee0; /* the first panel */
extern u8 av1_g_004048b8[]; /* the panel's methods */

typedef struct {
    u8 frame[0x1a0];
    s32 vtbl;
    u8 pad_01a4[0xc];
    u8 title[0x200];
    u8 picture[6][0x1b0];
    u8 label[4][0x200];
    s32 next;
    s32 word_15d4;
} Panel;

/* Puts a panel at the end of the list of panels. */
static __inline__ void link_panel(Panel *self) {
    self->next = 0;
    if (!av1_gp_00421ee0) {
        av1_gp_00421ee0 = PS2_ADDR(self);
    } else {
        Panel *last = (Panel *)PS2_PTR(av1_gp_00421ee0);
        while (last->next) last = (Panel *)PS2_PTR(last->next);
        last->next = PS2_ADDR(self);
    }
}

/* Sets up a panel with its title, six pictures and four texts. */
s32 func_0012E1E0(Panel *self) {
    (void)av1_fn_0033f410(self->frame);
    self->vtbl = PS2_ADDR(av1_g_004048b8);
    (void)av1_fn_00343a58(self->title);
    (void)av1_fn_0033f410(self->picture[0]);
    (void)av1_fn_0033f410(self->picture[1]);
    (void)av1_fn_0033f410(self->picture[2]);
    (void)av1_fn_0033f410(self->picture[3]);
    (void)av1_fn_0033f410(self->picture[4]);
    (void)av1_fn_0033f410(self->picture[5]);
    (void)av1_fn_00343a58(self->label[0]);
    (void)av1_fn_00343a58(self->label[1]);
    (void)av1_fn_00343a58(self->label[2]);
    (void)av1_fn_00343a58(self->label[3]);
    link_panel(self);
    self->word_15d4 = 0;
    return PS2_ADDR(self);
}
