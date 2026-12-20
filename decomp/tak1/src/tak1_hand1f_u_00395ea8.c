#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_fn_00377e28(s32, s32);
extern s32 av1_fn_00399c28(s32, s32);
extern void av1_fn_00399bf0(s32, s32, s32);
extern s32 av1_gp_0042cb70;
extern void av1_fn_00396038(s32);

#define W(p, o) (*(s32 *)PS2_PTR((p) + (o)))

static __inline__ s32 get_00395EA8(s32 a0, s32 req) {
    s32 r = W(req, 0xc);
    if (r == 0) {
        r = av1_fn_00377e28(a0, W(req, 0x10));
        if (r == 0) {
            r = av1_fn_00399c28(a0, W(W(req, 8), 4));
        }
    }
    return r;
}

s32 func_00395EA8(s32 a0, s32 req, s32 out, s32 a3, s32 t0) {
    s32 obj = W(req, 8);
    s32 e;
    s32 flag;
    e = W(req, 0xc);
    if (e == 0) {
        e = av1_fn_00377e28(a0, W(req, 0x10));
        if (e == 0) {
            e = av1_fn_00399c28(a0, W(W(req, 8), 4));
            if (e == 0) {
                get_00395EA8(a0, req);
            }
        }
    }
    if (W(e, 0x10) != W(req, 0x10) || W(e, 0x18) == 0) {
        flag = 0;
        if (W(e, 0x1c)) {
            av1_fn_00399bf0(a0, 1, 0);
            flag = av1_gp_0042cb70 == 0;
        }
        W(e, 0x14) = W(req, 0x14);
        {
            s32 k = W(req, 0x10);
            W(e, 0x10) = k;
            if (k == 0) {
                W(e, 0) = 1;
            } else {
                W(e, 0) = 0;
            }
        }
        W(e, 0x18) = 1;
        {
            s32 vt = W(obj, 8);
            PS2_CALLFN(void, (s32, s32, s32), W(vt, 0xc))(obj + *(s16 *)PS2_PTR(vt + 8), W(e, 8), flag);
        }
        if (flag) {
            av1_gp_0042cb70 = 1;
        }
    }
    W(e, 0x24) = a3;
    W(e, 0x20) = 1;
    if (t0) {
        av1_fn_00396038(a0);
    }
    W(out, 0) = W(e, 8);
    return 1;
}
