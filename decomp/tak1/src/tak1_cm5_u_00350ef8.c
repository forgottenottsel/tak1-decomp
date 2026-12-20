#include "ps2_types.h"
#include "ps2_vu0_mmi.h"
 extern s32 av1_fn_00331600(s32 n);
typedef struct { u8 v; } B1;
static __inline__ s32 nz(s32 v) { return v != 0; }
static __inline__ u8 has(s32 a0) {
    B1 r;
    r.v = 0;
    if (*(s32 *)PS2_PTR(a0 + 0x70) != 0) r.v = nz(*(s32 *)PS2_PTR(a0 + 0x74));
    return r.v;
}

s32 func_00350EF8(s32 a0, u32 a1) {
    s32 o = a0 + 0x30;
    s32 vt = *(s32 *)PS2_PTR(a0 + 0x34);
    if (PS2_CALLFN(s32, (s32), *(s32 *)PS2_PTR(vt + 0x2c))(o + *(s16 *)PS2_PTR(vt + 0x28)) == 0) return 0;
    if (has(a0)) {
        if (*(u32 *)PS2_PTR(a0 + 0x78) + *(s32 *)PS2_PTR(a0 + 0x74) * 2 < a1) {
            *(u32 *)PS2_PTR(a0 + 0x78) = a1 + av1_fn_00331600(*(s32 *)PS2_PTR(a0 + 0x74));
            return 0;
        }
    }
    return a1 >= *(u32 *)PS2_PTR(a0 + 0x78);
}
