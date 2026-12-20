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
u32 func_00373C50(u8 *d, s32 nbits)
{
    if (*(s32 *)(d + 0x818) != 0 || *(s32 *)(d + 0x83c) < nbits) {
        ipu_cmd(d, 0);
    }
    return *(u32 *)(d + 0x838) >> (32 - nbits);
}
