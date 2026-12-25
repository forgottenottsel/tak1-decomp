#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_fn_0021d158(s32 size);
extern s32 av1_fn_0021d2b8(s32 p);
extern s32 av1_fn_00285460(s32 a0, s32 a1, s32 a2, s32 a3);
extern s32 av1_fn_00290898(s32 a0, s32 a1, s32 a2, s32 a3, s32 t0);
extern s32 av1_fn_002ae3e8(s32 a0, s32 a1, s32 a2);

#define W_297620(p, o) (*(s32 *)PS2_PTR((p) + (o)))

s32 func_00297620(s32 a0, s32 a1, s32 a2) {
    s32 self = a0;
    s32 obj = a1;
    s32 val;
    s32 m;
    s32 stride;
    s32 i;

    if (W_297620(self, 4) >= W_297620(self, 8)) {
        return 0;
    }
    val = a2;
    stride = 0xb0;
    obj = av1_fn_00290898(av1_fn_0021d158(0x50), obj, W_297620(self, 0), 0, 0);
    m = av1_fn_0021d158(0x40);
    if (av1_fn_00285460(obj, W_297620(self, 0xc) + W_297620(self, 4) * stride, m, 1) == 0) {
        av1_fn_0021d2b8(m);
        if (obj != 0) {
            s32 vt = W_297620(obj, 0);
            PS2_CALLFN(void, (s32, s32), W_297620(vt, 0xc))(obj + *(s16 *)PS2_PTR(vt + 8), 3);
        }
        return 0;
    }
    i = W_297620(self, 4);
    {
        s32 base = W_297620(self, 0xc);
        s32 off = i * stride;
        W_297620(m, 0x18) = val;
        av1_fn_002ae3e8(base + off, 0, 0);
    }
    W_297620(self, 4)++;
    return 1;
}
