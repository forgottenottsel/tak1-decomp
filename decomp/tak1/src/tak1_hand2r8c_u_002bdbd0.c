#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern void av1_fn_002c1858(u8 *a0, f32 f0);

typedef struct {
    u8 pad[0xf0];
    s32 objs[8];
} Ctx_2bdbd0;

s32 func_002BDBD0(u8 *ctx, s32 idx, s32 *pc) {
    u8 *obj = (u8 *)PS2_PTR(((Ctx_2bdbd0 *)ctx)->objs[idx]);
    f32 v;
    if (obj != NULL) {
        u8 sp;
        if (*(s32 *)((u8 *)PS2_PTR(*(s32 *)(obj + 0x1c)) + 0x38) != 0) {
            *pc += 4;
        }
        sp = obj[8];
        obj[8] = (u8)(sp - 1);
        v = *(f32 *)((u8 *)PS2_PTR(*(s32 *)(obj + 0x30)) + (s8)sp * 4);
    } else {
        v = *(f32 *)PS2_PTR(*pc);
        *pc += 4;
    }
    av1_fn_002c1858(ctx + 0x108, v);
    return 0;
}
