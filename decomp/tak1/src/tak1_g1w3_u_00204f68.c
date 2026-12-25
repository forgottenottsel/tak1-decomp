#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 func_00226b30(void *self, s32 a1);
extern u32 func_00136bf0(void);
extern void func_0010e1c8(void *a0, s32 a1);
extern void func_001380a0(u32 a0);
extern void func_001ae080(s32 a0);
extern void func_00206348(void *a0, s32 a1, s32 a2);
extern s32 func_00226b80(void *a0, s32 a1);
extern void func_002271f8(void *p0, f32 f0);

struct Mat3 {
    f32 m[9];
};

struct Inner {
    u8 pad0[0x40];
    u8 v1[16];
    struct Mat3 m1;
    u8 pad1[0x18];
    f32 f8c;
    f32 f90;
    u8 pad2[0xc];
    u8 v2[16];
    struct Mat3 m2;
};

struct Obj {
    s32 base; /* u8 * */
    u8 pad0[0xd4];
    s32 ptr_d8;
    u8 pad1[0x24];
    s32 mode;
    u8 flag_104;
    u8 pad2[0xbf];
    u8 flag_1c4;
};

void func_00204f68(struct Obj *o) {
    if (o->flag_1c4 != 0) {
        if (o->flag_104 == 0) {
            struct Inner *in = *(struct Inner **)(((u8 *)PS2_PTR(o->base)) + 0x3e3c);
            func_002271f8(in, 1.0f);
            if (o->mode == 10) {
                s32 r = func_00226b80((u8 *)in + 0x74, 10);
                func_001ae080(r);
            }
            if (func_00226b30((u8 *)in + 0x74, o->mode) != 0) {
                f32 *s = in->m1.m;
                f32 *d = in->m2.m;
                in->f90 = in->f8c;
                PS2_SQ(in->v2, PS2_LQ(in->v1));
                d[0] = s[0];
                d[1] = s[1];
                d[2] = s[2];
                d[3] = s[3];
                d[4] = s[4];
                d[5] = s[5];
                d[6] = s[6];
                d[7] = s[7];
                d[8] = s[8];
            }
            func_001380a0(func_00136bf0());
        }
        if (o->ptr_d8 != 0) {
            func_0010e1c8(PS2_PTR(o->ptr_d8), 3);
        }
        o->ptr_d8 = 0;
    }
    func_00206348(o, 0, 1);
}
