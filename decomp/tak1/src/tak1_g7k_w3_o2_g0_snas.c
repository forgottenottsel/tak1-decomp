#include "ps2_types.h"

extern char *func_0038102C(const char *s, s32 c);
extern f32 g_00420b20;
extern s32 func_0010b390(u8 *a0, s32 a1, s32 a2, s32 a3);
extern s32 func_0010cbc8(u8 *a0);
extern s32 func_00141438(void *a0);
extern s32 func_00381438(const char *s);
extern s32 func_003854b0(u8 *a0, u8 *a1);
extern s32 g_0044121C;
extern u16 func_0029D810(void);
extern u16 func_002A4438(void);
extern u8 *av1_fn_002b64b8(s32 a0, s32 a1, s32 a2, s32 a3, s32 a4, f32 f12, f32 f13, f32 f14, f32 f15);
extern u8 *func_0021CA78(s32 a0, s32 a1, s32 a2);
extern u8 g_00420b18[];
extern void func_0010b550(u8 *a0);
extern void func_0010b5c8(u8 *a0);
extern void func_00143928(void *a0, s32 a1);
extern void func_0020d3f0(void *a0, s32 a1);
extern void func_0020d410(void *p, s32 v);
extern void func_0038131c(u8 *dst, u8 *src);
extern void func_00381908(char *dst, const char *src, s32 n);

void func_00108d58(u8 *a0) {
    s32 done = 0;
    s32 saved = *(s32 *)(a0 + 0x20);
    f32 end = g_00420b20;

    do {
        func_0010b5c8(a0);
        if (*(f32 *)(a0 + 0xe0) == end) {
            done = 1;
        } else if (func_0010cbc8(a0) != 0 && *(s32 *)(a0 + 0x1c0) == 9) {
            if (func_0010b390(a0, 0x1c, -1, -1) != 0 &&
                func_003854b0(a0 + 0x15c, g_00420b18) != 0) {
                func_0038131c(*(u8 **)(a0 + 8) + 0x68, a0 + 0x15c);
                done = 1;
            }
        }
    } while (!done);
    *(s32 *)(a0 + 0x20) = saved;
    func_0010b550(a0);
}
s32 func_00143950(u8 *a0) {
    s32 i;
    s32 found = 0;
    s32 ret;
    u8 *flags;

    *(s32 *)(a0 + 0x40) = 0;
    func_0020d410(a0, 0);
    for (i = 0; i < 3; i++) {
        func_0020d3f0(a0, i);
    }
    i = 0;
    flags = a0 + 0x4d;
    do {
        func_00143928(a0, i);
        ret = func_00141438(a0);
        if (ret == 0) {
            flags[i] = 0;
            if (found == 0) {
                *(s32 *)(a0 + 0x44) = i;
                a0[0x4c] = 1;
            }
            found = 1;
            *(s32 *)(a0 + 0x40) = *(s32 *)(a0 + 0x40) + 1;
        } else if (ret != 2) {
            return ret;
        }
        i++;
    } while (i < 3);
    return found ? 0 : 2;
}
s32 func_0014D768(u8 *a0, f32 dt) {
    f32 delay;

    if (*(f32 *)(a0 + 0xd4) != 0.0f) {
        delay = *(f32 *)(a0 + 0xdc);
        if (delay != 0.0f) {
            if (delay > 0.0f) {
                *(f32 *)(a0 + 0xdc) = delay - dt;
                if (*(f32 *)(a0 + 0xdc) < 0.0f) {
                    *(f32 *)(a0 + 0xdc) = 0.0f;
                }
            } else if (delay < 0.0f) {
                *(f32 *)(a0 + 0xdc) = delay + dt;
                if (*(f32 *)(a0 + 0xdc) > 0.0f) {
                    *(f32 *)(a0 + 0xdc) = 0.0f;
                }
            }
        }
        if (*(f32 *)(a0 + 0xdc) == 0.0f) {
            if (((*(u8 *)(a0 + 0xf8) ^ 1) & 1) != 0) {
                return 0;
            }
            *(f32 *)(a0 + 0xd0) += *(f32 *)(a0 + 0xd4) * dt;
            if (*(f32 *)(a0 + 0xd0) <= 0.0f) {
                return 0;
            }
        }
    }
    return 1;
}
u8 *func_0028CEA8(const char *a0, s32 a1) {
    u8 *p = func_0021CA78(0x114, 0x10, 0);
    char *s;

    *(s32 *)(p + 4) = a1;
    *(s32 *)(p + 8) = 0;
    if (a1 != 0) {
        *(s32 *)(p + 0xc) = g_0044121C;
    } else {
        *(s32 *)(p + 0xc) = 0;
    }
    *(s32 *)(p + 0x10) &= ~1;
    *(s32 *)(p + 0x10) &= ~2;
    *(s32 *)(p + 0x10) &= ~4;
    func_00381908((char *)(p + 0x11), a0, 0x100);
    p[0x110] = 0;
    for (s = func_0038102C((char *)(p + 0x11), '/'); s != 0; s = func_0038102C(s, '/')) {
        *s = '\\';
    }
    *(u16 *)(p + 0) = func_0029D810();
    *(u16 *)(p + 2) = func_002A4438();
    return p;
}
s32 func_002B4610(s32 a0, s32 a1, s32 a2, s32 a3, f32 f12, f32 f13, f32 f14, f32 f15, f32 f16, f32 f17) {
    u8 *p = av1_fn_002b64b8(0, -1, 0, a2, a3, f14, f12, f13, f15);
    if (p == 0) {
        return 0;
    }
    *(s32 *)(p + 0x10) = a0;
    *(s32 *)(p + 0x14) = a1;
    *(f32 *)(p + 0x18) = f16;
    *(f32 *)(p + 0x1c) = f17;
    if (f16 == 1.0f && f17 == 0.0f) {
        *(u16 *)(p + 8) |= 0x20;
    } else if (!(f16 == 0.0f && f17 == 1.0f)) {
        *(u16 *)(p + 8) |= 0x40;
    }
    return *(s32 *)p;
}
void func_0034E768(void *self, const char *path, char *out) {
    s32 i;
    s32 j;

    (void)self;
    i = func_00381438(path) - 1;
    while (i > 0 && path[i] != '\\') {
        i--;
    }
    if (path[i] == '\\') {
        i++;
    }
    j = 0;
    while (path[i] != '\0' && path[i] != '.') {
        out[j] = path[i];
        i++;
        j++;
    }
    out[j] = '\0';
}
void func_0034F210(void *self, const char *path, char *out) {
    s32 i;
    s32 j;

    (void)self;
    i = func_00381438(path) - 1;
    while (i > 0 && path[i] != '\\') {
        i--;
    }
    if (path[i] == '\\') {
        i++;
    }
    j = 0;
    while (path[i] != '\0' && path[i] != '.') {
        out[j] = path[i];
        i++;
        j++;
    }
    out[j] = '\0';
}
