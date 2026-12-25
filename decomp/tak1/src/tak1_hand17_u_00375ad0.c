/* Movie library, reconstructed from the retail binary only. */
#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

#define DMA_STATUS (*(volatile u32 *)PS2_PTR(0x1000e010))
#define DMA_CONTROL (*(volatile u32 *)PS2_PTR(0x1000b400))
#define DMA_ADDRESS (*(volatile u32 *)PS2_PTR(0x1000b410))
#define DMA_COUNT (*(volatile u32 *)PS2_PTR(0x1000b420))
#define DMA_TO_UNIT_START 0x101
#define ADDRESS_BITS 0x0fffffff
#define MOST_UNITS 0xffff /* of 16 bytes, in one transfer */
#define CHANNEL 4

/* What is left to transfer. */
typedef struct {
    u32 units;
    s32 from;
} Job;

extern s32 av1_fn_00390218(void); /* interrupts off */
extern s32 av1_fn_00390260(void); /* and on */

/* Interrupt handler: a transfer to the image unit is done, so start the next one. Returns 1 when none is left. */
s32 func_00375AD0(s32 channel, Job *job) {
    (void)channel;
    DMA_STATUS = 1 << CHANNEL;
    if (job->units == 0) return 1;
    if (job->units > MOST_UNITS) {
        av1_fn_00390218();
        DMA_ADDRESS = (u32)job->from;
        DMA_COUNT = MOST_UNITS;
        DMA_CONTROL = DMA_TO_UNIT_START;
        av1_fn_00390260();
        job->from = (job->from + MOST_UNITS * 16) & ADDRESS_BITS;
        job->units -= MOST_UNITS;
    } else {
        av1_fn_00390218();
        DMA_ADDRESS = (u32)job->from;
        DMA_COUNT = job->units;
        DMA_CONTROL = DMA_TO_UNIT_START;
        av1_fn_00390260();
        job->units = 0;
    }
    return 0;
}
