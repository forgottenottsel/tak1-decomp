#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_fn_0036a870(s32 a0, s32 a1);
extern s32 av1_fn_0021ca78(s32 a0, s32 a1, s32 a2);
extern void av1_fn_0036c0b0(void *a0, s16 a1, s32 a2, s32 a3, s32 t0, s32 t1, s32 t2, s16 t3);
extern void av1_fn_0036c1f0(void *a0, s32 a1);
extern void av1_fn_0038b6e0(s32 a0);

void av1_mm2_0024f588(s32 a0, s32 a1, s32 *a2) {
    u8 buf[0x70];
    s32 ptr = av1_fn_0021ca78(a1 << 7, 0x10, 0);
    *a2 = ptr;
    while (a1 > 0) {
        s32 chunk;
        PS2_MMI_PMINW_NV(chunk, 0x800, a1);
        a1 -= chunk;
        av1_fn_0036c0b0(buf, (s16)a0, 1, 2, 0, 0, 0x40, (s16)chunk);
        av1_fn_0038b6e0(0);
        av1_fn_0036c1f0(buf, ptr);
        av1_fn_0036a870(0, 0);
        ptr += chunk << 7;
        a0 += (s32)((u32)(chunk << 7) >> 8);
    }
}
