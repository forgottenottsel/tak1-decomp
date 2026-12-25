#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern const u8 av1_g_00408050[];
extern void av1_fn_0033b730(void *self, s32 flags);
extern void av1_fn_0033b8c0(void *self);
extern void av1_fn_0033f4a0(void *self, s32 flags);

typedef struct Method_11a5c8 {
    s16 delta;
    s16 pad;
    s32 fn;
} Method_11a5c8;

typedef struct Widget_11a5c8 {
    s32 pad000[104];
    s32 vtable;               /* 0x1a0 */
    s32 pad1a4[3];
} Widget_11a5c8;

#define ROWS 10

typedef struct Screen_11a5c8 {
    s32 pad00000[104];
    s32 vtable;                   /* 0x001a0 */
    u8 pad001a4[0xb19c];
    Widget_11a5c8 panel;          /* 0x0b340 */
    u8 pad0b4f0[0xb190];
    Widget_11a5c8 label[5];       /* 0x16680 */
    Widget_11a5c8 name[ROWS];     /* 0x16ef0 */
    Widget_11a5c8 value[ROWS];    /* 0x17fd0 */
    Widget_11a5c8 bar[ROWS];      /* 0x190b0 */
    Widget_11a5c8 icon[ROWS];     /* 0x1a190 */
} Screen_11a5c8;

/* Calls the virtual destructor. */
static __inline__ void widget_destroy(Widget_11a5c8 *w, s32 flags) {
    Method_11a5c8 *m = (Method_11a5c8 *)PS2_PTR(w->vtable) + 1;
    PS2_CALLFN(void, (s32, s32), m->fn)(PS2_ADDR(w) + m->delta, flags);
}

/* Destroys an array member of ten widgets, last one first. */
#define WIDGETS_DESTROY(array) { \
    if (PS2_ADDR(array) != 0) { \
        Widget_11a5c8 *w = &(array)[ROWS]; \
        while ((array) != w) { \
            w--; \
            widget_destroy(w, 0); \
        } \
    } \
}

/* Destructor of a screen made of ten rows of widgets. */
void func_0011A5C8(Screen_11a5c8 *self, s32 flags) {
    self->vtable = PS2_ADDR(av1_g_00408050);
    av1_fn_0033b8c0(self);
    WIDGETS_DESTROY(self->icon)
    WIDGETS_DESTROY(self->bar)
    WIDGETS_DESTROY(self->value)
    WIDGETS_DESTROY(self->name)
    av1_fn_0033f4a0(&self->label[4], 2);
    av1_fn_0033f4a0(&self->label[3], 2);
    av1_fn_0033f4a0(&self->label[2], 2);
    av1_fn_0033f4a0(&self->label[1], 2);
    av1_fn_0033f4a0(&self->label[0], 2);
    av1_fn_0033b730(&self->panel, 2);
    av1_fn_0033b730(self, flags);
}
