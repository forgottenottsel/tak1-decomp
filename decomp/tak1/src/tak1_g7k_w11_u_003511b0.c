#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_fn_00350058(u8 *a0, u8 *a1, ps2_u128 a2);
extern s32 av1_fn_003500d8(u8 *a0, u8 *a1, ps2_u128 a2);
extern s32 av1_fn_00350158(u8 *a0, u8 *a1, f32 f0);
extern s32 av1_fn_00350198(u8 *a0, u8 *a1, f32 f0);
extern s32 av1_fn_003507d0(u8 *a0, u8 *a1, f32 f0);
extern s32 av1_fn_00350810(u8 *a0, u8 *a1, f32 f0);
extern s32 av1_fn_00384098(void);
extern void *av1_fn_00350958(u8 *a0, u8 *a1);
extern void av1_fn_003508a0(u8 *a0, u8 *a1);
extern void av1_fn_00355698(u8 *a0, s32 a1);

void func_003511B0(u8 *s1, u8 *s2, u8 *s3, s32 s4) {
    if (s1[0x24] != 0) {
        s32 r = av1_fn_00384098();
        u8 *vt2 = *(u8 **)(s2 + 0x20);
        s32 n = PS2_CALLFN(s32, (void *), *(s32 *)(vt2 + 0xb4))(s2 + *(s16 *)(vt2 + 0xb0));
        s32 idx = r % n;
        s32 res;
        u8 *obj34;
        u8 *vt34;
        vt2 = *(u8 **)(s2 + 0x20);
        res = PS2_CALLFN(s32, (void *, s32), *(s32 *)(vt2 + 0xbc))(s2 + *(s16 *)(vt2 + 0xb8), idx);
        obj34 = *(u8 **)(s1 + 0x34);
        vt34 = *(u8 **)obj34;
        if (PS2_CALLFN(s32, (void *, s32, s32, void *), *(s32 *)(vt34 + 0x14))(
                obj34 + *(s16 *)(vt34 + 0x10), res, s4, s1 + 0x40) == 0) {
            if (*(u8 **)(s1 + 0x20) != 0) {
                u8 *vt1 = *(u8 **)(s1 + 0x28);
                PS2_CALLFN(void, (void *), *(s32 *)(vt1 + 0x1c))(s1 + *(s16 *)(vt1 + 0x18));
            }
        } else {
            u8 *vt3 = *(u8 **)(s3 + 0x3c);
            u8 *h = PS2_CALLFN(u8 *, (void *, void *), *(s32 *)(vt3 + 0x14))(
                s3 + *(s16 *)(vt3 + 0x10), s1);
            *(u8 **)(s1 + 0x20) = h;
            av1_fn_003507d0(s3, h, *(f32 *)(s1 + 0x60));
            av1_fn_00350810(s3, *(u8 **)(s1 + 0x20), *(f32 *)(s1 + 0x64));
            av1_fn_00350058(s3, *(u8 **)(s1 + 0x20), *(ps2_u128 *)(s1 + 0x40));
            av1_fn_003500d8(s3, *(u8 **)(s1 + 0x20), *(ps2_u128 *)(s1 + 0x50));
            av1_fn_00350158(s3, *(u8 **)(s1 + 0x20), *(f32 *)(s1 + 0x68));
            av1_fn_00350198(s3, *(u8 **)(s1 + 0x20), *(f32 *)(s1 + 0x6c));
            av1_fn_003508a0(s3, *(u8 **)(s1 + 0x20));
            if (av1_fn_00350958(s3, *(u8 **)(s1 + 0x20)) == 0) {
                if (*(u8 **)(s1 + 0x20) != 0) {
                    av1_fn_00355698(*(u8 **)(s1 + 0x20), 3);
                }
                *(u8 **)(s1 + 0x20) = 0;
            }
        }
    }
}
