#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_fn_00385390(const char *a0, const char *a1, s32 a2);

void *func_002BEE88(u8 *self, const char *name) {
    s32 i;
    u8 *arr = (u8 *)PS2_PTR(*(s32 *)(self + 0xc));
    for (i = 0; i < *(u16 *)(self + 0xa); i++) {
        u8 *e = arr + i * 0x3c;
        if (av1_fn_00385390((const char *)e, name, 0xf) == 0) {
            return e;
        }
    }
    return 0;
}
