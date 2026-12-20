#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef void (*Fn_20d728)(u8 *self, s32 a1);
extern void av1_fn_0033f4a0(u8 *self, s32 flags);
extern void av1_fn_0033b730(u8 *self, s32 flags);
extern void av1_fn_00343ab0(u8 *a0, s32 a1);

void func_0020D728(u8 *self, s32 flags) {
    u8 *m = self + 0x21bc0;
    u8 *p;
#if defined(__mips__)
    if (m + 0x1b0 != NULL) {
#else
    if (m != NULL) {
#endif
        p = m + 0x43b0;
        while (m + 0x1b0 != p) {
            const u8 *vt;
            p -= 0x580;
            vt = (const u8 *)PS2_PTR(*(s32 *)(p + 0x1a0));
            (*(const Fn_20d728 *)(vt + 0xc))(p + *(const s16 *)(vt + 8), 0);
        }
    }
    av1_fn_0033f4a0(m, 2);
    av1_fn_0033b730(self + 0x16880, 2);
    av1_fn_0033b730(self + 0xb540, 2);
    av1_fn_00343ab0(self + 0xb340, 2);
    av1_fn_0033b730(self, flags);
}
