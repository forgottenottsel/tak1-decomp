#include "ps2_types.h"

extern u8 av1_s9w15s1_g_003e9620[];
extern u8 av1_s9w15s1_g_003e9660[];
extern void av1_s9w15s1_fn_0036c880(u8 *dst, s32 len);
extern s32 av1_s9w15s1_fn_0036c998(u8 *a0);

#ifdef __mips__
#define REG_DMAC_CTRL (*(volatile u32 *)0x1000e000)
#define REG_DMAC_STAT (*(volatile u32 *)0x1000e010)
#define REG_DMAC_STAT_NV (*(u32 *)0x1000e010)
#else
static volatile u32 av1_s9w15s1_dummy_ctrl = 0;
static volatile u32 av1_s9w15s1_dummy_stat = 0;
#define REG_DMAC_CTRL av1_s9w15s1_dummy_ctrl
#define REG_DMAC_STAT av1_s9w15s1_dummy_stat
#define REG_DMAC_STAT_NV av1_s9w15s1_dummy_stat
#endif

u32 av1_s9w15s1_0036c8b8(u32 a0) {
    u32 s1;
    s32 i;
    u8 buf[20];
    u32 stat;

    s1 = REG_DMAC_CTRL & 1;
    for (i = 0; i < 10; i++) {
        if (((s32 *)av1_s9w15s1_g_003e9660)[i] != 0) {
            u8 *p = ((u8 **)av1_s9w15s1_g_003e9620)[i];
            *(volatile u32 *)(p + 0x80) = 0;
            *(volatile u32 *)(p + 0x00) = 0;
            *(volatile u32 *)(p + 0x30) = 0;
            *(volatile u32 *)(p + 0x10) = 0;
            *(volatile u32 *)(p + 0x50) = 0;
            *(volatile u32 *)(p + 0x40) = 0;
        }
    }
    REG_DMAC_STAT = 0xff1f;
    stat = REG_DMAC_STAT;
    REG_DMAC_STAT_NV = stat & 0xff1f0000;
    av1_s9w15s1_fn_0036c880(buf, 0x14);
    av1_s9w15s1_fn_0036c998(buf);
    if (a0 == 1) {
        REG_DMAC_CTRL |= 1;
    }
    return s1;
}
