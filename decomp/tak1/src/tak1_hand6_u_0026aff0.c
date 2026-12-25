#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern void av1_fn_0021d2b8(s32 p);
extern void av1_fn_0026c550(s32 a0, s32 flags);
extern void av1_fn_0026c6a8(s32 a0);

#define S32AT(o, off) (*(s32 *)PS2_PTR((o) + (off)))
#define VFN(vt, off) S32AT(vt, (off) + 4)
#define VDELTA(vt, off) (*(s16 *)PS2_PTR((vt) + (off)))
#define VCALL1(o, off, a) \
    PS2_CALLFN(void, (s32, s32), VFN(S32AT(o, 0x10), off))((o) + VDELTA(S32AT(o, 0x10), off), a)

/* Removes node n from the intrusive list in owner and deletes it. */
void func_0026AFF0(s32 owner, s32 n) {
    s32 list;
    if (n == 0) return;
    av1_fn_0026c6a8(n + 0x3c);
    {
        s32 h = S32AT(n, 0x38);
        if (h) {
            if (S32AT(h, 0)) {
                s32 tab;
                VCALL1(h, 8, 2);
                tab = S32AT(h, 0);
                if (S32AT(h, 0xc) == S32AT(tab, 0xc)) {
                    u32 i = S32AT(h, 4);
                    S32AT(tab, 0x10) = i;
                    if (i == 0xffffffffU) {
                        S32AT(tab, 0xc) = 0;
                    } else {
                        s32 e = S32AT(tab, 0) + i;
                        S32AT(tab, 0xc) = S32AT(e, 0xc);
                        S32AT(e, 8) = S32AT(tab, 0xc);
                    }
                } else {
                    S32AT(S32AT(tab, 0) + S32AT(h, 8), 4) = S32AT(h, 4);
                    if ((u32)S32AT(h, 4) != 0xffffffffU) S32AT(S32AT(tab, 0) + S32AT(h, 4), 8) = S32AT(h, 8);
                }
            } else {
                VCALL1(h, 8, 3);
            }
        }
    }
    list = owner + 0x44;
    if (S32AT(list, 0) == n)
        S32AT(list, 0) = S32AT(n, 0x44);
    else
        S32AT(S32AT(n, 0x40), 0x44) = S32AT(n, 0x44);
    if (S32AT(list, 4) == n)
        S32AT(list, 4) = S32AT(n, 0x40);
    else
        S32AT(S32AT(n, 0x44), 0x40) = S32AT(n, 0x40);
    S32AT(n, 0x40) = 0;
    S32AT(n, 0x44) = 0;
    S32AT(list, 0xc)--;
    if (n) {
        av1_fn_0026c550(n + 0x3c, 2);
        av1_fn_0021d2b8(n);
    }
}
