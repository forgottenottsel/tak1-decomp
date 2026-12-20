#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef void (*Fn_342d28)(u8 *self, s32 a1);
extern u8 av1_g_00416470[];
extern void av1_fn_0033f4a0(u8 *self, s32 flags);
extern void av1_fn_003395c0(u8 *a0, s32 a1);

void func_00342D28(u8 *self, s32 flags) {
    u8 *p;
    *(u8 **)(self + 0x10) = av1_g_00416470;
#if defined(__mips__)
    if (self + 0x1d0 != NULL) {
#else
    if (self != NULL) {
#endif
        p = self + 0x11d0;
        while (self + 0x1d0 != p) {
            const u8 *vt;
            p -= 0x200;
            vt = (const u8 *)PS2_PTR(*(s32 *)(p + 0x1a0));
            (*(const Fn_342d28 *)(vt + 0xc))(p + *(const s16 *)(vt + 8), 0);
        }
    }
    av1_fn_0033f4a0(self + 0x20, 2);
    av1_fn_003395c0(self, flags);
}
