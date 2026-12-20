#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct {
    u8 pad0[0x38];
    s32 f38;
} Sub_2bd760;

typedef struct Obj_2bd760 {
    u8 pad0[8];
    s8 sp0;
    u8 pad9[0x13];
    Sub_2bd760 *sub;
    u8 pad20[0x10];
    u32 *arr30;
    u8 *arr34;
} Obj_2bd760;

typedef struct {
    u8 pad0[0xf0];
    struct Obj_2bd760 *objs[4];
} Ctx_2bd760;

s32 func_002BD760(u8 *ctx_p, s32 idx, u8 **pc_p) {
    Ctx_2bd760 *ctx = (Ctx_2bd760 *)ctx_p;
    Obj_2bd760 *obj = ctx->objs[idx];
    u32 **pc = (u32 **)pc_p;
    u8 rt, lt;
    f32 *rhs, *lhs;
    if (obj != NULL && obj->sub->f38 != 0) {
        (*pc)++;
    }
    {
        u8 *tp = &obj->arr34[obj->sp0];
        rt = tp[0];
        lt = tp[-1];
    }
    rhs = (f32 *)&obj->arr30[obj->sp0];
    lhs = (f32 *)&obj->arr30[--obj->sp0];
    if (rt == lt && rt == 1) {
        if (*(s32 *)rhs < *(s32 *)lhs) {
            *(s32 *)lhs = *(s32 *)rhs;
        }
        obj->arr34[obj->sp0] = rt;
    } else {
        if (rt != lt) {
            if (rt == 1) *rhs = (f32)*(s32 *)rhs;
            else *lhs = (f32)*(s32 *)lhs;
        }
        if (*rhs < *lhs) {
            *lhs = *rhs;
        }
        obj->arr34[obj->sp0] = 2;
    }
    return 0;
}
