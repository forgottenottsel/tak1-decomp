#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef void (*Fn_3481b8)(u8 *self, s32 a1);
extern void av1_fn_0033f4a0(u8 *self, s32 flags);

void func_003481B8(u8 *self, s32 flags) {
    u8 *p;
#if defined(__mips__)
    if (self + 0x1b0 != NULL) {
#else
    if (self != NULL) {
#endif
        p = self + 0x43b0;
        while (self + 0x1b0 != p) {
            const u8 *vt;
            p -= 0x580;
            vt = (const u8 *)PS2_PTR(*(s32 *)(p + 0x1a0));
            (*(const Fn_3481b8 *)(vt + 0xc))(p + *(const s16 *)(vt + 8), 0);
        }
    }
    av1_fn_0033f4a0(self, flags);
}
