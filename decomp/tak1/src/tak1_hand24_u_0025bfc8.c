#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

/* TEX0 as a whole and as the image description followed by the colour table description. */
typedef union {
    u64 all;
    struct {
        u64 image : 37;
        u64 clut : 27;
    } part;
} Tex0;

/* A GIF packet of the sprite pool. */
typedef struct {
    u64 tag[4];
    Tex0 tex0;
    u8 pad28[0x58];
} Sprite;

typedef struct {
    u16 sprite;
    u16 width;
    u16 height;
    u16 format;
} Surface;

/* Two drawing surfaces that share one block of video memory. */
typedef struct {
    s32 address;
    Surface front;
    Surface back;
} SurfacePair;

typedef struct {
    u8 pad00[0x64];
    s32 top;       /* 0x64 */
    s32 next_free; /* 0x68 */
} VideoMemory;

extern s32 av1_gp_00428b10; /* the sprite pool */
extern u8 av1_g_003e5700[];
extern u16 av1_fn_0025ab70(void); /* takes a sprite from the pool */
extern u64 av1_fn_0025c348(u32 tbp, u32 tbw, u32 psm, u32 tw, u32 th, u32 tcc, u32 tfx);
extern void av1_fn_0025cc00(u32 sprite, s32 value);
extern void av1_fn_0025cc40(u32 sprite, s32 value);
extern void av1_fn_0025cc80(u32 sprite, s32 value);
extern u32 av1_fn_0025c260(u32 format, u32 width, u32 height); /* size in blocks */

#define VIDEO ((VideoMemory *)(void *)av1_g_003e5700)

static __inline__ Sprite *sprite_at(s32 index) { return (Sprite *)PS2_PTR(index * (s32)sizeof(Sprite) + av1_gp_00428b10); }


/* Sets up the pair at the next free video address and reserves room for the larger of the two. */
void func_0025BFC8(SurfacePair *pair, u16 width0, u16 height0, u16 format0, u16 width1, u16 height1, u16 format1) {
    u32 size;
    u32 other;
    u64 bits;
    pair->front.sprite = av1_fn_0025ab70();
    pair->front.format = format0;
    pair->front.width = width0;
    pair->front.height = height0;
    sprite_at(pair->front.sprite)->tex0.part.image = 0;
    bits = av1_fn_0025c348(VIDEO->next_free, width0, format0, width0, height0, 1, 0);
    sprite_at(pair->front.sprite)->tex0.all |= bits;
    av1_fn_0025cc00(pair->front.sprite, 0);
    av1_fn_0025cc40(pair->front.sprite, 0);
    av1_fn_0025cc80(pair->front.sprite, 1);
    pair->back.sprite = av1_fn_0025ab70();
    pair->back.format = format1;
    pair->back.width = width1;
    pair->back.height = height1;
    sprite_at(pair->back.sprite)->tex0.part.image = 0;
    bits = av1_fn_0025c348(VIDEO->next_free, width1, format1, width1, height1, 1, 0);
    sprite_at(pair->back.sprite)->tex0.all |= bits;
    av1_fn_0025cc00(pair->back.sprite, 0);
    av1_fn_0025cc40(pair->back.sprite, 0);
    av1_fn_0025cc80(pair->back.sprite, 1);
    pair->address = VIDEO->next_free;
    size = av1_fn_0025c260(format0, width0, height0);
    other = av1_fn_0025c260(format1, width1, height1);
    if (size <= other) size = other;
    VIDEO->next_free += size;
    VIDEO->top = VIDEO->next_free;
}
