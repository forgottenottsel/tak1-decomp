#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

/* A sprite's GIF packet: pairs of a register value and the register's number. */
typedef struct {
    u64 tag[2];
    u64 clamp;
    u64 clamp_reg;
    u64 tex0;       /* 0x20 */
    u64 tex0_reg;
    u64 tex1;       /* 0x30 */
    u64 tex1_reg;
    u64 miptbp1;    /* 0x40 */
    u64 miptbp1_reg;
    u64 miptbp2;    /* 0x50 */
    u64 miptbp2_reg;
    u8 pad60[0x20];
} Sprite;

#define TEX0_IMAGE 0x1fffffffffULL
#define TEX1_LEVELS 0x1cULL

extern s32 av1_gp_00428b10; /* the sprite pool */
extern u64 av1_fn_0025c348(u32 tbp, u32 tbw, u32 psm, u32 tw_in, u32 th_in, u32 tcc, u32 tfx);
extern void av1_fn_00396fe8(u32 address, u32 width, u32 height, const void *data, u32 format);

#define SPRITES ((Sprite *)PS2_PTR(av1_gp_00428b10))

#define BLOCKS(width) ((u64)(((width) + 63) >> 6))

/* Loads one mip level of a sprite's picture and points the sprite at it. */
void func_0025C428(u16 sprite, s32 level, u32 address, u32 width, u32 height, const void *data, u32 format) {
    u64 bits;
    if (data) av1_fn_00396fe8(address, width, height, data, format);
    if (level == 0) {
        SPRITES[sprite].tex0 &= ~TEX0_IMAGE;
        bits = av1_fn_0025c348(address, width, format, width, height, 1, 0);
        SPRITES[sprite].tex0 |= bits;
    }
    switch (level) {
    case 0:
        break;
    case 1:
        SPRITES[sprite].miptbp1 = (SPRITES[sprite].miptbp1 & ~((u64)0xfffff)) | (u64)address | BLOCKS(width) << 14;
        break;
    case 2:
        SPRITES[sprite].miptbp1 = (SPRITES[sprite].miptbp1 & ~((u64)0xfffff << 20)) | (u64)address << 20 | BLOCKS(width) << 34;
        break;
    case 3:
        SPRITES[sprite].miptbp1 = (SPRITES[sprite].miptbp1 & ~((u64)0xfffff << 40)) | (u64)address << 40 | BLOCKS(width) << 54;
        break;
    case 4:
        SPRITES[sprite].miptbp2 = (SPRITES[sprite].miptbp2 & ~((u64)0xfffff)) | (u64)address | BLOCKS(width) << 14;
        break;
    case 5:
        SPRITES[sprite].miptbp2 = (SPRITES[sprite].miptbp2 & ~((u64)0xfffff << 20)) | (u64)address << 20 | BLOCKS(width) << 34;
        break;
    case 6:
        SPRITES[sprite].miptbp2 = (SPRITES[sprite].miptbp2 & ~((u64)0xfffff << 40)) | (u64)address << 40 | BLOCKS(width) << 54;
        break;
    }
    SPRITES[sprite].tex1 = (SPRITES[sprite].tex1 & ~TEX1_LEVELS) | (s64)level << 2;
}
