#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { s16 delta; s16 index; s32 fn; } VEntry;
typedef struct { u8 pad0[0x1a0]; s32 vtable; } Widget;

/* Virtual call: table entry at byte offset `off`, `this` adjusted by the entry's delta. */
#define ENTRY(w, off) ((const VEntry *)PS2_PTR((w)->vtable + (off)))
#define SELF(w, entry) (PS2_ADDR(w) + (entry)->delta)
#define VCALL(ret, types, w, off) PS2_CALLFN(ret, types, ENTRY(w, off)->fn)

static __inline__ s32 widget_frame(Widget *w) { return VCALL(s32, (s32), w, 0x340)(SELF(w, ENTRY(w, 0x340))); }
static __inline__ f32 widget_x(Widget *w) { return VCALL(f32, (s32), w, 0x200)(SELF(w, ENTRY(w, 0x200))); }
static __inline__ f32 widget_height(Widget *w) { return VCALL(f32, (s32), w, 0x208)(SELF(w, ENTRY(w, 0x208))); }
static __inline__ void widget_set_origin(Widget *w, f32 x, f32 y) {
    VCALL(void, (s32, f32, f32), w, 0xe0)(SELF(w, ENTRY(w, 0xe0)), x, y);
}
static __inline__ void widget_set_position(Widget *w, f32 x, f32 y) {
    VCALL(void, (s32, f32, f32), w, 0xb0)(SELF(w, ENTRY(w, 0xb0)), x, y);
}
static __inline__ void text_set_size(Widget *w, f32 size) {
    VCALL(void, (s32, f32), w, 0x3a8)(SELF(w, ENTRY(w, 0x3a8)), size);
}
static __inline__ void text_set_spacing(Widget *w, f32 spacing) {
    VCALL(void, (s32, f32), w, 0x3b8)(SELF(w, ENTRY(w, 0x3b8)), spacing);
}
static __inline__ void widget_set_shadow(Widget *w, s32 on, s32 alpha, s32 x, s32 y) {
    VCALL(void, (s32, s32, s32, s32, s32), w, 0x1f0)(SELF(w, ENTRY(w, 0x1f0)), on, alpha, x, y);
}

/* Places one of the screen's three pictures (1 to 3), shows `image` in it and puts its caption to its right. */
void func_0012EEA0(u8 *screen, s32 which, s32 image) {
    f32 y = 0.0f;
    f32 x = 0.0f;
    Widget *picture = 0;
    Widget *caption = 0;

    switch (which) {
    case 1:
        caption = (Widget *)(void *)(screen + 0xdd0);
        x = 0.15f;
        y = 0.85f;
        picture = (Widget *)(void *)(screen + 0x8c0);
        break;
    case 2:
        caption = (Widget *)(void *)(screen + 0xfd0);
        x = 0.45f;
        y = 0.85f;
        picture = (Widget *)(void *)(screen + 0xa70);
        break;
    case 3:
        caption = (Widget *)(void *)(screen + 0x11d0);
        x = 0.75f;
        y = 0.85f;
        picture = (Widget *)(void *)(screen + 0xc20);
        break;
    }
    if (picture != 0) {
        const VEntry *load = ENTRY(picture, 0x10);
        s32 self = SELF(picture, load);
        s32 frame = widget_frame((Widget *)(void *)screen);
        f32 half = 0.5f;

        PS2_CALLFN(void, (s32, s32, s32, s32, s32, s32), load->fn)(self, frame, image, 0, 1, 1);
        widget_set_origin(picture, half, half);
        widget_set_position(picture, x, y);
        if (caption != 0) {
            const VEntry *move = ENTRY(caption, 0xa0);
            s32 caption_self = SELF(caption, move);
            f32 left = widget_x(picture) + 8.0f;

            PS2_CALLFN(void, (s32, f32, f32), move->fn)(caption_self, left, widget_height(picture) * half);
            widget_set_origin(caption, 0.0f, half);
            text_set_size(caption, 45.0f);
            text_set_spacing(caption, -4.0f);
            widget_set_shadow(caption, 1, 0xff, 2, 2);
        }
    }
}
