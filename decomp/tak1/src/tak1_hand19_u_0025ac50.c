#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct {
    s32 format;
    u8 pad04[8];
    s32 pixels;
    s16 width;
    s16 height;
    s16 blocks;
    u8 pad16[6];
    s32 palette;
    s16 palette_width;
    s16 palette_height;
    s16 palette_base;
    s16 start;
    char name[1];
} Image;

typedef struct {
    u8 pad00[0x70];
    s32 image; /* Image */
    u8 pad74[0xc];
} Slot;

extern s32 av1_gp_00428b10; /* the texture slots */
extern s32 av1_fn_00254838(void);
extern s32 av1_fn_00254848(void);
extern void av1_fn_00254878(s32 id);
extern s32 av1_fn_0025c1b8(s32 format);
extern void av1_fn_0025c428(s32 id, s32 address, s32 blocks, s32 width, s32 height, s32 pixels, s32 mode);
extern void av1_fn_0025c6c8(s32 id, s32 base, s32 width, s32 height, s32 palette);
extern s32 av1_fn_003854b0(const char *a, s32 b);

#define MEMORY_BLOCKS 0x4000
#define HAS_PALETTE(format) (((format) & 0x38) == 0x08 || ((format) & 0x38) == 0x28)

/* Room the palette takes in video memory. */
static __inline__ s32 palette_blocks(const Image *image) {
    s32 blocks;
#if !defined(__mips__)
    blocks = 0; /* the game leaves it unset for other sizes */
#endif
    switch (image->palette_width * image->palette_height) {
    case 16: blocks = 1; break;
    case 128: blocks = 2; break;
    case 256: blocks = 4; break;
    }
    return blocks;
}

/* Uploads an image to video memory for a texture slot; 0 if it does not fit. */
s32 func_0025AC50(u16 id, s32 address, Image *image) {
    s32 mode;
    ((Slot *)PS2_PTR(av1_gp_00428b10))[id].image = PS2_ADDR(image);
    if (image->blocks + image->start > MEMORY_BLOCKS) return 0;
    if (HAS_PALETTE(image->format) && image->palette_base + palette_blocks(image) > MEMORY_BLOCKS) return 0;
    if (HAS_PALETTE(image->format))
        av1_fn_0025c6c8(id, image->palette_base, image->palette_width, image->palette_height, image->palette);
    mode = av1_fn_0025c1b8(image->format);
    av1_fn_0025c428(id, address, image->blocks, image->width, image->height, image->pixels, mode);
    if (av1_fn_00254848() && av1_fn_003854b0(image->name, av1_fn_00254838())) av1_fn_00254878(id);
    return 1;
}
