#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern void av1_fn_0021fc78(s32 handle);
extern void av1_fn_00114a18(void *self);
/* Destructors; bit 1 of the flags also runs the base class's. */
extern void av1_fn_0033a8e8(void *self, s32 flags);
extern void av1_fn_0033b730(void *self, s32 flags);
extern void av1_fn_0033f4a0(void *self, s32 flags);
extern void av1_fn_00343ab0(void *self, s32 flags);
extern u8 av1_g_00406ee8[];
extern s32 av1_gp_00420f04; /* the first open screen */

typedef struct {
    s16 delta;
    s16 index;
    s32 fn;
} Method;

typedef struct {
    Method first;
    Method destroy;
} ItemVtbl;

typedef struct {
    u8 pad_000[0x1a0];
    s32 vtbl;
    u8 pad_1a4[0x3dc];
} Item;

typedef struct {
    u8 left[0x1c0];
    u8 right[0x1b0];
    u8 footer[0x210];
} PanelEdges;

typedef struct {
    u8 frame[0x6100];
    u8 title[0x200];
    PanelEdges edges;
} Panel;

typedef struct {
    u8 base[0x1b0];
    Item items[12];
} ItemList;

typedef struct {
    u8 frame[0xb340];
    u8 title[0x200];
    u8 left[0xb340];
    u8 right[0xb340];
    ItemList list;
} Page;

typedef struct {
    u8 pad_000[0x1a0];
    s32 vtbl;
    u8 pad_1a4[0xc];
    Panel panels[2];
    u8 frame[0xb340];
    Page page;
    u8 pad_3e560[0x10];
    u8 list[0xb340];
    u8 title[0x200];
    u8 cursor[0x1c0];
    s32 next;
    u8 pad_49c74[4];
    s32 sound;
} Screen;

static __inline__ void destroy_item(Item *item) {
    const Method *method = &((const ItemVtbl *)PS2_PTR(item->vtbl))->destroy;
    PS2_CALLFN(void, (void *, s32), method->fn)((u8 *)item + method->delta, 0);
}
static __inline__ void destroy_list(ItemList *list) {
    if (PS2_ADDR(list->items)) {
        Item *item = list->items + 12;
        while (list->items != item) destroy_item(--item);
    }
    av1_fn_0033f4a0(list, 2);
}

static __inline__ void destroy_page(Page *page) {
    destroy_list(&page->list);
    av1_fn_0033b730(page->right, 2);
    av1_fn_0033b730(page->left, 2);
    av1_fn_00343ab0(page->title, 2);
    av1_fn_0033b730(page->frame, 2);
}

static __inline__ void destroy_edges(PanelEdges *edges) {
    av1_fn_00343ab0(edges->footer, 2);
    av1_fn_0033f4a0(edges->right, 2);
    av1_fn_0033f4a0(edges->left, 2);
}

static __inline__ void destroy_panel(Panel *panel) {
    destroy_edges(&panel->edges);
    av1_fn_00343ab0(panel->title, 2);
    av1_fn_0033a8e8(panel->frame, 2);
}

/* Takes a screen out of the list of open screens. */
static __inline__ void unlink_screen(Screen *self) {
    if (av1_gp_00420f04 == PS2_ADDR(self)) {
        av1_gp_00420f04 = self->next;
    } else {
        Screen *other = (Screen *)PS2_PTR(av1_gp_00420f04);
        while (other && other->next) {
            if (other->next == PS2_ADDR(self)) other->next = self->next;
            other = (Screen *)PS2_PTR(other->next);
        }
    }
}

/* Destroys a menu screen: stops its sound, closes it and destroys its parts, last one first. */
void func_00114230(Screen *self, s32 flags) {
    self->vtbl = PS2_ADDR(av1_g_00406ee8);
    if (self->sound) av1_fn_0021fc78(self->sound);
    self->sound = 0;
    unlink_screen(self);
    av1_fn_00114a18(self);
    av1_fn_0033f4a0(self->cursor, 2);
    av1_fn_00343ab0(self->title, 2);
    av1_fn_0033b730(self->list, 2);
    destroy_page(&self->page);
    av1_fn_0033b730(self->frame, 2);
    destroy_panel(&self->panels[1]);
    destroy_panel(&self->panels[0]);
    av1_fn_0033f4a0(self, flags);
}
