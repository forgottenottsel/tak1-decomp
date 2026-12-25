#include "ps2_types.h"

extern char av1_g_00420b50[];
extern char av1_g_00420b58[];
extern const char *av1_fn_0010cb50(u8 *a0, s32 a1);
extern s32 *av1_fn_003535c8(const u8 *p0);
extern s32 av1_fn_0010c970(u8 *a0, s32 a1);
extern s32 av1_fn_0028e020(s32 a0, s32 a1);
extern s32 av1_fn_002aa0b8(u32 handle);
extern s32 av1_fn_002c6b10(void *a0, char *buf, s32 len);
extern s32 av1_fn_00330588(u8 **out, u8 *buf, u32 rem);
extern s32 av1_fn_00353600(const u8 *p0);
extern s32 av1_fn_00353e78(u8 *self);
extern s32 av1_fn_00354468(u8 *a0, u8 *a1);
extern s32 av1_fn_0036a260(void *dst, void *src, s32 len);
extern s32 av1_fn_00382258(const char *str, const char *fmt, ...);
extern s32 av1_fn_00385298(const char *s1, const char *s2);
extern u8 *av1_fn_0034c200(const u8 *p0);
extern u8 *av1_fn_0034fa90(u8 *a0, s32 a1);
extern u8 av1_fn_00353a88(const u8 *p0);
extern u8 av1_g_003fe088[];
extern u8 av1_g_003fe150[];
extern u8 av1_g_003fe170[];
extern u8 av1_g_003fe218[];
extern u8 av1_g_003fe3f8[];
extern u8 av1_g_003fe4c0[];
extern u8 av1_g_003fe4e0[];
extern u8 av1_g_003fe588[];
extern u8 av1_g_0041e8a9[];
extern u8 av1_g_00420b48;
extern u8 av1_g_0042b030[];
extern u8 av1_g_0042b040[];
extern u8 av1_g_0042b048[];
extern u8 av1_g_0042b050[];
extern u8 av1_g_0042b058[];
extern void av1_fn_00288480(u8 *obj);
extern void av1_fn_0030bd08(u8 *self, s32 a1);
extern void av1_fn_0034fb78(u8 *self, u8 *node);
extern void av1_fn_00353610(u8 *p, u8 *v);
extern void av1_fn_00354110(u8 *a0, u8 *a1);
extern void av1_fn_00380ef8(char *dst, const char *src);
extern void func_0021d098(s32 a0);
extern void func_0021d2b8(void *a0);
extern void func_002b7cb8(u32 handle);

s32 func_0010B390(u8 *a0, s32 a1, s32 a2, s32 a3) {
    char buf[112];
    const char *s0;
    const char *s1;
    const char *s2;
    s32 cur;

    if (av1_fn_0010c970(a0, 0) == 0) {
        return 0;
    }
    cur = *(s32 *)(a0 + 0x14c);
    if (cur == a1 || cur == a2 || cur == a3 || a1 == -1) {
        return 1;
    }

    s0 = av1_fn_0010cb50(a0, a1);
    s1 = av1_fn_0010cb50(a0, a2);
    s2 = av1_fn_0010cb50(a0, a3);
    buf[0] = (char)av1_g_00420b48;
    if (s0 != (const char *)0) {
        av1_fn_00380ef8(buf, av1_g_00420b50);
        av1_fn_00380ef8(buf, s0);
        av1_fn_00380ef8(buf, av1_g_00420b58);
    }
    if (s1 != (const char *)0) {
        av1_fn_00380ef8(buf, av1_g_00420b50);
        av1_fn_00380ef8(buf, s1);
        av1_fn_00380ef8(buf, av1_g_00420b58);
    }
    if (s2 != (const char *)0) {
        av1_fn_00380ef8(buf, av1_g_00420b50);
        av1_fn_00380ef8(buf, s2);
        av1_fn_00380ef8(buf, av1_g_00420b58);
    }
    return 0;
}
void func_001A1468(u8 *a0, s32 a1) {
    s32 i;

    *(u8 **)(a0 + 0x1f0) = av1_g_003fe170;
    *(u8 **)(a0 + 0x218) = av1_g_003fe150;
    *(u8 **)(a0 + 0x51c) = av1_g_003fe088;
    *(u8 **)(a0 + 0x30) = av1_g_003fe218;

    if (*(u32 *)(a0 + 0x6b8) != 0) {
        av1_fn_002aa0b8(*(u32 *)(a0 + 0x6b8));
    }
    if (*(u32 *)(a0 + 0x6bc) != 0) {
        av1_fn_002aa0b8(*(u32 *)(a0 + 0x6bc));
    }
    if (*(u32 *)(a0 + 0x6c0) != 0) {
        av1_fn_002aa0b8(*(u32 *)(a0 + 0x6c0));
    }

    for (i = 0; i < *(s32 *)(a0 + 0x6dc); i++) {
        av1_fn_002aa0b8(*(u32 *)(a0 + 0x6c4 + i * 4));
    }
    for (i = 0; i < *(s32 *)(a0 + 0x6e0); i++) {
        av1_fn_002aa0b8(*(u32 *)(a0 + 0x6d0 + i * 4));
    }

    if (*(u32 *)(a0 + 0x78c) != 0) {
        av1_fn_00288480(a0 + 0x78c);
    }

    *(u8 **)(a0 + 0x1f0) = av1_g_003fe4e0;
    *(u8 **)(a0 + 0x218) = av1_g_003fe4c0;
    *(u8 **)(a0 + 0x51c) = av1_g_003fe3f8;
    *(u8 **)(a0 + 0x30) = av1_g_003fe588;

    av1_fn_0030bd08(a0, a1);
}
void func_0029A160(void *a0, s32 a1, s32 *a2) {
    u8 *self = (u8 *)a0;
    s32 i;

    *(u8 *)(self + 0x3c) = 0;
    if (*(u16 *)(self + 0x28) != 0) {
        *(s32 *)(self + 0x2c) = *a2;
        *a2 += *(u16 *)(self + 0x28) * 4;
        for (i = 0; i < *(u16 *)(self + 0x28); i++) {
            (*(s32 **)(self + 0x2c))[i] = av1_fn_0028e020(a1, (*(s32 **)(self + 0x2c))[i]);
        }
    } else {
        *(s32 *)(self + 0x2c) = 0;
    }

    *(s32 *)(self + 0x30) = 0;
    if (*(u16 *)(self + 0x2a) != 0) {
        *(s32 *)(self + 0x34) = *a2;
        *a2 += *(u16 *)(self + 0x2a) * 4;
        for (i = 0; i < *(u16 *)(self + 0x2a); i++) {
            (*(s32 **)(self + 0x34))[i] = av1_fn_0028e020(a1, (*(s32 **)(self + 0x34))[i]);
        }
    } else {
        *(s32 *)(self + 0x34) = 0;
    }
    *(s32 *)(self + 0x38) = 0;
}
void func_002B5280(u8 *a0, s32 a1) {
    if (*(s32 *)(a0 + 0x44) != 0) {
        s32 i;
        for (i = 0; i < *(s32 *)(a0 + 0x40); i++) {
            func_002b7cb8((*(u32 **)(a0 + 0x44))[i]);
        }
        func_0021d098(*(s32 *)(a0 + 0x44));
        *(s32 *)(a0 + 0x44) = 0;
    }
    if (*(s32 *)(a0 + 0x48) != 0) {
        func_0021d098(*(s32 *)(a0 + 0x48));
        *(s32 *)(a0 + 0x48) = 0;
    }
    if (*(s32 *)(a0 + 0x4c) != 0) {
        func_0021d098(*(s32 *)(a0 + 0x4c));
        *(s32 *)(a0 + 0x4c) = 0;
    }
    if (*(s32 *)(a0 + 0x84) != 0) {
        func_0021d098(*(s32 *)(a0 + 0x84));
        *(s32 *)(a0 + 0x84) = 0;
    }
    if (*(s32 *)(a0 + 0x88) != 0) {
        func_0021d098(*(s32 *)(a0 + 0x88));
        *(s32 *)(a0 + 0x88) = 0;
    }
    if (*(s32 *)(a0 + 0x8c) != 0) {
        func_0021d098(*(s32 *)(a0 + 0x8c));
        *(s32 *)(a0 + 0x8c) = 0;
    }
    if (*(s32 *)(a0 + 0x90) != 0) {
        func_0021d098(*(s32 *)(a0 + 0x90));
        *(s32 *)(a0 + 0x90) = 0;
    }
    if (*(s32 *)(a0 + 0x94) != 0) {
        func_0021d098(*(s32 *)(a0 + 0x94));
        *(s32 *)(a0 + 0x94) = 0;
    }
    if (*(s32 *)(a0 + 0x98) != 0) {
        func_0021d098(*(s32 *)(a0 + 0x98));
        *(s32 *)(a0 + 0x98) = 0;
    }
    if (*(s32 *)(a0 + 0x9c) != 0) {
        func_0021d098(*(s32 *)(a0 + 0x9c));
        *(s32 *)(a0 + 0x9c) = 0;
    }
    if (a1 & 1) {
        func_0021d2b8(a0);
    }
}
s32 func_002FD770(u8 *a0, const char *key, s32 idx) {
    char buf[80];

    if (av1_fn_00385298(key, (const char *)av1_g_0042b030) == 0) {
        if (av1_fn_002c6b10(*((void **)a0), buf, 80) > 0) {
            s32 val;
            if (av1_fn_00382258(buf, (const char *)av1_g_0042b040, &val) != 1) {
                return 0;
            }
            *((s32 *)(*((u8 **)(a0 + 0x2c)) + idx * 0xc)) = val;
            return 1;
        }
    } else if (av1_fn_00385298(key, (const char *)av1_g_0042b048) == 0) {
        if (av1_fn_002c6b10(*((void **)a0), buf, 80) > 0) {
            f32 val;
            if (av1_fn_00382258(buf, (const char *)av1_g_0042b050, &val) != 1) {
                return 0;
            }
            *((f32 *)(*((u8 **)(a0 + 0x2c)) + idx * 0xc + 4)) = val;
            return 1;
        }
    } else if (av1_fn_00385298(key, (const char *)av1_g_0042b058) == 0) {
        if (av1_fn_002c6b10(*((void **)a0), buf, 80) > 0) {
            f32 val;
            if (av1_fn_00382258(buf, (const char *)av1_g_0042b050, &val) != 1) {
                return 0;
            }
            *((f32 *)(*((u8 **)(a0 + 0x2c)) + idx * 0xc + 8)) = val;
            return 1;
        }
    }
    return 0;
}
s32 func_00330660(u8 *a0, u8 *a1, u32 a2) {
    u8 *p = a1;

    while ((u32)(p - a1) < a2 && *p != '>' && *p != '/' && p[1] != '>') {
        if (av1_g_0041e8a9[*p] & 8) {
            p++;
        } else {
            u8 *node = 0;
            p += av1_fn_00330588(&node, p, a2 - (u32)(p - a1));
            if (node != 0) {
                u8 *cur = *(u8 **)(a0 + 0x14);
                u8 *prev = 0;
                while (cur != 0) {
                    prev = cur;
                    cur = *(u8 **)(cur + 8);
                }
                if (prev != 0) {
                    *(u8 **)(prev + 8) = node;
                    *(u8 **)(node + 8) = 0;
                } else {
                    *(u8 **)(node + 8) = *(u8 **)(a0 + 0x14);
                    *(u8 **)(a0 + 0x14) = node;
                }
            }
        }
    }
    return (s32)(p - a1);
}
s32 func_00353FC8(u8 *a0, u8 *a1) {
    s32 key;
    u8 *mgr;
    u8 *res;
    u8 *vt;

    if (a1 == (u8 *)0) {
        return 0;
    }
    if (av1_fn_00353600(a1) != 0) {
        return 1;
    }
    key = *av1_fn_003535c8(a1);
    mgr = av1_fn_0034c200((const u8 *)av1_fn_003535c8(a1));
    if (mgr == (u8 *)0) {
        return 0;
    }
    res = (u8 *)0;
    vt = *(u8 **)(a1 + 0x50);
    if ((*(s32 (**)(u8 *))(vt + 0x1c))(a1 + *(s16 *)(vt + 0x18)) != 0) {
        res = av1_fn_0034fa90(mgr, key);
        if (res != (u8 *)0 && av1_fn_00353e78(a0) < *(s32 *)(a0 + 0x58)) {
            goto have_or_try;
        }
        *(s32 *)(a0 + 0x60) += 1;
        if (av1_fn_00354468(a0, a1) != 0) {
have_or_try:
            if (res != (u8 *)0 || (res = av1_fn_0034fa90(mgr, key)) != (u8 *)0) {
                av1_fn_00353610(a1, res);
                return 1;
            }
            goto check_fail;
        }
    }
    if (res != (u8 *)0) {
        av1_fn_0034fb78(mgr, res);
    }
check_fail:
    if (av1_fn_00353a88(a1) != 0) {
        av1_fn_00354110(a0, a1);
    }
    return 0;
}
s32 func_0036A118(u8 *a0, s32 a1, u8 *a2, s32 a3, u8 *t0, s32 t1, u8 *t2, s32 t3) {
    s32 diff;

    if (a1 + a3 < t1 + t3) {
        s32 over = (t1 + t3) - (a1 + a3);
        if (over >= t3) {
            t1 -= (over - t3);
            t3 = 0;
        } else {
            t3 -= over;
        }
    }
    diff = a1 - t1;
    if (t1 >= a1) {
        av1_fn_0036a260(a0, t0, a1);
        av1_fn_0036a260(a2, t0 + a1, t1 - a1);
        av1_fn_0036a260(a2 + t1 - a1, t2, t3);
    } else if (t3 >= diff) {
        av1_fn_0036a260(a0, t0, t1);
        av1_fn_0036a260(a0 + t1, t2, diff);
        av1_fn_0036a260(a2, t2 + a1 - t1, t3 - diff);
    } else {
        av1_fn_0036a260(a0, t0, t1);
        av1_fn_0036a260(a0 + t1, t2, t3);
    }
    return t1 + t3;
}
