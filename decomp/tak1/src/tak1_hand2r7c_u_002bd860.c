#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct {
    u8 pad0[0x38];
    s32 f38;
} Sub_2bd860;

typedef struct Obj_2bd860 {
    u8 pad0[8];
    s8 sp0;
    u8 pad9[0x13];
    s32 sub; /* Sub_2bd860 * */
    u8 pad20[0x10];
    s32 arr30; /* u32 * */
    s32 arr34; /* u8 * */
} Obj_2bd860;

typedef struct {
    u8 pad0[0xf0];
    s32 objs[4]; /* struct Obj_2bd860 * */
} Ctx_2bd860;

s32 func_002BD860(u8 *ctx_p, s32 idx, u8 **pc_p) {
    Ctx_2bd860 *ctx = (Ctx_2bd860 *)ctx_p;
    Obj_2bd860 *obj = (struct Obj_2bd860 *)PS2_PTR(ctx->objs[idx]);
    u32 **pc = (u32 **)pc_p;
    u8 rt, lt;
    f32 *rhs, *lhs;
    if (obj != NULL && ((Sub_2bd860 *)PS2_PTR(obj->sub))->f38 != 0) {
        (*pc)++;
    }
    {
        u8 *tp = &((u8 *)PS2_PTR(obj->arr34))[obj->sp0];
        rt = tp[0];
        lt = tp[-1];
    }
    rhs = (f32 *)&((u32 *)PS2_PTR(obj->arr30))[obj->sp0];
    lhs = (f32 *)&((u32 *)PS2_PTR(obj->arr30))[--obj->sp0];
    if (rt == lt && rt == 1) {
        if (*(s32 *)rhs > *(s32 *)lhs) {
            *(s32 *)lhs = *(s32 *)rhs;
        }
        ((u8 *)PS2_PTR(obj->arr34))[obj->sp0] = rt;
    } else {
        if (rt != lt) {
            if (rt == 1) *rhs = (f32)*(s32 *)rhs;
            else *lhs = (f32)*(s32 *)lhs;
        }
        if (*rhs > *lhs) {
            *lhs = *rhs;
        }
        ((u8 *)PS2_PTR(obj->arr34))[obj->sp0] = 2;
    }
    return 0;
}
