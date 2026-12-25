#include "ps2_types.h"

extern u8 av1_fn_00353a88(const u8 *p0);
extern void av1_fn_00353618(u8 *self, u32 a1);
extern void av1_fn_00354110(u8 *a0, u8 *a1);
extern void av1_fn_00354520(u8 *a0, u8 *a1);

s32 func_00354468(u8 *a0, void *a1) {
    u8 *f, *vt, *obj;
    if (*(u32 *)(a0 + 0x48) == 0) return 0;
    f = *(u8 **)(a0 + 0x44); vt = *(u8 **)f;
    obj = (*(u8 *(**)(u8 *, u32, u32, void *))(vt + 0x0c))(
        f + *(s16 *)(vt + 0x08), *(u32 *)a0, *(u32 *)(a0 + 0x48), a1);
    av1_fn_00354520(a0, obj);
    if (obj == 0) return 0;
    if (av1_fn_00353a88(obj)) {
        av1_fn_00354110(a0, obj);
    } else {
        u8 *p = *(u8 **)a0; u8 *vt2 = *(u8 **)(p + 0x20);
        u32 res = (*(u32 (**)(u8 *))(vt2 + 0x4c))(p + *(s16 *)(vt2 + 0x48));
        av1_fn_00353618(obj, res);
    }
    return 1;
}
