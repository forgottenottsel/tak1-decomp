#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef void (*Mfp1Fn_334ff8)(u8 *self, s32 a1);
typedef struct {
    s16 delta;
    u16 flag;
    Mfp1Fn_334ff8 fn;
} Mfp_334ff8;

void func_00334FF8(u8 *a0, Mfp_334ff8 mfp, s32 a2) {
    if (a0 != NULL && mfp.flag != 0U) {
        mfp.fn(a0 + mfp.delta, a2);
    }
}
