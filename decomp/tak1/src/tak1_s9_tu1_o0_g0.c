#include "ps2_types.h"

extern s32 av1_s9tu_fn_00359a50(void *a0, s32 a1);
extern s32 av1_s9tu_fn_0035b178(s32 a0, s32 a1, s32 a2, s32 a3, s32 t0, s32 t1, s32 t2, s32 t3, s32 s8);
extern s32 av1_s9tu_fn_0035e540(u32 a0);
extern s32 av1_s9tu_fn_00361450(s32 a0);
extern s8 av1_s9tu_g_003e78d8[];
extern s8 av1_s9tu_g_0044d780[];
extern u32 av1_s9tu_fn_0035e0a8(u32 a0);
extern u8 av1_s9tu_g_0041ad60[];
extern u8 av1_s9tu_g_0041ad78[];
extern void av1_s9tu_fn_00357d80(s32 a0);
extern void av1_s9tu_fn_003593b8(void *a0);
extern void av1_s9tu_fn_0035ac40(s32 a0);
extern void av1_s9tu_fn_0035acc8(void);
extern void av1_s9tu_fn_0035aef8(s32 a0);
extern void av1_s9tu_fn_0035c670(s32 a0);
extern void av1_s9tu_fn_0035e038(s32 a0, s32 a1);
extern void av1_s9tu_fn_0035f4e0(s32 a0);
extern void av1_s9tu_fn_0035f550(s32 a0);
extern void av1_s9tu_fn_00362138(void);
extern void av1_s9tu_fn_003621d8(void);
extern void av1_s9tu_fn_00380e38(void *dst, s32 val, u32 len);
extern void av1_s9tu_fn_0038d258(const void *fmt, ...);

typedef struct {
    u8 pad0[0x5c];
    s32 f5c;
    s32 f60;
} S358090;

s32 av1_tu_00358090(register S358090 *a0, s32 a1) {
    s32 r;
    a1 = av1_s9tu_fn_00359a50(a0, a1);
    r = av1_s9tu_fn_00361450(a1);
    if (r == -1) {
        av1_s9tu_fn_003593b8(a0);
        return 0;
    } else if (r == -2) {
        av1_s9tu_fn_003593b8(a0);
        return 0;
    }
    if (++a0->f5c > a0->f60) {
        a0->f60 = a0->f5c;
    }
    return r;
}

typedef struct {
    u8 pad0[0x64];
    s32 f64[300];
    s32 f514;
    s32 f518;
} S358468;

u32 av1_tu_00358468(register S358468 *a0, s32 a1) {
    s32 i;
    for (i = 0; i < 0x12c; i++) {
        if (a0->f64[i] == 0) {
            a0->f64[i] = a1;
            av1_s9tu_fn_0035e038(i, a1);
            av1_s9tu_fn_00357d80(1);
            if (++a0->f514 > a0->f518) {
                a0->f518 = a0->f514;
            }
            return (u32)i;
        }
    }
    av1_s9tu_fn_003593b8(a0);
    return 0xFFFFFFFFU;
}

typedef struct {
    u32 pad0[10];
    u32 f28;
    u32 f2c;
    u32 f30;
    u32 f34;
    u32 f38;
    u32 f3c;
    u32 f40;
    u32 f44;
    u32 f48;
} Src358FE0;

typedef struct {
    u32 f00;
    u32 f04;
    u32 f08;
    u32 f0c;
    u32 f10;
    u32 f14;
    s32 f18;
    s32 f1c;
    u32 f20;
    u32 f24;
    u32 f28;
    u32 f2c;
    u32 f30;
    u32 f34;
} Dst358FE0;

void av1_tu_00358fe0(register s32 a0, Src358FE0 *a1, Dst358FE0 *a2) {
#if !defined(__mips__)
    (void)a0;
#endif
    av1_s9tu_fn_00380e38(a2, 0, 0x38);
    a2->f00 = a1->f30;
    a2->f04 = a1->f28;
    a2->f08 = av1_s9tu_fn_0035e0a8(a1->f38);
    a2->f0c = a1->f3c;
    a2->f1c = -1;
    a2->f18 = (s32)a1->f40;
    a2->f10 = a1->f44;
    a2->f14 = a1->f48;
    a2->f24 = 0xFFFFU;
    a2->f28 = 0xFFFFU;
    a2->f34 = 0;
}

s32 av1_tu_0035b610(s32 a0, s32 a1, s32 a2, s32 a3) {
    s32 ret;
    av1_s9tu_fn_00362138();
    if (a0 != 0x7e && a0 != 0x7b && a0 != 0x7d && a0 != 0x7f && a0 != 0x7f) {
        av1_s9tu_fn_0038d258(av1_s9tu_g_0041ad60);
        av1_s9tu_fn_0038d258(av1_s9tu_g_0041ad78);
        av1_s9tu_fn_003621d8();
        return -2;
    }
    if (a3 != 0) {
        if (a0 == 0x7e) {
            av1_s9tu_fn_0035f4e0(a3);
        } else if (a0 == 0x7f || a0 == 0x7f) {
            av1_s9tu_fn_0035c670(a3);
        } else if (a0 == 0x7d) {
            av1_s9tu_fn_0035f550(a3);
        }
    }
    ret = av1_s9tu_fn_0035b178(a2, a1, 0, 0, 0, 0, a0, 0, 0);
    av1_s9tu_fn_003621d8();
    return ret;
}

s32 av1_tu_0035bd00(s32 a0) {
    s32 v;
    if (a0 < 0) {
        return -1;
    }
    av1_s9tu_fn_00362138();
    if (a0 >= 0x40) {
        a0 -= 0x40;
        v = av1_s9tu_fn_0035e540((u32)a0);
        if (v >= 0) {
            av1_s9tu_g_003e78d8[a0] = -1;
            av1_s9tu_g_0044d780[v] = 3;
            a0 = v;
        } else {
            av1_s9tu_fn_003621d8();
            return -1;
        }
    } else {
        av1_s9tu_g_0044d780[a0] = 3;
    }
    av1_s9tu_fn_0035ac40(5);
    av1_s9tu_fn_0035aef8((s16)a0);
    av1_s9tu_fn_0035acc8();
    av1_s9tu_fn_003621d8();
    return 0;
}
