#include "ps2_types.h"
#include "ps2_vu0_mmi.h"
#if !defined(__mips__)
#include <string.h>
#endif

typedef struct {
    u8 pad0[0x38];
    s32 f38;
} Sub_2bbd80;

typedef struct Obj_2bbd80 {
    u8 pad0[8];
    s8 sp0;
    u8 pad9[0x13];
    s32 sub; /* Sub_2bbd80 * */
    u8 pad20[0x10];
    s32 arr30; /* u32 * */
    s32 arr34; /* u8 * */
} Obj_2bbd80;

typedef struct {
    u8 pad0[0xf0];
    s32 objs[4]; /* struct Obj_2bbd80 * */
} Ctx_2bbd80;

s32 func_002BC0C0(u8 *ctx_p, s32 idx, u8 **pc_p) {
    Ctx_2bbd80 *ctx = (Ctx_2bbd80 *)ctx_p;
    Obj_2bbd80 *obj = (struct Obj_2bbd80 *)PS2_PTR(ctx->objs[idx]);
    u32 **pc = (u32 **)pc_p;
    u8 rt, lt;
    f32 *rhs, *lhs;
    if (obj != NULL && ((Sub_2bbd80 *)PS2_PTR(obj->sub))->f38 != 0) {
        (*pc)++;
    }
    {
        u8 *tp = &((u8 *)PS2_PTR(obj->arr34))[obj->sp0];
        rhs = (f32 *)&((u32 *)PS2_PTR(obj->arr30))[obj->sp0];
        lhs = (f32 *)&((u32 *)PS2_PTR(obj->arr30))[obj->sp0 - 1];
        rt = tp[0];
        lt = tp[-1];
    }
    if (rt == 1) {
        *rhs = (f32)*(s32 *)rhs;
    }
    if (lt == 1) {
        *lhs = (f32)(s32)((u32 *)PS2_PTR(obj->arr30))[obj->sp0 - 1];
    }
    obj->sp0--;
    if (*rhs != 0.0f && *lhs != 0.0f) {
        ((u32 *)PS2_PTR(obj->arr30))[obj->sp0] = 1;
    } else {
        ((u32 *)PS2_PTR(obj->arr30))[obj->sp0] = 0;
    }
    ((u8 *)PS2_PTR(obj->arr34))[obj->sp0] = 1;
    return 0;
}
