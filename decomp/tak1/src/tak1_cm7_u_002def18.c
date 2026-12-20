#include "ps2_types.h"
#include "ps2_vu0_mmi.h"
typedef struct { u8 v; } B1;
extern s32 av1_fn_002dee40(s32 a0, s32 a1);
extern void av1_fn_002df488(s32 a0, s32 a1, s32 a2);
static __inline__ s32 z(u32 v) { return v == 0; }
static __inline__ u8 gone(s32 p) {
    B1 r;
    r.v = 0;
    if (*(u8 *)PS2_PTR(p + 0xac) != 0) r.v = z(*(u32 *)PS2_PTR(p + 0xa8));
    return r.v;
}

#define VC(o, n) PS2_CALLFN(void, (s32, s32), *(s32 *)PS2_PTR(*(s32 *)PS2_PTR(o) + 0x14))((o) + *(s16 *)PS2_PTR(*(s32 *)PS2_PTR(o) + 0x10), (n))
s32 func_002DEF18(s32 a0, s32 a1, s32 a2) {
    s32 n;
    for (n = *(s32 *)PS2_PTR(a0); n != 0; n = *(s32 *)PS2_PTR(n + 0x14)) {
        if (a1 == *(s32 *)PS2_PTR(n)) {

            if (a2 == 0) {
                VC(*(s32 *)PS2_PTR(a0 + 4), n);
                if (gone(a1) && a1 != 0) {
                    s32 vt2 = *(s32 *)PS2_PTR(a1 + 0x30);
                    PS2_CALLFN(void, (s32, s32), *(s32 *)PS2_PTR(vt2 + 0x3c))(a1 + *(s16 *)PS2_PTR(vt2 + 0x38), 3);
                }
            } else if (*(s32 *)PS2_PTR(a2 + 4) != *(s32 *)PS2_PTR(a0 + 4)) {
                VC(*(s32 *)PS2_PTR(a0 + 4), n);
                av1_fn_002dee40(a2, a1);
            } else {
                av1_fn_002df488(n, a2, 0);
            }
            return 1;
        }
    }
    return 0;
}
