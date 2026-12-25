#include "ps2_types.h"

extern s32 av1_fn_0021aee0(void *f);
extern s32 av1_fn_0021b000(void *f, void *buf, s32 sz, s32 flag);
extern s32 av1_fn_00286d38(void *obj, void *dst, s32 len);
extern s32 av1_fn_0028c110(const char *name, s32 a1, s32 a2);
extern s32 av1_fn_002c72c8(void *src, void *dst);
extern s32 av1_fn_00385298(const char *s1, const char *s2);
extern u32 av1_fn_002c7398(const void *src);
extern u8 *av1_fn_00287410(const char *name);
extern u8 *av1_fn_00287450(const char *name);
extern u8 av1_g_0040e318[];
extern u8 av1_g_0040e330[];
extern u8 av1_g_0040e348[];
extern u8 av1_g_0040e360[];
extern u8 av1_g_0040e378[];
extern u8 av1_g_004284c8[];
extern u8 av1_g_004284d0[];
extern u8 av1_g_004284d8[];
extern u8 av1_g_004284e0[];
extern u8 av1_g_00429670[];
extern u8 av1_g_00441408[];
extern void *av1_fn_0021aa70(const char *path, u32 *out, s32 mode);
extern void *av1_fn_0021ca78(s32 sz, s32 align, s32 pool);
extern void *av1_fn_0028d5c0(s32 a0, u8 *a1, s32 a2, u32 *a3);
extern void av1_fn_002175c8(void *a0, s32 a1, s32 a2);
extern void av1_fn_00217620(void *arg0, u8 *arg1, s32 arg2, s32 arg3);
extern void av1_fn_0021b238(void *f, s32 flag);
extern void av1_fn_0021d098(void *ptr);
extern void av1_fn_0022a6e0(void *a0, const char *fmt, ...);
extern void av1_fn_0022a730(void *a0, const char *fmt, ...);
extern void av1_fn_0022a780(void *a0, const char *fmt, ...);
extern void av1_fn_00286a30(u8 *obj);
extern void av1_fn_00286b00(void *a0, s32 a1, s32 a2);
extern void av1_fn_00286dc0(char *dst, const char *src);
extern void av1_fn_002b3428(void);
extern void av1_fn_002b35b0(void);
extern void av1_fn_002b8cc8(u8 *a0, s32 a1, s32 a2);
extern void av1_fn_002b8e88(u32 base, u8 *obj);
extern void av1_fn_002b91d0(u8 *a0);
extern void av1_fn_002b9260(u8 *a0, u8 *a1);
extern void av1_fn_002c77d0(void *self);
extern void av1_fn_002c8030(u8 *a0);
extern void av1_fn_002cd0f0(u8 *s, u8 *buf, u32 stored_len, s32 eof);
extern void av1_fn_00334750(u8 *, f32, f32);
extern void av1_fn_00334b58(u8 *, s32);
extern void av1_fn_00334bb8(u8 *, s32);
extern void av1_fn_00340270(u8 *, f32, f32);
extern void av1_fn_003402e0(u8 *, f32, f32);
extern void av1_fn_003404c8(u8 *, f32, f32, f32, f32);
extern void av1_fn_00340f90(u8 *);
extern void av1_fn_00340fc8(u8 *, s32);
extern void av1_fn_00343d20(u8 *, const char *);
extern void av1_fn_00345770(u8 *, f32);
extern void av1_fn_003457c8(u8 *, f32);
extern void av1_fn_00380c84(void *dst, const void *src, s32 len);
extern void av1_fn_00380e38(void *dst, s32 val, u32 len);

void func_0012E5E0(u8 *self, const char *str, f32 x, f32 y) {
    u8 *p = self + 432;
    av1_fn_00343d20(p, str);
    av1_fn_003457c8(p, -4.0f);
    av1_fn_00345770(p, 56.0f);
    av1_fn_00340270(p, x, y);
    av1_fn_003404c8(p, 1.0f, 1.0f, 0.0f, 1.0f);
    av1_fn_003402e0(p, 0.5f, 0.5f);
    av1_fn_00340f90(p);
    av1_fn_00340fc8(p, 0);
    av1_fn_00334750(*(u8 **)(self + 800) + 772, 0.0f, *(f32 *)(self + 528));
    av1_fn_00334750(*(u8 **)(self + 800) + 772, 0.1f, 1.0f);
    av1_fn_00334b58(*(u8 **)(self + 800) + 772, 1);
    av1_fn_00334bb8(*(u8 **)(self + 800) + 772, 0);
    av1_fn_00334750(*(u8 **)(self + 800) + 244, 0.0f, 0.2f);
    av1_fn_00334750(*(u8 **)(self + 800) + 244, 0.25f, 1.25f);
    av1_fn_00334750(*(u8 **)(self + 800) + 244, 0.5f, 1.0f);
    av1_fn_00334b58(*(u8 **)(self + 800) + 244, 1);
    av1_fn_00334bb8(*(u8 **)(self + 800) + 244, 0);
    av1_fn_00334750(*(u8 **)(self + 800) + 292, 0.0f, 0.2f);
    av1_fn_00334750(*(u8 **)(self + 800) + 292, 0.175f, 1.5f);
    av1_fn_00334750(*(u8 **)(self + 800) + 292, 0.5f, 1.0f);
    av1_fn_00334b58(*(u8 **)(self + 800) + 292, 1);
    av1_fn_00334bb8(*(u8 **)(self + 800) + 292, 0);
}
s32 func_0022C3B0(u8 *a0, s32 a1, const char *a2) {
    (void)a1;
    if (*a2 == '\0') {
        s32 v = *((s32 *)(a0 + 4));
        if (v == 0) {
            av1_fn_0022a6e0(a0, (const char *)av1_g_0040e318);
        } else if (v == 1) {
            av1_fn_0022a6e0(a0, (const char *)av1_g_0040e330);
        } else if (v == 2) {
            av1_fn_0022a6e0(a0, (const char *)av1_g_0040e348);
        } else {
            av1_fn_0022a6e0(a0, (const char *)av1_g_0040e360);
        }
    } else if (av1_fn_00385298(a2, (const char *)av1_g_004284c8) == 0) {
        *((s32 *)(a0 + 4)) = 0;
        av1_fn_0022a780(a0, (const char *)av1_g_0040e318);
    } else if (av1_fn_00385298(a2, (const char *)av1_g_004284d0) == 0) {
        *((s32 *)(a0 + 4)) = 1;
        av1_fn_0022a780(a0, (const char *)av1_g_0040e330);
    } else if (av1_fn_00385298(a2, (const char *)av1_g_004284d8) == 0) {
        *((s32 *)(a0 + 4)) = 2;
        av1_fn_0022a780(a0, (const char *)av1_g_0040e348);
    } else if (av1_fn_00385298(a2, (const char *)av1_g_004284e0) == 0) {
        *((s32 *)(a0 + 4)) = 3;
        av1_fn_0022a780(a0, (const char *)av1_g_0040e360);
    } else {
        av1_fn_0022a730(a0, (const char *)av1_g_0040e378, a2);
    }
    return 1;
}
s32 func_00286830(u8 *a0, const char *a1, s32 a2) {
    char buf[0x80];
    u32 tmp;
    u32 size;
    u8 *cached;
    void *packed;
    s32 id;
    void *fh;
    s32 ok;

    av1_fn_00286a30(a0);
    *(void **)(a0 + 0x10) = 0;
    a0[0x4] = 1;
    *(void **)(a0 + 0x0) = 0;
    *(u32 *)(a0 + 0x8) = 0;
    *(u32 *)(a0 + 0xc) = 0;

    if (a2 == 1) {
        *(void **)(a0 + 0x10) = av1_fn_0021aa70(a1, &tmp, 1);
        *(void **)(a0 + 0x14) = av1_fn_0021ca78(0x2000, 0x10, 0);
        *(u32 *)(a0 + 0x18) = 0;
        return *(void **)(a0 + 0x10) != 0;
    }

    cached = av1_fn_00287410(a1);
    if (cached != 0) {
        *(u32 *)(a0 + 0x0) = *(u32 *)(cached + 0x0);
        *(u32 *)(a0 + 0x8) = *(u32 *)(cached + 0x8);
        a0[0x4] = 0;
        *(u32 *)(a0 + 0xc) = 0;
        return 1;
    }

    packed = av1_fn_00287450(a1);
    if (packed != 0) {
        u32 sz = av1_fn_002c7398(packed);
        void *mem;
        *(u32 *)(a0 + 0x8) = sz;
        mem = av1_fn_0021ca78((s32)sz, 0x10, 0);
        *(void **)(a0 + 0x0) = mem;
        av1_fn_002c72c8(packed, mem);
        a0[0x4] = 1;
        *(u32 *)(a0 + 0xc) = 0;
        return 1;
    }

    av1_fn_00286dc0(buf, a1);
    id = av1_fn_0028c110(buf, 0, 0);
    if (id == 0) {
        fh = av1_fn_0021aa70(a1, &tmp, 0);
        if (fh == 0) {
            return 0;
        }
        size = (u32)av1_fn_0021aee0(fh);
        if ((s32)size <= 0) {
            av1_fn_0021b238(fh, 0);
            return 0;
        }
        *(void **)(a0 + 0x0) = av1_fn_0021ca78((s32)size, 0x10, 0);
        if (*(void **)(a0 + 0x0) == 0) {
            return 0;
        }
        ok = av1_fn_0021b000(fh, *(void **)(a0 + 0x0), (s32)size, 0);
        av1_fn_0021b238(fh, 0);
        if (ok == 0) {
            av1_fn_0021d098(*(void **)(a0 + 0x0));
            *(void **)(a0 + 0x0) = 0;
            return 0;
        }
    } else {
        *(void **)(a0 + 0x0) = av1_fn_0028d5c0(0x500, av1_g_00429670, id, &size);
        a0[0x4] = 0;
    }
    *(u32 *)(a0 + 0x8) = size;
    *(u32 *)(a0 + 0xc) = 0;
    return 1;
}
void func_002B1538(s32 a0) {
    void **node;
    s32 i;

    av1_fn_00380e38(av1_g_00441408, 0, 0x144);
    *(s32 *)(av1_g_00441408 + 0x2c) = 0;
    *(s32 *)(av1_g_00441408 + 0x00) = a0;
    *(void **)(av1_g_00441408 + 0x04) = av1_fn_0021ca78(a0 * 0xb0, 16, 0);
    av1_fn_002175c8(av1_g_00441408 + 0x08, 0, 4);
    av1_fn_00217620(av1_g_00441408 + 0x08, *(u8 **)(av1_g_00441408 + 0x04),
                    *(s32 *)(av1_g_00441408 + 0x00), 0xb0);
    av1_fn_002175c8(av1_g_00441408 + 0x18, 0, 4);
    node = *(void ***)(av1_g_00441408 + 0x08);
    while (node != 0) {
        node[6] = 0;
        node = (void **)node[0];
    }
    *(void **)(av1_g_00441408 + 0x34) = av1_fn_0021ca78(*(s32 *)(av1_g_00441408 + 0x00) * 0x60, 16, 0);
    *(void **)(av1_g_00441408 + 0x38) = av1_fn_0021ca78(*(s32 *)(av1_g_00441408 + 0x00) << 6, 16, 0);
    *(void **)(av1_g_00441408 + 0x3c) = av1_fn_0021ca78(*(s32 *)(av1_g_00441408 + 0x00) << 5, 16, 0);
    *(void **)(av1_g_00441408 + 0x40) = av1_fn_0021ca78(*(s32 *)(av1_g_00441408 + 0x00) << 4, 16, 0);
    av1_fn_002b3428();
    av1_fn_002b35b0();
    for (i = 0x27; i >= 0; i--) {
        ((s32 *)(av1_g_00441408 + 0x50))[i] = 0;
    }
    av1_g_00441408[0xf0] = 0;
}
s32 func_002B9348(u8 *a0, u8 *a1, u32 a2) {
    s32 i;
    s32 total = 0;
    u8 **pp = (u8 **)(a0 + 0xf0);

    u32 one = 1;

    for (i = 0; i < 4; i++, pp++) {
        u8 *obj = *pp;
        if (obj != 0 && *((s8 *)(obj + 5)) != 0 && (a2 & (one << i)) != 0) {
            u32 base = *((u32 *)(*((u8 **)(obj + 0x1c)) + 0x20));
            u32 sz;
            *((u8 *)(obj + 9)) = a1[4];
            *((u8 *)(obj + 8)) = a1[0];
            *((u32 *)(obj + 0x3c)) = *((u32 *)(a1 + 0xc));
            *((u32 *)(obj + 0x40)) = *((u32 *)(a1 + 0x10));
            *((u8 *)(obj + 6)) = a1[0x1c];
            *((u8 *)(obj + 7)) = a1[0x20];
            if (*((u32 *)(obj + 0xc)) != 0) {
                *((u32 *)(obj + 0xc)) = base + *((u32 *)(a1 + 8));
            }
            *((u32 *)(obj + 0x10)) = *((u32 *)(a1 + 0x28));
            *((u32 *)(obj + 0x14)) = *((u32 *)(a1 + 0x2c));
            *((u16 *)(obj + 0xa)) = *((u16 *)(a1 + 0x24));
            *((u8 *)(obj + 4)) = a1[0x26];
            *((u32 *)(a0 + 0x104)) = *((u32 *)(a1 + 0x18));
            av1_fn_002b91d0(obj);
            av1_fn_00380c84(*((void **)(obj + 0x44)), a1 + 0x34, *((s32 *)(obj + 0x3c)));
            av1_fn_002b9260(obj, a1);
            av1_fn_002b8e88(base, obj);
            {
                u32 extra = *((u32 *)(obj + 0x40)) + 0x34;
                sz = *((u32 *)(obj + 0x3c)) + extra;
            }
            sz += ((sz ^ 0xfU) + 1U) & 0xfU;
            a1 += sz;
            total += (s32)sz;
            av1_fn_002b8cc8(a0, i, 0);
        }
    }
    return total;
}
s32 func_002C6D98(void **a0, s8 *a1, s32 a2) {
    s8 ch;
    s32 n;

    if (*a0 == 0) {
        return -1;
    }

    while (1) {
        if (av1_fn_00286d38(*a0, &ch, 1) != 1) {
            return -1;
        }
        if (ch == '#') {
            do {
                if (av1_fn_00286d38(*a0, &ch, 1) != 1) {
                    return -1;
                }
            } while (ch != '\n');
            continue;
        }
        if ((u8)(ch - 0x21) < 0x5e) {
            break;
        }
    }

    a2--;
    n = 0;
    if (ch == '"') {
        while (av1_fn_00286d38(*a0, &ch, 1) == 1) {
            if (ch == '"') {
                break;
            }
            if (n < a2) {
                a1[n++] = ch;
            }
        }
    } else {
        while ((u8)(ch - 0x21) < 0x5e) {
            if (ch == '#') {
                av1_fn_00286b00(*a0, -1, 0);
                break;
            }
            if (n < a2) {
                a1[n++] = ch;
            }
            if (av1_fn_00286d38(*a0, &ch, 1) != 1) {
                break;
            }
        }
    }
    a1[n] = '\0';
    return n;
}
s32 func_002C8208(u8 *s, s32 flush) {
    u32 max_block_size = 0xffff;
    u32 max_start;

    if (max_block_size > *(u32 *)(s + 0xc) - 5U) {
        max_block_size = *(u32 *)(s + 0xc) - 5U;
    }

    for (;;) {
        if (*(u32 *)(s + 0x6c) <= 1) {
            av1_fn_002c8030(s);
            if (*(u32 *)(s + 0x6c) == 0 && flush == 0) {
                return 0;
            }
            if (*(u32 *)(s + 0x6c) == 0) {
                break;
            }
        }
        *(u32 *)(s + 0x64) += *(u32 *)(s + 0x6c);
        *(u32 *)(s + 0x6c) = 0;

        max_start = *(u32 *)(s + 0x54) + max_block_size;
        if (*(u32 *)(s + 0x64) == 0 || *(u32 *)(s + 0x64) >= max_start) {
            *(u32 *)(s + 0x6c) = *(u32 *)(s + 0x64) - max_start;
            *(u32 *)(s + 0x64) = max_start;
            av1_fn_002cd0f0(s,
                *(s32 *)(s + 0x54) >= 0 ? *(u8 **)(s + 0x30) + *(s32 *)(s + 0x54) : 0,
                *(u32 *)(s + 0x64) - *(u32 *)(s + 0x54),
                0);
            *(u32 *)(s + 0x54) = *(u32 *)(s + 0x64);
            av1_fn_002c77d0(*(void **)s);
            if (*(u32 *)(*(u8 **)s + 0x10) == 0) {
                return 0;
            }
        }
        if (*(u32 *)(s + 0x64) - *(u32 *)(s + 0x54) >= *(u32 *)(s + 0x24) - 0x106U) {
            av1_fn_002cd0f0(s,
                *(s32 *)(s + 0x54) >= 0 ? *(u8 **)(s + 0x30) + *(s32 *)(s + 0x54) : 0,
                *(u32 *)(s + 0x64) - *(u32 *)(s + 0x54),
                0);
            *(u32 *)(s + 0x54) = *(u32 *)(s + 0x64);
            av1_fn_002c77d0(*(void **)s);
            if (*(u32 *)(*(u8 **)s + 0x10) == 0) {
                return 0;
            }
        }
    }
    av1_fn_002cd0f0(s,
        *(s32 *)(s + 0x54) >= 0 ? *(u8 **)(s + 0x30) + *(s32 *)(s + 0x54) : 0,
        *(u32 *)(s + 0x64) - *(u32 *)(s + 0x54),
        flush == 4);
    *(u32 *)(s + 0x54) = *(u32 *)(s + 0x64);
    av1_fn_002c77d0(*(void **)s);
    if (*(u32 *)(*(u8 **)s + 0x10) == 0) {
        return flush == 4 ? 2 : 0;
    }
    return flush == 4 ? 3 : 1;
}
