#include "ps2_types.h"
#if !defined(__mips__)
#include <stdint.h>
#endif

/* Tak 1 (SLUS-20519) Sprint 6 Sony SDK Leaf Functions (0x00368000..0x0039a000).
 * Compiled with ee-gcc 2.9-ee-991111-01 (-O2 -G8 -fno-common -mips3 -mcpu=r5900 -mabi=eabi -ffunction-sections).
 */

/* --- Host MMIO shadows for PS2 hardware registers --- */
#if defined(__mips__)
#define AV1_S6SDK_REG32(addr) (*(volatile u32 *)(addr))
#define AV1_S6SDK_REG32_NV(addr) (*(u32 *)(addr))
#define AV1_S6SDK_REG8_NV(addr) (*(u8 *)(addr))
#define AV1_S6SDK_UNCACHED_PTR(addr) ((u32 *)((addr) | 0x20000000U))
#else
extern volatile u32 av1_s6sdk_mmio_dummy;
extern volatile u8 av1_s6sdk_mmio_dummy8;
extern u32 av1_s6sdk_uncached_dummy[64];
#define AV1_S6SDK_REG32(addr) (*((void)(addr), &av1_s6sdk_mmio_dummy))
#define AV1_S6SDK_REG32_NV(addr) (*((void)(addr), &av1_s6sdk_mmio_dummy))
#define AV1_S6SDK_REG8_NV(addr) (*((void)(addr), &av1_s6sdk_mmio_dummy8))
#define AV1_S6SDK_UNCACHED_PTR(addr) ((void)(addr), av1_s6sdk_uncached_dummy)
#endif

/* --- Extern globals --- */
typedef struct Av1S6SdkBuf32 {
    u32 words[8];
} Av1S6SdkBuf32;

typedef struct Av1S6SdkBuf256 {
    u32 words[64];
} Av1S6SdkBuf256;

typedef struct Av1S6SdkRing {
    s32 size;
    s32 count;
    u8 *rd;
    u8 *wr;
    u8 data[16];
} Av1S6SdkRing;

typedef struct Av1S6SdkPtrWrap {
    u32 *ptr;
    u8 pad[12];
} Av1S6SdkPtrWrap;

extern Av1S6SdkPtrWrap av1_s6sdk_00456e28;
extern Av1S6SdkPtrWrap av1_s6sdk_00456e2c;
extern Av1S6SdkPtrWrap av1_s6sdk_00456e30;
extern u32 av1_s6sdk_003e98c0[16];
extern void *av1_s6sdk_gp_0042c2c4;
extern void *av1_s6sdk_gp_0042c2e0;
extern void *av1_s6sdk_gp_0042c314;
extern u32 av1_s6sdk_0042e1f0[4];
extern u32 av1_s6sdk_003eacf4[4];
extern u32 av1_s6sdk_0045a2c0[8];
extern u32 av1_s6sdk_0045a900[8];
extern Av1S6SdkPtrWrap av1_s6sdk_0045a7e4;
extern Av1S6SdkPtrWrap av1_s6sdk_0045a7ec;
extern u8 av1_s6sdk_003e9730[256];
extern u32 av1_s6sdk_0042e1f0_vtable[4];
extern u32 av1_s6sdk_gp_00428ae0;
extern u16 av1_s6sdk_004374e4[8];
extern u8 av1_s6sdk_00441117[16];
extern f32 av1_s6sdk_00458618[4];
extern u8 av1_s6sdk_00458600[64];
extern u8 av1_s6sdk_00441308[128];
extern u8 av1_s6sdk_0041f470[16];

/* 0x00368128 (36 B) */
typedef struct Av1S6Sdk368128 {
    u32 f00;
    u32 f04;
    u32 f08;
    u8 f0c;
    u8 pad0d[3];
    u32 f10;
} Av1S6Sdk368128;

Av1S6Sdk368128 *av1_sdk_00368128(Av1S6Sdk368128 *p) {
    u32 *base = (u32 *)((u8 *)p + 4);
    base[1] = 0U;
    p->f04 = 0U;
    *((u8 *)base + 8) = 1U;
    base[3] = 0U;
    p->f00 = 0U;
    return p;
}

/* 0x0036a608 (80 B) */
void av1_sdk_0036a608(u64 *out, u64 a1, u32 a2, u64 a3, u64 t0, u64 t1, u64 t2) {
    u64 v = (a1 << 63);
    v |= ((u64)(a2 & 0xfffffff0U) << 32);
    v |= ((a3 << 32) >> 1);
    v |= ((t0 << 32) >> 4);
    v |= ((t1 << 32) >> 6);
    v |= ((t2 << 32) >> 32);
    *out = v;
}

/* 0x0036a790 (60 B) */
void av1_sdk_0036a790(u32 addr) {
    AV1_S6SDK_REG32(0x1000a030U) = addr & 0x0fffffffU;
    AV1_S6SDK_REG32(0x1000a020U) = 0U;
    AV1_S6SDK_REG32(0x1000a000U) = 0x105U;
}

/* 0x0036c880 (52 B) */
void av1_sdk_0036c880(u8 *dst, s32 len) {
    s32 i = len - 1;
    if (len != 0) {
        do {
            *dst++ = 0U;
            i--;
        } while (i != -1);
    }
}

/* 0x0036e4e0 (84 B) */
void av1_sdk_0036e4e0(u32 addr) {
    u32 *uncached = AV1_S6SDK_UNCACHED_PTR(addr);
    if (av1_s6sdk_00456e28.ptr != NULL) {
        *av1_s6sdk_00456e28.ptr = uncached[0];
    }
    if (av1_s6sdk_00456e2c.ptr != NULL) {
        *av1_s6sdk_00456e2c.ptr = uncached[1];
    }
    if (av1_s6sdk_00456e30.ptr != NULL) {
        *av1_s6sdk_00456e30.ptr = uncached[0x24];
    }
}

/* 0x0036f9a0 (84 B) */
typedef struct Av1MpegInner6F9A0 {
    u8 pad0[0x1b8];
    u32 *p1b8;
    u32 *p1bc;
    u8 pad1c0[8];
    u32 *p1c8;
    u32 *p1cc;
    u8 pad1d0[8];
    u32 *p1d8;
    u32 *p1dc;
} Av1MpegInner6F9A0;

typedef struct Av1MpegOuter6F9A0 {
    u8 pad0[0x40];
    Av1MpegInner6F9A0 *inner;
} Av1MpegOuter6F9A0;

s32 av1_sdk_0036f9a0(Av1MpegOuter6F9A0 *outer) {
    Av1MpegInner6F9A0 *in = outer->inner;
    if (in->p1b8 != NULL) { in->p1b8[10] = 0U; }
    if (in->p1c8 != NULL) { in->p1c8[10] = 0U; }
    if (in->p1d8 != NULL) { in->p1d8[10] = 0U; }
    if (in->p1bc != NULL) { in->p1bc[10] = 0U; }
    if (in->p1cc != NULL) { in->p1cc[10] = 0U; }
    if (in->p1dc != NULL) { in->p1dc[10] = 0U; }
    return 1;
}

/* 0x00372778 (40 B) */
void av1_sdk_00372778(u32 a0) {
    u32 v = AV1_S6SDK_REG32_NV(0x10002010U);
    AV1_S6SDK_REG32_NV(0x10002010U) = (v & 0xff7fffffU) | (a0 << 23);
}

/* 0x00373950 (44 B) */
void av1_sdk_00373950(u32 *ctx, u32 cmd) {
    u32 idx;
    AV1_S6SDK_REG32(0x10002000U) = cmd;
    idx = cmd >> 28;
    ctx[0x818 / 4] = av1_s6sdk_003e98c0[idx];
}

/* 0x00376030 (44 B) */
u32 av1_sdk_00376030(const u32 *p, s32 bits) {
    u32 v = p[2] + (u32)(bits >> 3);
    if (v >= p[9]) {
        v -= p[10];
    }
    return v;
}

/* 0x00377888 (36 B) */
typedef struct Av1Sdk377888Inner {
    u16 tag;
    u16 pad2;
    u32 pad4[6];
    u32 val1c;
} Av1Sdk377888Inner;

u32 av1_sdk_00377888(Av1Sdk377888Inner **pp) {
    Av1Sdk377888Inner *p = *pp;
    if (p->tag != 1U) {
        return 0U;
    }
    return p->val1c;
}

/* 0x003778b0 (8 B) */
void av1_sdk_003778b0(void *p) {
    av1_s6sdk_gp_0042c314 = p;
}

/* 0x003778b8 (8 B) */
void av1_sdk_003778b8(void *p) {
    av1_s6sdk_gp_0042c2e0 = p;
}

/* 0x00377978 (44 B) */
f32 av1_sdk_00377978(const f32 *v) {
    f32 x = v[0];
    f32 y = v[1];
    f32 z = v[2];
    f32 sum = x * x + y * y + z * z;
#if defined(__mips__)
    f32 res;
    __asm__("sqrt.s %0, %1" : "=f"(res) : "f"(sum));
    return res;
#else
    return sum;
#endif
}

/* 0x00377ae0 (32 B) */
u32 *av1_sdk_00377ae0(u32 *p, u32 a, u32 b) {
    p[0] = a;
    p[1] = b;
    p[2] = a;
    p[3] = b;
    p[4] = 0U;
    p[5] = 0U;
    return p;
}

/* 0x00377e00 (28 B) */
void av1_sdk_00377e00(u32 *p, u32 delta) {
    p[2] += delta;
    p[3] -= delta;
}

/* 0x0037c738 (40 B) */
void av1_sdk_0037c738(u32 *p, u32 addr) {
    if ((addr & 0x70000000U) == 0x70000000U) {
        addr = (addr & 0x0fffffffU) | 0x80000000U;
    }
    p[1] = addr;
}

/* 0x00389ac0 (12 B) */
void *av1_sdk_00389ac0(void) {
    return av1_s6sdk_0041f470;
}

/* 0x0038b8e0 (12 B) */
void av1_sdk_0038b8e0(void) {
    av1_s6sdk_003eacf4[0] = 0U;
}

/* 0x0038c018 (56 B) */
s32 av1_sdk_0038c018(u32 *dst, const u32 *src, u32 bytes) {
    u32 count = bytes >> 2;
    u32 i;
    for (i = 0U; i < count; ++i) {
        dst[i] = src[i];
    }
    return 0;
}

/* 0x0038c448 (60 B) */
void av1_sdk_0038c448(Av1S6SdkRing *r) {
    r->count++;
    r->wr++;
    if (r->wr == r->data + r->size) {
        r->wr = r->data;
    }
}

/* 0x0038c488 (60 B) */
void av1_sdk_0038c488(Av1S6SdkRing *r) {
    r->count--;
    r->rd++;
    if (r->rd == r->data + r->size) {
        r->rd = r->data;
    }
}

/* 0x0038d2b8 (28 B) */
void av1_sdk_0038d2b8(const u32 *a0, u32 *const *a1) {
    a1[7][a0[4]] = a0[5];
}

/* 0x0038d2e8 (24 B) */
u32 av1_sdk_0038d2e8(s32 idx) {
    return av1_s6sdk_0045a900[idx];
}

/* 0x0038dc20 (28 B) */
void av1_sdk_0038dc20(u32 *p) {
    p[6] = 0U;
    p[4] &= ~1U;
}

/* 0x003949a0 (12 B) */
u16 av1_sdk_003949a0(void) {
    return av1_s6sdk_004374e4[0];
}

/* 0x00394cb8 (8 B) */
void av1_sdk_00394cb8(u32 v) {
    av1_s6sdk_gp_00428ae0 = v;
}

/* 0x003956d0 (12 B) */
u8 av1_sdk_003956d0(void) {
    return av1_s6sdk_00441117[0];
}

/* 0x00395e80 (12 B) */
void av1_sdk_00395e80(f32 v) {
    av1_s6sdk_00458618[0] = v;
}

/* 0x00378210 (52 B) */
typedef struct Av1Sdk378210Node {
    struct Av1Sdk378210Node *next;
    u32 *val;
} Av1Sdk378210Node;

u32 *av1_sdk_00378210(Av1Sdk378210Node **head_p, u32 key) {
    Av1Sdk378210Node *cur = head_p[1];
    while (cur != NULL) {
        u32 *v = cur->val;
        if (v[1] == key) {
            return v;
        }
        cur = cur->next;
    }
    return NULL;
}

/* 0x0037bce8 (80 B) */
typedef struct Av1Sdk37BCE8Arg {
    u32 f00;
    u32 f04;
    u32 f08;
    u32 *f0c;
} Av1Sdk37BCE8Arg;

void av1_sdk_0037bce8(u32 *out, Av1Sdk37BCE8Arg *arg, const u32 *in, u32 count) {
    u32 i;
    u32 *f0c = arg->f0c;
    for (i = 0U; i < count; ++i) {
        out[i] = f0c[2] + ((in[i] - arg->f00) >> 3);
    }
}

/* 0x0038a368 (192 B): count trailing zeros (ctzsi2) */
s32 av1_sdk_0038a368(u32 *out) {
    u32 x = *out;
    s32 n;
    if ((x & 7U) != 0U) {
        if ((x & 1U) != 0U) {
            return 0;
        }
        if ((x & 2U) != 0U) {
            *out = x >> 1;
            return 1;
        }
        *out = x >> 2;
        return 2;
    }
    n = 0;
    if ((x & 0xffffU) == 0U) { n = 16; x >>= 16; }
    if ((x & 0xffU) == 0U) { n += 8; x >>= 8; }
    if ((x & 0xfU) == 0U) { n += 4; x >>= 4; }
    if ((x & 0x3U) == 0U) { n += 2; x >>= 2; }
    if ((x & 1U) == 0U) {
        x >>= 1;
        if (x == 0U) {
            return 32;
        }
        n += 1;
    }
    *out = x;
    return n;
}

/* 0x0038bbe0 (20 B) */
s32 av1_sdk_0038bbe0(u32 unused, u64 *p) {
    (void)unused;
    p[9] = 0ULL;
    *(u32 *)((u8 *)p + 4) = 0x2000U;
    return 0;
}

/* 0x0038ddc8 (76 B) */
typedef struct Av1Sdk38DDC8Inner {
    u32 key;
    u32 pad04[13];
    struct Av1Sdk38DDC8Inner *next;
} Av1Sdk38DDC8Inner;

typedef struct Av1Sdk38DDC8Node {
    u32 pad00[2];
    Av1Sdk38DDC8Inner *inner;
    u32 pad0c[2];
    struct Av1Sdk38DDC8Node *next;
} Av1Sdk38DDC8Node;

typedef struct Av1Sdk38DDC8Root {
    u32 pad00[10];
    Av1Sdk38DDC8Node *head;
} Av1Sdk38DDC8Root;

Av1Sdk38DDC8Inner *av1_sdk_0038ddc8(u32 key, Av1Sdk38DDC8Root *root) {
    Av1Sdk38DDC8Node *n = root->head;
    while (n != NULL) {
        Av1Sdk38DDC8Inner *in = n->inner;
        while (in != NULL) {
            if (in->key == key) {
                return in;
            }
            in = in->next;
        }
        n = n->next;
    }
    return NULL;
}

/* 0x00390260 (24 B): EIntr */
s32 av1_sdk_00390260(void) {
#if defined(__mips__)
    u32 sr;
    __asm__ volatile("mfc0 %0, $12" : "=r"(sr));
    sr &= 0x10000U;
    __asm__ volatile(".word 0x42000038");
    return sr != 0U;
#else
    return 1;
#endif
}

/* 0x003902c0 (52 B) */
u32 *av1_sdk_003902c0(u32 key) {
#if defined(__mips__)
    u32 *p = (u32 *)0x80000000U;
    while (*p != key) {
        p++;
    }
    return p;
#else
    (void)key;
    return NULL;
#endif
}

/* 0x003903c0 (56 B) */
s32 av1_sdk_003903c0(u32 *dst, const u32 *src, u32 bytes) {
    u32 count = bytes >> 2;
    u32 i;
    for (i = 0U; i < count; ++i) {
        dst[i] = src[i];
    }
    return 0;
}

/* 0x00390708 (56 B) */
s32 av1_sdk_00390708(u32 *dst, const u32 *src, u32 bytes) {
    u32 count = bytes >> 2;
    u32 i;
    for (i = 0U; i < count; ++i) {
        dst[i] = src[i];
    }
    return 0;
}

/* 0x00393b78 (88 B) */
void av1_sdk_00393b78(u32 unused, u32 *p) {
    u32 v = p[0];
    (void)unused;
    if ((v & 0x10000U) != 0U) {
        p[2] |= 0x30U;
        p[3] |= 0x20U;
    } else if ((v & 0x20000U) != 0U) {
        p[2] |= 0x20U;
        p[3] |= 0x400U;
    } else {
        p[2] |= 0x40U;
    }
}

/* 0x00395e90 (20 B) */
void av1_sdk_00395e90(f32 a, f32 b) {
    f32 *arr = (f32 *)av1_s6sdk_00458600;
    arr[7] = a;
    arr[8] = b;
}

/* 0x00396038 (68 B) */
typedef struct Av1Sdk396038Node {
    u32 pad00[7];
    u32 f1c;
    u32 f20;
    u32 f24;
    struct Av1Sdk396038Node *next;
} Av1Sdk396038Node;

void av1_sdk_00396038(Av1Sdk396038Node **head_p) {
    Av1Sdk396038Node *n = head_p[4];
    while (n != NULL) {
        if (n->f1c != 0U) {
            n->f1c = 0U;
        }
        if (n->f20 != 0U) {
            n->f20 = 0U;
            n->f1c = n->f24;
        }
        n = n->next;
    }
}

/* 0x00397cc0 (44 B) */
void av1_sdk_00397cc0(f32 v) {
    f32 *base = (f32 *)av1_s6sdk_00441308;
    if (v != base[0x48 / 4]) {
        base[0x48 / 4] = v;
        av1_s6sdk_00441308[0x4c] = 1U;
    }
}

/* 0x00399bf0 (52 B) */
void av1_sdk_00399bf0(Av1Sdk396038Node **head_p, s32 a1, s32 a2) {
    Av1Sdk396038Node *n = head_p[4];
    while (n != NULL) {
        if (a1 != 0) {
            n->f1c = 0U;
        }
        if (a2 != 0) {
            n->f20 = 0U;
        }
        n = n->next;
    }
}

/* 0x00399c80 (76 B) */
typedef struct Av1Sdk399C80Node {
    u32 pad00[3];
    u32 val0c;
    u32 val10;
    u32 pad14[2];
    u32 val1c;
    u32 val20;
    u32 pad24;
    struct Av1Sdk399C80Node *next;
} Av1Sdk399C80Node;

Av1Sdk399C80Node *av1_sdk_00399c80(Av1Sdk399C80Node **head_p, u32 lim) {
    Av1Sdk399C80Node *cur = (Av1Sdk399C80Node *)head_p[4];
    while (cur != NULL) {
        if (cur->val20 == 0U && cur->val1c != 0U && cur->val0c >= lim) {
            return cur;
        }
        cur = cur->next;
    }
    return NULL;
}

/* 0x00399cd0 (88 B) */
Av1Sdk399C80Node *av1_sdk_00399cd0(Av1Sdk399C80Node **head_p, u32 lim) {
    Av1Sdk399C80Node *cur = (Av1Sdk399C80Node *)head_p[4];
    while (cur != NULL) {
        if (cur->val20 == 0U && cur->val1c == 0U && cur->val10 == 0U && cur->val0c >= lim) {
            return cur;
        }
        cur = cur->next;
    }
    return NULL;
}

/* 0x00399d28 (76 B) */
Av1Sdk399C80Node *av1_sdk_00399d28(Av1Sdk399C80Node **head_p, u32 lim) {
    Av1Sdk399C80Node *cur = (Av1Sdk399C80Node *)head_p[4];
    while (cur != NULL) {
        if (cur->val20 == 0U && cur->val1c == 0U && cur->val0c >= lim) {
            return cur;
        }
        cur = cur->next;
    }
    return NULL;
}

