#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

static inline f32 my_fabs(f32 x) {
    return (x < 0.0f) ? -x : x;
}

typedef struct {
    u8 pad0[0x10];
    s16 adj;
    u16 pad1;
    s32 fn;
} Vtbl_002D2558;

typedef struct {
    s32 vtbl; /* Vtbl_002D2558 * */
} Obj_002D2558;

s32 func_002D2558(Obj_002D2558 *a0, f32 *a1, s32 a2, f32 f12, f32 f13) {
    f32 v0, v1;
    s32 i;

    if (PS2_CALLFN(s32, (u8 *, f32 *, f32), ((Vtbl_002D2558 *)PS2_PTR(a0->vtbl))->fn)((u8 *)a0 + ((Vtbl_002D2558 *)PS2_PTR(a0->vtbl))->adj, &v0, *a1 - f12) == 0) {
        return 0;
    }
    for (i = 0; i < a2; i++) {
        f32 tol;
        f32 cur;
        if (PS2_CALLFN(s32, (u8 *, f32 *, f32), ((Vtbl_002D2558 *)PS2_PTR(a0->vtbl))->fn)((u8 *)a0 + ((Vtbl_002D2558 *)PS2_PTR(a0->vtbl))->adj, &v1, *a1) == 0) {
            return 0;
        }
        tol = my_fabs(f12 * v1) * 1.0e-9f;
        if (v1 - tol <= v0 && v0 <= v1 + tol) {
            return 0;
        }
        f12 = f12 * (v1 / (v0 - v1));
        cur = *a1 + f12;
        *a1 = cur;
        if (my_fabs(cur) > 1.0f) {
            if (my_fabs(f12 / cur) < f13) {
                return 1;
            }
        } else {
            if (my_fabs(f12) < f13) {
                return 1;
            }
        }
        v0 = v1;
    }
    return 0;
}
