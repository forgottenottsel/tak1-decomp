#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern void *av1_fn_00287410(void *a0);
extern void *av1_fn_0021d158(s32 a0);
extern u8 *av1_fn_002866f8(void *p0);
extern u8 *av1_fn_002867a0(void *a0, s32 a1, s32 a2);
extern void av1_fn_002873f0(void *a0, void *a1);

void *func_00286FA8(void *self, s32 a1, s32 a2) {
    u8 *p;
    void *r = av1_fn_00287410(self);
    if (r != 0) {
        return r;
    }
    if (a1 != 0) {
        p = av1_fn_002866f8(av1_fn_0021d158(0x1c));
        *(s32 *)(p + 0x0) = a1;
        *(s32 *)(p + 0x8) = a2;
        p[4] = 0;
        *(s32 *)(p + 0xc) = 0;
    } else {
        p = av1_fn_002867a0(self, 0, 0);
    }
    if (p != 0) {
        av1_fn_002873f0(p, self);
        return p;
    }
    return 0;
}
