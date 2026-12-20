#include "ps2_types.h"
#include "ps2_vu0_mmi.h"
extern s32 av1_fn_0036fa70(s32 a0);
#define IPU_CMD (*(volatile s64 *)PS2_PTR(0x10002000U))
#define IPU_CTRL (*(volatile u32 *)PS2_PTR(0x10002010U))
s64 func_00373A28(u8 *d)
{
    s32 n = 0;
    s64 v;
    while ((v = IPU_CMD) < 0 && (IPU_CTRL & 0x4000) == 0) {
        if (n++ > 5000) {
            av1_fn_0036fa70(*(s32 *)(d + 0x858));
            n = 0;
        }
    }
    return v;
}
