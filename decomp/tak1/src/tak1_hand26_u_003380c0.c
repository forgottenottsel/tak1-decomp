#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

/* A virtual function, as the game's compiler stores it. */
typedef struct { s16 this_offset; s16 index; s32 function; } Method;

typedef struct {
    u8 pad_000[0x1a0];
    s32 methods;                /* 0x1a0 */
    u8 pad_1a4[0xc];
} Widget;

typedef struct { u8 pad_00[0x2c]; s32 methods; } Animation;

/* A line of a page: a name, and for a setting its value. */
typedef struct {
    u8 pad_000[0x10];
    s32 methods;                /* 0x010 */
    u8 pad_014[0x46c];
    f32 lowest;                 /* 0x480 */
    f32 highest;                /* 0x484 */
} Entry;

typedef struct { u8 pad_00[0x10]; s32 methods; } Page;

enum { ENTRIES = 18 };

typedef struct {
    u8 pad_000[0x10];
    s32 methods;                /* 0x010 */
    u8 pad_014[0xac];
    u8 is_solid;                /* 0x0c0 */
    u8 pad_0c1[0xf];
    Widget panel;               /* 0x0d0 */
    s32 icons[ENTRIES];         /* 0x280: Widget * */
    s32 bars[ENTRIES];          /* 0x2c8: Widget * */
    s32 ends[ENTRIES];          /* 0x310: Widget * */
    s32 labels[ENTRIES];        /* 0x358: Widget * */
    u8 pad_3a0[0x78];
    s32 flash[ENTRIES];         /* 0x418: Animation * */
    u8 pad_460[4];
    u8 is_built;                /* 0x464 */
} List;

extern const char av1_g_0042b898[]; /* class of the settings that are chosen from a list */
extern const char av1_g_0042b8e0[]; /* "name value" */
extern const char *av1_fn_00343040(const char *format, ...);
extern s32 av1_fn_003431d8(const char *a, const char *b); /* are they the same? */
extern f64 av1_fn_00383178(const char *text); /* atof */
extern void av1_fn_0033fcd8(void *panel);

#define WIDGET(p) ((Widget *)PS2_PTR(p))
#define METHOD(object, i) (&((const Method *)PS2_PTR((object)->methods))[i])
#define THIS(object, method) ((u8 *)(object) + (method)->this_offset)

static __inline__ Page *page_of(List *self) { const Method *m = METHOD(self, 54); return (Page *)PS2_CALLFN(void *, (void *), m->function)(THIS(self, m)); }
static __inline__ Entry *chosen(List *self) { const Method *m = METHOD(self, 55); return (Entry *)PS2_CALLFN(void *, (void *), m->function)(THIS(self, m)); }
static __inline__ Entry *first_entry(Page *page) { const Method *m = METHOD(page, 12); return (Entry *)PS2_CALLFN(void *, (void *), m->function)(THIS(page, m)); }
static __inline__ s32 count_entries(Page *page) { const Method *m = METHOD(page, 15); return PS2_CALLFN(s32, (void *), m->function)(THIS(page, m)); }
static __inline__ const char *class_of(Entry *entry) { const Method *m = METHOD(entry, 1); return PS2_CALLFN(const char *, (void *), m->function)(THIS(entry, m)); }
static __inline__ Entry *next_entry(Entry *entry) { const Method *m = METHOD(entry, 10); return (Entry *)PS2_CALLFN(void *, (void *), m->function)(THIS(entry, m)); }
/* The text in a column: 0 is the name, 1 the value or 0. */
static __inline__ const char *text_of(Entry *entry, s32 column) { const Method *m = METHOD(entry, 39); return PS2_CALLFN(const char *, (void *, s32), m->function)(THIS(entry, m), column); }
static __inline__ s32 is_changing(Entry *entry) { const Method *m = METHOD(entry, 52); return PS2_CALLFN(s32, (void *), m->function)(THIS(entry, m)); }

static __inline__ void show(Widget *w) { const Method *m = METHOD(w, 52); PS2_CALLFN(void, (void *), m->function)(THIS(w, m)); }
static __inline__ void hide(Widget *w) { const Method *m = METHOD(w, 54); PS2_CALLFN(void, (void *), m->function)(THIS(w, m)); }
static __inline__ f32 height_of(Widget *w) { const Method *m = METHOD(w, 65); return PS2_CALLFN(f32, (void *), m->function)(THIS(w, m)); }
static __inline__ void set_color(Widget *w, s32 red, s32 green, s32 blue, s32 alpha) {
    const Method *m = METHOD(w, 33);
    PS2_CALLFN(void, (void *, s32, s32, s32, s32), m->function)(THIS(w, m), red, green, blue, alpha);
}
static __inline__ void restart(Animation *a, s32 frame) { const Method *m = METHOD(a, 25); PS2_CALLFN(void, (void *, s32), m->function)(THIS(a, m), frame); }
static __inline__ f32 value_of(Animation *a) { const Method *m = METHOD(a, 33); return PS2_CALLFN(f32, (void *), m->function)(THIS(a, m)); }

/* The calls whose arguments are calls too: the method is looked up before them. */
#define SET_TEXT(w, text) { \
        Widget *w_ = (w); const Method *m_ = METHOD(w_, 101); \
        PS2_CALLFN(void, (void *, const char *), m_->function)(THIS(w_, m_), text); \
    }
#define SET_SIZE(w, width, height) { \
        Widget *w_ = (w); const Method *m_ = METHOD(w_, 16); \
        PS2_CALLFN(void, (void *, f32, f32), m_->function)(THIS(w_, m_), width, height); \
    }
#define SET_TINT(w, red, green, blue, alpha, share) { \
        Widget *w_ = (w); const Method *m_ = METHOD(w_, 39); \
        PS2_CALLFN(void, (void *, f32, f32, f32, f32, f32), m_->function)(THIS(w_, m_), red, green, blue, alpha, share); \
    }

/* Brings the 18 lines on the screen up to date with the page: texts, colours, and how far the bars reach. */
void func_003380C0(List *self) {
    if (self->is_built) {
        s32 count;
        Page *page = page_of(self);

        if (page != 0) {
            Entry *entry = first_entry(page);
            s32 i;
            count = count_entries(page);

            for (i = 0; i < count; i++) {
                if (self->icons[i] != 0 && self->bars[i] != 0 && self->ends[i] != 0 && self->labels[i] != 0) {
                    show(WIDGET(self->icons[i]));
                    show(WIDGET(self->bars[i]));
                    show(WIDGET(self->labels[i]));
                    if (text_of(entry, 1) != 0) {
                        SET_TEXT(WIDGET(self->labels[i]), av1_fn_00343040(av1_g_0042b8e0, text_of(entry, 0), text_of(entry, 1)));
                    } else {
                        SET_TEXT(WIDGET(self->labels[i]), text_of(entry, 0));
                    }
                    set_color(WIDGET(self->ends[i]), 0, 0, 0, 0x80);
                    if (entry == chosen(self)) {
                        if (is_changing(entry)) restart((Animation *)PS2_PTR(self->flash[i]), 0);
                        set_color(WIDGET(self->icons[i]), 0x60, 0, 0, 0xc0);
                        set_color(WIDGET(self->bars[i]), 0x60, 0, 0, 0xc0);
                        if (self->is_solid) {
                            set_color(WIDGET(self->icons[i]), 0, 0, 0, 0xff);
                            set_color(WIDGET(self->bars[i]), 0, 0, 0, 0xff);
                            set_color(WIDGET(self->ends[i]), 0, 0, 0, 0xff);
                        }
                    } else {
                        set_color(WIDGET(self->labels[i]), 0xff, 0xff, 0xff, 0xff);
                        set_color(WIDGET(self->icons[i]), 0, 0, 0xc0, 0);
                        set_color(WIDGET(self->bars[i]), 0, 0, 0xc0, 0x80);
                    }
                    SET_TINT(WIDGET(self->bars[i]), 1.0f, 1.0f, 0.0f, 1.0f, value_of((Animation *)PS2_PTR(self->flash[i])));
                    if (text_of(entry, 1) != 0) {
                        if (!av1_fn_003431d8(av1_g_0042b898, class_of(entry))) {
                            f32 lowest = entry->lowest, range = entry->highest - entry->lowest;
                            SET_SIZE(WIDGET(self->ends[i]), ((f32)av1_fn_00383178(text_of(entry, 1)) - lowest) * 100.0f / range + 8.0f,
                                     height_of(WIDGET(self->ends[i])));
                        } else {
                            SET_SIZE(WIDGET(self->ends[i]), (f32)av1_fn_00383178(text_of(entry, 1)) * 100.0f + 8.0f,
                                     height_of(WIDGET(self->ends[i])));
                        }
                        show(WIDGET(self->ends[i]));
                    } else {
                        hide(WIDGET(self->ends[i]));
                    }
                }
                entry = next_entry(entry);
            }
            for (i = count; i < ENTRIES; i++) {
                if (self->icons[i] != 0 && self->bars[i] != 0 && self->ends[i] != 0 && self->labels[i] != 0) {
                    hide(WIDGET(self->icons[i]));
                    show(WIDGET(self->bars[i]));
                    hide(WIDGET(self->ends[i]));
                    hide(WIDGET(self->labels[i]));
                    set_color(WIDGET(self->bars[i]), 0, 0, 0, 0x40);
                }
            }
        }
        av1_fn_0033fcd8(&self->panel);
    }
}
