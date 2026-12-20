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
    Sub_2bbd80 *sub;
    u8 pad20[0x10];
    u32 *arr30;
    u8 *arr34;
} Obj_2bbd80;

typedef struct {
    u8 pad0[0xf0];
    struct Obj_2bbd80 *objs[4];
} Ctx_2bbd80;

s32 func_002BBF78(u8 *ctx_p, s32 idx, u8 **pc_p) {
    Ctx_2bbd80 *ctx = (Ctx_2bbd80 *)ctx_p;
    Obj_2bbd80 *obj = ctx->objs[idx];
    u32 **pc = (u32 **)pc_p;
    s32 *rhs;
    f32 *lhs;
    s32 v;
    if (obj != NULL && obj->sub->f38 != 0) {
        (*pc)++;
    }
    rhs = (s32 *)&obj->arr30[obj->sp0];
    lhs = (f32 *)&obj->arr30[--obj->sp0];
    v = *(s32 *)lhs | *rhs;
#if defined(__mips__)
    *lhs = *(f32 *)&v;
#else
    memcpy(lhs, &v, sizeof(v));
#endif
    return 0;
}
