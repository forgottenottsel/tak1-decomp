#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_fn_002def18(s32 a0, s32 a1, s32 a2);
extern s32 av1_gp_0042ad84;
extern void av1_fn_002e5998(s32 a0, s32 a1);
extern s32 av1_g_0042861c;
extern void av1_fn_0021d2b8(s32 a0);
extern void av1_fn_00380d34(s32 a0, s32 a1, s32 a2);
extern void av1_fn_00380e38(s32 dst, s32 val, u32 len);

#define W(p, o) (*(s32 *)PS2_PTR((p) + (o)))

static inline s32 AT(s32 v, s32 i) {
    s32 k = i;
    if (k < 0) k = W(v, 4) - 1;
    else if (k >= W(v, 4)) return 0;
    return W(v, 0) + k * 4;
}

static inline void ERASE(s32 v, s32 i) {
    s32 k = i;
    s32 p;
    s32 n;
    s32 j;
    if (k >= 0) {
        if (k < W(v, 4)) goto ok;
        return;
    }
    k = W(v, 4) - 1;
ok:
    p = W(v, 0) + k * 4;
    j = k + 1;
    n = W(v, 4) - j;
    if (n > 0) av1_fn_00380d34(p, p + 4, n * 4);
    W(v, 4)--;
    if (*(u8 *)PS2_PTR(v + 0x10)) av1_fn_00380e38(W(v, 0) + W(v, 4) * 4, 0, 4);
}

static inline void UNLINK(s32 h, s32 e) {
    if (W(h, 0) == e) W(h, 0) = W(e, 0x1c);
    else W(W(e, 0x18), 0x1c) = W(e, 0x1c);
    if (W(h, 4) == e) W(h, 4) = W(e, 0x18);
    else W(W(e, 0x1c), 0x18) = W(e, 0x18);
    W(e, 0x18) = 0;
    W(e, 0x1c) = 0;
    W(h, 0xc) = W(h, 0xc) - 1;
}

void func_002F2690(s32 o, s32 x) {
    s32 i;
    s32 m;
    s32 n;
    av1_fn_002def18(o + 0x2c, x, o + 0x20);
    if (av1_fn_002def18(o + 0x5c, x, o + 0x50)) return;
    i = 0;
    av1_fn_002def18(o + 0x44, x, o + 0x38);
    av1_fn_002e5998(av1_gp_0042ad84 + 0x80, x);
    m = W(av1_g_0042861c, 0x10e0);
    n = W(W(m, 0x50), 4);
    for (; i < n; i++) {
        s32 e = W(AT(W(m, 0x50), i), 0);
        if (W(e, 0x14) == x) {
            s32 l = W(e, 0x10);
            if (l) {
                UNLINK(l + 0x10, e);
                W(e, 0x10) = 0;
            }
            if (e) {
                W(e, 0) = W(m, 0x40);
                W(m, 0x40) = e;
            }
            {
                s32 q = m + 0x50;
                if (W(q, 4)) {
                    s32 p = AT(W(q, 0), i);
                    if (p) av1_fn_0021d2b8(W(p, 0));
                }
                ERASE(W(q, 0), i);
            }
            return;
        }
    }
}
