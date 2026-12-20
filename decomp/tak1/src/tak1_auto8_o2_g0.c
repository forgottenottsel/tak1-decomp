#include "ps2_types.h"

extern s32 av1_fn_003589d8(s32 a0, s32 a1, s32 a2, s32 a3, s32 t0);
extern s32 av1_fn_0035c078(s32 a0);
extern s32 av1_fn_0035da78(s32 a0);
extern s32 av1_fn_00361ae0(s32 a0);
extern s32 av1_g_00456840[];
extern void av1_fn_00357d80(s32 a0);
extern void av1_fn_00358950(s32 a0, s32 a1, s32 a2);
extern void av1_fn_0035e2e0(s32 a0);

s32 func_0035A440(u8 *o)
{
    s32 i;
    s32 *p;
    if (*(u8 *)(o + 0x5e) != 0) {
        return 1;
    }
    i = 0;
    if (i < *(s32 *)(o + 8)) {
        p = (s32 *)(o + 0x28);
        do {
            av1_fn_00358950(*(s32 *)o, *p, 0);
            av1_fn_003589d8(*(s32 *)o, *p, 0, 0, 1);
            p++;
            i++;
        } while (i < *(s32 *)(o + 8));
    }
    av1_fn_00357d80(1);
    *(u8 *)(o + 0x5e) = 1;
    return 1;
}
s32 func_00369A00(void)
{
    if (av1_g_00456840[1] >= 0) {
        av1_fn_0035c078(av1_g_00456840[1]);
        av1_g_00456840[1] = -1;
    }
    if (av1_g_00456840[0] >= 0) {
        av1_fn_0035e2e0(av1_g_00456840[0]);
        av1_g_00456840[0] = -1;
    }
    if (av1_g_00456840[2] != 0) {
        av1_fn_00361ae0(av1_g_00456840[2]);
        av1_g_00456840[2] = 0;
    }
    av1_fn_0035da78(0);
    return 1;
}
s8 *func_003877C8(s8 *s)
{
    s32 n = 0;
    s32 i;
    s8 c;
    while (s[n] != 0) {
        n++;
    }
    n--;
    for (i = 0; i < n; i++, n--) {
        c = s[i];
        s[i] = s[n];
        s[n] = c;
    }
    return s;
}
