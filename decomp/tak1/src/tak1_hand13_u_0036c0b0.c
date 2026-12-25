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
    u64 first_reg : 4;
    u64 other_regs : 60;
} GifTag;

typedef struct { u64 value; u64 address; } GsRegister;

typedef struct {
    u32 vif[4];
    union { ps2_u128 all; GifTag bits; } tag;
    GsRegister buffer;     /* BITBLTBUF */
    GsRegister position;   /* TRXPOS */
    GsRegister size;       /* TRXREG */
    GsRegister finish;     /* FINISH */
    GsRegister direction;  /* TRXDIR */
} StoreImage;

/* Fills in the packet that starts a transfer from GS memory to main memory. Returns its length in quadwords. */
s32 func_0036C0B0(StoreImage *packet, s16 base, s16 width, s16 format, s16 x, s16 y, s16 w, s16 h) {
    packet->vif[0] = 0;
    packet->vif[1] = 0x06008000; /* MSKPATH3 */
    packet->vif[2] = 0x13000000; /* FLUSHA */
    packet->vif[3] = 0x50000006; /* DIRECT, 6 quadwords */
    packet->tag.all = PS2_U128_ZERO;
    packet->tag.bits.loops = 5;
    packet->tag.bits.last = 1;
    packet->tag.bits.reg_count = 1;
    packet->tag.bits.first_reg = 0xe;
    packet->buffer.value = (s64)base | (s64)width << 16 | (s64)format << 24;
    packet->buffer.address = 0x50;
    packet->position.value = (s64)x | (s64)y << 16;
    packet->position.address = 0x51;
    packet->size.value = (s64)w | (s64)h << 32;
    packet->size.address = 0x52;
    packet->finish.value = 0;
    packet->finish.address = 0x61;
    packet->direction.value = 1;
    packet->direction.address = 0x53;
    PS2_EE_SYNC();
    return 7;
}
