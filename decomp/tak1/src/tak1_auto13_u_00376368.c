#include "ps2_types.h"
#include "ps2_vu0_mmi.h"
#define IPU_CTRL (*(volatile s32 *)PS2_PTR(0x10002010U))
s32 func_00376368(s32 mode)
{
    s32 r = 0;
    switch (mode) {
    case 0:
        while (IPU_CTRL < 0) {
        }
        r = 0;
        break;
    case 1:
        r = (u32)IPU_CTRL >> 31;
        break;
    }
    return r;
}
