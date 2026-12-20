#include "ps2_types.h"

void av1_s9w14s1_0036a058(s32 *arg0, s32 *arg1, s32 *arg2, s32 *arg3, u8 *arg4, s32 arg5) {
    s32 rem;
    s32 t3;
    s32 t4;

    t3 = *(s32 *)(arg4 + 0x48);
    t4 = *(s32 *)(arg4 + 0x4c);
    rem = ((arg5 + t3 - t4) - 0x400) % t3;
    if ((u32)(arg5 - t4) < 0x400U) {
        *arg0 = *(s32 *)(arg4 + 0x44);
        *arg1 = 0;
        *arg2 = *(s32 *)(arg4 + 0x44);
        *arg3 = 0;
        return;
    }
    rem = (rem / 0x400) * 0x400;
    if (rem <= t3 - t4) {
        *arg0 = *(s32 *)(arg4 + 0x44) + t4;
        *arg1 = rem;
        *arg2 = 0;
        *arg3 = 0;
        return;
    }
    *arg0 = *(s32 *)(arg4 + 0x44) + t4;
    *arg1 = *(s32 *)(arg4 + 0x48) - *(s32 *)(arg4 + 0x4c);
    *arg2 = *(s32 *)(arg4 + 0x44);
    *arg3 = rem - (*(s32 *)(arg4 + 0x48) - *(s32 *)(arg4 + 0x4c));
}
