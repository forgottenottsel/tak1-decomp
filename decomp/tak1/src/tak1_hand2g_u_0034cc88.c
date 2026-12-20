#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern u8 av1_g_0041a250[];
extern void av1_fn_00380e38(s32 dst, s32 val, u32 len);
extern void av1_fn_0021d2b8(s32 a0);

static __inline__ s32 elem_34cc88(s32 hdr, s32 idx) {
    if (idx < 0) {
        idx = *(s32 *)PS2_PTR(hdr + 4) - 1;
    } else if (idx >= *(s32 *)PS2_PTR(hdr + 4)) {
        return 0;
    }
    return *(s32 *)PS2_PTR(hdr) + idx * 4;
}

void func_0034CC88(s32 a0, u32 a1) {
    s32 hdr;
    *(s32 *)PS2_PTR(a0 + 0x20) = PS2_ADDR(av1_g_0041a250);
    if (*(s32 *)PS2_PTR(a0 + 4) != 0) {
        u32 n = *(u32 *)PS2_PTR(*(s32 *)PS2_PTR(a0) + 4);
        u32 i = 0;
        if (n != 0) {
            do {
                s32 obj = *(s32 *)PS2_PTR(elem_34cc88(*(s32 *)PS2_PTR(a0), (s32)i));
                if (obj != 0) {
                    s32 vt = *(s32 *)PS2_PTR(obj + 0xc);
                    PS2_CALLFN(void, (s32, s32), *(s32 *)PS2_PTR(vt + 0x1c))(obj + *(s16 *)PS2_PTR(vt + 0x18), 3);
                }
                i++;
            } while (i < n);
        }
    }
    hdr = *(s32 *)PS2_PTR(a0);
    if (*(u8 *)PS2_PTR(hdr + 0x10) == 0) {
        *(u32 *)PS2_PTR(hdr + 4) = 0;
    } else {
        if (*(s32 *)PS2_PTR(hdr) != 0) av1_fn_00380e38(*(s32 *)PS2_PTR(hdr), 0, *(s32 *)PS2_PTR(hdr + 8) << 2);
        *(u32 *)PS2_PTR(hdr + 4) = 0;
    }
    hdr = *(s32 *)PS2_PTR(a0);
    if (hdr != 0) {
        if (*(s32 *)PS2_PTR(hdr) != 0) av1_fn_0021d2b8(*(s32 *)PS2_PTR(hdr));
        av1_fn_0021d2b8(hdr);
    }
    if (a1 & 1) av1_fn_0021d2b8(a0);
}
