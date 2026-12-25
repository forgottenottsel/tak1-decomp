#include "ps2_types.h"

extern char *func_0021D208(s32 size);
extern const char g_00428568[];
extern s32 av1_fn_0036d838(s32 port, s32 slot, const u8 *src);
extern s32 av1_fn_003821d0(char *str, const char *fmt, ...);
extern s32 func_002D2FC8(u32 a0, const char *a1, u32 a2);
extern s32 func_00381438(const char *s);
extern u32 func_002D2BE0(void);
extern u32 func_002D2D98(u32 a0, const char *a1);
extern u64 av1_fn_00212798(f32 arg_a);
extern u8 av1_g_004285b0[];
extern u8 av1_g_004442a8[];
extern u8 av1_g_004458c0[];
extern u8 g_00422058[];
extern u8 g_00429F60[];
extern u8 g_0044e7c0[];
extern void *av1_fn_0019d770(const u8 *a0);
extern void *av1_fn_0019d7a0(const u8 *a0);
extern void *av1_fn_0019d800(u8 *self);
extern void av1_fn_002c3920(u8 *obj, void *a1, void *a2, void *a3, u8 *t0);
extern void av1_fn_002c3a80(u8 *obj, void *a1, void *a2, void *a3, u8 *t0);
extern void func_0021D348(void *a0);
extern void func_0022CEB0(char *a0);
extern void func_0025D340(u8 *a0);
extern void func_0025D350(u8 *a0);
extern void func_00369d90(u8 *a0, u8 **a1, s32 *a2, u8 **a3, s32 *t0);
extern void func_00369e40(void *arg0, u32 arg1);
extern void func_00380EF8(char *dst, const char *src);
extern void func_00380c84(void *dst, void *src, s32 size);
extern void func_0038131C(char *dst, const char *src);

void func_0019E6F8(u8 *a0, s32 a1)
{
    void *target;

    if ((*(u32 *)(a0 + 0x5ac) & 0x38) == 0) {
        return;
    }

    switch (a1) {
    case 0:
        target = av1_fn_0019d770(a0);
        break;
    case 1:
        target = av1_fn_0019d7a0(a0);
        break;
    default:
        target = 0;
        break;
    }

    if (target == 0) {
        return;
    }

    if (*(u32 *)(a0 + 0x5ac) & 0x10) {
        av1_fn_002c3920(av1_g_004442a8, target, av1_fn_0019d800(a0), *(void **)(a0 + 0x568), a0 + 0x200);
    } else if (*(u32 *)(a0 + 0x5ac) & 0x20) {
        av1_fn_002c3a80(av1_g_004442a8, target, av1_fn_0019d800(a0), a0, *(u8 **)(a0 + 0x568));
    }

    if (*(u32 *)(a0 + 0x5ac) & 0x8) {
        av1_fn_002c3920(av1_g_004442a8, target, av1_fn_0019d800(a0), a0, 0);
    }
}
void func_001C8948(void *a0) {
    char buf[64];
    u32 h;
    u32 id;

    func_0038131C(buf, *(const char **)((u8 *)a0 + 4));
    if (buf[func_00381438(buf) - 1] == 'A' || buf[func_00381438(buf) - 1] == 'a') {
        buf[func_00381438(buf) - 1] = 'b';
    } else if (buf[func_00381438(buf) - 1] == 'B' || buf[func_00381438(buf) - 1] == 'b') {
        buf[func_00381438(buf) - 1] = 'a';
    }
    h = func_002D2BE0();
    id = func_002D2D98(func_002D2BE0(), (const char *)g_00422058);
    func_002D2FC8(h, buf, id);
}
void *func_0022E468(void *a0, void *a1) {
    u8 *p = (u8 *)a0;

    if ((*((s32 *)p) >> 1) & 1) {
        return 0;
    }
    if (p[0x44] != 0) {
        av1_fn_003821d0((char *)a1, (const char *)av1_g_004285b0,
                        av1_fn_00212798((*(f32 **)(p + 0x40))[0]),
                        av1_fn_00212798((*(f32 **)(p + 0x40))[1]),
                        av1_fn_00212798((*(f32 **)(p + 0x40))[2]));
    } else {
        av1_fn_003821d0((char *)a1, (const char *)av1_g_004285b0,
                        av1_fn_00212798((*(f32 **)(p + 0x40))[0]),
                        av1_fn_00212798((*(f32 **)(p + 0x40))[1]),
                        av1_fn_00212798((*(f32 **)(p + 0x40))[2]));
    }
    return a1;
}
void func_00297138(void *a0, s32 a1) {
    u8 *p = (u8 *)a0;
    u32 i;
    u8 *hdr = *(u8 **)(p + 4);
    for (i = 0; i < *(u16 *)(hdr + 0x32); i++) {
        u32 count = *(u16 *)(*(u8 **)(hdr + 0x18) + i * 0x18 + 0x14);
        u32 j;
        func_0025D340(*(u8 **)(p + 0x14) + i * 4);
        for (j = 0; j < count; j++) {
            u8 *sub = *(u8 **)(*(u8 **)(p + 0x14) + i * 4);
            *(s32 *)(*(u8 **)(sub + 0x28) + (*(s32 *)(sub + 0x2c) * j + *(s32 *)(sub + 0x54))) = a1;
        }
        func_0025D350(*(u8 **)(p + 0x14) + i * 4);
        hdr = *(u8 **)(p + 4);
    }
}
s32 func_002C4438(void *a0, const char *a1) {
    char **p = (char **)a0;
    p[2] = p[1];
    p[1] = p[0];
    if (a1 != 0) {
        s32 len;
        if (a1[0] == '\0') {
            return 1;
        }
        len = func_00381438(p[0]) + func_00381438(a1);
        p[0] = func_0021D208(len + 2);
        if (p[0] == 0) {
            return 0;
        }
        func_0038131C(p[0], p[1]);
        func_00380EF8(p[0], a1);
        if (p[0][func_00381438(p[0]) - 1] == '\\') {
            return 1;
        }
        if (p[0][func_00381438(p[0]) - 1] != '/') {
            func_00380EF8(p[0], (const char *)g_00429F60);
        }
    }
    return 1;
}
s32 func_002DA400(u8 *a0, s32 a1) {
    u8 *p;
    u8 prev[2];

    if (a0[0x6e] == 0) {
        return 0;
    }
    if (a0[0x447c] == 0) {
        return 0;
    }
    if (*(s32 *)(a0 + 0x4480) != 0) {
        return 0;
    }
    p = av1_g_004458c0 + *(s32 *)(a0 + 0x4474) * 0x440 + *(s32 *)(a0 + 0x4478) * 0x110 + 0x100;
    prev[0] = p[0];
    prev[1] = p[1];
    p[0] = (u8)((a1 >> 8) & 1);
    p[1] = (u8)a1;
    if (p[0] != prev[0] || (u8)a1 != prev[1]) {
        av1_fn_0036d838(*(s32 *)(a0 + 0x4474), *(s32 *)(a0 + 0x4478), p);
        *(s32 *)(a0 + 0x4480) = 0;
    }
    return 1;
}
s32 func_00369448(s32 a0, u8 *a1) {
    u8 *p0;
    s32 s0;
    u8 *p1;
    s32 s1;
    s32 rem;
    (void)a0;

    func_00369d90(g_0044e7c0, &p0, &s0, &p1, &s1);
    *(s32 *)(a1 + 0xc) -= 4;
    *(u8 **)(a1 + 8) += 4;
    if ((u32)(s0 + s1) < (u32)*(s32 *)(a1 + 0xc)) {
        return 0;
    }
    rem = *(s32 *)(a1 + 0xc) - s0;
    if (rem > 0) {
        func_00380c84(p0, *(u8 **)(a1 + 8), *(s32 *)(a1 + 0xc) - rem);
        func_00380c84(p1, *(u8 **)(a1 + 8) + (*(s32 *)(a1 + 0xc) - rem), rem);
    } else {
        func_00380c84(p0, *(u8 **)(a1 + 8), *(s32 *)(a1 + 0xc));
    }
    func_00369e40(g_0044e7c0, (u32)*(s32 *)(a1 + 0xc));
    return 1;
}
