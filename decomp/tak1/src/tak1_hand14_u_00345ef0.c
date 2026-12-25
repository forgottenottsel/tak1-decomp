#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

enum { ROWS = 5 };

typedef struct {
    u8 pad000[0x1a0];
    s32 methods;        /* 0x1a0 */
    u8 pad1a4[0xc];
} Widget;

typedef struct {
    Widget base;
    Widget title;           /* 0x01b0 */
    Widget first_heading;   /* 0x0360 */
    Widget first[ROWS];     /* 0x0510 */
    Widget second_heading;  /* 0x0d80 */
    Widget second[ROWS];    /* 0x0f30 */
    Widget third_heading;   /* 0x17a0 */
    Widget third[ROWS];     /* 0x1950 */
    Widget fourth_heading;  /* 0x21c0 */
    Widget fourth[ROWS];    /* 0x2370 */
    Widget footer;          /* 0x2be0 */
    u8 prompt[4];           /* 0x2d90: another widget type */
} Page;

extern void *av1_fn_0033f410(void *widget);
extern void *av1_fn_00343a58(void *widget);
extern void av1_fn_0033f5a8(void *parent, void *child);
extern void av1_fn_00346350(void *self, const char *text, f32 x, f32 y);
extern const u8 av1_g_00418bb8[]; /* methods of Page */
extern const char av1_g_0042b908[];

static __inline__ void construct(Widget *widgets) {
    s32 i;
    for (i = ROWS - 1; i != -1; i--) {
        av1_fn_0033f410(widgets);
        widgets++;
    }
}

/* Builds the page: four headed columns of five rows, all children of the page. */
Page* func_00345EF0(Page *self) {
    s32 i;

    av1_fn_0033f410(&self->base);
    self->base.methods = PS2_ADDR(av1_g_00418bb8);
    av1_fn_0033f410(&self->title);
    av1_fn_0033f410(&self->first_heading);
    construct(self->first);
    av1_fn_0033f410(&self->second_heading);
    construct(self->second);
    av1_fn_0033f410(&self->third_heading);
    construct(self->third);
    av1_fn_0033f410(&self->fourth_heading);
    construct(self->fourth);
    av1_fn_0033f410(&self->footer);
    av1_fn_00343a58(self->prompt);

    av1_fn_0033f5a8(self, &self->title);
    av1_fn_0033f5a8(self, &self->first_heading);
    av1_fn_0033f5a8(self, &self->second_heading);
    av1_fn_0033f5a8(self, &self->third_heading);
    av1_fn_0033f5a8(self, &self->fourth_heading);
    for (i = 0; i < ROWS; i++) {
        av1_fn_0033f5a8(self, &self->first[i]);
        av1_fn_0033f5a8(self, &self->second[i]);
        av1_fn_0033f5a8(self, &self->third[i]);
        av1_fn_0033f5a8(self, &self->fourth[i]);
    }
    av1_fn_0033f5a8(self, self->prompt);
    av1_fn_0033f5a8(self, &self->footer);
    av1_fn_00346350(self, av1_g_0042b908, 0.5f, 0.0f);
    return self;
}
