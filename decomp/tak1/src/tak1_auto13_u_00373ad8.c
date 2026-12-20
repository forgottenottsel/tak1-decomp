#include "ps2_types.h"
#include "ps2_vu0_mmi.h"
extern s32 av1_fn_0036fa70(s32 a0);
extern s64 av1_fn_00373a28(void *d);
extern s32 av1_g_003e98c0[];
#define IPU_CMD32 (*(volatile u32 *)PS2_PTR(0x10002000U))
#define IPU_CTRL (*(volatile u32 *)PS2_PTR(0x10002010U))
static __inline__ void ipu_wait(u8 *d)
{
    s32 n = 0;
    while ((IPU_CTRL & 0x80004000U) == 0x80000000U) {
        if (n++ > 5000) {
            av1_fn_0036fa70(*(s32 *)(d + 0x858));
            n = 0;
        }
    }
}
static __inline__ void ipu_cmd(u8 *d, u32 cmd)
{
    u32 v;
    ipu_wait(d);
    v = cmd | 0x40000000U;
    IPU_CMD32 = v;
    *(s32 *)(d + 0x818) = av1_g_003e98c0[v >> 28];
    *(s32 *)(d + 0x838) = (s32)av1_fn_00373a28(d);
    *(s32 *)(d + 0x83c) = 32;
}
#define IPU_CMD64 (*(volatile s64 *)PS2_PTR(0x10002000U))
#define IPU_BP (*(volatile u32 *)PS2_PTR(0x10002020U))
#define IPU_TOP64 (*(s64 *)PS2_PTR(0x10002030U))
s16 func_00373AD8(u8 *d, s32 mode)
{
    s32 n = 0;
    s32 v;
    s64 x;
    s64 top;
    u32 bp;
    ipu_wait(d);
    v = (mode << 26) | 0x30000000;
    IPU_CMD32 = v;
    *(s32 *)(d + 0x818) = av1_g_003e98c0[v >> 28];
    while ((x = IPU_CMD64) < 0) {
        if (n++ > 5000) {
            av1_fn_0036fa70(*(s32 *)(d + 0x858));
            n = 0;
        }
    }
    bp = IPU_BP;
    top = IPU_TOP64;
    *(s32 *)(d + 0x838) = (s32)top;
    if (top < 0) {
        *(s32 *)(d + 0x83c) = -(bp & 0x1f) & 0x1f;
    } else {
        *(s32 *)(d + 0x83c) = 32;
    }
    *(s32 *)(d + 0x11c) = (s32)x == 0;
    return (s16)x;
}
