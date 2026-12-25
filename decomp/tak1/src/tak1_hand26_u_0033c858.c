#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

/* 0x33c858: lays out a menu: its message, the visible entries, the scroll bar and the marker of the current entry. */

/* A virtual function, as the game's compiler stores it. */
typedef struct { s16 this_offset; s16 index; s32 function; } Method;

/* Something on the screen; the part all of them share. */
typedef struct {
    u8 pad000[0x14];
    s32 texture;             /* 0x014 */
    u8 pad018[0x10];
    f32 y;                   /* 0x028 */
    f32 width;               /* 0x02c */
    f32 height;              /* 0x030 */
    u8 pad034[0x2c];
    f32 unk_60;
    u8 pad064[0x19c];
} Item;

/* A line of the menu. */
typedef struct {
    u8 pad000[0x10];
    s32 methods;             /* 0x010 */
    u8 pad014[0xc];
    Item label;              /* 0x020 */
    Item icon;               /* 0x220 */
} Entry;

typedef struct {
    u8 pad0000[0x2c];
    f32 width;               /* 0x002c */
    f32 height;              /* 0x0030 */
    u8 pad0034[0x16c];
    s32 methods;             /* 0x01a0 */
    u8 pad01a4[0x1c];
    u8 border[0x2d90];       /* 0x01c0 */
    u8 heading[0x210];       /* 0x2f50 */
    u8 title[0x2fa0];        /* 0x3160 */
    Item message;            /* 0x6100 */
    Item footer;             /* 0x6300 */
    u8 pad6500[0x41c0];
    Item scroll_bar;         /* 0xa6c0 */
    u8 pada8c0[0x680];
    Item marker;             /* 0xaf40 */
    u8 padb140[0x168];
    s32 first_visible;       /* 0xb2a8 */
    s32 last_visible;        /* 0xb2ac */
    u8 entries[0x14];        /* 0xb2b0 */
    s32 current;             /* 0xb2c4: address of an Entry */
    u8 padb2c8[4];
    f32 color[4];            /* 0xb2cc */
    f32 current_color[4];    /* 0xb2dc; not used while the last one is 0 */
    u8 padb2ec[8];
    u8 has_marker;           /* 0xb2f4 */
    u8 keep_centered;        /* 0xb2f5 */
    u8 padb2f6[6];
    s32 columns;             /* 0xb2fc */
    f32 entry_gap;           /* 0xb300 */
    f32 entries_offset;      /* 0xb304 */
    u8 style_a;              /* 0xb308 */
    u8 style_b;              /* 0xb309 */
    s8 style_c;              /* 0xb30a */
    s8 style_d;              /* 0xb30b */
    f32 entry_height;        /* 0xb30c */
    f32 unk_b310;
    f32 align;               /* 0xb314: 0 left, 1 right */
    f32 unk_b318;
    s32 least_visible;       /* 0xb31c */
    f32 left, right, top, bottom; /* 0xb320: margins; 0 for those of the border */
} Menu;

/* Where a text ended up. */
typedef struct { f32 x, y, unk_08, unk_0c, unk_10, size, unk_18, unk_1c; } Extent;

enum { MENU_SELECT_FIRST = 135, ENTRY_NEXT = 10, ENTRY_INDEX = 18 };

extern void av1_fn_0033b3e8(void *self);
extern f32 av1_fn_003451c8(void *text);
extern f32 av1_fn_00347f08(void *border);
extern f32 av1_fn_00347f50(void *border);
extern void av1_fn_003402e0(void *item, f32 x, f32 y);
extern void av1_fn_00345820(void *text, f32 width, f32 height);
extern s32 av1_fn_00339930(void *list);
extern f32 av1_fn_00345818(void *text);
extern void av1_fn_00340248(void *item, f32 x, f32 y);
extern void av1_fn_00335b88(void *bar, s32 low, s32 high);
extern void av1_fn_00335ba0(void *bar, s32 value);
extern void av1_fn_00335b98(void *bar, s32 page);
extern void av1_fn_00340618(void *item, f32 red, f32 green, f32 blue, f32 alpha);
extern s32 av1_fn_003398b0(void *list);
extern void av1_fn_00345770(void *text, f32 height);
extern void av1_fn_003457c8(void *text, f32 unk);
extern void av1_fn_00340fb0(void *item, s32 a, s32 b, s32 c, s32 d);
extern void av1_fn_003404c8(void *item, f32 red, f32 green, f32 blue, f32 alpha);
extern void av1_fn_00345800(void *text, f32 unk);
extern void av1_fn_00345200(void *text, void *extent);
extern void av1_fn_00340348(void *item, f32 width, f32 height);
extern void av1_fn_00340e98(void *item);
extern void av1_fn_0033f5a8(void *parent, void *child);
extern void av1_fn_00340930(void *item, s32 corner, f32 x, f32 y);
extern void av1_fn_003403f8(void *item, f32 x, f32 y);
extern void av1_fn_00346330(void *title);

#define METHOD(object, i) (((const Method *)PS2_PTR((object)->methods))[i])
#define CALL(ret, object, i) \
    PS2_CALLFN(ret, (void *), METHOD(object, i).function)((u8 *)(object) + METHOD(object, i).this_offset)

static __inline__ s32 float_bits(f32 f) {
    union { f32 f; s32 bits; } value;
    value.f = f;
    return value.bits;
}
/* Compares the bits, which gives the right answer when neither number is negative. */
static __inline__ s32 less_positive(f32 a, f32 b) { return float_bits(a) < float_bits(b); }

static __inline__ s32 has_icon(const Entry *entry) { return entry->icon.texture != 0; }
static __inline__ s32 is_current(const Menu *menu, const Entry *entry) { return PS2_ADDR(entry) == menu->current; }

void func_0033C858(Menu *self) {
    f32 heading, left, right, top, bottom, width, height, entry_height, message, space, x, y;
    s32 count;
    Extent extent;

    av1_fn_0033b3e8(self);
    if (self->current == 0) CALL(void, self, MENU_SELECT_FIRST);
    heading = av1_fn_003451c8(self->heading);
    left = self->left;
    right = self->right;
    top = self->top;
    bottom = self->bottom;
    if (float_bits(left) == 0) left = av1_fn_00347f08(self->border);
    if (float_bits(right) == 0) right = av1_fn_00347f08(self->border);
    if (float_bits(top) == 0) top = av1_fn_00347f50(self->border);
    if (less_positive(top, heading)) top = heading;
    if (float_bits(bottom) == 0) {
        bottom = av1_fn_00347f50(self->border);
        if (less_positive(bottom, self->footer.height)) bottom = self->footer.height;
    }
    width = self->width - left - right;
    height = self->height - top - bottom;
    x = left;

    /* the message above the entries */
    av1_fn_003402e0(&self->message, 0.5f, 0.5f);
    av1_fn_00345820(&self->message, 0.0f, height);
    entry_height = self->entry_height;
    message = av1_fn_003451c8(&self->message);
    count = av1_fn_00339930(self->entries);
    self->scroll_bar.unk_60 = 0.0f;
    space = entry_height * (f32)count;
    if (float_bits(message) > 0) {
        if (height < message) message = height;
        if (message < height - space) message = height - space;
    }
    space = height - message;
    if (count > 0) {
        s32 least = self->least_visible;
        f32 needed;
        if (count < least) least = count;
        needed = entry_height * (f32)least;
        if (space < needed) {
            space = needed;
            message = height - needed;
        }
    }
    av1_fn_003402e0(&self->message, av1_fn_00345818(&self->message), 0.5f);
    av1_fn_00340248(&self->message, self->width * 0.5f, top + message * 0.5f);

    if (count > 0) {
        s32 visible, index, first, last, i;
        f32 half;
        Entry *entry;

        /* which entries can be seen */
        if (float_bits(message) == 0) {
            space = entry_height * (f32)count;
            if (height < space) space = height;
        }
        visible = (s32)(space / entry_height);
        space = (f32)visible * entry_height;
        index = CALL(s32, (Entry *)PS2_PTR(self->current), ENTRY_INDEX);
        first = self->first_visible;
        last = self->last_visible;
        if (index < first) first = index;
        else if (last < index) first = index - visible + 1;
        if (self->keep_centered) first = index - visible / 2;
        else if (first < 0) first = 0;
        last = first + visible - 1;
        self->first_visible = first;
        self->last_visible = last;

        half = entry_height * 0.5f;
        y = self->height - bottom - space + half;
        if (float_bits(message) == 0) y = top + height * 0.5f - space * 0.5f + half;
        if (first != 0 || last != count - 1) {
            self->scroll_bar.height = space;
            self->scroll_bar.y = y - half;
            av1_fn_00335b88(&self->scroll_bar, 0, count - 1);
            av1_fn_00335ba0(&self->scroll_bar, index);
            av1_fn_00340618(&self->scroll_bar, 1.0f, 1.0f, 1.0f, 0.4f);
            av1_fn_00335b98(&self->scroll_bar, last - first);
        }

        entry = (Entry *)PS2_PTR(av1_fn_003398b0(self->entries));
        if (first < 0) y -= entry_height * (f32)first;
        y += self->entries_offset;
        if (count < self->columns) self->columns = count;
        {
            s32 per_column = count / self->columns;
            s32 rest = count - per_column * self->columns;
            s32 row = -1;
            f32 step = width / (f32)self->columns + 20.0f;
            f32 start = y;
            if (self->columns >= 2) x = 0.0f;
            for (i = 0; i < count; i++) {
                if (i < first || last < i) {
                    av1_fn_00340618(&entry->label, 1.0f, 1.0f, 1.0f, 0.0f);
                    av1_fn_00340618(&entry->icon, 1.0f, 1.0f, 1.0f, 0.0f);
                } else {
                    if (self->columns >= 2) {
                        s32 rows = per_column + (rest > 0);
                        row++;
                        self->align = 0.0f;
                        if (row >= rows) {
                            x += step;
                            row = 0;
                            rest--;
                            y = start;
                        }
                    }
                    av1_fn_00340618(&entry->label, 1.0f, 1.0f, 1.0f, 1.0f);
                    av1_fn_00340618(&entry->icon, 1.0f, 1.0f, 1.0f, 1.0f);
                    av1_fn_003402e0(&entry->label, self->align, 0.5f);
                    av1_fn_00345770(&entry->label, entry_height);
                    av1_fn_003457c8(&entry->label, self->unk_b310);
                    av1_fn_00340fb0(&entry->label, self->style_a, self->style_b, self->style_c, self->style_d);
                    av1_fn_003404c8(&entry->label, self->color[0], self->color[1], self->color[2], self->color[3]);
                    av1_fn_00345800(&entry->label, self->unk_b318);
                    av1_fn_00345820(&entry->label, width, 0.0f);
                    av1_fn_00340248(&entry->label, x + width * self->align, y);
                    if (has_icon(entry)) {
                        av1_fn_00345200(&entry->label, &extent);
                        av1_fn_003402e0(&entry->icon, 0.5f, 0.5f);
                        av1_fn_00340348(&entry->icon, extent.size, extent.size);
                        av1_fn_00340fb0(&entry->icon, 1, 0xff, 2, 2);
                        av1_fn_00340248(&entry->icon, extent.x - extent.size * 0.5f, extent.y + extent.size * 0.5f);
                        av1_fn_00340e98(&entry->icon);
                    }
                    if (is_current(self, entry)) {
                        av1_fn_00345200(&entry->label, &extent);
                        if (float_bits(self->current_color[3]) != 0)
                            av1_fn_003404c8(&entry->label, self->current_color[0], self->current_color[1], self->current_color[2], self->current_color[3]);
                        av1_fn_0033f5a8(&entry->label, &self->marker);
                        if (self->has_marker) {
                            f32 edge;
                            f32 marker_width = width - 12.0f;
                            if (self->columns >= 2) {
                                av1_fn_00340248(&self->marker, x, 0.0f);
                                av1_fn_00340348(&self->marker, step, extent.size * 0.55f);
                            } else {
                                av1_fn_00340248(&self->marker, x, 0.0f);
                                av1_fn_00340348(&self->marker, marker_width, extent.size * 0.55f);
                            }
                            edge = -(x + 12.0f + left + right) * 0.5f;
                            av1_fn_00340930(&self->marker, 0, edge, self->marker.height * -0.28f);
                            av1_fn_00340930(&self->marker, 1, 0.0f, self->marker.height * -0.28f);
                            av1_fn_00340930(&self->marker, 2, 0.0f, self->marker.height * 0.28f);
                            av1_fn_00340930(&self->marker, 3, edge, self->marker.height * 0.28f);
                            if (has_icon(entry)) av1_fn_003403f8(&self->marker, -entry->icon.width, 0.0f);
                        }
                    }
                    y = y + entry_height + self->entry_gap;
                }
                entry = (Entry *)PS2_PTR(CALL(s32, entry, ENTRY_NEXT));
            }
        }
    }
    av1_fn_00346330(self->title);
    av1_fn_00340348(&self->footer, width, bottom);
    av1_fn_003402e0(&self->footer, 0.5f, 0.5f);
    av1_fn_00340248(&self->footer, self->width * 0.5f, self->height - bottom * 0.5f);
}
