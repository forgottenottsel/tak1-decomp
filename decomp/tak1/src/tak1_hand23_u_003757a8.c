/* Movie library: the end of a picture transfer. */
#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct {
    volatile s32 parts_done; /* 0x00 */
    s32 failed;      /* 0x04 */
    s32 blocks_left; /* 0x08 */
    s32 target;      /* 0x0c: address */
    s32 part_count;  /* 0x10 */
} Transfer;

extern s32 av1_fn_00390218(void); /* interrupts off */
extern s32 av1_fn_00390260(void); /* interrupts on */

#define IPU_COMMAND (*(volatile u32 *)PS2_PTR(0x10002000))
#define FROM_IPU_CHCR (*(volatile s32 *)PS2_PTR(0x1000b000))
#define FROM_IPU_MADR (*(volatile s32 *)PS2_PTR(0x1000b010))
#define FROM_IPU_QWC (*(volatile s32 *)PS2_PTR(0x1000b020))
#define DMA_STATUS (*(volatile s32 *)PS2_PTR(0x1000e010))
#define FROM_IPU_DONE 8
#define DMA_START 0x100
#define CONVERT_COLOURS 0x70000000
#define PART_BLOCKS 1023 /* the most one command converts */
#define BLOCK_BYTES 0x400
#define BLOCK_QUADS 0x40

/* Interrupt handler: a part of the picture has arrived, so ask for the next one. The last part is smaller. */
s32 func_003757A8(s32 channel, Transfer *transfer) {
    (void)channel;
    DMA_STATUS = FROM_IPU_DONE;
    transfer->parts_done++;
    if (FROM_IPU_QWC != 0 || (FROM_IPU_CHCR & DMA_START)) {
        transfer->failed = 1;
        return 0;
    }
    if (transfer->parts_done < transfer->part_count - 1) {
        av1_fn_00390218();
        FROM_IPU_MADR = transfer->target;
        FROM_IPU_QWC = PART_BLOCKS * BLOCK_QUADS;
        FROM_IPU_CHCR = DMA_START;
        av1_fn_00390260();
        IPU_COMMAND = CONVERT_COLOURS | PART_BLOCKS;
        transfer->target = (transfer->target + PART_BLOCKS * BLOCK_BYTES) & 0x0fffffff;
    } else if (transfer->parts_done == transfer->part_count - 1) {
        transfer->blocks_left -= transfer->parts_done * PART_BLOCKS;
        av1_fn_00390218();
        FROM_IPU_MADR = transfer->target;
        FROM_IPU_QWC = transfer->blocks_left * BLOCK_QUADS;
        FROM_IPU_CHCR = DMA_START;
        av1_fn_00390260();
        IPU_COMMAND = CONVERT_COLOURS | transfer->blocks_left;
    }
    PS2_EE_SYNC();
    PS2_EE_EI();
    return 0;
}
