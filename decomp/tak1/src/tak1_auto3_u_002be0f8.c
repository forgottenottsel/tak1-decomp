#include "ps2_types.h"
#include "ps2_vu0_mmi.h"
typedef struct {
    u8 pad[0xf0];
    s32 objs[4];
} Av1L3Ctx2be0f8;
f32 func_002BE0F8(Av1L3Ctx2be0f8 *ctx, s32 idx) {
    u8 *obj = (u8 *)PS2_PTR(ctx->objs[idx]);
    s8 sp = (s8)obj[8];
    f32 v;
    u8 *types = (u8 *)PS2_PTR(*(s32 *)(obj + 0x34));
    f32 *vals = (f32 *)PS2_PTR(*(s32 *)(obj + 0x30));
    v = vals[sp];
    if (types[sp] == 1) {
        union {
            f32 f;
            s32 i;
        } u;
        u.f = v;
        v = (f32)u.i;
    }
    obj[8]--;
    return v;
}
