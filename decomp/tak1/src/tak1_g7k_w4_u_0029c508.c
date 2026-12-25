#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern u8 *func_0029b5c0(void);
extern s32 func_0029c9d0(s32 a1, ps2_u128 a2, ps2_u128 a3, u8 *obj);
extern s32 func_002a8610(s32 a0, u8 *pos, s32 a2, s32 a3, s32 t0, s32 t1, s32 t2, s32 t3, s32 sp0);
extern void func_0029cf48(u8 *obj);

s32 func_0029C508(s32 a0, s32 a1, ps2_u128 a2, ps2_u128 a3, f32 f12) {
    u8 *obj = func_0029b5c0();
    if (obj != 0) {
        if (func_0029c9d0(a1, a2, a3, obj) != 0) {
            s32 h = func_002a8610(a0, obj + 0x10, 0, 0, 0, 0, 0, 0, -1);
            *(s32 *)(obj + 0x48) = h;
            if (h != 0) {
                *(s32 *)(obj + 0x8) = a1;
                *(s16 *)(obj + 0x44) = 2;
                *(f32 *)(obj + 0xc) = f12;
                return *(s32 *)obj;
            }
        }
        func_0029cf48(obj);
    }
    return 0;
}
