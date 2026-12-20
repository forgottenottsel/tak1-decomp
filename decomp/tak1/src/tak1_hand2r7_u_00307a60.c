#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_fn_002be098(s32 a0, s32 a1);
extern void av1_fn_003215f0(s32 self);
typedef struct { u8 pad[0x38]; s32 v[8]; } O_307a60;

void func_00307A60(s32 a0, s32 a1) {
    s32 i = av1_fn_002be098(a0, a1);
    s32 v = av1_fn_002be098(a0, a1);
    s32 o = *(s32 *)PS2_PTR(*(s32 *)PS2_PTR(a0 + 0xc8) + 0x5f0);
    if (o != 0) {
        ((O_307a60 *)PS2_PTR(o))->v[i] = v;
        av1_fn_003215f0(o);
    }
}
