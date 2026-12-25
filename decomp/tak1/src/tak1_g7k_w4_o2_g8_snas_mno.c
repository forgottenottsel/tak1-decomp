#include "ps2_types.h"

extern s32 av1_fn_002b80f0(u8 *a0);
extern u8 *av1_fn_0021f320(u8 *a0);
extern u8 *av1_fn_0028b748(void *a0, u16 a1);
extern u8 av1_g_00429a38[];
extern u8 av1_g_0042cdb0[8];
extern u8 av1_g_0044119c[];
extern void av1_fn_0021f390(void *a0, void *a1);
extern void av1_fn_0028b400(void);
extern void av1_fn_0038131c(char *dst, const char *src);

s32 func_0028B628(void *a0, u16 a1, s32 a2, u16 a3, u16 t0, const char *t1, s32 t2) {
    u8 *grp;
    u8 *cur;
    u8 *node;

    grp = av1_fn_0028b748(a0, a1);
    if (grp == 0) {
        return 0;
    }
    for (cur = *(u8 **)(grp + 0xc); cur != 0; cur = *(u8 **)cur) {
        if (*(s32 *)(cur + 4) == a2) {
            return 1;
        }
    }
    node = av1_fn_0021f320(av1_g_0044119c);
    if (node == 0) {
        av1_fn_0028b400();
        return 0;
    }
    av1_fn_0021f390(grp + 0xc, node);
    *(s32 *)(node + 4) = a2;
    *(u16 *)(node + 8) = a3;
    *(u16 *)(node + 10) = t0;
    if (t1 != 0) {
        av1_fn_0038131c((char *)(node + 0xc), t1);
    } else {
        node[0xc] = av1_g_00429a38[0];
    }
    *(s32 *)(node + 0x2c) = av1_fn_002b80f0(av1_g_0042cdb0);
    *(s32 *)(node + 0x30) = t2;
    return 1;
}
