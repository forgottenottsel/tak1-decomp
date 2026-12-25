#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

#define UNIT_COMMAND (*(volatile u32 *)PS2_PTR(0x10002000))
#define UNIT_CONTROL (*(volatile s32 *)PS2_PTR(0x10002010))

#define UNIT_BUSY(control) ((control) < 0)
#define DMA_STATUS (*(volatile u32 *)PS2_PTR(0x1000e010))
#define DMA_CONTROL(channel) (*(volatile u32 *)PS2_PTR(0x1000b000 + (channel)))
#define DMA_ADDRESS(channel) (*(volatile u32 *)PS2_PTR(0x1000b010 + (channel)))
#define DMA_COUNT(channel) (*(volatile u32 *)PS2_PTR(0x1000b020 + (channel)))
#define FROM_UNIT 0
#define TO_UNIT 0x400
#define DMA_START 0x100
#define ADDRESS_BITS 0x0fffffff

typedef struct {
    u8 pad000[0xd8];
    s32 blocks;   /* 0x0d8: address of the decoded blocks */
    u8 pad0dc[0x77c];
    s32 stream; /* 0x858 */
} Decoder;

extern s32 av1_fn_00390218(void); /* interrupts off */
extern s32 av1_fn_00390260(void); /* and on */
extern s32 av1_fn_0036fa20(void *stream, void *event); /* calls back the program */
extern s32 av1_fn_0038b180(s32 channel, s32 (*handler)(s32 channel, void *job, void *at), s32 next, void *job); /* adds a handler */
extern s32 av1_fn_0038b190(s32 channel, s32 handler); /* removes it */
extern s32 av1_fn_0038bf90(s32 channel); /* lets the channel interrupt */
extern s32 av1_fn_0038bf28(s32 channel); /* and no longer */

#define MOST_UNITS 0xffff /* of 16 bytes, in one transfer */
#define PICTURE_BLOCK_UNITS 24
#define FEW_BLOCKS 0x400
#define DMA_TO_UNIT_START 0x101
#define CHANNEL 4

typedef struct {
    s32 from;   /* 0x00: address of the coded blocks */
    s32 pad04[2];
    s32 width;  /* 0x0c: in blocks */
    s32 height; /* 0x10 */
} Picture;

/* What the interrupt handler needs to start the next transfer. */
typedef struct {
    u32 units;
    s32 from;
} Job;

extern s32 av1_fn_00375ad0(s32 channel, void *job, void *at);
extern void av1_fn_00373950(void *decoder, s32 command);
extern void av1_fn_00375690(void *decoder, s32 to, s32 blocks);
extern void av1_fn_00375920(void *decoder, s32 to, s32 blocks);

/* Has the image unit convert the blocks of a picture. */
void func_00375BD8(Decoder *decoder, Picture *picture) {
    s32 event[8];
    Job job;
    s32 blocks = picture->width * picture->height;
    s32 handler;

    event[0] = 2;
    av1_fn_0036fa20(PS2_PTR(decoder->stream), event);
    if (UNIT_CONTROL & 0x4000) UNIT_CONTROL = 0x40000000;
    while (UNIT_BUSY(UNIT_CONTROL)) {
    }
    av1_fn_00373950(decoder, 0);
    while (UNIT_BUSY(UNIT_CONTROL)) {
    }
    job.units = (u32)(blocks * PICTURE_BLOCK_UNITS);
    job.from = picture->from & ADDRESS_BITS;
    if (job.units > MOST_UNITS) {
        handler = av1_fn_0038b180(CHANNEL, av1_fn_00375ad0, 0, &job);
        DMA_STATUS = 1 << CHANNEL;
        av1_fn_0038bf90(CHANNEL);
        av1_fn_00390218();
        DMA_ADDRESS(TO_UNIT) = (u32)job.from;
        DMA_COUNT(TO_UNIT) = MOST_UNITS;
        DMA_CONTROL(TO_UNIT) = DMA_TO_UNIT_START;
        av1_fn_00390260();
        job.from = (job.from + MOST_UNITS * 16) & ADDRESS_BITS;
        job.units -= MOST_UNITS;
        if (blocks < FEW_BLOCKS) av1_fn_00375690(decoder, decoder->blocks, blocks);
        else av1_fn_00375920(decoder, decoder->blocks, blocks);
        av1_fn_0038bf28(CHANNEL);
        av1_fn_0038b190(CHANNEL, handler);
    } else {
        av1_fn_00390218();
        DMA_ADDRESS(TO_UNIT) = (u32)(picture->from & ADDRESS_BITS);
        DMA_COUNT(TO_UNIT) = job.units;
        DMA_CONTROL(TO_UNIT) = DMA_TO_UNIT_START;
        av1_fn_00390260();
        job.units = 0;
        if (blocks < FEW_BLOCKS) av1_fn_00375690(decoder, decoder->blocks, blocks);
        else av1_fn_00375920(decoder, decoder->blocks, blocks);
    }
    event[0] = 3;
    av1_fn_0036fa20(PS2_PTR(decoder->stream), event);
}
