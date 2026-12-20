#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef void (*Fn_20d508)(u8 *self, s32 a1);
extern void av1_fn_0011c698(u8 *a0, u32 a1);
extern void av1_fn_0011a5c8(u8 *a0, s32 a1);
extern void av1_fn_0033f4a0(u8 *self, s32 flags);
extern void av1_fn_0010fc18(u8 *a0, s32 a1);
extern void av1_fn_00345bc0(u8 *a0, s32 a1);

void func_0020D508(u8 *self, s32 flags) {
    u8 *p;
    u8 *m = self + 0x1d0;
    av1_fn_0011c698(self + 0x1f820, 2);
    av1_fn_0011a5c8(self + 0x4590, 2);
#if defined(__mips__)
    if (self + 0x380 != NULL) {
#else
    if (self != NULL) {
#endif
        p = self + 0x4580;
        while (self + 0x380 != p) {
            const u8 *vt;
            p -= 0x580;
            vt = (const u8 *)PS2_PTR(*(s32 *)(p + 0x1a0));
            (*(const Fn_20d508 *)(vt + 0xc))(p + *(const s16 *)(vt + 8), 0);
        }
    }
    av1_fn_0033f4a0(m, 2);
    av1_fn_0010fc18(self + 0x10, 2);
    av1_fn_00345bc0(self, flags);
}
