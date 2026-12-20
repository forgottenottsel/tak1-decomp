#include "ps2_types.h"

extern s32 av1_s9w2s1_fn_0038b350(void);
extern u32 av1_s9w2s1_fn_0038fa40(u32 val);
extern void *av1_s9w2s1_fn_0021ca78(s32, s32, s32);
extern void av1_s9w2s1_fn_0035da78(s32);
extern void av1_s9w2s1_fn_0035fec8(void);
extern void av1_s9w2s1_fn_00360028(s32, void *, s32);
extern void av1_s9w2s1_fn_00360408(s32);
extern void av1_s9w2s1_fn_00380e38(void *dst, s32 val, u32 len);
extern void av1_s9w2s1_fn_0038b2f0(s32, s32);

void *av1_s9w2s1_00368ba8(f32 fparg0) {
    u8 *p;

    p = (u8 *)av1_s9w2s1_fn_0021ca78(0x3C, 0x40, 0);
    if (p == NULL) {
        return NULL;
    }

    av1_s9w2s1_fn_00380e38(p, 0, 0x3CU);
    *(void **)(p + 0x00) = av1_s9w2s1_fn_0021ca78(0x17D268, 0x40, 0);
    *(s32 *)(p + 0x04) = 0x17D268;
    *(void **)(p + 0x08) = av1_s9w2s1_fn_0021ca78(0x151800, 0x40, 0);
    *(void **)(p + 0x0C) = av1_s9w2s1_fn_0021ca78(0x3F600, 0x40, 0);
    *(void **)(p + 0x10) = av1_s9w2s1_fn_0021ca78(0x30000, 0x40, 0);
    *(s32 *)(p + 0x14) = 0x30000;
    *(void **)(p + 0x18) = av1_s9w2s1_fn_0021ca78(0xC000, 0x40, 0);
    *(s32 *)(p + 0x1C) = 0xC000;
    *(u32 *)(p + 0x20) = av1_s9w2s1_fn_0038fa40(0x6000U);
    *(s32 *)(p + 0x24) = 0x6000;
    *(void **)(p + 0x28) = av1_s9w2s1_fn_0021ca78(0x800, 0x40, 0);
    *(u32 *)(p + 0x2C) = av1_s9w2s1_fn_0038fa40(0x800U);
    *(void **)(p + 0x30) = av1_s9w2s1_fn_0021ca78(0x7800, 0x40, 0);
    *(s32 *)(p + 0x34) = 0x6000;
    av1_s9w2s1_fn_0038b2f0(av1_s9w2s1_fn_0038b350(), 0xA);
    av1_s9w2s1_fn_00360028(9, *(void **)(p + 0x30), 0x7800);
    av1_s9w2s1_fn_0035da78(0);
    av1_s9w2s1_fn_00360408(1);
    av1_s9w2s1_fn_00360408(2);
    av1_s9w2s1_fn_0035fec8();
    av1_s9w2s1_fn_0035da78(0);
    *(f32 *)(p + 0x38) = fparg0;
    return p;
}
