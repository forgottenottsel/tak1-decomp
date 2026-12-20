#include "ps2_vu0_mmi.h"

extern f32 av1_fn_002be0f8(s32, s32);
extern s32 av1_fn_00268f78(s32, s32);
extern s32 av1_fn_002be150(s32, s32, void *);
extern s32 av1_fn_00363138(void *, s32, s32);
extern s32 av1_fn_00363668(void *);
extern s32 av1_fn_003636d8(void *);
extern s32 av1_fn_003811d0(s32, s32);
extern u8 av1_g_0043f9a0[];
extern u8 av1_g_00441408[];
extern void av1_fn_0021d348(s32);
extern void av1_fn_002b2e78(void);
extern void av1_fn_002b33d0(void);
extern void av1_fn_002deb70(s32, s32, f32);
extern void av1_fn_00363638(void *, s32);
extern void av1_fn_00363670(void *);
extern void av1_fn_00380e38(s32, s32, s32);
extern void av1_fn_0038131c(s32, s32);

void func_00308AF8(s32 a0, s32 a1) {
    s32 s3;
    s32 h;
    f32 t;
    u8 owned[16];
    s3 = *(s32 *)PS2_PTR(a0 + 200);
    h = av1_fn_002be150(a0, a1, owned);
    t = av1_fn_002be0f8(a0, a1);
    if (h != -1) {
        av1_fn_002deb70(s3 + 196, h, t);
    }
    if (owned[0] != 0 && h != 0) {
        av1_fn_0021d348(h);
    }
}
