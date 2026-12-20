#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_fn_00193b18(void *a0, const char *a1, s32 a2);
extern void av1_fn_001912f8(void *a0);

/* Resolve the name at +0x30 of the (optionally indirect) +0x78 object once and cache it at +0x4a0. */
void func_00191A98(u8 *self)
{
    if (*(s32 *)(self + 0x4a0) == 0) {
        u8 *d = (u8 *)PS2_PTR(*(s32 *)(self + 0xa4));
        char *o;
        char *n;

        if (*(u16 *)(d + 2) & 4) {
            o = (char *)PS2_PTR(*(s32 *)PS2_PTR(*(s32 *)(d + 0x78)));
            n = o + 0x30;
            if (n != 0 && o[0x30] != 0) {
                *(s32 *)(self + 0x4a0) = av1_fn_00193b18(self, n, 0);
            }
        } else {
            o = (char *)PS2_PTR(*(s32 *)(d + 0x78));
            n = o + 0x30;
            if (n != 0 && o[0x30] != 0) {
                *(s32 *)(self + 0x4a0) = av1_fn_00193b18(self, n, 0);
            }
        }
    }
    if (*(s32 *)(self + 0x4a0) != 0) {
        av1_fn_001912f8(self);
    }
}
