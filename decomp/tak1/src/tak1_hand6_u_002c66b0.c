#include "ps2_types.h"
#include "ps2_vu0_mmi.h"
extern s32 av1_fn_002c6ba0(s32 a0, void *a1, void *a2, void *a3);
extern s32 av1_fn_002c6cd8(s32 a0);
extern s32 av1_fn_002c6d20(s32 a0);
extern s32 av1_fn_002c6d98(s32 a0, void *a1, s32 a2);
typedef struct { s16 off; s16 idx; s32 fn; } VE;

s32 func_002C66B0(s32 a0) {
    u8 buf[256];
    s32 k;
    s32 v;
    s32 i;
    s32 n;
     av1_fn_002c6cd8(a0 + 8);
    if (*(s32 *)PS2_PTR(a0 + 8) == 0) return 0;
    i = -1;
    while (av1_fn_002c6d98(a0 + 8, buf, 256) > 0) {
        if (av1_fn_002c6ba0(a0, buf, &k, &v) != 0) {
            VE *e = &((VE *)PS2_PTR(*(s32 *)PS2_PTR(a0 + 0x10)))[5]; s32 o = a0 + e->off; s32 x = PS2_CALLFN(s32, (s32, s32), ((VE *)PS2_PTR(*(s32 *)PS2_PTR(a0 + 0x10)))[3].fn)(a0 + ((VE *)PS2_PTR(*(s32 *)PS2_PTR(a0 + 0x10)))[3].off, k); s32 y = PS2_CALLFN(s32, (s32, s32), ((VE *)PS2_PTR(*(s32 *)PS2_PTR(a0 + 0x10)))[4].fn)(a0 + ((VE *)PS2_PTR(*(s32 *)PS2_PTR(a0 + 0x10)))[4].off, v); i = PS2_CALLFN(s32, (s32, s32, s32), e->fn)(o, x, y);
        } else if (i >= 0) {
            n = *(s32 *)PS2_PTR(a0 + 4); while (n != 0) { if (PS2_CALLFN(s32, (s32, void *, s32), ((VE *)PS2_PTR(*(s32 *)PS2_PTR(n + 8)))[3].fn)(n + ((VE *)PS2_PTR(*(s32 *)PS2_PTR(n + 8)))[3].off, buf, i) != 0) break; n = *(s32 *)PS2_PTR(n + 4); }
        }
    }
    av1_fn_002c6d20(a0 + 8);
    return 1;
}
