#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_fn_00287410(s32);
extern s32 av1_fn_00287450(s32);
extern s32 av1_gp_0042ccd0;
extern u32 av1_fn_002c7398(s32);
extern s32 av1_fn_0021ca78(s32, s32, s32);
extern s32 av1_fn_002c72c8(s32, s32);
extern void av1_fn_002866f8(s32);
extern u8 av1_g_0043f980[];
extern void av1_fn_003830e0(s32);
extern u8 av1_g_00286e48[];
extern void av1_fn_00286830(s32, s32, s32, s32);
extern void av1_fn_00286a30(s32);

typedef struct {
    s32 data;
    u8 busy;
    u8 pad[3];
    s32 size;
} Buf_00286E70;

s32 func_00286E70(s32 a0, s32 a1, s32 a2) {
    s32 e;
    s32 fh;
    s32 r;
    Buf_00286E70 *g;
    e = av1_fn_00287410(a0);
    if (e != 0) {
        if (a1 != 0) {
            *(s32 *)PS2_PTR(a1) = *(s32 *)PS2_PTR(e + 8);
        }
        if (a2 != 0) {
            *(u8 *)PS2_PTR(a2) = 0;
        }
        return *(s32 *)PS2_PTR(e);
    }
    fh = av1_fn_00287450(a0);
    if (fh != 0) {
        u32 sz = av1_fn_002c7398(fh);
        r = av1_fn_0021ca78(sz, 16, 0);
        av1_fn_002c72c8(fh, r);
        if (a1 != 0) {
            *(u32 *)PS2_PTR(a1) = sz;
        }
        if (a2 != 0) {
            *(u8 *)PS2_PTR(a2) = 1;
        }
        return r;
    }
    if (av1_gp_0042ccd0 == 0) {
        av1_fn_002866f8(PS2_ADDR(av1_g_0043f980));
        av1_gp_0042ccd0 = 1;
        av1_fn_003830e0(PS2_ADDR(av1_g_00286e48));
    }
    g = (Buf_00286E70 *)av1_g_0043f980;
    av1_fn_00286830(PS2_ADDR(g), a0, 0, 0);
    r = g->data;
    if (a1 != 0) {
        *(s32 *)PS2_PTR(a1) = g->size;
    }
    if (a2 != 0) {
        *(u8 *)PS2_PTR(a2) = 1;
    }
    g->busy = 0;
    av1_fn_00286a30(PS2_ADDR(g));
    return r;
}
