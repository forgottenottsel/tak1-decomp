#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

#define UNIT_CONTROL (*(volatile s32 *)PS2_PTR(0x10002010))
#define UNIT_BUSY(control) ((control) < 0)
#define DMA_CONTROL (*(volatile u32 *)PS2_PTR(0x1000b000))
#define DMA_ADDRESS (*(volatile u32 *)PS2_PTR(0x1000b010))
#define DMA_COUNT (*(volatile u32 *)PS2_PTR(0x1000b020))
#define DMA_START 0x100
#define READ_BLOCKS 0x70000000
#define BLOCK_UNITS 64 /* of 16 bytes, for one block of pixels */

typedef struct {
    u8 pad000[0x858];
    s32 stream; /* 0x858 */
} Decoder;

extern s32 av1_fn_00390218(void); /* interrupts off */
extern s32 av1_fn_00390260(void); /* and on */
extern void av1_fn_00373950(void *decoder, s32 command);
extern s32 av1_fn_0036fa20(void *stream, void *event);

/* Has the image unit decode some blocks into memory and waits for it. */
void func_00375690(Decoder *decoder, u32 to, s32 blocks) {
    s32 event[8];
    s32 units = blocks * BLOCK_UNITS;

    while (UNIT_BUSY(UNIT_CONTROL)) {
    }
    av1_fn_00390218();
    DMA_ADDRESS = to & 0x0fffffff;
    DMA_COUNT = (u32)units;
    DMA_CONTROL = DMA_START;
    av1_fn_00390260();
    av1_fn_00373950(decoder, blocks | READ_BLOCKS);
    event[0] = 4;
    av1_fn_0036fa20(PS2_PTR(decoder->stream), event);
    while ((DMA_CONTROL >> 8) & 1) {
    }
    while (UNIT_BUSY(UNIT_CONTROL)) {
    }
}
