#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern u8 av1_g_00417cc0[];
extern s32 av1_fn_00337890(s32);
extern s32 av1_gp_0042b8d8;
extern void av1_fn_003342d0(s32, s32);
extern void av1_fn_0033f4a0(s32, s32);
extern void av1_fn_003368b8(s32, s32);

#define W(p, o) (*(s32 *)PS2_PTR((p) + (o)))
#define VC(o, vo) \
    do { \
        s32 vt = W(o, vo); \
        PS2_CALLFN(void, (s32, s32), W(vt, 0xc))(o + *(s16 *)PS2_PTR(vt + 8), 3); \
    } while (0)

typedef struct {
    u8 pad[0x280];
    s32 a[18];
    s32 b[18];
    s32 c[18];
    s32 d[18];
    u8 pad2[0x3d0 - 0x3a0];
    s32 e[18];
    s32 f[18];
} O_003376C0;

void func_003376C0(s32 a0, s32 a1) {
    s32 i;
    s32 o;
    O_003376C0 *p = (O_003376C0 *)PS2_PTR(a0);
    W(a0, 0x10) = PS2_ADDR(av1_g_00417cc0);
    av1_fn_00337890(a0);
    for (i = 0; i < 18; i++) {
        if ((o = p->d[i]) != 0) VC(o, 0x1a0);
        if ((o = p->a[i]) != 0) VC(o, 0x1a0);
        if ((o = p->b[i]) != 0) VC(o, 0x1a0);
        if ((o = p->c[i]) != 0) VC(o, 0x1a0);
        if ((o = p->e[i]) != 0) VC(o, 0x2c);
        if ((o = p->f[i]) != 0) VC(o, 0x2c);
    }
    av1_gp_0042b8d8 -= 0x480;
    av1_fn_003342d0(a0 + 0x3a0, 2);
    av1_fn_0033f4a0(a0 + 0xd0, 2);
    av1_fn_003368b8(a0, a1);
}
