#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef void (*Fn_10ea98)(u8 *self, s32 a1);
extern u8 av1_g_004060c0[];
extern u8 av1_g_00408ee8[];
extern void av1_fn_0033f4a0(u8 *self, s32 flags);
extern void av1_fn_00343ab0(u8 *a0, s32 a1);
extern void av1_fn_0021d2b8(void *a0);

void func_0010EA98(u8 *self, s32 flags) {
    u8 *p;
    *(u8 **)self = av1_g_004060c0;
    av1_fn_0033f4a0(self + 0xdf0, 2);
    av1_fn_0033f4a0(self + 0xc40, 2);
    av1_fn_0033f4a0(self + 0xa90, 2);
#if defined(__mips__)
    if (self + 0x580 != NULL) {
#else
    if (self != NULL) {
#endif
        p = self + 0xa90;
        while (self + 0x580 != p) {
            const u8 *vt;
            p -= 0x1b0;
            vt = (const u8 *)PS2_PTR(*(s32 *)(p + 0x1a0));
            (*(const Fn_10ea98 *)(vt + 0xc))(p + *(const s16 *)(vt + 8), 0);
        }
    }
    av1_fn_0033f4a0(self + 0x3d0, 2);
    av1_fn_0033f4a0(self + 0x220, 2);
    av1_fn_00343ab0(self + 0x20, 2);
    *(u8 **)self = av1_g_00408ee8;
    if (flags & 1) {
        av1_fn_0021d2b8(self);
    }
}
