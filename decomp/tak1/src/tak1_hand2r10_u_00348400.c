#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef void (*Fn_348400)(u8 *self, s32 a1);
extern void av1_fn_0033a8e8(u8 *a0, s32 a1);

void func_00348400(u8 *self, s32 flags) {
    u8 *p;
#if defined(__mips__)
    if (self + 0x7100 != NULL) {
#else
    if (self != NULL) {
#endif
        p = self + 0x8700;
        while (self + 0x7100 != p) {
            const u8 *vt;
            p -= 0x580;
            vt = (const u8 *)PS2_PTR(*(s32 *)(p + 0x1a0));
            (*(const Fn_348400 *)(vt + 0xc))(p + *(const s16 *)(vt + 8), 0);
        }
    }
#if defined(__mips__)
    if (self + 0x6100 != NULL) {
#else
    if (self != NULL) {
#endif
        p = self + 0x7100;
        while (self + 0x6100 != p) {
            const u8 *vt;
            p -= 0x200;
            vt = (const u8 *)PS2_PTR(*(s32 *)(p + 0x1a0));
            (*(const Fn_348400 *)(vt + 0xc))(p + *(const s16 *)(vt + 8), 0);
        }
    }
    av1_fn_0033a8e8(self, flags);
}
