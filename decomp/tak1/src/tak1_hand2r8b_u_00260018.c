#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern void *av1_fn_002d2be0(void);
extern void *av1_fn_002d2fc8(void *a0, void *a1, s32 a2);
extern s32 av1_fn_00266730(void *a0, void *a1, void *a2);

s32 func_00260018(void *a0, void *a1, u8 *a2) {
    void *m;
    void *x;
    void *y;
    (void)a0;
    m = av1_fn_002d2be0();
    if (m == 0) {
        return 0;
    }
    x = av1_fn_002d2fc8(m, a2 + 0x20, -1);
    y = av1_fn_002d2fc8(m, a2 + 0x40, -1);
    if (x == 0 || y == 0) {
        return 0;
    }
    return av1_fn_00266730(a1, x, y);
}
