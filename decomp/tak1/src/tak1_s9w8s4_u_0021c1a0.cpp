#include "ps2_types.h"

#ifdef __cplusplus
extern "C" {
#endif

extern s32 av1_s9w8s4_fn_00381908(s8 *, s8 *, s32);
extern s32 av1_s9w8s4_fn_00385540(s8 *);
extern s8 *av1_s9w8s4_fn_0021c558(s8 *);
extern s8 *av1_s9w8s4_fn_0038102c(s8 *, s32);
extern s8 av1_s9w8s4_g_00435500[];
extern void av1_s9w8s4_fn_00380e38(void *dst, s32 val, u32 len);
extern void av1_s9w8s4_fn_00380ef8(s8 *dst, const s8 *src);

s32 av1_s9w8s4_0021c1a0(s8 *arg0) {
    s8 *sp4;
    s8 *sp8;
    s8 *spC;

    av1_s9w8s4_fn_00380e38(av1_s9w8s4_g_00435500, 0, 0x100U);
    sp4 = arg0;
    spC = av1_s9w8s4_g_00435500;
    while (((sp8 = av1_s9w8s4_fn_0038102c(sp4, 0x5C)) != NULL) ||
           ((sp8 = av1_s9w8s4_fn_0038102c(sp4, 0x2F)) != NULL) ||
           ((sp8 = av1_s9w8s4_fn_0038102c(sp4, 0x2E)) != NULL)) {
        av1_s9w8s4_fn_00381908(spC, sp4, (s32)(sp8 - sp4));
        spC = av1_s9w8s4_fn_0021c558(spC);
        if (*sp8 == 0x2E) {
            *spC++ = 0x2E;
        } else {
            *spC++ = 0x5C;
        }
        *spC = 0;
        sp4 = sp8 + 1;
    }
    av1_s9w8s4_fn_00380ef8(spC, sp4);
    spC = av1_s9w8s4_fn_0021c558(spC);
    return av1_s9w8s4_fn_00385540(av1_s9w8s4_g_00435500);
}

#ifdef __cplusplus
}
#endif
