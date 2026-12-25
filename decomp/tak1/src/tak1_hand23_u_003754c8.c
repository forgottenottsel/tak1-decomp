/* Movie library: sends the motion data of one picture to the scratchpad. */
#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct {
    s32 target;      /* 0x000: scratchpad address */
    u8 pad004[4];
    s32 vectors[4];  /* 0x008: address of each block's vectors */
    s32 blocks[69];  /* 0x018: address of each block's data */
    s32 count;       /* 0x12c */
    u8 pad130[0x10];
} Picture;
typedef struct {
    u8 pad000[0x590];
    Picture pictures[2]; /* 0x590 */
    s32 current;         /* 0x810 */
} Decoder;
typedef struct { u64 vectors; u64 pad08; u64 blocks; u64 pad18; } Tags;

extern u8 av1_g_00458400[]; /* the DMA list */
extern s32 av1_fn_00390218(void); /* interrupts off */
extern s32 av1_fn_00390260(void); /* interrupts on */

#define PHYSICAL(address) ((address) & 0x0fffffff)
#define UNCACHED(address) (PHYSICAL(address) | 0x20000000)
#define DMA_REF 0x30000000
#define DMA_REF_ID 3
#define BLOCK_QUADS 0x30
#define SPR_CHCR (*(volatile s32 *)PS2_PTR(0x1000d400))
#define SPR_QWC (*(volatile s32 *)PS2_PTR(0x1000d420))
#define SPR_TADR (*(volatile s32 *)PS2_PTR(0x1000d430))
#define SPR_SADR (*(volatile s32 *)PS2_PTR(0x1000d480))
#define CHAIN_START 0x105

/* Builds the list of copies for the current picture and starts it. The last copy ends the list. */
void func_003754C8(Decoder *decoder) {
    Tags *tag = (Tags *)PS2_PTR(UNCACHED(PS2_ADDR(av1_g_00458400)));
    s32 count = decoder->pictures[decoder->current].count;
    s32 i;

    for (i = 0; i < count; i++) {
        u64 id;
        u64 blocks;

        tag->vectors = ((u64)PHYSICAL(decoder->pictures[decoder->current].vectors[i]) << 32) | DMA_REF | BLOCK_QUADS;
        blocks = (u64)PHYSICAL(decoder->pictures[decoder->current].blocks[i]) << 32;
        id = i == count - 1 ? 0 : DMA_REF_ID;
        tag->blocks = blocks | (id << 28) | BLOCK_QUADS;
        tag++;
    }
    av1_fn_00390218();
    PS2_EE_SYNC();
    SPR_SADR = decoder->pictures[decoder->current].target;
    SPR_TADR = PS2_ADDR(av1_g_00458400);
    SPR_QWC = 0;
    SPR_CHCR = CHAIN_START;
    av1_fn_00390260();
}
