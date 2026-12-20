#include "ps2_types.h"

/* Tak 1 (SLUS-20519) Sprint 8 GameCore (-O0 -snas -G0 -mno-split-addresses -mno-check-zero-division -fno-common). */

typedef struct Av1S8O0Obj14 {
    u8 pad0[0x14];
    f32 f14[8];
} Av1S8O0Obj14;

typedef struct Av1S8O0Obj08 {
    u8 pad0[0x08];
    f32 f08[8];
} Av1S8O0Obj08;

typedef struct Av1S8O0Node {
    u32 f00;
    f32 f04;
    f32 f08;
    f32 f0c;
    f32 f10;
    f32 f14;
    f32 f18;
    f32 f1c;
    u32 f20;
    struct Av1S8O0Node *f24;
} Av1S8O0Node;

typedef struct Av1S8O0SubEntry {
    u32 f00;
    u32 f04;
} Av1S8O0SubEntry;

typedef struct Av1S8O0Sub64 {
    u8 pad0[0x18];
    Av1S8O0SubEntry entries[8];
} Av1S8O0Sub64;

typedef struct Av1S8O0Head {
    u8 pad0[0x14];
    f32 f14;
    f32 f18;
    f32 f1c;
    u8 pad20[0x04];
    f32 f24;
    u8 pad28[0x2c];
    u32 f54;
    u8 pad58[0x0c];
    Av1S8O0Sub64 *f64;
    u8 pad68[0x104];
    Av1S8O0Node *f16c;
    u32 f170;
    u32 f174;
    u32 f178;
} Av1S8O0Head;

#if !defined(__mips__)
#include <string.h>

extern u8 *av1_s8gc_ptr32_read(const void *base, s32 off);
extern void av1_s8gc_ptr32_write(void *base, s32 off, const void *p);

static __attribute__((unused)) inline u8 av1_s8gc_o0_rd_u8(const void *b, s32 o) { u8 v = 0U; if (b != NULL) memcpy(&v, (const u8 *)b + o, sizeof(v)); return v; }
static __attribute__((unused)) inline s32 av1_s8gc_o0_rd_s32(const void *b, s32 o) { s32 v = 0; if (b != NULL) memcpy(&v, (const u8 *)b + o, sizeof(v)); return v; }
static __attribute__((unused)) inline u32 av1_s8gc_o0_rd_u32(const void *b, s32 o) { u32 v = 0U; if (b != NULL) memcpy(&v, (const u8 *)b + o, sizeof(v)); return v; }
static __attribute__((unused)) inline f32 av1_s8gc_o0_rd_f32(const void *b, s32 o) { f32 v = 0.0f; if (b != NULL) memcpy(&v, (const u8 *)b + o, sizeof(v)); return v; }
static __attribute__((unused)) inline void av1_s8gc_o0_wr_u32(void *b, s32 o, u32 v) { if (b != NULL) memcpy((u8 *)b + o, &v, sizeof(v)); }
static __attribute__((unused)) inline void av1_s8gc_o0_wr_f32(void *b, s32 o, f32 v) { if (b != NULL) memcpy((u8 *)b + o, &v, sizeof(v)); }

#define AV1_S8O0_OFF(b, o)          ((b) != NULL ? (u8 *)(b) + (s32)(o) : (u8 *)NULL)
#define AV1_S8O0_RD_PTR(b, o)       av1_s8gc_ptr32_read((b), (o))
#define AV1_S8O0_WR_PTR(b, o, v)    av1_s8gc_ptr32_write((b), (o), (v))
#define AV1_S8O0_RD_U32(b, o)       av1_s8gc_o0_rd_u32((b), (o))
#define AV1_S8O0_RD_F32(b, o)       av1_s8gc_o0_rd_f32((b), (o))
#define AV1_S8O0_WR_U32(b, o, v)    av1_s8gc_o0_wr_u32((b), (o), (v))
#define AV1_S8O0_WR_F32(b, o, v)    av1_s8gc_o0_wr_f32((b), (o), (v))
#else
#define AV1_S8O0_OFF(b, o)          ((u8 *)(b) + (o))
#define AV1_S8O0_RD_PTR(b, o)       (*(u8 **)((u8 *)(b) + (o)))
#define AV1_S8O0_WR_PTR(b, o, v)    (*(const void **)((u8 *)(b) + (o)) = (const void *)(v))
#define AV1_S8O0_RD_U32(b, o)       (*(u32 *)((const u8 *)(b) + (o)))
#define AV1_S8O0_RD_F32(b, o)       (*(f32 *)((const u8 *)(b) + (o)))
#define AV1_S8O0_WR_U32(b, o, v)    (*(u32 *)((u8 *)(b) + (o)) = (v))
#define AV1_S8O0_WR_F32(b, o, v)    (*(f32 *)((u8 *)(b) + (o)) = (v))
#endif

extern f32 av1_s8gc_g_0042b840;
extern f32 av1_s8gc_g_0042b844;
extern f32 av1_s8gc_g_0042b860;
extern f32 av1_s8gc_g_0042b864;
extern u8 av1_s8gc_g_0042d300[];
extern u8 av1_s8gc_g_0042c400[];
extern u8 av1_s8gc_g_0042cdf0[];
extern void *av1_s8gc_ro_003da120[];

extern void av1_s8gc_c_00100448_vp(void *);
extern void av1_s8gc_c_001009f8_vpu(void *, u32);
extern void av1_s8gc_c_00100db8_vpfii(void *, f32, s32, s32);
extern s32 av1_s8gc_c_00101800_vpi(void *, s32);
extern s32 av1_s8gc_c_00104a58_ii(s32, s32);
extern f32 av1_s8gc_c_00104c40_ff(f32);
extern void av1_s8gc_c_00105100_vpuu(void *, u32, u32);
extern f32 av1_s8gc_c_001051a0_ff(f32);
extern s32 av1_s8gc_c_001c2978_ipp(s32, void *);
extern void av1_s8gc_c_001c2a50_vppp(s32, f32 *, f32 *);
extern void *av1_s8gc_c_0021d158_pu(u32);
extern void av1_s8gc_c_0021d2b8_vp(void *);
extern s32 av1_s8gc_c_002c5ee0_ipii(void *, s32, s32);
extern void av1_s8gc_c_00333648_vp(void *);
extern void av1_s8gc_c_00380e38_vpui(void *, s32, u32);
extern void av1_s8gc_c_00380ef8_vpp(void *, const void *);
extern u32 av1_s8gc_c_00381438_ip(const void *);

Av1S8O0Node *av1_s8gc_001010f0(register Av1S8O0Head *a0) {
#if defined(__mips__)
    Av1S8O0Node *p = a0->f16c;
    if (p != NULL) {
        while (p->f24 != NULL) {
            p = p->f24;
        }
    }
    return p;
#else
    Av1S8O0Node *p = (Av1S8O0Node *)AV1_S8O0_RD_PTR(a0, 0x16c);
    if (p != NULL) {
        while (AV1_S8O0_RD_PTR(p, 0x24) != NULL) {
            p = (Av1S8O0Node *)AV1_S8O0_RD_PTR(p, 0x24);
        }
    }
    return p;
#endif
}

void av1_s8gc_00101008(register void *a0, f32 a1, s32 a2) {
    av1_s8gc_c_00100db8_vpfii(a0, a1, a2, 0);
}

void av1_s8gc_00100340(register Av1S8O0Head *a0, s32 a1) {
#if defined(__mips__)
    if (a0->f16c != NULL) {
        Av1S8O0Node *p = a0->f16c;
        while (p != NULL) {
            Av1S8O0Node *next = p->f24;
            av1_s8gc_c_0021d2b8_vp(p);
            p = next;
        }
        a0->f16c = NULL;
    }
    av1_s8gc_c_00101800_vpi(a0, a1);
    *(u32 *)&a0->f14 = 0U;
    *(u32 *)&a0->f18 = 0U;
    *(u32 *)&a0->f1c = 0U;
    a0->f24 = 1.0f;
    av1_s8gc_c_00105100_vpuu(a0, 0U, 0U);
    if (a0->f64 != NULL) {
        av1_s8gc_00101008(a0, 0.0f, a1);
    }
    av1_s8gc_c_00333648_vp((u8 *)a0 + 0x40);
    a0->f170 = 0U;
    a0->f174 = 0U;
    a0->f178 = 0U;
#else
    if (AV1_S8O0_RD_PTR(a0, 0x16c) != NULL) {
        u8 *p = AV1_S8O0_RD_PTR(a0, 0x16c);
        while (p != NULL) {
            u8 *next = AV1_S8O0_RD_PTR(p, 0x24);
            av1_s8gc_c_0021d2b8_vp(p);
            p = next;
        }
        AV1_S8O0_WR_PTR(a0, 0x16c, NULL);
    }
    av1_s8gc_c_00101800_vpi(a0, a1);
    AV1_S8O0_WR_U32(a0, 0x14, 0U);
    AV1_S8O0_WR_U32(a0, 0x18, 0U);
    AV1_S8O0_WR_U32(a0, 0x1c, 0U);
    AV1_S8O0_WR_F32(a0, 0x24, 1.0f);
    av1_s8gc_c_00105100_vpuu(a0, 0U, 0U);
    if (AV1_S8O0_RD_PTR(a0, 0x64) != NULL) {
        av1_s8gc_00101008(a0, 0.0f, a1);
    }
    av1_s8gc_c_00333648_vp(AV1_S8O0_OFF(a0, 0x40));
    AV1_S8O0_WR_U32(a0, 0x170, 0U);
    AV1_S8O0_WR_U32(a0, 0x174, 0U);
    AV1_S8O0_WR_U32(a0, 0x178, 0U);
#endif
}

void av1_s8gc_00100448(register Av1S8O0Head *a0) {
    Av1S8O0Node *p = av1_s8gc_001010f0(a0);
#if defined(__mips__)
    if (p == NULL) {
        p = (Av1S8O0Node *)av1_s8gc_c_0021d158_pu(0x28U);
        av1_s8gc_c_00380e38_vpui(p, 0, 0x28U);
        a0->f16c = p;
        p->f20 = a0->f54;
        p->f08 = a0->f14;
        p->f0c = a0->f18;
        p->f10 = a0->f1c;
        p->f14 = a0->f14;
        p->f18 = a0->f18;
        p->f1c = a0->f1c;
    }
    if (p->f00 != 0U) {
        p->f14 = a0->f14;
        p->f18 = a0->f18;
        p->f1c = a0->f1c;
    } else {
        p->f08 = a0->f14;
        p->f0c = a0->f18;
        p->f10 = a0->f1c;
        p->f14 = a0->f14;
        p->f18 = a0->f18;
        p->f1c = a0->f1c;
    }
#else
    if (p == NULL) {
        p = (Av1S8O0Node *)av1_s8gc_c_0021d158_pu(0x28U);
        av1_s8gc_c_00380e38_vpui(p, 0, 0x28U);
        AV1_S8O0_WR_PTR(a0, 0x16c, p);
        AV1_S8O0_WR_U32(p, 0x20, AV1_S8O0_RD_U32(a0, 0x54));
        AV1_S8O0_WR_F32(p, 0x8, AV1_S8O0_RD_F32(a0, 0x14));
        AV1_S8O0_WR_F32(p, 0xc, AV1_S8O0_RD_F32(a0, 0x18));
        AV1_S8O0_WR_F32(p, 0x10, AV1_S8O0_RD_F32(a0, 0x1c));
        AV1_S8O0_WR_F32(p, 0x14, AV1_S8O0_RD_F32(a0, 0x14));
        AV1_S8O0_WR_F32(p, 0x18, AV1_S8O0_RD_F32(a0, 0x18));
        AV1_S8O0_WR_F32(p, 0x1c, AV1_S8O0_RD_F32(a0, 0x1c));
    }
    if (AV1_S8O0_RD_U32(p, 0x0) != 0U) {
        AV1_S8O0_WR_F32(p, 0x14, AV1_S8O0_RD_F32(a0, 0x14));
        AV1_S8O0_WR_F32(p, 0x18, AV1_S8O0_RD_F32(a0, 0x18));
        AV1_S8O0_WR_F32(p, 0x1c, AV1_S8O0_RD_F32(a0, 0x1c));
    } else {
        AV1_S8O0_WR_F32(p, 0x8, AV1_S8O0_RD_F32(a0, 0x14));
        AV1_S8O0_WR_F32(p, 0xc, AV1_S8O0_RD_F32(a0, 0x18));
        AV1_S8O0_WR_F32(p, 0x10, AV1_S8O0_RD_F32(a0, 0x1c));
        AV1_S8O0_WR_F32(p, 0x14, AV1_S8O0_RD_F32(a0, 0x14));
        AV1_S8O0_WR_F32(p, 0x18, AV1_S8O0_RD_F32(a0, 0x18));
        AV1_S8O0_WR_F32(p, 0x1c, AV1_S8O0_RD_F32(a0, 0x1c));
    }
#endif
}

void av1_s8gc_001005a0(register Av1S8O0Obj14 *a0, s32 a1, f32 a2) {
#if defined(__mips__)
    a0->f14[a1] += a2 * AV1_S8O0_RD_F32(a0, 0x24);
#else
    AV1_S8O0_WR_F32(a0, 0x14 + (a1 * 4),
        AV1_S8O0_RD_F32(a0, 0x14 + (a1 * 4)) + a2 * AV1_S8O0_RD_F32(a0, 0x24));
#endif
    av1_s8gc_c_00100448_vp(a0);
}

void av1_s8gc_00100628(register Av1S8O0Obj14 *a0, s32 a1, f32 a2) {
#if defined(__mips__)
    a0->f14[a1] = a2;
#else
    AV1_S8O0_WR_F32(a0, 0x14 + (a1 * 4), a2);
#endif
    av1_s8gc_c_00100448_vp(a0);
}

extern f32 av1_s8gc_00104bc0(register f32 a0);
extern f32 av1_s8gc_00104c00(register f32 a0);
extern f32 av1_s8gc_00104c40(register f32 a0);

void av1_s8gc_00100690(register Av1S8O0Obj14 *a0, s32 a1, f32 a2) {
#if defined(__mips__)
    a0->f14[a1] += av1_s8gc_00104c00(av1_s8gc_c_00104c40_ff(av1_s8gc_00104bc0(a2 - a0->f14[a1])));
#else
    f32 cur = AV1_S8O0_RD_F32(a0, 0x14 + (a1 * 4));
    f32 d = av1_s8gc_c_00104c40_ff((a2 - cur) * av1_s8gc_g_0042b860) * av1_s8gc_g_0042b864;
    AV1_S8O0_WR_F32(a0, 0x14 + (a1 * 4), cur + d);
#endif
    av1_s8gc_c_00100448_vp(a0);
}

void av1_s8gc_00100750(register Av1S8O0Obj08 *a0, s32 a1, f32 a2) {
#if defined(__mips__)
    a0->f08[a1] = a2;
#else
    AV1_S8O0_WR_F32(a0, 0x8 + (a1 * 4), a2);
#endif
}

void av1_s8gc_00100bc8(register u8 *a0) {
    AV1_S8O0_WR_U32(a0, 0x20, 0U);
}

void av1_s8gc_00100bf0(register u8 *a0, const u32 *a1) {
    while (*a1 != 0U) {
        av1_s8gc_c_001009f8_vpu(a0, *a1);
        a1++;
    }
}

void av1_s8gc_00100c70(register Av1S8O0Head *a0, Av1S8O0Sub64 *a1) {
    Av1S8O0Node *p;
#if defined(__mips__)
    register Av1S8O0Node *tail __asm__("$17");
    a0->f64 = a1;
    p = av1_s8gc_001010f0(a0);
    if (p == NULL || (p != NULL && p->f00 != 0U)) {
        p = (Av1S8O0Node *)av1_s8gc_c_0021d158_pu(0x28U);
        av1_s8gc_c_00380e38_vpui(p, 0, 0x28U);
        if (a0->f16c == NULL) {
            a0->f16c = p;
        }
        tail = av1_s8gc_001010f0(a0);
        tail->f24 = p;
        p->f20 = a0->f54;
        p->f08 = a0->f14;
        p->f0c = a0->f18;
        p->f10 = a0->f1c;
        p->f14 = a0->f14;
        p->f18 = a0->f18;
        p->f1c = a0->f1c;
    }
    p->f00 = *(u32 *)&a1;
    p->f04 = 0.0f;
    p->f24 = NULL;
#else
    AV1_S8O0_WR_PTR(a0, 0x64, a1);
    p = av1_s8gc_001010f0(a0);
    if (p == NULL || AV1_S8O0_RD_U32(p, 0x0) != 0U) {
        Av1S8O0Node *tail;
        p = (Av1S8O0Node *)av1_s8gc_c_0021d158_pu(0x28U);
        av1_s8gc_c_00380e38_vpui(p, 0, 0x28U);
        if (AV1_S8O0_RD_PTR(a0, 0x16c) == NULL) {
            AV1_S8O0_WR_PTR(a0, 0x16c, p);
        }
        tail = av1_s8gc_001010f0(a0);
        AV1_S8O0_WR_PTR(tail, 0x24, p);
        AV1_S8O0_WR_U32(p, 0x20, AV1_S8O0_RD_U32(a0, 0x54));
        AV1_S8O0_WR_F32(p, 0x8, AV1_S8O0_RD_F32(a0, 0x14));
        AV1_S8O0_WR_F32(p, 0xc, AV1_S8O0_RD_F32(a0, 0x18));
        AV1_S8O0_WR_F32(p, 0x10, AV1_S8O0_RD_F32(a0, 0x1c));
        AV1_S8O0_WR_F32(p, 0x14, AV1_S8O0_RD_F32(a0, 0x14));
        AV1_S8O0_WR_F32(p, 0x18, AV1_S8O0_RD_F32(a0, 0x18));
        AV1_S8O0_WR_F32(p, 0x1c, AV1_S8O0_RD_F32(a0, 0x1c));
    }
    AV1_S8O0_WR_PTR(p, 0x0, a1);
    AV1_S8O0_WR_U32(p, 0x4, 0U);
    AV1_S8O0_WR_PTR(p, 0x24, NULL);
#endif
}

void av1_s8gc_00101060(register Av1S8O0Head *a0, f32 a1) {
    Av1S8O0Node *p = av1_s8gc_001010f0(a0);
    if (p != NULL) {
#if defined(__mips__)
        p->f04 += a1;
        p->f14 = a0->f14;
        p->f18 = a0->f18;
        p->f1c = a0->f1c;
#else
        AV1_S8O0_WR_F32(p, 0x4, AV1_S8O0_RD_F32(p, 0x4) + a1);
        AV1_S8O0_WR_F32(p, 0x14, AV1_S8O0_RD_F32(a0, 0x14));
        AV1_S8O0_WR_F32(p, 0x18, AV1_S8O0_RD_F32(a0, 0x18));
        AV1_S8O0_WR_F32(p, 0x1c, AV1_S8O0_RD_F32(a0, 0x1c));
#endif
    }
}

f32 av1_s8gc_00101cd0(s32 a0, s32 a1) {
    f32 res = 0.0f;
    f32 v0;
    f32 v1;
    av1_s8gc_c_001c2a50_vppp(a0, &v0, &v1);
    switch (a1) {
    case 0:
        res = v0;
        break;
    case 1:
        res = v1;
        break;
    case 2:
        break;
    }
    return res;
}

f32 av1_s8gc_00102b88(f32 a0, f32 a1) {
    f32 d = 0.0f;
    d = a1 - a0;
    return d;
}

s32 av1_s8gc_00102bd8(s32 a0) {
    s32 x = a0;
    if (x < 0) {
        x = (x - 180) / 360;
    } else {
        x = (x + 180) / 360;
    }
    return x;
}

s32 av1_s8gc_00102c58(s32 a0) {
    s32 x = a0;
    if (x < 0) {
        x = (x - 90) / 180;
    } else {
        x = (x + 90) / 180;
    }
    return x;
}

void av1_s8gc_00102d20(const char *a0) {
    u8 *buf = av1_s8gc_g_0042d300;
    if (av1_s8gc_c_00381438_ip(a0) + av1_s8gc_c_00381438_ip(buf) > 0x400U) {
        av1_s8gc_g_0042c400[0] = 1U;
    }
    if (av1_s8gc_g_0042c400[0] == 0U) {
        av1_s8gc_c_00380ef8_vpp(buf, a0);
    }
}

void *av1_s8gc_00102db8(void) {
    return av1_s8gc_ro_003da120[av1_s8gc_c_002c5ee0_ipii(av1_s8gc_g_0042cdf0, 1, 14) - 1];
}

u8 *av1_s8gc_00102e20(u8 a0) {
    (void)a0;
    return av1_s8gc_g_0042d300;
}

f32 av1_s8gc_00102e58(f32 a0) {
    if (a0 < 1.0f) {
        a0 = a0 + 0.5f;
    } else if (a0 < 6.0f) {
        a0 = (a0 - 1.0f) * 0.2f;
        a0 = a0 * 1.5f + 1.5f;
    } else {
        a0 = a0 * 0.5f;
    }
    return a0;
}

s32 av1_s8gc_00104460(register void *a0) {
    s32 x = 0;
    (void)a0;
    x += 0x50;
    return x;
}

f32 av1_s8gc_00104bc0(register f32 a0) {
    return a0 * av1_s8gc_g_0042b860;
}

f32 av1_s8gc_00104c00(register f32 a0) {
    return a0 * av1_s8gc_g_0042b864;
}

f32 av1_s8gc_00104c40(register f32 a0) {
    if (a0 > 1000.0f || a0 < -1000.0f) {
        a0 = 0.0f;
    }
    while (a0 < -av1_s8gc_g_0042b840) {
        a0 += av1_s8gc_g_0042b844;
    }
    while (a0 > av1_s8gc_g_0042b840) {
        a0 -= av1_s8gc_g_0042b844;
    }
    return a0;
}

f32 av1_s8gc_00104d30(register f32 a0) {
    return av1_s8gc_00104c00(av1_s8gc_c_00104c40_ff(av1_s8gc_00104bc0(a0)));
}

f32 av1_s8gc_00104d98(register f32 a0) {
    return av1_s8gc_c_001051a0_ff(a0 * av1_s8gc_g_0042b860);
}

u32 av1_s8gc_00104e38(register u32 a0) {
    return a0;
}

u32 *av1_s8gc_00105068(register u32 *a0) {
    a0[0] = 0U;
    a0[1] = 0U;
    return a0;
}

void av1_s8gc_001050a0(register void *a0, register u32 a1) {
    if ((a1 & 1U) != 0U) {
        av1_s8gc_c_0021d2b8_vp(a0);
        return;
    }
}

u32 av1_s8gc_00105130(register const u32 *a0) {
    return a0[0];
}

u32 av1_s8gc_00105168(register const u32 *a0) {
    return a0[1];
}

void av1_s8gc_00105850(void) {
    av1_s8gc_c_00104a58_ii(1, 0xffff);
}
