#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_fn_002be098(void);
extern s32 av1_gp_0042ad84;
extern s32 av1_gp_0042c824;
extern s32 av1_gp_0042c820;
extern s32 av1_fn_002be530(s32, s32, s32);
extern u8 av1_g_003f9518[];
extern u8 av1_g_003f9530[];
extern s32 av1_fn_00384098(void);

#define W(p, o) (*(s32 *)PS2_PTR((p) + (o)))

void func_00177678(void) {
    s32 list[16];
    s32 n = 0;
    s32 cnt;
    s32 node;
    cnt = av1_fn_002be098();
    node = W(av1_gp_0042ad84, 0x2c);
    while (node) {
        s32 o = W(node, 0);
        if ((W(o, 0) & av1_gp_0042c824) == av1_gp_0042c820 && W(o, 0x268) == 0x15) {
            s32 a = av1_fn_002be530(W(o, 0xa4), 3, PS2_ADDR(av1_g_003f9518)) != 0;
            s32 b = av1_fn_002be530(W(o, 0xa4), 3, PS2_ADDR(av1_g_003f9530));
            if (a && !b && n < 16) {
                list[n] = o;
                n++;
            }
        }
        if (node) {
            node = W(node, 0x14);
        } else {
            node = W(av1_gp_0042ad84, 0x2c);
        }
    }
    while (cnt > 0) {
        s32 r = av1_fn_00384098() % n;
        s32 i;
        s32 o = list[r];
        s32 vt = W(o, 0x218);
        s32 sub = o + 0x200;
        PS2_CALLFN(void, (s32, s32, s32, s32), W(vt, 0x14))(sub + *(s16 *)PS2_PTR(vt + 0x10), 0x2000c, 0, 0);
        for (i = r; i + 1 < n; i++) {
            list[i] = list[i + 1];
        }
        n--;
        cnt--;
    }
}
