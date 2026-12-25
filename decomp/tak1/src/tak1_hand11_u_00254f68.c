#include "ps2_types.h"

/* How the GS stores a picture: block order inside a page, per storage format. */
extern const u8 av1_g_0040f9a8[];
extern const u8 av1_g_0040f9c8[];
extern const u8 av1_g_0040f9e8[];
extern const u8 av1_g_0040fa08[];
extern const u8 av1_g_0040fa28[];
extern const u8 av1_g_0040fa48[];
extern const u8 av1_g_0040fa68[];
extern const u8 av1_g_0040fa88[];

/* Pixel storage formats of the GS. */
enum {
    FORMAT_CT32 = 0x00,
    FORMAT_CT24 = 0x01,
    FORMAT_CT16 = 0x02,
    FORMAT_CT16S = 0x0a,
    FORMAT_T8 = 0x13,
    FORMAT_T4 = 0x14,
    FORMAT_T8H = 0x1b,
    FORMAT_T4HL = 0x24,
    FORMAT_T4HH = 0x2c,
    FORMAT_Z32 = 0x30,
    FORMAT_Z24 = 0x31,
    FORMAT_Z16 = 0x32,
    FORMAT_Z16S = 0x3a
};

typedef struct {
    u32 used_blocks;     /* 0x00: one bit per block of a page */
    s32 free_blocks;     /* 0x04: blocks left after the last used one */
    u32 blocks_wide;     /* 0x08 */
    u32 blocks_high;     /* 0x0c */
    u32 pages_wide;      /* 0x10 */
    u32 pages_high;      /* 0x14 */
    u32 page_blocks_wide; /* 0x18 */
    u32 page_blocks_high; /* 0x1c */
    u32 buffer_width;    /* 0x20: in pixels at first, then in pages */
} Layout;

static __inline__ u32 divide_up(u32 value, u32 by) { return (value + by - 1) / by; }

/* Works out how many blocks and pages of video memory a picture takes, and which blocks of a page it uses. */
void func_00254F68(u32 width, u32 height, u32 buffer_width, u32 format, s32 keep_page, Layout *layout) {
    const u8 *order;
    u32 block_width;
    u32 block_height;
    u32 last;
    u32 x;
    u32 y;

#if !defined(__mips__)
    /* Retail leaves these unset for an unknown format. */
    block_width = 1;
    block_height = 1;
    order = av1_g_0040fa28;
#endif
    layout->buffer_width = buffer_width;
    switch (format) {
    case FORMAT_CT32:
    case FORMAT_CT24:
    case FORMAT_T8H:
    case FORMAT_T4HL:
    case FORMAT_T4HH:
        block_width = 8;
        block_height = 8;
        layout->page_blocks_wide = 8;
        layout->page_blocks_high = 4;
        order = av1_g_0040fa28;
        break;
    case FORMAT_CT16:
        block_width = 16;
        block_height = 8;
        layout->page_blocks_wide = 4;
        layout->page_blocks_high = 8;
        order = av1_g_0040f9a8;
        break;
    case FORMAT_CT16S:
        block_width = 16;
        block_height = 8;
        layout->page_blocks_wide = 4;
        layout->page_blocks_high = 8;
        order = av1_g_0040f9c8;
        break;
    case FORMAT_T8:
        block_width = 16;
        block_height = 16;
        layout->page_blocks_wide = 8;
        layout->page_blocks_high = 4;
        order = av1_g_0040fa68;
        break;
    case FORMAT_T4:
        block_width = 32;
        block_height = 16;
        layout->page_blocks_wide = 4;
        layout->page_blocks_high = 8;
        order = av1_g_0040fa88;
        break;
    case FORMAT_Z32:
    case FORMAT_Z24:
        block_width = 8;
        block_height = 8;
        layout->page_blocks_wide = 8;
        layout->page_blocks_high = 4;
        order = av1_g_0040fa48;
        break;
    case FORMAT_Z16:
        block_width = 16;
        block_height = 8;
        layout->page_blocks_wide = 4;
        layout->page_blocks_high = 8;
        order = av1_g_0040f9e8;
        break;
    case FORMAT_Z16S:
        block_width = 16;
        block_height = 8;
        layout->page_blocks_wide = 4;
        layout->page_blocks_high = 8;
        order = av1_g_0040fa08;
        break;
    }
    layout->blocks_wide = divide_up(width, block_width);
    layout->blocks_high = divide_up(height, block_height);
    layout->pages_wide = divide_up(layout->blocks_wide, layout->page_blocks_wide);
    layout->pages_high = divide_up(layout->blocks_high, layout->page_blocks_high);
    layout->buffer_width = divide_up(divide_up(layout->buffer_width, block_width), layout->page_blocks_wide);
    if (layout->blocks_wide > layout->page_blocks_wide) layout->blocks_wide = layout->page_blocks_wide;
    if (layout->blocks_high > layout->page_blocks_high) layout->blocks_high = layout->page_blocks_high;
    if (layout->blocks_wide == layout->page_blocks_wide && layout->blocks_high == layout->page_blocks_high) {
        layout->free_blocks = 0;
        layout->used_blocks = 0xffffffffU;
        return;
    }
    last = 0;
    layout->used_blocks = 0;
    for (x = 0; x < layout->blocks_wide; x++) {
        for (y = 0; y < layout->blocks_high; y++) {
            u32 block = order[x + y * layout->page_blocks_wide];
            layout->used_blocks |= 1U << block;
            if (block > last) last = block;
        }
    }
    layout->free_blocks = 0;
    if (!keep_page) layout->free_blocks = 31 - last;
}
