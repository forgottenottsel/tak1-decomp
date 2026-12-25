/* Console system library, reconstructed from the retail binary only. */
#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { u64 value; u64 address; } GsRegister;

/* The packet that starts a transfer from video memory to main memory. */
typedef struct {
    u32 vif[4];
    ps2_u128 tag;
    GsRegister buffer;     /* 0x20: its format is in bits 24 to 29 */
    GsRegister position;   /* 0x30 */
    GsRegister size;       /* 0x40: width, and height in the high word */
    GsRegister finish;     /* 0x50 */
    GsRegister direction;  /* 0x60 */
} StoreImage;

/* The channel to the first vector unit, that unit's interface, and the video chip. */
#define CHANNEL_CONTROL (*(volatile u32 *)PS2_PTR(0x10009000))
#define CHANNEL_ADDRESS (*(volatile u32 *)PS2_PTR(0x10009010))
#define CHANNEL_COUNT (*(volatile u32 *)PS2_PTR(0x10009020))
#define GIF_CONTROL (*(volatile u32 *)PS2_PTR(0x10003000))
#define VIF_STATUS (*(volatile u32 *)PS2_PTR(0x10003c00))
#define VIF_RESET (*(volatile u32 *)PS2_PTR(0x10003c10))
#define VIF_QUEUE (*(volatile ps2_u128 *)PS2_PTR(0x10005000))
#define GS_STATUS (*(volatile u64 *)PS2_PTR(0x12001000))
#define GS_DIRECTION (*(volatile u64 *)PS2_PTR(0x12001040))

enum { BUSY = 0x100, FINISHED = 2, FROM_GS = 0x800000, QUEUE_FILLED = 0x1f000000, MOST_WAITS = 0x1000000, PACKET_QUADWORDS = 7 };
#define SCRATCHPAD 0x70000000
#define UNCACHED(at) PS2_PTR(PS2_ADDR(at) | 0x20000000)
#define PHYSICAL(at) ((u32)PS2_ADDR(at) & 0xfffffff)

extern u64 av1_fn_0038b780(void);         /* which events of the video chip interrupt */
extern s32 av1_fn_0038b7a0(u64 masked);   /* sets that and returns what it was */
extern s32 av1_fn_00381fe8(const char *format, ...);
extern const char av1_g_0041d360[];
extern const char av1_g_0041d398[];
extern const char av1_g_0041d3c8[];
extern const char av1_g_0041d408[];
extern u8 av1_g_003e9610[]; /* a quadword that lets the third path run again */
#define RESUME (*(ps2_u128 *)(void *)av1_g_003e9610)

/* Gives the interface back after a transfer that did not end. */
static __inline__ void reset_interface(void) {
    GS_STATUS = 0x100;
    GS_DIRECTION = 0;
    GIF_CONTROL = 1;
    VIF_RESET = 1;
}

/* Copies part of the video memory to main memory as the packet says. Returns 0, or -1 when something takes too long. */
s32 func_0036C1F0(StoreImage *packet, void *to) {
    s32 unwanted = 0, rest = 0, whole = 0, more = 0;
    u32 waited = 0;
    s32 padded = 0;
    s32 width = (s32)(packet->size.value & 0xfff);
    s32 height = (s32)((packet->size.value >> 32) & 0xfff);
    s32 format = (s32)((packet->buffer.value >> 24) & 0x3f);
    s32 masked, bytes, stored, i;

    switch (format) {
    case 0x00: case 0x30: /* 32 bits for each pixel */
        bytes = width * height * 4;
        rest = bytes & 15;
        more = (bytes >> 4) & 7;
        whole = (bytes >> 4) & 0xfffffff8U;
        if (rest == 0) {
            padded = height;
            unwanted = 0;
        } else {
            padded = (height + 3) & 0xfffffffcU;
            stored = width * padded >> 2;
            unwanted = stored - whole - more - 1;
        }
        break;
    case 0x01: case 0x31: /* 24 bits */
        bytes = width * height * 3;
        rest = bytes & 15;
        more = (bytes >> 4) & 7;
        whole = (bytes >> 4) & 0xfffffff8U;
        if (rest == 0) {
            padded = height;
            unwanted = 0;
        } else {
            padded = (height + 15) & 0xfffffff0U;
            stored = width * padded * 3 >> 4;
            unwanted = stored - whole - more - 1;
        }
        break;
    case 0x02: case 0x0a: case 0x32: case 0x3a: /* 16 bits */
        bytes = width * height * 2;
        rest = bytes & 15;
        more = (bytes >> 4) & 7;
        whole = (bytes >> 4) & 0xfffffff8U;
        if (rest == 0) {
            padded = height;
            unwanted = 0;
        } else {
            padded = (height + 7) & 0xfffffff8U;
            stored = width * padded >> 3;
            unwanted = stored - whole - more - 1;
        }
        break;
    case 0x13: case 0x1b: /* 8 bits */
        bytes = width * height;
        rest = bytes & 15;
        more = (bytes >> 4) & 7;
        whole = (bytes >> 4) & 0xfffffff8U;
        if (rest == 0) {
            padded = height;
            unwanted = 0;
        } else {
            padded = (height + 7) & 0xfffffff8U;
            stored = width * padded >> 4;
            unwanted = stored - whole - more - 1;
        }
        break;
    case 0x14: case 0x24: case 0x2c: /* 4 bits */
        bytes = width * height >> 1;
        rest = bytes & 15;
        more = (width * height >> 5) & 7;
        whole = (width * height >> 5) & 0xfffffff8U;
        if (rest == 0) {
            padded = height;
            unwanted = 0;
        } else {
            padded = (height + 7) & 0xfffffff8U;
            stored = width * padded >> 5;
            unwanted = stored - whole - more - 1;
        }
        break;
    }
    if (rest) *(u64 *)UNCACHED(&packet->size.value) = (s64)(s32)(packet->size.value & 0xfff) | (s64)padded << 32;

    while (CHANNEL_CONTROL & BUSY) {
        if (waited++ > MOST_WAITS) {
            av1_fn_00381fe8(av1_g_0041d360);
            return -1;
        }
    }
    masked = av1_fn_0038b7a0(av1_fn_0038b780() | 0x200);
    GS_STATUS = FINISHED;
    CHANNEL_COUNT = PACKET_QUADWORDS;
    if ((PS2_ADDR(packet) & SCRATCHPAD) == SCRATCHPAD) CHANNEL_ADDRESS = PHYSICAL(packet) | 0x80000000U; /* bit 31 stands for the scratchpad */
    else CHANNEL_ADDRESS = PHYSICAL(packet);
    CHANNEL_CONTROL = BUSY | 1;
    while (CHANNEL_CONTROL & BUSY) {
        if (waited++ > MOST_WAITS) {
            av1_fn_00381fe8(av1_g_0041d360);
            return -1;
        }
    }
    while (!(GS_STATUS & FINISHED)) {
        if (waited++ > MOST_WAITS) {
            av1_fn_00381fe8(av1_g_0041d398);
            VIF_QUEUE = RESUME;
            return -1;
        }
    }

    VIF_STATUS = FROM_GS;
    GS_DIRECTION = 1;
    if (whole) {
        CHANNEL_COUNT = (u32)whole;
        if ((PS2_ADDR(to) & SCRATCHPAD) == SCRATCHPAD) CHANNEL_ADDRESS = PHYSICAL(to) | 0x80000000U; /* bit 31 stands for the scratchpad */
        else CHANNEL_ADDRESS = PHYSICAL(to);
        CHANNEL_CONTROL = BUSY;
        while (CHANNEL_CONTROL & BUSY) {
            if (waited++ > MOST_WAITS) {
                av1_fn_00381fe8(av1_g_0041d3c8);
                reset_interface();
                return -1;
            }
        }
    }
    for (i = 0; i < more; i++) {
        while (!(VIF_STATUS & QUEUE_FILLED)) {
            if (waited++ > MOST_WAITS) {
                av1_fn_00381fe8(av1_g_0041d408);
                reset_interface();
                return -1;
            }
        }
        ((ps2_u128 *)to)[whole + i] = VIF_QUEUE;
    }
    if (rest) {
        union { ps2_u128 all; u8 part[16]; } last;
        while (!(VIF_STATUS & QUEUE_FILLED)) {
            if (waited++ > MOST_WAITS) {
                av1_fn_00381fe8(av1_g_0041d408);
                reset_interface();
                return -1;
            }
        }
        last.all = VIF_QUEUE;
        for (i = 0; i < rest; i++) ((u8 *)((ps2_u128 *)to + (whole + more)))[i] = last.part[i];
        for (i = 0; i < unwanted; i++) {
            while (!(VIF_STATUS & QUEUE_FILLED)) {
                if (waited++ > MOST_WAITS) {
                    av1_fn_00381fe8(av1_g_0041d408);
                    reset_interface();
                    return -1;
                }
            }
            last.all = VIF_QUEUE;
        }
    }
    VIF_STATUS = 0;
    GS_DIRECTION = 0;
    av1_fn_0038b7a0(masked);
    GS_STATUS = FINISHED;
    VIF_QUEUE = RESUME;
    return 0;
}
