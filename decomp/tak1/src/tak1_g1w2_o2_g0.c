#include "ps2_types.h"

extern s32 av1_fn_00343320(void *, void *);

void func_003370F0(u8 *a0, s32 a1) {
    u8 *vt;
    u8 *s2;
    u8 *s1;
    vt = *(u8 **)(a0 + 16);
    s2 = (*(u8 *(**)(u8 *, s32))(vt + 116))(a0 + *(s16 *)(vt + 112), 0);
    vt = *(u8 **)(a0 + 16);
    s1 = (*(u8 *(**)(u8 *, s32))(vt + 116))(a0 + *(s16 *)(vt + 112), 1);
    while (s2 != 0 && s1 != 0) {
        void *r1;
        void *r2;
        vt = *(u8 **)(s2 + 16);
        r1 = (*(void *(**)(u8 *, s32))(vt + 316))(s2 + *(s16 *)(vt + 312), a1);
        vt = *(u8 **)(s1 + 16);
        r2 = (*(void *(**)(u8 *, s32))(vt + 316))(s1 + *(s16 *)(vt + 312), a1);
        if (av1_fn_00343320(r1, r2) != 0) {
            u8 *p;
            { u8 *v = *(u8 **)(s1 + 16); (*(void (**)(void *, void *))(v + 60))(s1 + *(s16 *)(v + 56), s2); }
            { u8 *v = *(u8 **)(s1 + 16); p = (*(u8 *(**)(u8 *))(v + 92))(s1 + *(s16 *)(v + 88)); }
            if (p != 0) {
                vt = *(u8 **)(s1 + 16);
                s2 = (*(u8 *(**)(u8 *))(vt + 92))(s1 + *(s16 *)(vt + 88));
                continue;
            }
        } else {
            s2 = s1;
        }
        vt = *(u8 **)(s2 + 16);
        s1 = (*(u8 *(**)(u8 *))(vt + 84))(s2 + *(s16 *)(vt + 80));
    }
}
s32 func_003431D8(const s8 *a0, const s8 *a1) {
    s32 i;
    if (a0 == a1) {
        return 0;
    }
    if (a0 != 0) {
        if (a1 == 0) {
            return *a0;
        }
    }
    if (a1 != 0) {
        if (a0 == 0) {
            return -*a1;
        }
    }
    for (i = 0; a0[i] == a1[i]; i++) {
        if (a0[i] == 0) {
            return 0;
        }
    }
    return a1[i] - a0[i];
}
s32 func_0037BCB0(s32 a0, u8 *a1, s32 a2, s32 a3) { s32 v = ((s32 *)a1)[a2]; (void)a0; switch (a3) { case 0: v -= *(s32 *)(a1 + 0x24); break; case 1: v -= *(s32 *)(a1 + 0x58); break; default: v -= *(s32 *)(a1 + 0x1c); break; } return v; }
