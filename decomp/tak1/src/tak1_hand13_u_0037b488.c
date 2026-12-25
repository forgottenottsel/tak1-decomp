#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

/* GIF tag */
typedef struct {
    u64 loops : 15;
    u64 last : 1;
    u64 pad : 30;
    u64 use_prim : 1;
    u64 prim : 11;
    u64 format : 2;
    u64 reg_count : 4;
    u32 regs_low;
    u32 regs_high;
} GifTag;

typedef struct {
    s32 count;        /* 0x00 */
    u32 limit;        /* 0x04 */
    u8 pad0008[8];
    GifTag tag;       /* 0x10 */
    s32 methods;      /* 0x20 */
    u8 pad0024[12];
    GifTag end_tag;   /* 0x30 */
} Packet;

extern u8 av1_g_0041e100[];
extern u8 av1_g_0041e150[];
extern s32 av1_g_0042c2d8;

static __inline__ void tag_set(GifTag *tag, s32 loops, s32 last, s32 use_prim, s32 prim, s32 format, s32 reg_count, u32 regs) {
    tag->loops = loops;
    tag->last = last;
    tag->use_prim = use_prim;
    tag->prim = prim;
    tag->format = format;
    tag->reg_count = reg_count;
    tag->regs_low = regs;
    tag->regs_high = 0;
}

/* Constructor: an empty packet whose vertices have a texture coordinate, a colour and a position. */
s32 func_0037B488(Packet *self) {
    self->methods = PS2_ADDR(av1_g_0041e100);
    tag_set(&self->tag, 0, 1, 0, 0, 0, 3, 0x512);
    self->methods = PS2_ADDR(av1_g_0041e150);
    self->count = 0;
    tag_set(&self->end_tag, 0, 0, 0, 0, 0, 0, 0);
    self->limit = (u32)(0x400 - av1_g_0042c2d8) >> 1;
    return PS2_ADDR(self);
}
