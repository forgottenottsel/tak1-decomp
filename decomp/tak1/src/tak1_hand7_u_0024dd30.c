#include "ps2_types.h"
#include "ps2_vu0_mmi.h"
extern s32 av1_g_00428ad0;
extern s32 av1_g_00428ad4;
extern u8 av1_g_003e5700[];
extern void av1_fn_00250290(void);
extern void av1_fn_002555b0(void);
extern void av1_fn_00255880(void);
extern void av1_fn_00255bb0(u8 a0, u8 a1, u8 a2, u8 a3);
extern void av1_fn_00255e00(s32 a0, s32 a1, s32 a2, s32 a3, s32 a4);
extern void av1_fn_003949b0(void);

typedef struct {
    u8 pad00[0x94];
    s32 w; /* 0x94 */
    s32 h; /* 0x98 */
} Screen_24dd30;
#define SCREEN(p) ((Screen_24dd30 *)(void *)(p))

static __inline__ u64 SC(s32 x1, s32 y1) { return ((u64)(u32)x1 << 16) | ((u64)(u32)(y1 << 1) << 48); }
static __inline__ void pD(u64 d, u64 r) {
    s32 n;
    u64 *p;
    if (av1_g_00428ad0 == 32) av1_fn_003949b0();
    n = av1_g_00428ad0;
    p = (u64 *)PS2_PTR(n * 16 + av1_g_00428ad4);
    n++;
    p[0] = d;
    p[1] = r;
    av1_g_00428ad0 = n;
}

void func_0024DD30(void) {
    u8 *g;
    u64 d;
    av1_fn_00250290();
    av1_fn_002555b0();
    av1_fn_00255bb0(0, 0, 0, 0);
    g = av1_g_003e5700;
    d = SC(SCREEN(g)->w - 1, SCREEN(g)->h - 1);
    pD(d, 0x40);
    av1_fn_00255e00(0, SCREEN(g)->w, SCREEN(g)->h * 2, 2, 0);
    av1_fn_00255880();
    for (;;) {
        if (!(*(volatile u32 *)PS2_PTR(0x10009000) & 0x100)) break;
    }
}
