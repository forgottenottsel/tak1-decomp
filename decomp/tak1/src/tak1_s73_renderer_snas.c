#include "ps2_types.h"

#if defined(__mips__)
#define AV1_S73_FN2VP(f) ((void *)(f))
#define AV1_S73_I2VP(x)  ((void *)(x))
#else
#include <stdint.h>
#define AV1_S73_FN2VP(f) ((void *)(uintptr_t)(f))
#define AV1_S73_I2VP(x)  ((void *)(intptr_t)(x))
#endif

/* Tak 1 (SLUS-20519) Sprint 7.3 Renderer / Scene / Scripts (-O2 -G0 -snas -fno-common). */

#if !defined(__mips__)
#include <stdint.h>
#include <string.h>
typedef void (*Av1S73RnAnyFn)(void);
typedef void (*Av1S73RnOpCb3)(void *, s32, u32);
extern void av1_s73rn_ptr32_write(void *base, s32 off, const void *val);
extern void *av1_s73rn_ptr32_read(const void *base, s32 off);
extern void *av1_s73rn_ptr_read(const void *base, s32 off);
extern void av1_s73rn_fn32_write(void *base, s32 off, Av1S73RnAnyFn fn);
extern Av1S73RnAnyFn av1_s73rn_fn32_read(const void *base, s32 off);

static inline u8 *av1_s73rn_sn_off(void *base, s32 off) {
    return (base != NULL) ? ((u8 *)base + (s64)off) : NULL;
}
static inline s32 av1_s73rn_sn_rd_s32(const void *base, s32 off) {
    s32 v = 0;
    if (base != NULL) { memcpy(&v, (const u8 *)base + (s64)off, sizeof(v)); }
    return v;
}
static inline u32 av1_s73rn_sn_rd_u32(const void *base, s32 off) {
    u32 v = 0U;
    if (base != NULL) { memcpy(&v, (const u8 *)base + (s64)off, sizeof(v)); }
    return v;
}
static inline u64 av1_s73rn_sn_rd_u64(const void *base, s32 off) {
    u64 v = 0ULL;
    if (base != NULL) { memcpy(&v, (const u8 *)base + (s64)off, sizeof(v)); }
    return v;
}
static inline f32 av1_s73rn_sn_rd_f32(const void *base, s32 off) {
    f32 v = 0.0f;
    if (base != NULL) { memcpy(&v, (const u8 *)base + (s64)off, sizeof(v)); }
    return v;
}
static inline s16 av1_s73rn_sn_rd_s16(const void *base, s32 off) {
    s16 v = 0;
    if (base != NULL) { memcpy(&v, (const u8 *)base + (s64)off, sizeof(v)); }
    return v;
}
static inline u16 av1_s73rn_sn_rd_u16(const void *base, s32 off) {
    u16 v = 0U;
    if (base != NULL) { memcpy(&v, (const u8 *)base + (s64)off, sizeof(v)); }
    return v;
}
static inline s8 av1_s73rn_sn_rd_s8(const void *base, s32 off) {
    s8 v = 0;
    if (base != NULL) { memcpy(&v, (const u8 *)base + (s64)off, sizeof(v)); }
    return v;
}
static inline u8 av1_s73rn_sn_rd_u8(const void *base, s32 off) {
    u8 v = 0U;
    if (base != NULL) { memcpy(&v, (const u8 *)base + (s64)off, sizeof(v)); }
    return v;
}
static inline void av1_s73rn_sn_wr_s32(void *base, s32 off, s32 v) {
    if (base != NULL) { memcpy((u8 *)base + (s64)off, &v, sizeof(v)); }
}
static inline void av1_s73rn_sn_wr_u32(void *base, s32 off, u32 v) {
    if (base != NULL) { memcpy((u8 *)base + (s64)off, &v, sizeof(v)); }
}
static inline void av1_s73rn_sn_wr_u64(void *base, s32 off, u64 v) {
    if (base != NULL) { memcpy((u8 *)base + (s64)off, &v, sizeof(v)); }
}
static inline void av1_s73rn_sn_wr_f32(void *base, s32 off, f32 v) {
    if (base != NULL) { memcpy((u8 *)base + (s64)off, &v, sizeof(v)); }
}
static __attribute__((unused)) inline void av1_s73rn_sn_wr_s16(void *base, s32 off, s16 v) {
    if (base != NULL) { memcpy((u8 *)base + (s64)off, &v, sizeof(v)); }
}
static inline void av1_s73rn_sn_wr_u16(void *base, s32 off, u16 v) {
    if (base != NULL) { memcpy((u8 *)base + (s64)off, &v, sizeof(v)); }
}
static inline void av1_s73rn_sn_wr_s8(void *base, s32 off, s8 v) {
    if (base != NULL) { memcpy((u8 *)base + (s64)off, &v, sizeof(v)); }
}
static inline void av1_s73rn_sn_wr_u8(void *base, s32 off, u8 v) {
    if (base != NULL) { memcpy((u8 *)base + (s64)off, &v, sizeof(v)); }
}
#define AV1_OFF(b, o)         av1_s73rn_sn_off((b), (o))
#define AV1_RD_PTR32(b, o)    ((u8 *)av1_s73rn_ptr32_read((b), (o)))
#define AV1_WR_PTR32(b, o, v) av1_s73rn_ptr32_write((b), (o), (v))
#define AV1_RD_FN32(b, o)     av1_s73rn_fn32_read((b), (o))
#define AV1_RD_S32(b, o)      av1_s73rn_sn_rd_s32((b), (o))
#define AV1_RD_U32(b, o)      av1_s73rn_sn_rd_u32((b), (o))
#define AV1_RD_U64(b, o)      av1_s73rn_sn_rd_u64((b), (o))
#define AV1_RD_F32(b, o)      av1_s73rn_sn_rd_f32((b), (o))
#define AV1_RD_S16(b, o)      av1_s73rn_sn_rd_s16((b), (o))
#define AV1_RD_U16(b, o)      av1_s73rn_sn_rd_u16((b), (o))
#define AV1_RD_S8(b, o)       av1_s73rn_sn_rd_s8((b), (o))
#define AV1_RD_U8(b, o)       av1_s73rn_sn_rd_u8((b), (o))
#define AV1_WR_S32(b, o, v)   av1_s73rn_sn_wr_s32((b), (o), (v))
#define AV1_WR_U32(b, o, v)   av1_s73rn_sn_wr_u32((b), (o), (v))
#define AV1_WR_U64(b, o, v)   av1_s73rn_sn_wr_u64((b), (o), (v))
#define AV1_WR_F32(b, o, v)   av1_s73rn_sn_wr_f32((b), (o), (v))
#define AV1_WR_S16(b, o, v)   av1_s73rn_sn_wr_s16((b), (o), (v))
#define AV1_WR_U16(b, o, v)   av1_s73rn_sn_wr_u16((b), (o), (v))
#define AV1_WR_S8(b, o, v)    av1_s73rn_sn_wr_s8((b), (o), (v))
#define AV1_WR_U8(b, o, v)    av1_s73rn_sn_wr_u8((b), (o), (v))
#else
typedef void (*Av1S73RnOpCb3)(void *, s32, u32);
typedef struct {
    u8 pad0[0x14];
    u32 f14;
    u8 pad18[8];
    u8 *f20;
    u8 pad24[4];
    u32 *f28;
    u32 *f2c;
    u8 pad30[8];
    s32 f38;
} Av1S73RnScriptSub;

typedef struct {
    u8 pad0[5];
    s8 f05;
    u8 pad6[2];
    s8 sp0;
    s8 sp1;
    u16 f0a;
    u32 f0c;
    u32 f10;
    s32 f14;
    u8 pad18[4];
    Av1S73RnScriptSub *sub;
    Av1S73RnOpCb3 *f20;
    u32 *f24;
    u32 *arr28;
    u8 *arr2c;
    u32 *arr30;
    u8 *arr34;
    u32 *arr38;
    u32 f3c;
    u32 f40;
} Av1S73RnScriptObj;

typedef struct {
    u8 pad0[0xf0];
    Av1S73RnScriptObj *objs[4];
    u32 pad100;
    u32 flags;
    u16 f108;
    u8 pad10a[6];
    u32 f110;
    u32 f114;
    u32 f118;
    u8 f11c[20];
} Av1S73RnScriptCtx;

typedef struct {
    f32 m[16];
} OPENTAK_ALIGNED(4) Av1S73RnMat64;
#endif

/* Externs */
extern u8 av1_s73rn_g_00440c80[];
extern u8 av1_s73rn_g_00440f40[];
extern u8 av1_s73rn_g_00441158[];
extern u8 av1_s73rn_g_004412d0[];
extern u8 av1_s73rn_g_00441308[];
extern u8 av1_s73rn_g_00441360[];
extern u8 av1_s73rn_g_00441380[];
extern u8 av1_s73rn_g_004413a0[];
extern u8 av1_s73rn_g_004415f8[];
extern u8 av1_s73rn_g_00441020[];
extern u8 av1_s73rn_g_0042cdf0[];

extern void *av1_s73rn_c_0028ba78_pi(s32 a0);
extern void av1_s73rn_c_0028b818_vp(void *p);
extern void *av1_s73rn_c_0028baa0_pv(void);
extern void *av1_s73rn_c_0028cfa0_ppp(void *a0, void *a1);
extern void av1_s73rn_c_0029cf48_vp(void *p);
extern void av1_s73rn_c_0029ff00_vp(void *p);
extern void av1_s73rn_c_002a0f28_vp(void *p);
extern void av1_s73rn_c_002a1108_vp(void *p);
extern void av1_s73rn_c_002a1420_vp(void *p);
extern void av1_s73rn_c_002b08b0_vpp(void *a0, void *a1);
extern u32 av1_s73rn_c_002c5e70_uv(void);
extern void av1_s73rn_c_002b8838_vpui(void *a0, s32 a1, u32 a2);
extern u32 av1_s73rn_c_00381438_up(const char *s);
extern void av1_s73rn_c_0021d098_vp(void *p);
extern void *av1_s73rn_c_0021ca78_puii(u32 a0, s32 a1, s32 a2);
extern void av1_s73rn_c_0038131c_vpp(char *dst, const char *src);
extern s32 av1_s73rn_c_002c5ee0_ipii(void *p, s32 a, s32 b);
extern u32 av1_s73rn_c_002126d0_uf(f32 x);
extern void av1_s73rn_c_002c1858_vpf(void *p, f32 f);
extern u32 av1_s73rn_c_002878b0_upuu(const char *s, u32 len, u32 seed);
extern s32 av1_s73rn_c_00385390_ippu(const char *a, const char *b, u32 n);
extern void av1_s73rn_c_002bfc70_vp(void *p);
extern void av1_s73rn_c_002bf1d8_vpp(void *a0, void *a1);
extern void *av1_s73rn_c_002bfd28_ppi(void *a0, s32 a1);
extern void *av1_s73rn_c_002c03d0_pp(void *a0);
extern void av1_s73rn_c_002c12f0_vp(void *a0);
extern void av1_s73rn_c_002c1bc0_vpuii(void *a0, u32 a1, s32 a2, s32 a3);
extern u32 av1_s73rn_c_002c1580_up(void *a0);
extern void av1_s73rn_c_002c1628_vpu(void *a0, u32 a1);
extern s32 av1_s73rn_c_00381740_ippu(const char *a, const char *b, u32 n);
extern void av1_s73rn_c_002bf6f8_v5(void *a0, void *a1, void *a2, u32 a3, u8 a4);
extern s32 av1_s73rn_c_002c2848_ip(void *a0);
extern void av1_s73rn_c_002c1478_vppi(void *a0, void *a1, s32 a2);
extern f32 av1_s73rn_c_002c3378_ff(f32 x);
extern void av1_s73rn_002c2228(void *a0, void *a1, u16 a2, u32 a3, u32 a4);

#if !defined(__mips__)
static inline u8 *av1_s73rn_script_step(u8 *ctx_p, s32 idx, u8 **pc_p) {
    u8 *obj = (ctx_p != NULL) ? AV1_RD_PTR32(ctx_p, 0xf0 + idx * 4) : NULL;
    if (obj != NULL) {
        u8 *sub = AV1_RD_PTR32(obj, 0x1c);
        if (sub != NULL && AV1_RD_S32(sub, 0x38) != 0 && pc_p != NULL) {
            u8 *pc = AV1_RD_PTR32(pc_p, 0);
            if (pc != NULL) { AV1_WR_PTR32(pc_p, 0, pc + 4); }
        }
    }
    return obj;
}
#endif

/* ---- Wave 1 (-snas) ---- */

f32 av1_s73rn_00283e90(f32 x, f32 lo, f32 hi) {
    if (x < lo) { return lo; }
    if (hi < x) { return hi; }
    return x;
}

void av1_s73rn_00287470(void) {
    void *p = av1_s73rn_c_0028ba78_pi(20);
    while (p != NULL) {
        av1_s73rn_c_0028b818_vp(p);
        p = av1_s73rn_c_0028baa0_pv();
    }
}

void av1_s73rn_0028bfc0(void *arg) {
    void *p = av1_s73rn_c_0028ba78_pi(12);
    while (p != NULL) {
        av1_s73rn_c_0028cfa0_ppp(p, arg);
        p = av1_s73rn_c_0028baa0_pv();
    }
}

void av1_s73rn_0029b720(void) {
#if !defined(__mips__)
    while (AV1_RD_PTR32(av1_s73rn_g_00440c80, 0x0c) != NULL) {
        av1_s73rn_c_0029cf48_vp(AV1_RD_PTR32(av1_s73rn_g_00440c80, 0x0c));
    }
#else
    typedef struct { u8 pad0[0x0c]; void *f0c; } G;
    if (((G *)av1_s73rn_g_00440c80)->f0c != NULL) {
        do { av1_s73rn_c_0029cf48_vp(((G *)av1_s73rn_g_00440c80)->f0c); }
        while (((G *)av1_s73rn_g_00440c80)->f0c != NULL);
    }
#endif
}

void av1_s73rn_0029d760(void) {
#if !defined(__mips__)
    while (AV1_RD_PTR32(av1_s73rn_g_004412d0, 0x0c) != NULL) {
        av1_s73rn_c_0029ff00_vp(AV1_RD_PTR32(av1_s73rn_g_004412d0, 0x0c));
    }
#else
    typedef struct { u8 pad0[0x0c]; void *f0c; } G;
    if (((G *)av1_s73rn_g_004412d0)->f0c != NULL) {
        do { av1_s73rn_c_0029ff00_vp(((G *)av1_s73rn_g_004412d0)->f0c); }
        while (((G *)av1_s73rn_g_004412d0)->f0c != NULL);
    }
#endif
}

void av1_s73rn_002a0e20(void) {
#if !defined(__mips__)
    while (AV1_RD_PTR32(av1_s73rn_g_00441360, 0x14) != NULL) {
        av1_s73rn_c_002a0f28_vp(AV1_RD_PTR32(av1_s73rn_g_00441360, 0x14));
    }
#else
    typedef struct { u8 pad0[0x14]; void *f14; } G;
    if (((G *)av1_s73rn_g_00441360)->f14 != NULL) {
        do { av1_s73rn_c_002a0f28_vp(((G *)av1_s73rn_g_00441360)->f14); }
        while (((G *)av1_s73rn_g_00441360)->f14 != NULL);
    }
#endif
}

void av1_s73rn_002a1010(void) {
#if !defined(__mips__)
    while (AV1_RD_PTR32(av1_s73rn_g_00441380, 0x14) != NULL) {
        av1_s73rn_c_002a1108_vp(AV1_RD_PTR32(av1_s73rn_g_00441380, 0x14));
    }
#else
    typedef struct { u8 pad0[0x14]; void *f14; } G;
    if (((G *)av1_s73rn_g_00441380)->f14 != NULL) {
        do { av1_s73rn_c_002a1108_vp(((G *)av1_s73rn_g_00441380)->f14); }
        while (((G *)av1_s73rn_g_00441380)->f14 != NULL);
    }
#endif
}

void av1_s73rn_002a1318(void) {
#if !defined(__mips__)
    while (AV1_RD_PTR32(av1_s73rn_g_004413a0, 0x14) != NULL) {
        av1_s73rn_c_002a1420_vp(AV1_RD_PTR32(av1_s73rn_g_004413a0, 0x14));
    }
#else
    typedef struct { u8 pad0[0x14]; void *f14; } G;
    if (((G *)av1_s73rn_g_004413a0)->f14 != NULL) {
        do { av1_s73rn_c_002a1420_vp(((G *)av1_s73rn_g_004413a0)->f14); }
        while (((G *)av1_s73rn_g_004413a0)->f14 != NULL);
    }
#endif
}

u8 *av1_s73rn_002ae140(s32 target_id) {
#if !defined(__mips__)
    u8 *p = AV1_RD_PTR32(av1_s73rn_g_00440f40, 0);
    if (target_id == 2) { return p; }
    while (p != NULL && AV1_RD_S32(p, 0x90c) != target_id) {
        p = AV1_RD_PTR32(p, 0);
    }
    return p;
#else
    typedef struct Node { struct Node *next; u8 pad[0x908]; s32 id; } Node;
    if (target_id == 2) { return *(u8 **)av1_s73rn_g_00440f40; }
    {
        Node *p = *(Node **)av1_s73rn_g_00440f40;
        while (p != NULL) {
            if (p->id == target_id) { break; }
            p = p->next;
        }
        return (u8 *)p;
    }
#endif
}

u8 *av1_s73rn_002ae188(u8 *node, s32 target_id) {
#if !defined(__mips__)
    u8 *p = AV1_RD_PTR32(node, 0);
    if (target_id == 2) { return p; }
    while (p != NULL && AV1_RD_S32(p, 0x90c) != target_id) {
        p = AV1_RD_PTR32(p, 0);
    }
    return p;
#else
    typedef struct Node { struct Node *next; u8 pad[0x908]; s32 id; } Node;
    Node *n = (Node *)node;
    if (target_id == 2) { return (u8 *)n->next; }
    {
        Node *p = n->next;
        while (p != NULL) {
            if (p->id == target_id) { break; }
            p = p->next;
        }
        return (u8 *)p;
    }
#endif
}

void av1_s73rn_002b09e8(void *arg) {
#if !defined(__mips__)
    u8 *p = AV1_RD_PTR32(av1_s73rn_g_00441158, 0);
    while (p != NULL) {
        av1_s73rn_c_002b08b0_vpp(AV1_RD_PTR32(p, 0xa0), arg);
        p = AV1_RD_PTR32(p, 0);
    }
#else
    typedef struct Node { struct Node *next; u8 pad[0x9c]; void *fa0; } Node;
    Node *p = *(Node **)av1_s73rn_g_00441158;
    while (p != NULL) {
        av1_s73rn_c_002b08b0_vpp(p->fa0, arg);
        p = p->next;
    }
#endif
}

void av1_s73rn_002c1630(u16 *dst, u16 val) {
#if !defined(__mips__)
    if (dst != NULL) {
        u16 v = (u16)(s32)((f32)val * 10.000001f);
        memcpy(dst, &v, sizeof(v));
    }
#else
    *dst = (u16)(s32)((f32)val * 10.000001f);
#endif
}

s32 av1_s73rn_002c5220(u8 *a0, u8 *head_ptr, u32 val) {
#if !defined(__mips__)
    u8 *p = AV1_RD_PTR32(head_ptr, 0);
    (void)a0;
    while (p != NULL) {
        if (AV1_RD_U32(p, 0x108) == val) { return 1; }
        p = AV1_RD_PTR32(p, 4);
    }
    return 0;
#else
    typedef struct Node { u32 f0; struct Node *f4; u8 pad[0x100]; u32 f108; } Node;
    Node *p = *(Node **)head_ptr;
    (void)a0;
    while (p != NULL) {
        if (p->f108 == val) { return 1; }
        p = p->f4;
    }
    return 0;
#endif
}

f32 av1_s73rn_002c5f30(void) {
    return (f32)(s32)av1_s73rn_c_002c5e70_uv() * 0.00003051851f;
}

f32 av1_s73rn_002c5fe8(void) {
    return (f32)(s32)av1_s73rn_c_002c5e70_uv() * 0.000030517578f;
}

s32 av1_s73rn_002c5ea0(s32 a0, s32 n) {
    (void)a0;
    return (s32)(av1_s73rn_002c5fe8() * (f32)(n + 1));
}

/* ---- Wave 2: Script VM & Scene (-snas) ---- */

void av1_s73rn_002b8758(u8 *ctx_p, s32 idx, u16 val, s32 force) {
#if !defined(__mips__)
    u8 *obj = (ctx_p != NULL) ? AV1_RD_PTR32(ctx_p, 0xf0 + idx * 4) : NULL;
    if (force == 0 && obj != NULL && ((AV1_RD_S16(obj, 0x0a) & 0xff00) == (val & 0xff00))) {
        return;
    }
    if (ctx_p != NULL && (AV1_RD_U32(ctx_p, 0x104) & 0x02000000U) == 0U) {
        if (obj != NULL) {
            AV1_WR_S8(obj, 8, -1);
            AV1_WR_S8(obj, 9, -1);
        }
        av1_s73rn_c_002b8838_vpui(ctx_p, idx, (u32)(val >> 8));
        if (obj != NULL) {
            AV1_WR_U16(obj, 0x0a, val);
            AV1_WR_U32(obj, 0x10, 0U);
        }
        {
            u32 f110 = AV1_RD_U32(ctx_p, 0x110);
            if ((f110 & 2U) != 0U) {
                AV1_WR_U16(ctx_p, 0x108, 0U);
                AV1_WR_U32(ctx_p, 0x114, AV1_RD_U32(ctx_p, 0x118));
            }
            AV1_WR_U32(ctx_p, 0x110, (AV1_RD_U32(ctx_p, 0x110) & 0xfffffffdU) & 0xfffffffeU);
        }
    }
#else
    Av1S73RnScriptCtx *ctx = (Av1S73RnScriptCtx *)ctx_p;
    Av1S73RnScriptObj *obj;
    if (force == 0 && (((s16)ctx->objs[idx]->f0a & 0xff00) == (val & 0xff00))) {
        return;
    }
    if ((ctx->flags & 0x02000000U) == 0U) {
        obj = ctx->objs[idx];
        if (obj != NULL) {
            obj->sp1 = -1;
            obj->sp0 = -1;
        }
        av1_s73rn_c_002b8838_vpui(ctx, idx, (u32)val >> 8);
        obj->f0a = val;
        obj->f10 = 0U;
        if ((ctx->f110 & 2U) != 0U) {
            u32 t = ctx->f118;
            ctx->f108 = 0U;
            ctx->f114 = t;
        }
        ctx->f110 &= ~2U;
        ctx->f110 &= ~1U;
    }
#endif
}

u32 av1_s73rn_002b8ad0(u8 *ctx_p, s32 idx) {
#if !defined(__mips__)
    u8 *obj = (ctx_p != NULL) ? AV1_RD_PTR32(ctx_p, 0xf0 + idx * 4) : NULL;
    u32 total = 0U;
    if (obj != NULL && AV1_RD_S8(obj, 5) != 0) {
        u32 base = AV1_RD_U32(obj, 0x3c) + 0x34U;
        u8 *a28 = AV1_RD_PTR32(obj, 0x28);
        u8 *sub = AV1_RD_PTR32(obj, 0x1c);
        if (a28 != NULL && sub != NULL && AV1_RD_U32(sub, 0x14) != 0U) {
            u32 i = 0U;
            do {
                u8 *a2c = AV1_RD_PTR32(obj, 0x2c);
                if (a2c != NULL && AV1_RD_U8(a2c, (s32)i) == 5U) {
                    const char *s = (const char *)AV1_RD_PTR32(a28, (s32)(i * 4U));
                    total += 1U + av1_s73rn_c_00381438_up(s);
                }
                i++;
            } while (i < AV1_RD_U32(sub, 0x14));
        }
        AV1_WR_U32(obj, 0x40, total);
        total += base;
        return total + (((total ^ 0x0fU) + 1U) & 0x0fU);
    }
    return 0U;
#else
    Av1S73RnScriptCtx *ctx = (Av1S73RnScriptCtx *)ctx_p;
    Av1S73RnScriptObj *obj = ctx->objs[idx];
    u32 total = 0U;
    u32 base;
    if (obj != NULL && obj->f05 != 0) {
        base = obj->f3c + 0x34U;
        if (obj->arr28 != NULL && obj->sub->f14 != 0U) {
            u32 i = 0U;
            do {
                if (obj->arr2c[i] == 5U) {
                    total += 1U;
                    total += av1_s73rn_c_00381438_up((const char *)obj->arr28[i]);
                }
                i++;
            } while (i < obj->sub->f14);
        }
        base += total;
        obj->f40 = total;
        return base + (((base ^ 0x0fU) + 1U) & 0x0fU);
    }
    return 0U;
#endif
}

void av1_s73rn_002b91d0(u8 *obj_p) {
#if !defined(__mips__)
    if (obj_p != NULL) {
        u8 *sub = AV1_RD_PTR32(obj_p, 0x1c);
        u32 n = (sub != NULL) ? AV1_RD_U32(sub, 0x14) : 0U;
        u32 i;
        for (i = 0U; i < n; i++) {
            u8 *a2c = AV1_RD_PTR32(obj_p, 0x2c);
            if (a2c != NULL && AV1_RD_U8(a2c, (s32)i) == 5U) {
                u8 *a28 = AV1_RD_PTR32(obj_p, 0x28);
                av1_s73rn_c_0021d098_vp(AV1_RD_PTR32(a28, (s32)(i * 4U)));
            }
        }
    }
#else
    Av1S73RnScriptObj *obj = (Av1S73RnScriptObj *)obj_p;
    u32 n = obj->sub->f14;
    if (n != 0U) {
        u32 i = 0U;
        if (n != 0U) {
            do {
                if (obj->arr2c[i] == 5U) {
                    av1_s73rn_c_0021d098_vp((void *)obj->arr28[i]);
                }
                i++;
            } while (i < obj->sub->f14);
        }
    }
#endif
}

void av1_s73rn_002b9260(u8 *obj_p, u32 off_base) {
#if !defined(__mips__)
    if (obj_p != NULL) {
        u8 *sub = AV1_RD_PTR32(obj_p, 0x1c);
        u32 n = (sub != NULL) ? AV1_RD_U32(sub, 0x14) : 0U;
        if (n != 0U && AV1_RD_U32(obj_p, 0x40) != 0U) {
            u32 cursor = off_base + AV1_RD_U32(obj_p, 0x3c) + 0x34U;
            u32 i = 0U;
            do {
                u8 *a2c = AV1_RD_PTR32(obj_p, 0x2c);
                if (a2c != NULL && AV1_RD_U8(a2c, (s32)i) == 5U) {
                    const char *src = (const char *)(uintptr_t)cursor;
                    u32 sz = av1_s73rn_c_00381438_up(src) + 1U;
                    char *dst = (char *)av1_s73rn_c_0021ca78_puii(sz, 16, 0);
                    u8 *a28 = AV1_RD_PTR32(obj_p, 0x28);
                    av1_s73rn_c_0038131c_vpp(dst, src);
                    cursor += sz;
                    AV1_WR_PTR32(a28, (s32)(i * 4U), dst);
                }
                i++;
            } while (i < AV1_RD_U32(sub, 0x14));
        }
    }
#else
    Av1S73RnScriptObj *obj = (Av1S73RnScriptObj *)obj_p;
    u32 n = obj->sub->f14;
    if (n != 0U && obj->f40 != 0U) {
        u8 *cursor = (u8 *)(off_base + obj->f3c + 0x34U);
        if (n != 0U) {
            u32 i = 0U;
            do {
                if (obj->arr2c[i] == 5U) {
                    u32 sz = av1_s73rn_c_00381438_up((const char *)cursor) + 1U;
                    char *dst = (char *)av1_s73rn_c_0021ca78_puii(sz, 16, 0);
                    av1_s73rn_c_0038131c_vpp(dst, (const char *)cursor);
                    cursor += sz;
                    *(char **)&obj->arr28[i] = dst;
                }
                i++;
            } while (i < obj->sub->f14);
        }
    }
#endif
}

s32 av1_s73rn_002b9b30(u8 *ctx_p, s32 idx, u8 **pc_p) {
#if !defined(__mips__)
    u8 *obj = av1_s73rn_script_step(ctx_p, idx, pc_p);
    if (obj != NULL) {
        s8 sp = AV1_RD_S8(obj, 8);
        u8 *a30 = AV1_RD_PTR32(obj, 0x30);
        u32 v = AV1_RD_U32(a30, sp * 4);
        AV1_WR_S8(obj, 8, (s8)(sp - 1));
        AV1_WR_U32(obj, 0x10, (u32)(s32)((f32)v * 10.000001f));
    }
    return 1;
#else
    Av1S73RnScriptCtx *ctx = (Av1S73RnScriptCtx *)ctx_p;
    u32 **pc = (u32 **)pc_p;
    Av1S73RnScriptObj *obj = ctx->objs[idx];
    u32 v;
    if (obj != NULL && obj->sub->f38 != 0) { (*pc)++; }
    v = obj->arr30[obj->sp0--];
    ctx->objs[idx]->f10 = (u32)(s32)((f32)v * 10.000001f);
    return 1;
#endif
}

s32 av1_s73rn_002b9d40(u8 *ctx_p, s32 idx, u8 **pc_p) {
#if !defined(__mips__)
    u8 *obj = av1_s73rn_script_step(ctx_p, idx, pc_p);
    if (obj != NULL) {
        s8 sp = AV1_RD_S8(obj, 8);
        u8 *a30 = AV1_RD_PTR32(obj, 0x30);
        u16 val = AV1_RD_U16(a30, sp * 4);
        u8 hi = AV1_RD_U8(a30, sp * 4 + 1);
        u8 *sub = AV1_RD_PTR32(obj, 0x1c);
        u8 *base = (sub != NULL) ? AV1_RD_PTR32(sub, 0x20) : NULL;
        AV1_WR_S8(obj, 8, (s8)(sp - 1));
        if (base != NULL) {
            AV1_WR_PTR32(obj, 0x0c, AV1_OFF(base, (s32)((u32)hi * 4U)));
        }
        AV1_WR_U32(obj, 0x10, 0U);
        AV1_WR_U16(obj, 0x0a, val);
    }
    return 0;
#else
    Av1S73RnScriptCtx *ctx = (Av1S73RnScriptCtx *)ctx_p;
    u32 **pc = (u32 **)pc_p;
    Av1S73RnScriptObj *obj = ctx->objs[idx];
    u32 v;
    u8 hi;
    u8 *base;
    if (obj != NULL && obj->sub->f38 != 0) { (*pc)++; }
    v = obj->arr30[obj->sp0--];
    hi = (u8)(v >> 8);
    obj = ctx->objs[idx];
    base = (obj != NULL) ? obj->sub->f20 : NULL;
    obj = ctx->objs[idx];
    obj->f0c = (u32)(base + hi * 4U);
    obj = ctx->objs[idx];
    obj->f10 = 0U;
    ctx->objs[idx]->f0a = (u16)v;
    return 0;
#endif
}

s32 av1_s73rn_002bac38(u8 *ctx_p, s32 idx, u8 **pc_p) {
#if !defined(__mips__)
    u8 *obj = av1_s73rn_script_step(ctx_p, idx, pc_p);
    if (obj != NULL) {
        s8 sp = AV1_RD_S8(obj, 8);
        u8 *a30 = AV1_RD_PTR32(obj, 0x30);
        s32 v = AV1_RD_S32(a30, sp * 4);
        AV1_WR_S8(obj, 8, (s8)(sp - 1));
        AV1_WR_S32(obj, 0x14, av1_s73rn_c_002c5ee0_ipii(av1_s73rn_g_0042cdf0, 0, v - 1));
    }
    return 0;
#else
    Av1S73RnScriptCtx *ctx = (Av1S73RnScriptCtx *)ctx_p;
    u32 **pc = (u32 **)pc_p;
    Av1S73RnScriptObj *obj = ctx->objs[idx];
    if (obj != NULL && obj->sub->f38 != 0) { (*pc)++; }
    obj->f14 = av1_s73rn_c_002c5ee0_ipii(av1_s73rn_g_0042cdf0, 0, (s32)obj->arr30[obj->sp0--] - 1);
    return 0;
#endif
}

s32 av1_s73rn_002bb020(u8 *ctx_p, s32 idx, u8 **pc_p) {
#if !defined(__mips__)
    u8 *obj = av1_s73rn_script_step(ctx_p, idx, pc_p);
    if (obj != NULL && ctx_p != NULL) {
        s8 sp = AV1_RD_S8(obj, 8);
        u8 *a30 = AV1_RD_PTR32(obj, 0x30);
        u32 rhs = AV1_RD_U32(a30, sp * 4);
        u32 lhs = av1_s73rn_c_002126d0_uf((f32)AV1_RD_U16(ctx_p, 0x108) * 0.1f);
        AV1_WR_S8(obj, 8, (s8)(sp - 1));
        AV1_WR_S32(obj, 0x14, (lhs >= rhs) ? 1 : 0);
    }
    return 0;
#else
    Av1S73RnScriptCtx *ctx = (Av1S73RnScriptCtx *)ctx_p;
    u32 **pc = (u32 **)pc_p;
    Av1S73RnScriptObj *obj = ctx->objs[idx];
    u32 rhs;
    u32 lhs;
    if (obj != NULL && obj->sub->f38 != 0) { (*pc)++; }
    rhs = obj->arr30[obj->sp0--];
    lhs = av1_s73rn_c_002126d0_uf((f32)ctx->f108 * 0.1f);
    ctx->objs[idx]->f14 = (lhs >= rhs) ? 1 : 0;
    return 0;
#endif
}

s32 av1_s73rn_002bb150(u8 *ctx_p, s32 idx, u8 **pc_p) {
#if !defined(__mips__)
    u8 *obj = av1_s73rn_script_step(ctx_p, idx, pc_p);
    if (pc_p != NULL) {
        u8 *pc = AV1_RD_PTR32(pc_p, 0);
        if (pc != NULL) {
            s32 n = AV1_RD_S32(pc, 0);
            s32 val = (obj != NULL) ? AV1_RD_S32(obj, 0x14) : 0;
            s32 slot = n - 1;
            u8 *next_pc = pc + 4;
            if (val >= 0 && val < n) { slot = val; }
            {
                s32 off = AV1_RD_S32(next_pc, slot * 4);
                u8 *sub = (obj != NULL) ? AV1_RD_PTR32(obj, 0x1c) : NULL;
                u8 *base = (sub != NULL) ? AV1_RD_PTR32(sub, 0x20) : NULL;
                AV1_WR_PTR32(pc_p, 0, (base != NULL) ? AV1_OFF(base, off) : AV1_OFF(NULL, off));
            }
        }
    }
    return 0;
#else
    Av1S73RnScriptCtx *ctx = (Av1S73RnScriptCtx *)ctx_p;
    u32 **pc = (u32 **)pc_p;
    Av1S73RnScriptObj *obj = ctx->objs[idx];
    s32 n;
    s32 val;
    s32 slot;
    s32 off;
    u8 *base;
    if (obj != NULL && obj->sub->f38 != 0) { (*pc)++; }
    n = (s32)*(*pc)++;
    val = obj->f14;
    slot = n - 1;
    if (val >= 0 && val < n) { slot = val; }
    off = ((s32 *)(*pc))[slot];
    obj = ctx->objs[idx];
    base = (obj != NULL) ? obj->sub->f20 : NULL;
    *pc = (u32 *)(base + off);
    return 0;
#endif
}

s32 av1_s73rn_002bb6b8(u8 *ctx_p, s32 idx, u8 **pc_p) {
#if !defined(__mips__)
    u8 *obj = av1_s73rn_script_step(ctx_p, idx, pc_p);
    if (obj != NULL && pc_p != NULL) {
        u8 *pc = AV1_RD_PTR32(pc_p, 0);
        if (pc != NULL) {
            u32 imm = AV1_RD_U32(pc, 0);
            u8 *sub = AV1_RD_PTR32(obj, 0x1c);
            u8 *f2c = (sub != NULL) ? AV1_RD_PTR32(sub, 0x2c) : NULL;
            f32 fv = AV1_RD_F32(f2c, (s32)(imm * 4U));
            s8 sp = (s8)(AV1_RD_S8(obj, 8) + 1);
            u8 *a30 = AV1_RD_PTR32(obj, 0x30);
            u8 *a34 = AV1_RD_PTR32(obj, 0x34);
            AV1_WR_PTR32(pc_p, 0, pc + 4);
            AV1_WR_S8(obj, 8, sp);
            AV1_WR_F32(a30, sp * 4, fv);
            AV1_WR_U8(a34, sp, 3U);
        }
    }
    return 0;
#else
    Av1S73RnScriptCtx *ctx = (Av1S73RnScriptCtx *)ctx_p;
    u32 **pc = (u32 **)pc_p;
    Av1S73RnScriptObj *obj = ctx->objs[idx];
    u32 imm;
    f32 fv;
    if (obj != NULL && obj->sub->f38 != 0) { (*pc)++; }
    imm = *(*pc)++;
    fv = ((f32 *)obj->sub->f2c)[imm];
    *(f32 *)&obj->arr30[++obj->sp0] = fv;
    obj->arr34[obj->sp0] = 3U;
    return 0;
#endif
}

s32 av1_s73rn_002bbd80(u8 *ctx_p, s32 idx, u8 **pc_p) {
#if !defined(__mips__)
    u8 *obj = av1_s73rn_script_step(ctx_p, idx, pc_p);
    if (obj != NULL) {
        s8 sp = AV1_RD_S8(obj, 8);
        u8 *a34 = AV1_RD_PTR32(obj, 0x34);
        u8 *a30 = AV1_RD_PTR32(obj, 0x30);
        u8 t1 = AV1_RD_U8(a34, sp);
        u8 t0 = AV1_RD_U8(a34, sp - 1);
        s8 sp_out = (s8)(sp - 1);
        AV1_WR_S8(obj, 8, sp_out);
        if (t1 == t0) {
            if (t1 == 1U) {
                s32 b = AV1_RD_S32(a30, sp * 4);
                s32 a = AV1_RD_S32(a30, sp_out * 4);
                AV1_WR_S32(a30, sp_out * 4, (b != 0) ? (a / b) : 0);
                AV1_WR_U8(a34, sp_out, t1);
                return 0;
            }
        } else if (t1 == 1U) {
            AV1_WR_F32(a30, sp * 4, (f32)AV1_RD_S32(a30, sp * 4));
        } else {
            AV1_WR_F32(a30, sp_out * 4, (f32)AV1_RD_S32(a30, sp_out * 4));
        }
        {
            f32 b = AV1_RD_F32(a30, sp * 4);
            f32 a = AV1_RD_F32(a30, sp_out * 4);
            AV1_WR_F32(a30, sp_out * 4, a / b);
            AV1_WR_U8(a34, sp_out, 2U);
        }
    }
    return 0;
#else
    Av1S73RnScriptCtx *ctx = (Av1S73RnScriptCtx *)ctx_p;
    u32 **pc = (u32 **)pc_p;
    Av1S73RnScriptObj *obj = ctx->objs[idx];
    s8 sp;
    u8 t1, t0;
    u32 *rhs;
    u32 *lhs;
    if (obj != NULL && obj->sub->f38 != 0) { (*pc)++; }
    sp = obj->sp0--;
    t1 = obj->arr34[sp];
    t0 = obj->arr34[sp - 1];
    lhs = &obj->arr30[sp - 1];
    rhs = &obj->arr30[sp];
    if (t1 == t0) {
        if (t1 == 1U) {
            *lhs = (u32)((s32)*lhs / (s32)*rhs);
            obj->arr34[obj->sp0] = t1;
            return 0;
        }
    } else if (t1 == 1U) {
        *(f32 *)rhs = (f32)(s32)*rhs;
    } else {
        *(f32 *)lhs = (f32)(s32)*lhs;
    }
    *(f32 *)lhs = *(f32 *)lhs / *(f32 *)rhs;
    obj->arr34[obj->sp0] = 2U;
    return 0;
#endif
}

s32 av1_s73rn_002bbe78(u8 *ctx_p, s32 idx, u8 **pc_p) {
#if !defined(__mips__)
    u8 *obj = av1_s73rn_script_step(ctx_p, idx, pc_p);
    if (obj != NULL) {
        s8 sp = AV1_RD_S8(obj, 8);
        u8 *a30 = AV1_RD_PTR32(obj, 0x30);
        u8 *a34 = AV1_RD_PTR32(obj, 0x34);
        s32 b = AV1_RD_S32(a30, sp * 4);
        s8 sp_out = (s8)(sp - 1);
        s32 a = AV1_RD_S32(a30, sp_out * 4);
        AV1_WR_S8(obj, 8, sp_out);
        AV1_WR_S32(a30, sp_out * 4, (b != 0) ? (a % b) : 0);
        AV1_WR_U8(a34, sp_out, 1U);
    }
    return 0;
#else
    Av1S73RnScriptCtx *ctx = (Av1S73RnScriptCtx *)ctx_p;
    u32 **pc = (u32 **)pc_p;
    Av1S73RnScriptObj *obj = ctx->objs[idx];
    s8 sp;
    if (obj != NULL && obj->sub->f38 != 0) { (*pc)++; }
    sp = obj->sp0--;
    obj->arr30[sp - 1] = (u32)((s32)obj->arr30[sp - 1] % (s32)obj->arr30[sp]);
    obj->arr34[obj->sp0] = 1U;
    return 0;
#endif
}

s32 av1_s73rn_002bbf00(u8 *ctx_p, s32 idx, u8 **pc_p) {
#if !defined(__mips__)
    u8 *obj = av1_s73rn_script_step(ctx_p, idx, pc_p);
    if (obj != NULL) {
        s8 sp = AV1_RD_S8(obj, 8);
        u8 *a30 = AV1_RD_PTR32(obj, 0x30);
        u32 b = AV1_RD_U32(a30, sp * 4);
        s8 sp_out = (s8)(sp - 1);
        AV1_WR_S8(obj, 8, sp_out);
        AV1_WR_U32(a30, sp_out * 4, AV1_RD_U32(a30, sp_out * 4) & b);
    }
    return 0;
#else
    Av1S73RnScriptCtx *ctx = (Av1S73RnScriptCtx *)ctx_p;
    u32 **pc = (u32 **)pc_p;
    Av1S73RnScriptObj *obj = ctx->objs[idx];
    s32 sp;
    u32 res;
    if (obj != NULL && obj->sub->f38 != 0) { (*pc)++; }
    sp = obj->sp0;
    obj->sp0 = (s8)(sp - 1);
    res = obj->arr30[obj->sp0] & obj->arr30[sp];
    *(f32 *)&obj->arr30[obj->sp0] = *(f32 *)&res;
    return 0;
#endif
}

s32 av1_s73rn_002bbf78(u8 *ctx_p, s32 idx, u8 **pc_p) {
#if !defined(__mips__)
    u8 *obj = av1_s73rn_script_step(ctx_p, idx, pc_p);
    if (obj != NULL) {
        s8 sp = AV1_RD_S8(obj, 8);
        u8 *a30 = AV1_RD_PTR32(obj, 0x30);
        u32 b = AV1_RD_U32(a30, sp * 4);
        s8 sp_out = (s8)(sp - 1);
        AV1_WR_S8(obj, 8, sp_out);
        AV1_WR_U32(a30, sp_out * 4, AV1_RD_U32(a30, sp_out * 4) | b);
    }
    return 0;
#else
    Av1S73RnScriptCtx *ctx = (Av1S73RnScriptCtx *)ctx_p;
    u32 **pc = (u32 **)pc_p;
    Av1S73RnScriptObj *obj = ctx->objs[idx];
    s32 sp;
    u32 res;
    if (obj != NULL && obj->sub->f38 != 0) { (*pc)++; }
    sp = obj->sp0;
    obj->sp0 = (s8)(sp - 1);
    res = obj->arr30[obj->sp0] | obj->arr30[sp];
    *(f32 *)&obj->arr30[obj->sp0] = *(f32 *)&res;
    return 0;
#endif
}

s32 av1_s73rn_002bbff0(u8 *ctx_p, s32 idx, u8 **pc_p) {
#if !defined(__mips__)
    u8 *obj = av1_s73rn_script_step(ctx_p, idx, pc_p);
    if (obj != NULL) {
        s8 sp = AV1_RD_S8(obj, 8);
        u8 *a30 = AV1_RD_PTR32(obj, 0x30);
        u32 b = AV1_RD_U32(a30, sp * 4);
        s8 sp_out = (s8)(sp - 1);
        AV1_WR_S8(obj, 8, sp_out);
        AV1_WR_U32(a30, sp_out * 4, AV1_RD_U32(a30, sp_out * 4) ^ b);
    }
    return 0;
#else
    Av1S73RnScriptCtx *ctx = (Av1S73RnScriptCtx *)ctx_p;
    u32 **pc = (u32 **)pc_p;
    Av1S73RnScriptObj *obj = ctx->objs[idx];
    s32 sp;
    u32 res;
    if (obj != NULL && obj->sub->f38 != 0) { (*pc)++; }
    sp = obj->sp0;
    obj->sp0 = (s8)(sp - 1);
    res = obj->arr30[obj->sp0] ^ obj->arr30[sp];
    *(f32 *)&obj->arr30[obj->sp0] = *(f32 *)&res;
    return 0;
#endif
}

s32 av1_s73rn_002bc2d8(u8 *ctx_p, s32 idx, u8 **pc_p) {
#if !defined(__mips__)
    u8 *obj = av1_s73rn_script_step(ctx_p, idx, pc_p);
    if (obj != NULL) {
        s8 sp = AV1_RD_S8(obj, 8);
        u8 *a34 = AV1_RD_PTR32(obj, 0x34);
        u8 *a30 = AV1_RD_PTR32(obj, 0x30);
        f32 v;
        if (AV1_RD_U8(a34, sp) == 1U) {
            v = (f32)AV1_RD_S32(a30, sp * 4);
        } else {
            v = AV1_RD_F32(a30, sp * 4);
        }
        AV1_WR_U32(a30, sp * 4, (v == 0.0f) ? 1U : 0U);
        AV1_WR_U8(a34, sp, 1U);
    }
    return 0;
#else
    Av1S73RnScriptCtx *ctx = (Av1S73RnScriptCtx *)ctx_p;
    u32 **pc = (u32 **)pc_p;
    Av1S73RnScriptObj *obj = ctx->objs[idx];
    s8 sp;
    f32 *fp;
    if (obj != NULL && obj->sub->f38 != 0) { (*pc)++; }
    sp = obj->sp0;
    fp = (f32 *)&obj->arr30[sp];
    if (obj->arr34[sp] == 1U) {
        *fp = (f32)(s32)obj->arr30[sp];
    }
    if (*fp == 0.0f) {
        obj->arr30[obj->sp0] = 1U;
    } else {
        obj->arr30[obj->sp0] = 0U;
    }
    obj->arr34[obj->sp0] = 1U;
    return 0;
#endif
}

s32 av1_s73rn_002bc398(u8 *ctx_p, s32 idx, u8 **pc_p) {
#if !defined(__mips__)
    u8 *obj = av1_s73rn_script_step(ctx_p, idx, pc_p);
    if (obj != NULL) {
        s8 sp = AV1_RD_S8(obj, 8);
        u8 *a34 = AV1_RD_PTR32(obj, 0x34);
        u8 *a30 = AV1_RD_PTR32(obj, 0x30);
        if (AV1_RD_U8(a34, sp) != 1U) {
            AV1_WR_F32(a30, sp * 4, (f32)(s32)AV1_RD_F32(a30, sp * 4));
            AV1_WR_U8(a34, sp, 1U);
        }
    }
    return 0;
#else
    Av1S73RnScriptCtx *ctx = (Av1S73RnScriptCtx *)ctx_p;
    u32 **pc = (u32 **)pc_p;
    Av1S73RnScriptObj *obj = ctx->objs[idx];
    s8 sp;
    if (obj != NULL && obj->sub->f38 != 0) { (*pc)++; }
    sp = obj->sp0;
    if (obj->arr34[sp] != 1U) {
        f32 *fp = (f32 *)&obj->arr30[sp];
        *fp = (f32)(s32)*fp;
        obj->arr34[obj->sp0] = 1U;
    }
    return 0;
#endif
}

s32 av1_s73rn_002bce68(u8 *ctx_p, s32 idx, u8 **pc_p) {
#if !defined(__mips__)
    u8 *obj = av1_s73rn_script_step(ctx_p, idx, pc_p);
    if (pc_p != NULL) {
        u8 *pc = AV1_RD_PTR32(pc_p, 0);
        if (pc != NULL) {
            u32 op = AV1_RD_U32(pc, 0);
            AV1_WR_PTR32(pc_p, 0, pc + 4);
            if (obj != NULL) {
                u8 *f20 = AV1_RD_PTR32(obj, 0x20);
                Av1S73RnOpCb3 fn = (Av1S73RnOpCb3)AV1_RD_FN32(f20, (s32)(op * 4U));
                if (fn != NULL) {
                    u8 *f24 = AV1_RD_PTR32(obj, 0x24);
                    fn(ctx_p, idx, AV1_RD_U32(f24, (s32)(op * 4U)));
                }
            }
        }
    }
    return 0;
#else
    Av1S73RnScriptCtx *ctx = (Av1S73RnScriptCtx *)ctx_p;
    u32 **pc = (u32 **)pc_p;
    Av1S73RnScriptObj *obj = ctx->objs[idx];
    u32 op;
    Av1S73RnOpCb3 fn;
    if (obj != NULL && obj->sub->f38 != 0) { (*pc)++; }
    op = *(*pc)++;
    fn = obj->f20[op];
    if (fn != NULL) {
        fn(ctx, idx, obj->f24[op]);
    }
    return 0;
#endif
}

s32 av1_s73rn_002bd1c0(u8 *ctx_p, s32 idx, u8 **pc_p) {
#if !defined(__mips__)
    u8 *obj = av1_s73rn_script_step(ctx_p, idx, pc_p);
    if (obj != NULL && ctx_p != NULL) {
        s8 sp = AV1_RD_S8(obj, 8);
        u8 *a30 = AV1_RD_PTR32(obj, 0x30);
        u32 slot = AV1_RD_U32(a30, sp * 4);
        u32 rhs = AV1_RD_U32(a30, (sp - 1) * 4);
        u32 lhs = av1_s73rn_c_002126d0_uf((f32)AV1_RD_U16(ctx_p, 0x108 + (s32)(slot * 20U)) * 0.1f);
        AV1_WR_S8(obj, 8, (s8)(sp - 2));
        AV1_WR_S32(obj, 0x14, (lhs >= rhs) ? 1 : 0);
    }
    return 0;
#else
    Av1S73RnScriptCtx *ctx = (Av1S73RnScriptCtx *)ctx_p;
    u32 **pc = (u32 **)pc_p;
    Av1S73RnScriptObj *obj = ctx->objs[idx];
    s32 slot;
    u32 rhs;
    u32 lhs;
    if (obj != NULL && obj->sub->f38 != 0) { (*pc)++; }
    slot = (s32)obj->arr30[obj->sp0--];
    rhs = obj->arr30[obj->sp0--];
    lhs = av1_s73rn_c_002126d0_uf((f32)*(u16 *)((u8 *)ctx + slot * 20 + 0x108) * 0.1f);
    ctx->objs[idx]->f14 = (lhs >= rhs) ? 1 : 0;
    return 0;
#endif
}

s32 av1_s73rn_002bd760(u8 *ctx_p, s32 idx, u8 **pc_p) {
#if !defined(__mips__)
    u8 *obj = av1_s73rn_script_step(ctx_p, idx, pc_p);
    if (obj != NULL) {
        s8 sp = AV1_RD_S8(obj, 8);
        u8 *a34 = AV1_RD_PTR32(obj, 0x34);
        u8 *a30 = AV1_RD_PTR32(obj, 0x30);
        u8 t1 = AV1_RD_U8(a34, sp);
        u8 t0 = AV1_RD_U8(a34, sp - 1);
        s8 sp_out = (s8)(sp - 1);
        AV1_WR_S8(obj, 8, sp_out);
        if (t1 == t0) {
            if (t1 == 1U) {
                s32 b = AV1_RD_S32(a30, sp * 4);
                s32 a = AV1_RD_S32(a30, sp_out * 4);
                if (b < a) { AV1_WR_S32(a30, sp_out * 4, b); }
                AV1_WR_U8(a34, sp_out, t1);
                return 0;
            }
        } else if (t1 == 1U) {
            AV1_WR_F32(a30, sp * 4, (f32)AV1_RD_S32(a30, sp * 4));
        } else {
            AV1_WR_F32(a30, sp_out * 4, (f32)AV1_RD_S32(a30, sp_out * 4));
        }
        {
            f32 b = AV1_RD_F32(a30, sp * 4);
            f32 a = AV1_RD_F32(a30, sp_out * 4);
            if (b < a) { AV1_WR_F32(a30, sp_out * 4, b); }
            AV1_WR_U8(a34, sp_out, 2U);
        }
    }
    return 0;
#else
    Av1S73RnScriptCtx *ctx = (Av1S73RnScriptCtx *)ctx_p;
    u32 **pc = (u32 **)pc_p;
    Av1S73RnScriptObj *obj = ctx->objs[idx];
    s8 sp;
    u8 t1, t0;
    u32 *rhs, *lhs;
    if (obj != NULL && obj->sub->f38 != 0) { (*pc)++; }
    sp = obj->sp0--;
    t1 = obj->arr34[sp];
    t0 = obj->arr34[sp - 1];
    lhs = &obj->arr30[sp - 1];
    rhs = &obj->arr30[sp];
    if (t1 == t0) {
        if (t1 == 1U) {
            if ((s32)*rhs < (s32)*lhs) { *lhs = *rhs; }
            obj->arr34[obj->sp0] = t1;
            return 0;
        }
    } else if (t1 == 1U) {
        *(f32 *)rhs = (f32)(s32)*rhs;
    } else {
        *(f32 *)lhs = (f32)(s32)*lhs;
    }
    if (*(f32 *)rhs < *(f32 *)lhs) { *(f32 *)lhs = *(f32 *)rhs; }
    obj->arr34[obj->sp0] = 2U;
    return 0;
#endif
}

s32 av1_s73rn_002bd860(u8 *ctx_p, s32 idx, u8 **pc_p) {
#if !defined(__mips__)
    u8 *obj = av1_s73rn_script_step(ctx_p, idx, pc_p);
    if (obj != NULL) {
        s8 sp = AV1_RD_S8(obj, 8);
        u8 *a34 = AV1_RD_PTR32(obj, 0x34);
        u8 *a30 = AV1_RD_PTR32(obj, 0x30);
        u8 t1 = AV1_RD_U8(a34, sp);
        u8 t0 = AV1_RD_U8(a34, sp - 1);
        s8 sp_out = (s8)(sp - 1);
        AV1_WR_S8(obj, 8, sp_out);
        if (t1 == t0) {
            if (t1 == 1U) {
                s32 b = AV1_RD_S32(a30, sp * 4);
                s32 a = AV1_RD_S32(a30, sp_out * 4);
                if (a < b) { AV1_WR_S32(a30, sp_out * 4, b); }
                AV1_WR_U8(a34, sp_out, t1);
                return 0;
            }
        } else if (t1 == 1U) {
            AV1_WR_F32(a30, sp * 4, (f32)AV1_RD_S32(a30, sp * 4));
        } else {
            AV1_WR_F32(a30, sp_out * 4, (f32)AV1_RD_S32(a30, sp_out * 4));
        }
        {
            f32 b = AV1_RD_F32(a30, sp * 4);
            f32 a = AV1_RD_F32(a30, sp_out * 4);
            if (a < b) { AV1_WR_F32(a30, sp_out * 4, b); }
            AV1_WR_U8(a34, sp_out, 2U);
        }
    }
    return 0;
#else
    Av1S73RnScriptCtx *ctx = (Av1S73RnScriptCtx *)ctx_p;
    u32 **pc = (u32 **)pc_p;
    Av1S73RnScriptObj *obj = ctx->objs[idx];
    s8 sp;
    u8 t1, t0;
    u32 *rhs, *lhs;
    if (obj != NULL && obj->sub->f38 != 0) { (*pc)++; }
    sp = obj->sp0--;
    t1 = obj->arr34[sp];
    t0 = obj->arr34[sp - 1];
    lhs = &obj->arr30[sp - 1];
    rhs = &obj->arr30[sp];
    if (t1 == t0) {
        if (t1 == 1U) {
            if ((s32)*lhs < (s32)*rhs) { *lhs = *rhs; }
            obj->arr34[obj->sp0] = t1;
            return 0;
        }
    } else if (t1 == 1U) {
        *(f32 *)rhs = (f32)(s32)*rhs;
    } else {
        *(f32 *)lhs = (f32)(s32)*lhs;
    }
    if (*(f32 *)lhs < *(f32 *)rhs) { *(f32 *)lhs = *(f32 *)rhs; }
    obj->arr34[obj->sp0] = 2U;
    return 0;
#endif
}

s32 av1_s73rn_002bd960(u8 *ctx_p, s32 idx, u8 **pc_p) {
#if !defined(__mips__)
    u8 *obj = av1_s73rn_script_step(ctx_p, idx, pc_p);
    if (obj != NULL) {
        s8 sp = AV1_RD_S8(obj, 8);
        u8 *a34 = AV1_RD_PTR32(obj, 0x34);
        u8 *a30 = AV1_RD_PTR32(obj, 0x30);
        if (AV1_RD_U8(a34, sp) == 1U) {
            s32 v = AV1_RD_S32(a30, sp * 4);
            if (v < 0) { AV1_WR_S32(a30, sp * 4, -v); }
            AV1_WR_U8(a34, sp, 1U);
        } else {
            f32 v = AV1_RD_F32(a30, sp * 4);
            if (v < 0.0f) { AV1_WR_F32(a30, sp * 4, -v); }
            AV1_WR_U8(a34, sp, 2U);
        }
    }
    return 0;
#else
    Av1S73RnScriptCtx *ctx = (Av1S73RnScriptCtx *)ctx_p;
    u32 **pc = (u32 **)pc_p;
    Av1S73RnScriptObj *obj = ctx->objs[idx];
    s8 sp;
    u32 *slot;
    if (obj != NULL && obj->sub->f38 != 0) { (*pc)++; }
    sp = obj->sp0;
    slot = &obj->arr30[sp];
    if (obj->arr34[sp] == 1U) {
        s32 v = (s32)*slot;
        if (v < 0) { *slot = (u32)(-v); }
        obj->arr34[obj->sp0] = 1U;
    } else {
        f32 v = *(f32 *)slot;
        if (v < 0.0f) { *(f32 *)slot = -v; }
        obj->arr34[obj->sp0] = 2U;
    }
    return 0;
#endif
}

s32 av1_s73rn_002bdbd0(u8 *ctx_p, s32 idx, u8 **pc_p) {
#if !defined(__mips__)
    u8 *obj = av1_s73rn_script_step(ctx_p, idx, pc_p);
    f32 v = 0.0f;
    if (obj != NULL) {
        s8 sp = AV1_RD_S8(obj, 8);
        u8 *a30 = AV1_RD_PTR32(obj, 0x30);
        AV1_WR_S8(obj, 8, (s8)(sp - 1));
        v = AV1_RD_F32(a30, sp * 4);
    } else if (pc_p != NULL) {
        u8 *pc = AV1_RD_PTR32(pc_p, 0);
        if (pc != NULL) {
            v = AV1_RD_F32(pc, 0);
            AV1_WR_PTR32(pc_p, 0, pc + 4);
        }
    }
    av1_s73rn_c_002c1858_vpf(AV1_OFF(ctx_p, 0x108), v);
    return 0;
#else
    Av1S73RnScriptCtx *ctx = (Av1S73RnScriptCtx *)ctx_p;
    u32 **pc = (u32 **)pc_p;
    Av1S73RnScriptObj *obj = ctx->objs[idx];
    f32 v;
    if (obj != NULL && obj->sub->f38 != 0) { (*pc)++; }
    if (obj != NULL) {
        v = *(f32 *)&obj->arr30[obj->sp0--];
    } else {
        u32 *p = *pc;
        *pc = p + 1;
        v = *(f32 *)p;
    }
    av1_s73rn_c_002c1858_vpf(&ctx->f108, v);
    return 0;
#endif
}

s32 av1_s73rn_002bdc58(u8 *ctx_p, s32 idx, u8 **pc_p) {
#if !defined(__mips__)
    u8 *obj = av1_s73rn_script_step(ctx_p, idx, pc_p);
    f32 v = 0.0f;
    if (obj != NULL) {
        s8 sp = AV1_RD_S8(obj, 8);
        u8 *a30 = AV1_RD_PTR32(obj, 0x30);
        AV1_WR_S8(obj, 8, (s8)(sp - 1));
        v = AV1_RD_F32(a30, sp * 4);
    } else if (pc_p != NULL) {
        u8 *pc = AV1_RD_PTR32(pc_p, 0);
        if (pc != NULL) {
            v = AV1_RD_F32(pc, 0);
            AV1_WR_PTR32(pc_p, 0, pc + 4);
        }
    }
    av1_s73rn_c_002c1858_vpf(AV1_OFF(ctx_p, 0x11c), v);
    return 0;
#else
    Av1S73RnScriptCtx *ctx = (Av1S73RnScriptCtx *)ctx_p;
    u32 **pc = (u32 **)pc_p;
    Av1S73RnScriptObj *obj = ctx->objs[idx];
    f32 v;
    if (obj != NULL && obj->sub->f38 != 0) { (*pc)++; }
    if (obj != NULL) {
        v = *(f32 *)&obj->arr30[obj->sp0--];
    } else {
        u32 *p = *pc;
        *pc = p + 1;
        v = *(f32 *)p;
    }
    av1_s73rn_c_002c1858_vpf(ctx->f11c, v);
    return 0;
#endif
}

s32 av1_s73rn_002bdf10(u8 *obj_p, const char *name) {
#if !defined(__mips__)
    if (obj_p != NULL) {
        u32 len = av1_s73rn_c_00381438_up(name);
        u32 h = av1_s73rn_c_002878b0_upuu(name, len, 0U);
        u8 *sub = AV1_RD_PTR32(obj_p, 0x1c);
        u32 n = (sub != NULL) ? AV1_RD_U32(sub, 0x14) : 0U;
        u8 *arr = (sub != NULL) ? AV1_RD_PTR32(sub, 0x28) : NULL;
        u32 i;
        for (i = 0U; i < n; i++) {
            if (AV1_RD_U32(arr, (s32)(i * 20U)) == h) {
                return (s32)i;
            }
        }
    }
    return -1;
#else
    typedef struct { u32 hash; u8 pad[16]; } Entry;
    Av1S73RnScriptObj *obj = (Av1S73RnScriptObj *)obj_p;
    u32 len = av1_s73rn_c_00381438_up(name);
    u32 h = av1_s73rn_c_002878b0_upuu(name, len, 0U);
    Av1S73RnScriptSub *sub = obj->sub;
    u32 n = sub->f14;
    if (n != 0U) {
        Entry *arr = (Entry *)sub->f28;
        u32 i = 0U;
        do {
            if (arr->hash == h) { return (s32)i; }
            i++;
            arr++;
        } while (i < n);
    }
    return -1;
#endif
}

void av1_s73rn_002be028(u8 *ctx_p, s32 idx, f32 val, s32 is_ptr, s32 is_str) {
#if !defined(__mips__)
    u8 *obj = (ctx_p != NULL) ? AV1_RD_PTR32(ctx_p, 0xf0 + idx * 4) : NULL;
    if (obj != NULL) {
        u8 tag = (is_ptr != 0) ? 4U : ((is_str != 0) ? 5U : 3U);
        s8 sp = (s8)(AV1_RD_S8(obj, 8) + 1);
        u8 *a34 = AV1_RD_PTR32(obj, 0x34);
        u8 *a30 = AV1_RD_PTR32(obj, 0x30);
        AV1_WR_S8(obj, 8, sp);
        AV1_WR_U8(a34, sp, tag);
        AV1_WR_F32(a30, AV1_RD_S8(obj, 8) * 4, val);
    }
#else
    Av1S73RnScriptCtx *ctx = (Av1S73RnScriptCtx *)ctx_p;
    Av1S73RnScriptObj *obj = ctx->objs[idx];
    u8 tag;
    if (is_ptr != 0) {
        tag = 4U;
    } else if (is_str != 0) {
        tag = 5U;
    } else {
        tag = 3U;
    }
    obj->arr34[++obj->sp0] = tag;
    *(f32 *)&obj->arr30[obj->sp0] = val;
#endif
}

void *av1_s73rn_002be6b8(void *ctx_p, const char *name, u32 val) {
#if !defined(__mips__)
    u32 len = av1_s73rn_c_00381438_up(name);
    u32 h = av1_s73rn_c_002878b0_upuu(name, len, 0U);
    u8 *g = av1_s73rn_g_004415f8;
    s32 n = AV1_RD_S32(g, 0);
    s32 i;
    for (i = 0; i < n; i++) {
        u8 *e = AV1_OFF(g, 4 + i * 12);
        if (AV1_RD_U32(e, 0) == h) {
            if (AV1_RD_PTR32(e, 8) != ctx_p) { return NULL; }
            AV1_WR_U32(e, 4, val);
            AV1_WR_PTR32(e, 8, ctx_p);
            return ctx_p;
        }
    }
    {
        s32 idx = AV1_RD_S32(g, 0);
        u8 *e = AV1_OFF(g, 4 + idx * 12);
        AV1_WR_U32(e, 0, h);
        AV1_WR_U32(e, 4, val);
        AV1_WR_PTR32(e, 8, ctx_p);
        AV1_WR_S32(g, 0, idx + 1);
    }
    return ctx_p;
#else
    typedef struct { u32 h; u32 v; void *ctx; } Slot;
    typedef struct { s32 count; Slot slots[1]; } Table;
    u32 len = av1_s73rn_c_00381438_up(name);
    u32 h = av1_s73rn_c_002878b0_upuu(name, len, 0U);
    Table *t = (Table *)av1_s73rn_g_004415f8;
    s32 i = 0;
    if (t->count > 0) {
        Slot *s = t->slots;
        do {
            if (s->h == h) {
                if (s->ctx != ctx_p) { return NULL; }
                s->v = val;
                s->ctx = ctx_p;
                return ctx_p;
            }
            i++;
            s++;
        } while (i < t->count);
    }
    t->slots[t->count].h = h;
    t->slots[t->count].v = val;
    t->slots[t->count].ctx = ctx_p;
    t->count++;
    return ctx_p;
#endif
}

f32 av1_s73rn_002be908(u8 *obj_p, u16 idx, s32 sub_idx, f32 scale) {
#if !defined(__mips__)
    u8 *base = AV1_RD_PTR32(obj_p, 4);
    u8 *e = AV1_OFF(base, sub_idx * 4);
    f32 x = (f32)idx;
    f32 x0 = (f32)AV1_RD_U16(e, 0);
    f32 x1 = (f32)AV1_RD_U16(e, 4);
    f32 y0 = (f32)AV1_RD_S16(e, 2) * scale;
    f32 y1 = (f32)AV1_RD_S16(e, 6) * scale;
    return y0 + ((x - x0) / (x1 - x0)) * (y1 - y0);
#else
    typedef struct { u16 x0; s16 y0; u16 x1; s16 y1; } Key;
    typedef struct { u32 pad; Key *keys; } Obj;
    Key *k = (Key *)((u8 *)((Obj *)obj_p)->keys + sub_idx * 4);
    f32 x = (f32)idx;
    f32 x0 = (f32)k->x0;
    f32 x1 = (f32)k->x1;
    f32 y1 = (f32)k->y1 * scale;
    f32 y0 = (f32)k->y0 * scale;
    return y0 + ((x - x0) / (x1 - x0)) * (y1 - y0);
#endif
}

u8 *av1_s73rn_002bee88(u8 *obj_p, const char *name) {
#if !defined(__mips__)
    u16 n = AV1_RD_U16(obj_p, 0x0a);
    u8 *p = AV1_RD_PTR32(obj_p, 0x0c);
    u16 i;
    for (i = 0U; i < n; i++) {
        if (av1_s73rn_c_00385390_ippu((const char *)p, name, 15U) == 0) {
            return p;
        }
        p = AV1_OFF(p, 60);
    }
    return NULL;
#else
    typedef struct { u8 pad0[0x0a]; u16 n; u8 *arr; } Obj;
    Obj *o = (Obj *)obj_p;
    u16 n = o->n;
    if (n != 0U) {
        u8 *p = o->arr;
        s32 i = 0;
        do {
            if (av1_s73rn_c_00385390_ippu((const char *)p, name, 15U) == 0) {
                return p;
            }
            i++;
            p += 60;
        } while (i < o->n);
    }
    return NULL;
#endif
}

void av1_s73rn_002bf8b0(u8 *node_p) {
#if !defined(__mips__)
    if (node_p != NULL) {
        u64 f = AV1_RD_U64(node_p, 0xd8);
        if ((f & (1ULL << 40)) == 0ULL) {
            u8 *child;
            AV1_WR_U64(node_p, 0xd8, f | (1ULL << 40));
            child = AV1_RD_PTR32(node_p, 0xc8);
            if (child != NULL) {
                av1_s73rn_002bf8b0(child);
            }
        }
        {
            u8 *sib = AV1_RD_PTR32(node_p, 0xcc);
            if (sib != NULL) {
                av1_s73rn_002bf8b0(sib);
            }
        }
    }
#else
    typedef struct Node {
        u8 pad0[0xc8];
        struct Node *child;
        struct Node *sib;
        u8 pad_d0[8];
        u64 flags;
    } Node;
    Node *n = (Node *)node_p;
    if ((n->flags & (1ULL << 40)) == 0ULL) {
        n->flags |= (1ULL << 40);
        if (n->child != NULL) { av1_s73rn_002bf8b0((u8 *)n->child); }
    }
    if (n->sib != NULL) { av1_s73rn_002bf8b0((u8 *)n->sib); }
#endif
}

void av1_s73rn_002bf828(u8 *node_p) {
#if !defined(__mips__)
    if (node_p != NULL) {
        u64 f = AV1_RD_U64(node_p, 0xd8) & ~(1ULL << 41);
        u8 *d0;
        AV1_WR_U64(node_p, 0xd8, f);
        if ((f & (1ULL << 40)) == 0ULL) {
            u8 *child;
            AV1_WR_U64(node_p, 0xd8, f | (1ULL << 40));
            child = AV1_RD_PTR32(node_p, 0xc8);
            if (child != NULL) { av1_s73rn_002bf8b0(child); }
        }
        d0 = AV1_RD_PTR32(node_p, 0xd0);
        if (d0 != NULL) { AV1_WR_U8(d0, 0x14, 1U); }
    }
    AV1_WR_U32(av1_s73rn_g_00441020, 0x7c, AV1_RD_U32(av1_s73rn_g_00441020, 0x7c) + 1U);
#else
    typedef struct {
        u8 pad0[0xc8];
        u8 *child;
        u8 *sib;
        u8 *d0;
        u8 pad_d4[4];
        u64 flags;
    } Node;
    typedef struct { u8 pad0[0x7c]; u32 f7c; } G;
    Node *n = (Node *)node_p;
    if (n != NULL) {
        u64 f = n->flags & ~(1ULL << 41);
        n->flags = f;
        if ((f & (1ULL << 40)) == 0ULL) {
            n->flags = f | (1ULL << 40);
            if (n->child != NULL) { av1_s73rn_002bf8b0(n->child); }
        }
        n->d0[0x14] = 1U;
    }
    ((G *)av1_s73rn_g_00441020)->f7c++;
#endif
}

void av1_s73rn_002bf918(u8 *node_p, s32 flag) {
#if !defined(__mips__)
    if (node_p != NULL) {
        u8 val = (flag != 0) ? 0x20U : 0U;
        if (AV1_RD_U8(node_p, 0xdc) != val) {
            u64 f;
            u8 *d0;
            AV1_WR_U8(node_p, 0xdc, val);
            if (val == 0x20U) { av1_s73rn_c_002bfc70_vp(node_p); }
            f = AV1_RD_U64(node_p, 0xd8);
            if ((f & (1ULL << 40)) == 0ULL) {
                u8 *child;
                AV1_WR_U64(node_p, 0xd8, f | (1ULL << 40));
                child = AV1_RD_PTR32(node_p, 0xc8);
                if (child != NULL) { av1_s73rn_002bf8b0(child); }
            }
            d0 = AV1_RD_PTR32(node_p, 0xd0);
            if (d0 != NULL) { AV1_WR_U8(d0, 0x14, 1U); }
        }
    }
#else
    typedef struct {
        u8 pad0[0xc8];
        u8 *child;
        u8 *sib;
        u8 *d0;
        u8 pad_d4[4];
        union {
            u64 flags;
            struct {
                u32 lo;
                u8 fdc;
                u8 pad_dd[3];
            } s;
        } u;
    } Node;
    Node *n = (Node *)node_p;
    if (n != NULL) {
        u8 val = (flag != 0) ? 0x20U : 0U;
        if (n->u.s.fdc != val) {
            u64 f;
            n->u.s.fdc = val;
            if (val == 0x20U) { av1_s73rn_c_002bfc70_vp(n); }
            f = n->u.flags;
            if ((f & (1ULL << 40)) == 0ULL) {
                n->u.flags = f | (1ULL << 40);
                if (n->child != NULL) { av1_s73rn_002bf8b0(n->child); }
            }
            n->d0[0x14] = 1U;
        }
    }
#endif
}

void av1_s73rn_002bf9a0(u8 *node_p, f32 alpha) {
#if !defined(__mips__)
    u32 iv = av1_s73rn_c_002126d0_uf(alpha * 32.0f);
    u8 val = (iv < 256U) ? (u8)iv : 0xffU;
    if (node_p != NULL && AV1_RD_U8(node_p, 0xdc) != val) {
        u64 f;
        u8 *d0;
        AV1_WR_U8(node_p, 0xdc, val);
        f = AV1_RD_U64(node_p, 0xd8);
        if ((f & (1ULL << 40)) == 0ULL) {
            u8 *child;
            AV1_WR_U64(node_p, 0xd8, f | (1ULL << 40));
            child = AV1_RD_PTR32(node_p, 0xc8);
            if (child != NULL) { av1_s73rn_002bf8b0(child); }
        }
        d0 = AV1_RD_PTR32(node_p, 0xd0);
        if (d0 != NULL) { AV1_WR_U8(d0, 0x14, 1U); }
    }
#else
    typedef struct {
        u8 pad0[0xc8];
        u8 *child;
        u8 *sib;
        u8 *d0;
        u8 pad_d4[4];
        union {
            u64 flags;
            struct {
                u32 lo;
                u8 fdc;
                u8 pad_dd[3];
            } s;
        } u;
    } Node;
    Node *n = (Node *)node_p;
    u32 iv = av1_s73rn_c_002126d0_uf(alpha * 32.0f);
    u32 val = 255U;
    if (iv < 256U) { val = iv; }
    if (n != NULL && n->u.s.fdc != (u8)val) {
        u64 f;
        n->u.s.fdc = (u8)val;
        f = n->u.flags;
        if ((f & (1ULL << 40)) == 0ULL) {
            n->u.flags = f | (1ULL << 40);
            if (n->child != NULL) { av1_s73rn_002bf8b0(n->child); }
        }
        n->d0[0x14] = 1U;
    }
#endif
}

void av1_s73rn_002bfb78(u8 *node_p, const u8 *mat_p) {
#if !defined(__mips__)
    if (node_p != NULL) {
        s32 i;
        u64 f;
        u8 *d0;
        for (i = 0; i < 16; i++) {
            AV1_WR_F32(node_p, 0x40 + i * 4, AV1_RD_F32(mat_p, i * 4));
        }
        f = AV1_RD_U64(node_p, 0xd8) & ~(1ULL << 41);
        AV1_WR_U64(node_p, 0xd8, f);
        if ((f & (1ULL << 40)) == 0ULL) {
            u8 *child;
            AV1_WR_U64(node_p, 0xd8, f | (1ULL << 40));
            child = AV1_RD_PTR32(node_p, 0xc8);
            if (child != NULL) { av1_s73rn_002bf8b0(child); }
        }
        d0 = AV1_RD_PTR32(node_p, 0xd0);
        if (d0 != NULL) { AV1_WR_U8(d0, 0x14, 1U); }
    }
#else
    typedef struct {
        u8 pad0[0x40];
        Av1S73RnMat64 mat;
        u8 pad80[0x48];
        u8 *child;
        u8 *sib;
        u8 *d0;
        u8 pad_d4[4];
        u64 flags;
    } Node;
    Node *n = (Node *)node_p;
    if (n != NULL) {
        u64 f;
        n->mat = *(const Av1S73RnMat64 *)mat_p;
        f = n->flags & ~(1ULL << 41);
        n->flags = f;
        if ((f & (1ULL << 40)) == 0ULL) {
            n->flags = f | (1ULL << 40);
            if (n->child != NULL) { av1_s73rn_002bf8b0(n->child); }
        }
        n->d0[0x14] = 1U;
    }
#endif
}

s32 av1_s73rn_002c0900(u8 *obj_p, u8 *out_ptr, const char *name) {
#if !defined(__mips__)
    if (obj_p != NULL) {
        u16 n = AV1_RD_U16(obj_p, 0);
        u8 *cur = AV1_RD_PTR32(obj_p, 0x0c);
        u16 i;
        AV1_WR_PTR32(out_ptr, 0, cur);
        for (i = 0U; i < n; i++) {
            u8 *d8 = AV1_RD_PTR32(cur, 0xd8);
            if (av1_s73rn_c_00385390_ippu(name, (const char *)AV1_OFF(d8, 0xb0), 16U) == 0) {
                return 1;
            }
            cur = AV1_OFF(cur, 0xe0);
            AV1_WR_PTR32(out_ptr, 0, cur);
        }
    }
    AV1_WR_PTR32(out_ptr, 0, NULL);
    return 0;
#else
    typedef struct Node { u8 pad0[0xd8]; u8 *d8; u8 pad_dc[4]; } Node;
    typedef struct { u16 n; u8 pad2[10]; Node *arr; } Obj;
    Obj *o = (Obj *)obj_p;
    Node **out = (Node **)out_ptr;
    if (o != NULL) {
        u16 n = o->n;
        *out = o->arr;
        if (n != 0U) {
            s32 i = 0;
            do {
                if (av1_s73rn_c_00385390_ippu(name, (const char *)((*out)->d8 + 0xb0), 16U) == 0) {
                    return 1;
                }
                i++;
                (*out)++;
            } while (i < o->n);
        }
    }
    *out = NULL;
    return 0;
#endif
}

s32 av1_s73rn_002c09a8(u8 *obj_p, u8 *out_idx, const char *name) {
#if !defined(__mips__)
    u16 n = AV1_RD_U16(obj_p, 0);
    u8 *p = AV1_RD_PTR32(obj_p, 4);
    u16 i;
    for (i = 0U; i < n; i++) {
        u32 len = av1_s73rn_c_00381438_up(name);
        u32 cmp_len = (len > 15U) ? 16U : len;
        if (av1_s73rn_c_00385390_ippu(name, (const char *)AV1_OFF(p, 0xb0), cmp_len) == 0) {
            AV1_WR_U8(out_idx, 0, AV1_RD_U8(p, 0xc9));
            return 1;
        }
        p = AV1_OFF(p, 0xf0);
    }
    AV1_WR_U8(out_idx, 0, 0xffU);
    return 0;
#else
    typedef struct { u8 pad0[0xb0]; char name[0x19]; u8 c9; u8 pad[0x26]; } Entry;
    typedef struct { u16 n; u8 pad2[2]; Entry *arr; } Obj;
    Obj *o = (Obj *)obj_p;
    u16 n = o->n;
    if (n != 0U) {
        Entry *p = o->arr;
        s32 i = 0;
        do {
            u32 len = av1_s73rn_c_00381438_up(name);
            u32 cmp_len = (len > 15U) ? 16U : len;
            if (av1_s73rn_c_00385390_ippu(name, p->name, cmp_len) == 0) {
                *out_idx = p->c9;
                return 1;
            }
            i++;
            p++;
        } while (i < o->n);
    }
    *out_idx = 0xffU;
    return 0;
#endif
}

void av1_s73rn_002c0a78(void *a0, u8 a1, u8 *out_mat) {
#if !defined(__mips__)
    void *p = av1_s73rn_c_002bfd28_ppi(a0, (s32)a1);
    if (p != NULL) {
        const u8 *src = (const u8 *)av1_s73rn_c_002c03d0_pp(p);
        s32 i;
        for (i = 0; i < 16; i++) {
            AV1_WR_F32(out_mat, i * 4, AV1_RD_F32(src, i * 4));
        }
    }
#else
    void *p = av1_s73rn_c_002bfd28_ppi(a0, (s32)a1);
    if (p != NULL) {
        const f32 *src = (const f32 *)av1_s73rn_c_002c03d0_pp(p);
        f32 *dst = (f32 *)out_mat;
        s32 i;
        for (i = 0; i < 16; i += 2) {
            f32 x = src[i];
            f32 y = src[i + 1];
            dst[i] = x;
            dst[i + 1] = y;
        }
    }
#endif
}

void av1_s73rn_002c0b30(void *a0, u8 a1, u8 *out_mat) {
#if !defined(__mips__)
    u8 *p = (u8 *)av1_s73rn_c_002bfd28_ppi(a0, (s32)a1);
    if (p != NULL) {
        u8 *c0 = AV1_RD_PTR32(p, 0xc0);
        const u8 *src = (const u8 *)av1_s73rn_c_002c03d0_pp((c0 != NULL) ? c0 : p);
        s32 i;
        for (i = 0; i < 16; i++) {
            AV1_WR_F32(out_mat, i * 4, AV1_RD_F32(src, i * 4));
        }
    }
#else
    typedef struct { u8 pad0[0xc0]; void *fc0; } Node;
    Node *p = (Node *)av1_s73rn_c_002bfd28_ppi(a0, (s32)a1);
    if (p != NULL) {
        void *arg = p->fc0;
        const f32 *src;
        f32 *dst = (f32 *)out_mat;
        s32 i;
        if (arg == NULL) { arg = p; }
        src = (const f32 *)av1_s73rn_c_002c03d0_pp(arg);
        for (i = 0; i < 16; i += 2) {
            f32 x = src[i];
            f32 y = src[i + 1];
            dst[i] = x;
            dst[i + 1] = y;
        }
    }
#endif
}

void *av1_s73rn_002c1070(u8 *src_p) {
#if !defined(__mips__)
    u8 *obj = (u8 *)av1_s73rn_c_0021ca78_puii(12U, 16, 0);
    if (obj != NULL) {
        u16 n = AV1_RD_U16(src_p, 2);
        void *arr = av1_s73rn_c_0021ca78_puii((u32)n * 44U, 16, 0);
        AV1_WR_PTR32(obj, 8, arr);
        AV1_WR_PTR32(obj, 4, src_p);
        AV1_WR_U32(obj, 0, (u32)AV1_RD_U16(src_p, 2));
        av1_s73rn_c_002c12f0_vp(obj);
    }
    return obj;
#else
    typedef struct { u16 f0; u16 n; } Src;
    typedef struct { u32 f0; Src *f4; void *f8; } Obj;
    Src *s = (Src *)src_p;
    Obj *o = (Obj *)av1_s73rn_c_0021ca78_puii(12U, 16, 0);
    o->f8 = av1_s73rn_c_0021ca78_puii((u32)s->n * 44U, 16, 0);
    o->f4 = s;
    o->f0 = s->n;
    av1_s73rn_c_002c12f0_vp(o);
    return o;
#endif
}

void av1_s73rn_002c1500(void *a0, void *a1, u8 a2, u8 *obj_p, s16 a4) {
#if !defined(__mips__)
    (void)a0;
    if (obj_p != NULL && (AV1_RD_U8(obj_p, 8) & 1U) == 0U) {
        u32 flags = AV1_RD_U32(obj_p, 8);
        if ((flags & 2U) != 0U) {
            av1_s73rn_c_002c1bc0_vpuii(AV1_RD_PTR32(obj_p, 0x10), (u32)AV1_RD_U16(obj_p, 0), (s32)a4, (s32)AV1_RD_S16(obj_p, 2));
        } else if ((flags & 0x1000U) != 0U) {
            av1_s73rn_c_002c1bc0_vpuii(AV1_RD_PTR32(obj_p, 0x10), (u32)AV1_RD_U16(obj_p, 0), (s32)AV1_RD_S16(obj_p, 4), 0x7fff);
        } else {
            av1_s73rn_002c2228(AV1_RD_PTR32(obj_p, 0x0c), a1, AV1_RD_U16(obj_p, 0), a2, flags);
        }
    }
#else
    typedef struct { u16 f0; s16 f2; s16 f4; u16 f6; u32 flags; void *fc; void *f10; } Obj;
    Obj *o = (Obj *)obj_p;
    (void)a0;
    if ((*(u8 *)&o->flags & 1U) == 0U) {
        u32 flags = o->flags;
        if ((flags & 2U) != 0U) {
            av1_s73rn_c_002c1bc0_vpuii(o->f10, o->f0, (s32)a4, (s32)o->f2);
        } else if ((flags & 0x1000U) != 0U) {
            av1_s73rn_c_002c1bc0_vpuii(o->f10, o->f0, (s32)o->f4, 0x7fff);
        } else {
            av1_s73rn_002c2228(o->fc, a1, o->f0, a2, flags);
        }
    }
#endif
}

void av1_s73rn_002c15b8(u8 *obj_p, f32 scale) {
#if !defined(__mips__)
    if (obj_p != NULL && AV1_RD_PTR32(obj_p, 0x0c) != NULL && (AV1_RD_U32(obj_p, 8) & 0x0800U) != 0U) {
        u32 u = av1_s73rn_c_002c1580_up(AV1_RD_PTR32(obj_p, 0x0c));
        u16 val = (u16)(s32)((f32)(s32)u * scale);
        av1_s73rn_c_002c1628_vpu(obj_p, (u32)val);
    }
#else
    typedef struct { u16 f0; u8 pad2[6]; u32 flags; void *fc; } Obj;
    Obj *o = (Obj *)obj_p;
    if (o->fc != NULL && (o->flags & 0x0800U) != 0U) {
        u32 u = av1_s73rn_c_002c1580_up(o->fc);
        u16 val = (u16)(s32)((f32)(s32)u * scale);
        av1_s73rn_c_002c1628_vpu(o, (u32)val);
    }
#endif
}

f32 av1_s73rn_002c1698(u8 *obj_p) {
#if !defined(__mips__)
    if (obj_p != NULL && AV1_RD_PTR32(obj_p, 0x0c) != NULL) {
        u32 den = av1_s73rn_c_002c1580_up(AV1_RD_PTR32(obj_p, 0x0c));
        return (den != 0U) ? ((f32)AV1_RD_U16(obj_p, 0) / (f32)(s32)den) : 0.0f;
    }
    return 1.0f;
#else
    typedef struct { u16 f0; u8 pad2[10]; void *fc; } Obj;
    Obj *o = (Obj *)obj_p;
    if (o->fc == NULL) {
        return 1.0f;
    } else {
        u32 den = av1_s73rn_c_002c1580_up(o->fc);
        return (f32)o->f0 / (f32)(s32)den;
    }
#endif
}

s32 av1_s73rn_002c18e8(u8 *obj_p) {
#if !defined(__mips__)
    if (obj_p == NULL) { return 0; }
    if (AV1_RD_PTR32(obj_p, 0x0c) == NULL) { return 1; }
    if ((AV1_RD_U32(obj_p, 8) & 0x0802U) != 0U) { return 0; }
    if (AV1_RD_PTR32(obj_p, 0x0c) != NULL) {
        u32 u = av1_s73rn_c_002c1580_up(AV1_RD_PTR32(obj_p, 0x0c));
        if (AV1_RD_U16(obj_p, 0) < u) { return 0; }
        return 1;
    }
    return 0;
#else
    typedef struct { u16 f0; u8 pad2[6]; u32 flags; void *fc; } Obj;
    Obj *o = (Obj *)obj_p;
    if (o == NULL) { return 0; }
    if (o->fc == NULL) { return 1; }
    if ((o->flags & 0x0802U) != 0U) { return 0; }
    if (o->fc != NULL) {
        u32 u = av1_s73rn_c_002c1580_up(o->fc);
        if (o->f0 < u) { return 0; }
    }
    return 1;
#endif
}

void av1_s73rn_002c1998(u8 *obj_p, u16 val) {
#if !defined(__mips__)
    u32 r = av1_s73rn_c_002126d0_uf((f32)val * 10.000001f);
    if (obj_p != NULL) {
        AV1_WR_U16(obj_p, 2, (r > 0x7fffU) ? 0x7fffU : (u16)r);
        AV1_WR_U32(obj_p, 8, AV1_RD_U32(obj_p, 8) | 2U);
    }
#else
    typedef struct { u16 f0; u16 f2; u8 pad4[4]; u32 flags; } Obj;
    Obj *o = (Obj *)obj_p;
    u32 r = av1_s73rn_c_002126d0_uf((f32)val * 10.000001f);
    if (r > 0x7fffU) {
        o->f2 = 0x7fffU;
    } else {
        o->f2 = (u16)r;
    }
    o->flags |= 2U;
#endif
}

const char *av1_s73rn_002c1a10(const char *name, u8 *obj_p) {
#if !defined(__mips__)
    if (obj_p != NULL) {
        u16 n = AV1_RD_U16(obj_p, 2);
        u8 *arr = AV1_RD_PTR32(obj_p, 8);
        u16 i;
        for (i = 0U; i < n; i++) {
            const char *e = (const char *)AV1_OFF(arr, (s32)i * 32);
            if (av1_s73rn_c_00381740_ippu(name, e, 16U) == 0) {
                return e + 16;
            }
            if (av1_s73rn_c_00381740_ippu(name, e + 16, 16U) == 0) {
                return e;
            }
        }
    }
    return name;
#else
    typedef struct { char a[16]; char b[16]; } Pair;
    typedef struct { u16 f0; u16 n; u32 f4; Pair *arr; } Obj;
    Obj *o = (Obj *)obj_p;
    if (o != NULL) {
        u16 n = o->n;
        if (n != 0U) {
            u32 i = 0U;
            do {
                if (av1_s73rn_c_00381740_ippu(name, o->arr[i].a, 16U) == 0) {
                    return o->arr[i].b;
                }
                if (av1_s73rn_c_00381740_ippu(name, o->arr[i].b, 16U) == 0) {
                    return o->arr[i].a;
                }
                i++;
            } while (i < o->n);
        }
    }
    return name;
#endif
}

void av1_s73rn_002c1ad0(u8 *a0, u8 *a1, u8 a2, u32 a3) {
#if !defined(__mips__)
    if (a1 != NULL) {
        u8 *arr10 = AV1_RD_PTR32(a1, 0x10);
        s32 off = (s32)a2 * 8;
        u8 *key = ((a3 & 0x10U) != 0U) ? AV1_OFF(a0, 1) : a0;
        if (AV1_RD_PTR32(arr10, off) != key) {
            u8 *p = AV1_RD_PTR32(arr10, off + 4);
            while (p != NULL) {
                const char *nm = (const char *)AV1_OFF(AV1_RD_PTR32(p, 0xd8), 0xb0);
                const char *mapped = ((a3 & 0x10U) != 0U)
                    ? av1_s73rn_002c1a10(nm, AV1_RD_PTR32(a1, 8))
                    : nm;
                u8 *found = av1_s73rn_002bee88(a0, mapped);
                AV1_WR_PTR32(p, 0xd4, found);
                if (found != NULL) {
                    av1_s73rn_c_002bf1d8_vpp(p, AV1_OFF(found, 0x14));
                }
                p = AV1_RD_PTR32(p, 0xc4);
            }
            AV1_WR_PTR32(AV1_RD_PTR32(a1, 0x10), off, key);
        }
    }
#else
    typedef struct Node {
        u8 pad0[0xc4];
        struct Node *fc4;
        u8 pad_c8[8];
        u8 *fd4;
        u8 *fd8;
    } Node;
    typedef struct { void *key; Node *head; } Slot;
    typedef struct { u8 pad0[8]; u8 *f8; u8 padc[4]; Slot *f10; } Obj;
    Obj *o = (Obj *)a1;
    Slot *sl = &o->f10[a2];
    u32 mask = a3 & 0x10U;
    void *key = (mask != 0U) ? (a0 + 1) : a0;
    if (sl->key != key) {
        Node *p = sl->head;
        while (p != NULL) {
            const char *mapped = (mask != 0U)
                ? av1_s73rn_002c1a10((const char *)(p->fd8 + 0xb0), o->f8)
                : (const char *)(p->fd8 + 0xb0);
            u8 *found = av1_s73rn_002bee88(a0, mapped);
            p->fd4 = found;
            if (found != NULL) {
                av1_s73rn_c_002bf1d8_vpp(p, found + 0x14);
            }
            p = p->fc4;
        }
        o->f10[a2].key = key;
    }
#endif
}

void av1_s73rn_002c2228(void *a0, void *a1, u16 a2, u32 a3, u32 a4) {
#if !defined(__mips__)
    av1_s73rn_002c1ad0((u8 *)a0, (u8 *)a1, (u8)a3, a4);
    if (a1 != NULL) {
        u8 *arr10 = AV1_RD_PTR32(a1, 0x10);
        u8 *p = AV1_RD_PTR32(arr10, (s32)a3 * 8 + 4);
        u32 flag = ((u32)((s32)a4 >> 4)) & 1U;
        while (p != NULL) {
            u8 *d4 = AV1_RD_PTR32(p, 0xd4);
            if (d4 != NULL) {
                av1_s73rn_c_002bf6f8_v5(d4, p, AV1_OFF(p, 0x40), (u32)a2, flag);
                av1_s73rn_002bf828(p);
            } else {
                av1_s73rn_c_002bfc70_vp(p);
            }
            p = AV1_RD_PTR32(p, 0xc4);
        }
    }
#else
    typedef struct Node {
        u8 pad0[0x40];
        u8 f40[0x84];
        struct Node *fc4;
        u8 pad_c8[12];
        void *fd4;
    } Node;
    typedef struct { void *key; Node *head; } Slot;
    typedef struct { u8 pad0[0x10]; Slot *f10; } Obj;
    Node *p;
    u8 flag;
    av1_s73rn_002c1ad0((u8 *)a0, (u8 *)a1, (u8)a3, a4);
    p = ((Obj *)a1)->f10[a3].head;
    if (p != NULL) {
        flag = (u8)(((u32)((s32)a4 >> 4)) & 1U);
        do {
            if (p->fd4 != NULL) {
                av1_s73rn_c_002bf6f8_v5(p->fd4, p, p->f40, (u32)a2, flag);
                av1_s73rn_002bf828((u8 *)p);
            } else {
                av1_s73rn_c_002bfc70_vp(p);
            }
            p = p->fc4;
        } while (p != NULL);
    }
#endif
}

u8 *av1_s73rn_002c2638(u8 *obj_p, u32 a1, s32 a2) {
#if !defined(__mips__)
    u32 n = AV1_RD_U32(obj_p, 0);
    u8 *p = AV1_RD_PTR32(obj_p, 0x0c);
    u32 best_v = 0xffffffffU;
    u8 *best = NULL;
    u32 i;
    for (i = 0U; i < n; i++) {
        if (AV1_RD_U32(p, 8) != 0U && AV1_RD_U32(p, 4) != a1) {
            u32 v = AV1_RD_U32(p, 0);
            if (v <= best_v) {
                u8 *p14 = AV1_RD_PTR32(p, 0x14);
                if (p14 != NULL) {
                    u32 f8 = AV1_RD_U32(p14, 8);
                    if (a2 != 0) {
                        if ((f8 & 0x1000U) != 0U) { best_v = v; best = p; }
                    } else {
                        if ((f8 & 0x1000U) == 0U) { best_v = v; best = p; }
                    }
                } else if (a2 == 0) {
                    best_v = v;
                    best = p;
                }
            }
        }
        p = AV1_OFF(p, 0x1c);
    }
    if (best != NULL) { AV1_WR_U32(best, 4, a1); }
    return best;
#else
    typedef struct { u8 pad0[8]; u32 f8; } Sub;
    typedef struct { u32 f0; u32 f4; u32 f8; u8 padc[8]; Sub *f14; u8 pad18[4]; } Entry;
    typedef struct { u32 n; u8 pad4[8]; Entry *arr; } Obj;
    Obj *o = (Obj *)obj_p;
    u32 best_v = 0xffffffffU;
    u32 n = o->n;
    Entry *p = o->arr;
    Entry *best = NULL;
    u32 i;
    for (i = 0U; i < n; i++, p++) {
        if (p->f8 != 0U && p->f4 != a1) {
            u32 v = p->f0;
            if (v <= best_v) {
                Sub *s = p->f14;
                if (s != NULL) {
                    if (a2 != 0) {
                        if ((s->f8 & 0x1000U) != 0U) { best_v = v; best = p; }
                    } else {
                        if ((s->f8 & 0x1000U) == 0U) { best_v = v; best = p; }
                    }
                } else if (a2 == 0) {
                    best_v = v;
                    best = p;
                }
            }
        }
    }
    if (best != NULL) { best->f4 = a1; }
    return (u8 *)best;
#endif
}

void av1_s73rn_002c2860(u8 *obj_p, u8 *slot_ptr, s16 a2) {
#if !defined(__mips__)
    u8 *p = AV1_RD_PTR32(slot_ptr, 0);
    if (p != NULL && av1_s73rn_c_002c2848_ip(p) == 0) {
        u8 *cur = AV1_RD_PTR32(slot_ptr, 0);
        AV1_WR_U32(cur, 8, 0U);
        cur = AV1_RD_PTR32(slot_ptr, 0);
        av1_s73rn_c_002c1478_vppi(AV1_RD_PTR32(obj_p, 4), AV1_RD_PTR32(cur, 0x10), (s32)a2);
        cur = AV1_RD_PTR32(slot_ptr, 0);
        AV1_WR_U32(AV1_RD_PTR32(cur, 0x18), 0, 0U);
        if (AV1_RD_PTR32(slot_ptr, 0) != NULL) {
            AV1_WR_PTR32(slot_ptr, 0, NULL);
        }
    }
#else
    typedef struct { u8 pad0[8]; u32 f8; u8 padc[4]; void *f10; u8 pad14[4]; u32 *f18; } Slot;
    typedef struct { u32 pad0; void *f4; } Obj;
    Slot **sp = (Slot **)slot_ptr;
    Slot *p = *sp;
    if (p != NULL && av1_s73rn_c_002c2848_ip(p) == 0) {
        (*sp)->f8 = 0U;
        av1_s73rn_c_002c1478_vppi(((Obj *)obj_p)->f4, (*sp)->f10, (s32)a2);
        *(*sp)->f18 = 0U;
        if (*sp != NULL) { *sp = NULL; }
    }
#endif
}

typedef s32 (*Av1S73RnVt3028A)(void *, void *, u32);
typedef void *(*Av1S73RnVt3028B)(void *, void *, void *, f32, f32);
typedef void (*Av1S73RnVt3028C)(void *, void *);

s32 av1_s73rn_002c3028(u8 *obj_p, void *a1, void *a2, f32 scale) {
#if !defined(__mips__)
    u8 *vt = AV1_RD_PTR32(obj_p, 0x18);
    if (vt != NULL) {
        s16 d0 = AV1_RD_S16(vt, 0x10);
        Av1S73RnVt3028A fn0 = (Av1S73RnVt3028A)AV1_RD_FN32(vt, 0x14);
        if (fn0 != NULL && fn0(AV1_OFF(obj_p, (s32)d0), a2, 0U) != 0) {
            u8 *vt2 = AV1_RD_PTR32(obj_p, 0x18);
            s16 d1 = AV1_RD_S16(vt2, 0x20);
            f32 s = av1_s73rn_c_002c3378_ff(scale);
            Av1S73RnVt3028B fn1 = (Av1S73RnVt3028B)AV1_RD_FN32(vt2, 0x24);
            void *res = (fn1 != NULL) ? fn1(AV1_OFF(obj_p, (s32)d1), a1, AV1_RD_PTR32(obj_p, 0), s, AV1_RD_F32(obj_p, 4)) : NULL;
            if (res != NULL) {
                u8 *vt3 = AV1_RD_PTR32(obj_p, 0x18);
                s16 d2 = AV1_RD_S16(vt3, 0x18);
                Av1S73RnVt3028C fn2 = (Av1S73RnVt3028C)AV1_RD_FN32(vt3, 0x1c);
                if (fn2 != NULL) { fn2(AV1_OFF(obj_p, (s32)d2), a2); }
                AV1_WR_PTR32(obj_p, 8, res);
                return 1;
            }
        }
    }
    return 0;
#else
    typedef struct {
        u8 pad0[0x10];
        s16 d0; u16 p12; Av1S73RnVt3028A fn0;
        s16 d2; u16 p1a; Av1S73RnVt3028C fn2;
        s16 d1; u16 p22; Av1S73RnVt3028B fn1;
    } Vt;
    typedef struct { void *f0; f32 f4; void *f8; u8 padc[12]; Vt *vt; } Obj;
    Obj *o = (Obj *)obj_p;
    Vt *vt = o->vt;
    if (vt->fn0((u8 *)o + vt->d0, a2, 0U) != 0) {
        Vt *vt2 = o->vt;
        s16 d1 = vt2->d1;
        f32 s = av1_s73rn_c_002c3378_ff(scale);
        void *res = vt2->fn1((u8 *)o + d1, a1, o->f0, s, o->f4);
        if (res != NULL) {
            Vt *vt3 = o->vt;
            vt3->fn2((u8 *)o + vt3->d2, a2);
            o->f8 = res;
            return 1;
        }
    }
    return 0;
#endif
}

s32 av1_s73rn_002c3100(u8 *obj_p, void *a1, void *a2, f32 scale) {
#if !defined(__mips__)
    u8 *vt = AV1_RD_PTR32(obj_p, 0x18);
    if (vt != NULL) {
        s16 d0 = AV1_RD_S16(vt, 0x10);
        Av1S73RnVt3028A fn0 = (Av1S73RnVt3028A)AV1_RD_FN32(vt, 0x14);
        if (fn0 != NULL && fn0(AV1_OFF(obj_p, (s32)d0), a2, 0U) != 0) {
            u8 *vt2 = AV1_RD_PTR32(obj_p, 0x18);
            s16 d1 = AV1_RD_S16(vt2, 0x20);
            f32 s = av1_s73rn_c_002c3378_ff(scale);
            Av1S73RnVt3028B fn1 = (Av1S73RnVt3028B)AV1_RD_FN32(vt2, 0x24);
            void *res = (fn1 != NULL) ? fn1(AV1_OFF(obj_p, (s32)d1), a1, NULL, s, AV1_RD_F32(obj_p, 4)) : NULL;
            if (res != NULL) {
                u8 *vt3 = AV1_RD_PTR32(obj_p, 0x18);
                s16 d2 = AV1_RD_S16(vt3, 0x18);
                Av1S73RnVt3028C fn2 = (Av1S73RnVt3028C)AV1_RD_FN32(vt3, 0x1c);
                if (fn2 != NULL) { fn2(AV1_OFF(obj_p, (s32)d2), a2); }
                AV1_WR_PTR32(obj_p, 8, res);
                return 1;
            }
        }
    }
    return 0;
#else
    typedef struct {
        u8 pad0[0x10];
        s16 d0; u16 p12; Av1S73RnVt3028A fn0;
        s16 d2; u16 p1a; Av1S73RnVt3028C fn2;
        s16 d1; u16 p22; Av1S73RnVt3028B fn1;
    } Vt;
    typedef struct { void *f0; f32 f4; void *f8; u8 padc[12]; Vt *vt; } Obj;
    Obj *o = (Obj *)obj_p;
    Vt *vt = o->vt;
    if (vt->fn0((u8 *)o + vt->d0, a2, 0U) != 0) {
        Vt *vt2 = o->vt;
        s16 d1 = vt2->d1;
        f32 s = av1_s73rn_c_002c3378_ff(scale);
        void *res = vt2->fn1((u8 *)o + d1, a1, NULL, s, o->f4);
        if (res != NULL) {
            Vt *vt3 = o->vt;
            vt3->fn2((u8 *)o + vt3->d2, a2);
            o->f8 = res;
            return 1;
        }
    }
    return 0;
#endif
}

/* ---- Wave 1 extras (-snas) ---- */
extern u8 av1_s73rn_g_004413d8[];
extern u8 av1_s73rn_g_00441408[];
extern u8 av1_s73rn_g_004283ac[];
extern void av1_s73rn_c_002a05c0_vp(void *p);
extern void av1_s73rn_c_002b2da0_vp(void *p);
extern void av1_s73rn_c_002c8df0_vppp(void *a0, void *a1, void *a2);
extern void av1_s73rn_c_0022b4a0_v7(void *a0, void *a1, u32 a2, void *a3, s32 a4, s32 a5, s32 a6);
extern void av1_s73rn_c_0022ba38_v7(void *a0, void *a1, u32 a2, void *a3, s32 a4, s32 a5, s32 a6);
extern void av1_s73rn_c_0022bcd8_v7(void *a0, void *a1, u32 a2, void *a3, s32 a4, s32 a5, s32 a6);

void av1_s73rn_002876a8(char *s) {
#if !defined(__mips__)
    if (s != NULL) {
        s32 len = (s32)av1_s73rn_c_00381438_up(s);
        char *p = s + len;
        s32 i = len - 1;
        while (i > 0) {
            p--;
            if (*p == '\\') { break; }
            if (*p == '.') { *p = '\0'; break; }
            i--;
        }
    }
#else
    s32 len = (s32)av1_s73rn_c_00381438_up(s);
    char *p = s + len;
    s32 i = len - 1;
    while (i > 0) {
        p--;
        if (*p == '\\') { break; }
        if (*p == '.') { *p = '\0'; break; }
        i--;
    }
#endif
}

void av1_s73rn_0029d5e0(void) {
#if !defined(__mips__)
    u8 *g = av1_s73rn_g_004412d0;
    u8 *p;
    av1_s73rn_0029d760();
    AV1_WR_U16(g, 0x26, 0x9000U);
    AV1_WR_U8(g, 0x24, 0U);
    AV1_WR_U32(g, 0x30, 0U);
    p = AV1_RD_PTR32(g, 0);
    while (p != NULL) {
        AV1_WR_U32(p, 4, 0U);
        p = AV1_RD_PTR32(p, 0x84);
    }
#else
    typedef struct NodeD5 {
        u32 f0; u32 f4; u8 pad8[0x7c]; struct NodeD5 *f84;
    } NodeD5;
    typedef struct {
        NodeD5 *f0; u8 pad4[0x20]; u8 f24; u8 pad25; u16 f26; u8 pad28[8]; u32 f30;
    } G4412D0_D5;
    G4412D0_D5 *g;
    NodeD5 *p;
    av1_s73rn_0029d760();
    g = (G4412D0_D5 *)av1_s73rn_g_004412d0;
    p = g->f0;
    g->f26 = 0x9000U;
    g->f30 = 0U;
    g->f24 = 0U;
    while (p != NULL) {
        p->f4 = 0U;
        p = p->f84;
    }
#endif
}

void av1_s73rn_002a0640(void) {
#if !defined(__mips__)
    u8 *g = av1_s73rn_g_00441308;
    while (AV1_RD_PTR32(g, 0x14) != NULL) {
        u8 *p14 = AV1_RD_PTR32(g, 0x14);
        av1_s73rn_c_002a05c0_vp(AV1_RD_PTR32(p14, 0x50));
    }
#else
    typedef struct { u8 pad0[0x50]; void *f50; } NodeA06;
    typedef struct { u8 pad0[0x14]; NodeA06 *f14; } G441308;
    G441308 *g = (G441308 *)av1_s73rn_g_00441308;
    while (g->f14 != NULL) {
        av1_s73rn_c_002a05c0_vp(g->f14->f50);
    }
#endif
}

void av1_s73rn_002ac0c0(void) {
#if !defined(__mips__)
    u8 *g = av1_s73rn_g_004413d8;
    while (AV1_RD_PTR32(g, 0x10) != NULL) {
        u8 *p10 = AV1_RD_PTR32(g, 0x10);
        av1_s73rn_c_002a05c0_vp(AV1_RD_PTR32(p10, 0xc8));
    }
#else
    typedef struct { u8 pad0[0xc8]; void *fc8; } NodeC0C0;
    typedef struct { u8 pad0[0x10]; NodeC0C0 *f10; } G4413D8;
    G4413D8 *g = (G4413D8 *)av1_s73rn_g_004413d8;
    while (g->f10 != NULL) {
        av1_s73rn_c_002a05c0_vp(g->f10->fc8);
    }
#endif
}

void av1_s73rn_002b2e78(void) {
#if !defined(__mips__)
    u8 *g = av1_s73rn_g_00441408;
    while (AV1_RD_PTR32(g, 0x18) != NULL) {
        u8 *p18 = AV1_RD_PTR32(g, 0x18);
        av1_s73rn_c_002b2da0_vp(AV1_RD_PTR32(p18, 0x18));
    }
#else
    typedef struct { u8 pad0[0x18]; void *f18; } Node2E78;
    typedef struct { u8 pad0[0x18]; Node2E78 *f18; } G441408;
    G441408 *g = (G441408 *)av1_s73rn_g_00441408;
    while (g->f18 != NULL) {
        av1_s73rn_c_002b2da0_vp(g->f18->f18);
    }
#endif
}

s32 av1_s73rn_002ca838(u8 *obj) {
#if !defined(__mips__)
    u8 *sub;
    if (obj == NULL) { return -2; }
    sub = AV1_RD_PTR32(obj, 0x1c);
    if (sub != NULL) {
        AV1_WR_U32(obj, 0x14, 0U);
        AV1_WR_U32(obj, 8, 0U);
        AV1_WR_U32(obj, 0x18, 0U);
        AV1_WR_U32(sub, 0, (AV1_RD_U32(sub, 0x0c) != 0U) ? 7U : 0U);
        sub = AV1_RD_PTR32(obj, 0x1c);
        av1_s73rn_c_002c8df0_vppp(AV1_RD_PTR32(sub, 0x14), obj, NULL);
        return 0;
    }
    return -2;
#else
    typedef struct { u32 f0; u8 pad4[8]; u32 f0c; u8 pad10[4]; void *f14; } SubA838;
    typedef struct { u8 pad0[8]; u32 f8; u8 padc[8]; u32 f14; u32 f18; SubA838 *f1c; } ObjA838;
    ObjA838 *o = (ObjA838 *)obj;
    SubA838 *sub;
    if (o == NULL) { return -2; }
    sub = o->f1c;
    if (sub != NULL) {
        o->f14 = 0U;
        o->f8 = 0U;
        o->f18 = 0U;
        sub->f0 = (sub->f0c != 0U) ? 7U : 0U;
        av1_s73rn_c_002c8df0_vppp(o->f1c->f14, o, NULL);
        return 0;
    }
    return -2;
#endif
}

#if defined(__mips__)
typedef struct { u8 pad0[0x1c]; void *f1c; } Av1S73RnObj5C;
static __inline__ void av1_s73rn_set_f32_5c(Av1S73RnObj5C *o, f32 *dst, u32 a2, s32 a3, f32 val, s32 a4) {
    *dst = val;
    if (o->f1c != NULL) {
        av1_s73rn_c_0022b4a0_v7(*(void **)av1_s73rn_g_004283ac, o->f1c, a2, dst, a4, 0, a3);
    }
}
static __inline__ void av1_s73rn_set_u8_5c(Av1S73RnObj5C *o, u8 *dst, u32 a2, u8 val, u32 a4) {
    *dst = val;
    if (o->f1c != NULL) {
        av1_s73rn_c_0022ba38_v7(*(void **)av1_s73rn_g_004283ac, o->f1c, a2, dst, 0, (s32)a4, 0);
    }
}
static __inline__ void av1_s73rn_set_v3_5c(Av1S73RnObj5C *o, f32 *dst, u32 a2, s32 a3, f32 x, f32 y, f32 z) {
    dst[0] = x; dst[1] = y; dst[2] = z;
    if (o->f1c != NULL) {
        av1_s73rn_c_0022bcd8_v7(*(void **)av1_s73rn_g_004283ac, o->f1c, a2, dst, 0, 0, a3);
    }
}
#endif

void av1_s73rn_002c5c40(u8 *obj, void *dst, u32 a2, s32 a3, f32 val) {
#if !defined(__mips__)
    AV1_WR_F32(dst, 0, val);
    if (obj != NULL) {
        void *sub = AV1_RD_PTR32(obj, 0x1c);
        if (sub != NULL) {
            av1_s73rn_c_0022b4a0_v7(AV1_RD_PTR32(av1_s73rn_g_004283ac, 0), sub, a2, dst, 0, 0, a3);
        }
    }
#else
    av1_s73rn_set_f32_5c((Av1S73RnObj5C *)obj, (f32 *)dst, a2, a3, val, 0);
#endif
}

void av1_s73rn_002c5cc8(u8 *obj, void *dst, u32 a2, u8 val, u32 a4) {
#if !defined(__mips__)
    AV1_WR_U8(dst, 0, val);
    if (obj != NULL) {
        void *sub = AV1_RD_PTR32(obj, 0x1c);
        if (sub != NULL) {
            av1_s73rn_c_0022ba38_v7(AV1_RD_PTR32(av1_s73rn_g_004283ac, 0), sub, a2, dst, 0, (s32)a4, 0);
        }
    }
#else
    av1_s73rn_set_u8_5c((Av1S73RnObj5C *)obj, (u8 *)dst, a2, val, a4);
#endif
}

void av1_s73rn_002c5d98(u8 *obj, void *dst, u32 a2, s32 a3, f32 x, f32 y, f32 z) {
#if !defined(__mips__)
    AV1_WR_F32(dst, 0, x);
    AV1_WR_F32(dst, 4, y);
    AV1_WR_F32(dst, 8, z);
    if (obj != NULL) {
        void *sub = AV1_RD_PTR32(obj, 0x1c);
        if (sub != NULL) {
            av1_s73rn_c_0022bcd8_v7(AV1_RD_PTR32(av1_s73rn_g_004283ac, 0), sub, a2, dst, 0, 0, a3);
        }
    }
#else
    av1_s73rn_set_v3_5c((Av1S73RnObj5C *)obj, (f32 *)dst, a2, a3, x, y, z);
#endif
}

void av1_s73rn_002c5de8(u8 *obj, void *dst, u32 a2, s32 a3, f32 val) {
#if !defined(__mips__)
    AV1_WR_F32(dst, 0, val);
    if (obj != NULL) {
        void *sub = AV1_RD_PTR32(obj, 0x1c);
        if (sub != NULL) {
            av1_s73rn_c_0022b4a0_v7(AV1_RD_PTR32(av1_s73rn_g_004283ac, 0), sub, a2, dst, 1, 0, a3);
        }
    }
#else
    av1_s73rn_set_f32_5c((Av1S73RnObj5C *)obj, (f32 *)dst, a2, a3, val, 1);
#endif
}


/* ---- Wave 3 Batch 1: Non-script Renderer / Scene (100..160 B) ---- */
extern u8 av1_s73rn_g_00441178[];
extern u8 av1_s73rn_g_00441188[];
extern u8 av1_s73rn_g_00441200[];
extern u8 av1_s73rn_g_00441214[];
extern u8 av1_s73rn_g_00444360[];
extern u8 av1_s73rn_g_0042cdb0[];
extern const char av1_s73rn_str_00429a40[];

extern u16 av1_s73rn_c_00253cd0_upu(void *p, u16 v);
extern void av1_s73rn_c_0025cc00_vuu(u32 a, u32 b);
extern void av1_s73rn_c_0025cc40_vuu(u32 a, u32 b);
extern void av1_s73rn_c_00281300_vp(void *p);
extern void *av1_s73rn_c_002866f8_pp(void *p);
extern s32 av1_s73rn_c_00286830_i4(void *p, void *a1, void *a2, void *a3);
extern void av1_s73rn_c_00286720_vpi(void *p, s32 v);
extern void av1_s73rn_c_00286ab0_vp(void *p);
extern void av1_s73rn_c_0021b238_vpi(void *p, s32 v);
extern void *av1_s73rn_c_0021d158_pi(s32 sz);
extern void *av1_s73rn_c_0021d208_pu(u32 sz);
extern void *av1_s73rn_c_00380c84_pppu(void *dst, const void *src, u32 n);
extern void *av1_s73rn_c_002884f0_pp(void *p);
extern void av1_s73rn_c_00350990_vpp(void *a0, void *a1);
extern void av1_s73rn_c_00355698_vpi(void *a0, s32 v);
extern void av1_s73rn_c_0028aae8_vv(void);
extern void av1_s73rn_c_0028ab40_v5(void *a0, void *a1, void *a2, void *a3, void *a4);
extern void av1_s73rn_c_002b80e0_vp(void *p);
extern s32 av1_s73rn_c_0028bac8_ip(void *p);
extern void av1_s73rn_c_0028db08_vpp(void *a0, void *a1);
extern void av1_s73rn_c_00220980_vi(s32 a0);
extern void av1_s73rn_c_00220ae0_vi(s32 a0);
extern void *av1_s73rn_c_0028c4e0_p4(void *a0, void *a1, void *a2, void *a3);
extern s32 av1_s73rn_c_0028c420_ipp(void *a0, void *a1);
extern s32 av1_s73rn_c_0028be20_ipp(void *a0, void *a1);
extern s32 av1_s73rn_c_0028bc20_i8(void *a0, u32 a1, void *a2, void *a3, void *a4, void *a5, void *a6, void *a7);
extern void av1_s73rn_c_00253cf0_vp(void *p);
extern s32 av1_s73rn_c_0028bca0_iv(void);
extern void av1_s73rn_c_0021ccd8_vpu(void *p, u32 sz);
extern void *av1_s73rn_c_0028d5c0_i4(s32 a0, const char *s, void *a2, s32 a3);
extern s32 av1_s73rn_c_003811d0_ipp(const char *a, const char *b);
extern void av1_s73rn_c_002ae3e8_vpup(void *a0, u32 a1, void *a2);
extern void av1_s73rn_c_002ae788_vppu(void *a0, void *a1, u32 a2);

void av1_s73rn_00281a08(u8 *obj, u8 *a1) {
#if !defined(__mips__)
    if (obj != NULL) {
        u8 *p0;
        u8 *sub;
        u16 v;
        AV1_WR_PTR32(obj, 0x4c, a1);
        p0 = AV1_RD_PTR32(a1, 0);
        sub = (AV1_RD_S32(p0, 4) > 0) ? AV1_RD_PTR32(p0, 0) : NULL;
        v = av1_s73rn_c_00253cd0_upu(AV1_RD_PTR32(AV1_RD_PTR32(sub, 0), 0x170), AV1_RD_U16(obj, 0x44));
        AV1_WR_U16(obj, 0x44, v);
        av1_s73rn_c_0025cc00_vuu((u32)v, 0U);
        av1_s73rn_c_0025cc40_vuu((u32)AV1_RD_U16(obj, 0x44), 0U);
        av1_s73rn_c_00281300_vp(obj);
    }
#else
    typedef struct { u8 pad0[0x170]; void *f170; } Inner;
    typedef struct { Inner *f0; s32 f4; } Arr;
    typedef struct { Arr *f0; } Wrap;
    typedef struct { u8 pad0[0x44]; u16 f44; u8 pad46[6]; Wrap *f4c; } Obj;
    Obj *o = (Obj *)obj;
    Arr *a;
    Arr *sub;
    o->f4c = (Wrap *)a1;
    a = o->f4c->f0;
    sub = (a->f4 <= 0) ? NULL : (Arr *)a->f0;
    o->f44 = av1_s73rn_c_00253cd0_upu(sub->f0->f170, o->f44);
    av1_s73rn_c_0025cc00_vuu((u32)o->f44, 0U);
    av1_s73rn_c_0025cc40_vuu((u32)o->f44, 0U);
    av1_s73rn_c_00281300_vp(o);
#endif
}

typedef void (*Av1S73RnVt2890)(void *);

void av1_s73rn_00282890(u8 *obj) {
#if !defined(__mips__)
    if (obj != NULL) {
        u8 *vt;
        if (AV1_RD_U8(obj, 0x1c) != 0U) {
            vt = AV1_RD_PTR32(obj, 0);
            if (vt != NULL) {
                Av1S73RnVt2890 fn = (Av1S73RnVt2890)AV1_RD_FN32(vt, 0x64);
                if (fn != NULL) { fn(AV1_OFF(obj, (s32)AV1_RD_S16(vt, 0x60))); }
            }
        } else {
            AV1_WR_U8(obj, 0x1c, 1U);
            vt = AV1_RD_PTR32(obj, 0);
            if (vt != NULL) {
                Av1S73RnVt2890 fn = (Av1S73RnVt2890)AV1_RD_FN32(vt, 0x64);
                if (fn != NULL) { fn(AV1_OFF(obj, (s32)AV1_RD_S16(vt, 0x60))); }
            }
            vt = AV1_RD_PTR32(obj, 0);
            if (vt != NULL) {
                Av1S73RnVt2890 fn = (Av1S73RnVt2890)AV1_RD_FN32(vt, 0x6c);
                if (fn != NULL) { fn(AV1_OFF(obj, (s32)AV1_RD_S16(vt, 0x68))); }
            }
        }
    }
#else
    typedef struct {
        u8 pad0[0x60];
        s16 d60; u16 p62; Av1S73RnVt2890 fn60;
        s16 d68; u16 p6a; Av1S73RnVt2890 fn68;
    } Vt;
    typedef struct { Vt *vt; u8 pad4[0x18]; u8 f1c; } Obj;
    Obj *o = (Obj *)obj;
    if (o->f1c != 0U) {
        Vt *vt = o->vt;
        vt->fn60((u8 *)o + vt->d60);
    } else {
        Vt *vt;
        o->f1c = 1U;
        vt = o->vt;
        vt->fn60((u8 *)o + vt->d60);
        vt = o->vt;
        vt->fn68((u8 *)o + vt->d68);
    }
#endif
}

void *av1_s73rn_002867a0(void *a0, void *a1, void *a2) {
    void *p = av1_s73rn_c_002866f8_pp(av1_s73rn_c_0021d158_pi(28));
    if (p != NULL) {
        if (av1_s73rn_c_00286830_i4(p, a0, a1, a2) == 0) {
            av1_s73rn_c_00286720_vpi(p, 3);
            return NULL;
        }
    }
    return p;
}

void av1_s73rn_00286a30(u8 *obj) {
#if !defined(__mips__)
    if (obj != NULL) {
        u8 *p;
        av1_s73rn_c_00286ab0_vp(obj);
        p = AV1_RD_PTR32(obj, 0x14);
        if (p != NULL) {
            av1_s73rn_c_0021d098_vp(p);
            AV1_WR_PTR32(obj, 0x14, NULL);
        }
        p = AV1_RD_PTR32(obj, 0x10);
        if (p != NULL) {
            av1_s73rn_c_0021b238_vpi(p, 0);
            AV1_WR_PTR32(obj, 0x10, NULL);
        }
        AV1_WR_U32(obj, 0x0c, 0U);
        AV1_WR_U32(obj, 8, 0U);
        if (AV1_RD_U8(obj, 4) != 0U) {
            p = AV1_RD_PTR32(obj, 0);
            if (p != NULL) { av1_s73rn_c_0021d098_vp(p); }
            AV1_WR_PTR32(obj, 0, NULL);
        }
    }
#else
    typedef struct { void *f0; u8 f4; u8 pad5[3]; u32 f8; u32 f0c; void *f10; void *f14; } Obj;
    Obj *o = (Obj *)obj;
    av1_s73rn_c_00286ab0_vp(o);
    if (o->f14 != NULL) {
        av1_s73rn_c_0021d098_vp(o->f14);
        o->f14 = NULL;
    }
    if (o->f10 != NULL) {
        av1_s73rn_c_0021b238_vpi(o->f10, 0);
        o->f10 = NULL;
    }
    o->f0c = 0U;
    o->f8 = 0U;
    if (o->f4 != 0U && o->f0 != NULL) {
        av1_s73rn_c_0021d098_vp(o->f0);
    }
    o->f0 = NULL;
#endif
}

s32 av1_s73rn_00286d38(u8 *obj, void *dst, s32 len) {
#if !defined(__mips__)
    if (dst != NULL && obj != NULL) {
        u8 *buf = AV1_RD_PTR32(obj, 0);
        if (buf != NULL) {
            s32 rem = AV1_RD_S32(obj, 8) - AV1_RD_S32(obj, 0x0c);
            if (rem != 0) {
                s32 off = AV1_RD_S32(obj, 0x0c);
                if (rem < len) { len = rem; }
                av1_s73rn_c_00380c84_pppu(dst, AV1_OFF(buf, off), (u32)len);
                AV1_WR_S32(obj, 0x0c, AV1_RD_S32(obj, 0x0c) + len);
                return len;
            }
        }
    }
    return 0;
#else
    typedef struct { u8 *f0; u32 f4; s32 f8; s32 f0c; } Obj;
    Obj *o = (Obj *)obj;
    u8 *buf;
    s32 rem;
    if (dst == NULL) { return 0; }
    buf = o->f0;
    if (buf == NULL) { return 0; }
    rem = o->f8 - o->f0c;
    if (rem == 0) { return 0; }
    if (rem < len) { len = rem; }
    av1_s73rn_c_00380c84_pppu(dst, buf + o->f0c, (u32)len);
    o->f0c += len;
    return len;
#endif
}

void av1_s73rn_00287050(s32 a0) {
#if !defined(__mips__)
    u8 *p = (u8 *)av1_s73rn_c_0028ba78_pi(18);
    while (p != NULL) {
        if (AV1_RD_U8(p, 5) == 0U || a0 == 1) {
            av1_s73rn_c_0028b818_vp(p);
            av1_s73rn_c_00286720_vpi(p, 3);
        }
        p = (u8 *)av1_s73rn_c_0028baa0_pv();
    }
#else
    typedef struct { u8 pad0[5]; u8 f5; } Obj;
    Obj *p = (Obj *)av1_s73rn_c_0028ba78_pi(18);
    while (p != NULL) {
        if (p->f5 == 0U || a0 == 1) {
            av1_s73rn_c_0028b818_vp(p);
            if (p != NULL) { av1_s73rn_c_00286720_vpi(p, 3); }
        }
        p = (Obj *)av1_s73rn_c_0028baa0_pv();
    }
#endif
}

s32 av1_s73rn_00287628(const char *s) {
#if !defined(__mips__)
    if (s != NULL) {
        s32 len = (s32)av1_s73rn_c_00381438_up(s);
        s32 i = len - 1;
        if (i > 0) {
            const char *p = s + i;
            if (*p != '\\') {
                while (*p != '.') {
                    i--;
                    p--;
                    if (i <= 0) { return 0; }
                    if (*p == '\\') { return 0; }
                }
                return 1;
            }
        }
    }
    return 0;
#else
    s32 len = (s32)av1_s73rn_c_00381438_up(s);
    s32 i = len - 1;
    if (i > 0) {
        const char *p = s + i;
        if (*p != '\\') {
            while (*p != '.') {
                i--;
                p--;
                if (i <= 0) { return 0; }
                if (*p == '\\') { return 0; }
            }
            return 1;
        }
    }
    return 0;
#endif
}

void av1_s73rn_00288480(u8 *obj) {
#if !defined(__mips__)
    if (obj != NULL) {
        void *p = AV1_RD_PTR32(obj, 0);
        if (p != NULL) {
            void *sub = av1_s73rn_c_002884f0_pp(p);
            if (sub != NULL) {
                av1_s73rn_c_00350990_vpp(sub, obj);
            } else {
                void *p2 = AV1_RD_PTR32(obj, 0);
                if (p2 != NULL) { av1_s73rn_c_00355698_vpi(p2, 3); }
            }
            AV1_WR_PTR32(obj, 0, NULL);
        }
    }
#else
    void **p = (void **)obj;
    if (*p != NULL) {
        void *sub = av1_s73rn_c_002884f0_pp(*p);
        if (sub != NULL) {
            av1_s73rn_c_00350990_vpp(sub, p);
        } else if (*p != NULL) {
            av1_s73rn_c_00355698_vpi(*p, 3);
        }
        *p = NULL;
    }
#endif
}

s32 av1_s73rn_002888a0(u8 *obj, u8 *out_v, u8 *out_b) {
#if !defined(__mips__)
    if (obj != NULL) {
        u8 *sub = AV1_RD_PTR32(obj, 0x804);
        if (sub != NULL) {
            s32 idx = AV1_RD_S32(obj, 0x808);
            u8 *a0;
            u8 *e = NULL;
            AV1_WR_S32(obj, 0x808, idx + 1);
            a0 = AV1_RD_PTR32(sub, 0xa0);
            if (a0 != NULL && idx >= 0 && idx < AV1_RD_S32(a0, 0x24)) {
                e = AV1_OFF(AV1_RD_PTR32(a0, 0x2c), idx * 48);
            }
            if (e != NULL) {
                s32 i;
                for (i = 0; i < 4; i++) {
                    AV1_WR_U32(out_v, i * 4, AV1_RD_U32(e, 0x10 + i * 4));
                }
                AV1_WR_U8(out_b, 0, AV1_RD_U8(AV1_RD_PTR32(e, 0), 6));
                return 1;
            }
        }
    }
    return 0;
#else
    typedef struct { u8 pad0[6]; u8 f6; } Leaf;
    typedef struct { Leaf *f0; u8 pad4[0x0c]; OpenTakVec4 f10; u8 pad20[0x10]; } Entry;
    typedef struct { u8 pad0[0x24]; s32 n; u8 pad28[4]; Entry *arr; } Sub;
    typedef struct { u8 pad0[0xa0]; Sub *fa0; } Mid;
    typedef struct { u8 pad0[0x804]; Mid *f804; s32 idx; } Obj;
    Obj *o = (Obj *)obj;
    Mid *m = o->f804;
    s32 idx;
    Sub *s;
    Entry *e;
    if (m == NULL) { return 0; }
    idx = o->idx;
    o->idx = idx + 1;
    s = m->fa0;
    e = NULL;
    if (s != NULL && idx >= 0 && idx < s->n) {
        e = &s->arr[idx];
    }
    if (e != NULL) {
        *(OpenTakVec4 *)out_v = e->f10;
        *out_b = e->f0->f6;
        return 1;
    }
    return 0;
#endif
}

void av1_s73rn_0028ab60(void *a0, void *a1, void *a2, void *a3, void *t0, void *t1, void *t2) {
    (void)a0;
    (void)a1;
    av1_s73rn_c_0028aae8_vv();
    av1_s73rn_c_0028ab40_v5(a2, a3, t0, t1, t2);
}

s32 av1_s73rn_0028b240(u8 *obj) {
#if !defined(__mips__)
    if (obj != NULL) {
        u8 *s = AV1_RD_PTR32(obj, 0x0c);
        if (s != NULL) {
            u8 *p10 = AV1_RD_PTR32(s, 0x10);
            u8 *p0c = AV1_RD_PTR32(s, 0x0c);
            av1_s73rn_c_0021d098_vp(p10);
            av1_s73rn_c_0021d098_vp(p0c);
            av1_s73rn_c_0021d098_vp(s);
            AV1_WR_PTR32(obj, 0x0c, NULL);
            return (p10 != NULL && p0c != NULL && s != NULL) ? 1 : 0;
        }
    }
    return 1;
#else
    typedef struct { u8 pad0[0x0c]; void *f0c; void *f10; } Sub;
    typedef struct { u8 pad0[0x0c]; Sub *f0c; } Obj;
    Obj *o = (Obj *)obj;
    Sub *s = o->f0c;
    void *r1;
    void *r2;
    if (s == NULL) { return 1; }
    av1_s73rn_c_0021d098_vp(s->f10);
    av1_s73rn_c_0021d098_vp(s->f0c);
    r1 = s->f0c;
    av1_s73rn_c_0021d098_vp(s);
    r2 = s;
    o->f0c = NULL;
    return (r1 != NULL && r2 != NULL) ? 1 : 0;
#endif
}

s32 av1_s73rn_0028b2b8(u8 *obj) {
#if !defined(__mips__)
    if (obj != NULL && AV1_RD_U8(obj, 0) != 17U) {
        u8 *p2c = AV1_RD_PTR32(obj, 0x2c);
        if (p2c != NULL && (AV1_RD_U8(obj, 2) & 1U) == 0U) {
            av1_s73rn_c_0021d098_vp(p2c);
            AV1_WR_PTR32(obj, 0x2c, NULL);
        }
    }
    return 1;
#else
    typedef struct { u8 f0; u8 f1; u8 f2; u8 pad3[0x29]; void *f2c; } Obj;
    Obj *o = (Obj *)obj;
    if (o != NULL && o->f0 != 17U && o->f2c != NULL && ((o->f2 ^ 1U) & 1U) != 0U) {
        av1_s73rn_c_0021d098_vp(o->f2c);
        o->f2c = NULL;
    }
    return 1;
#endif
}

void av1_s73rn_0028b588(void) {
#if !defined(__mips__)
    u8 *p = AV1_RD_PTR32(av1_s73rn_g_00441188, 0);
    while (p != NULL) {
        u8 *c;
        AV1_WR_U16(p, 0x0a, (u16)(AV1_RD_U16(p, 0x0a) | 4U));
        c = AV1_RD_PTR32(p, 0x0c);
        while (c != NULL) {
            AV1_WR_U16(c, 0x0a, (u16)(AV1_RD_U16(c, 0x0a) | 2U));
            c = AV1_RD_PTR32(c, 0);
        }
        p = AV1_RD_PTR32(p, 0);
    }
    av1_s73rn_c_002b80e0_vp(av1_s73rn_g_0042cdb0);
#else
    typedef struct NodeB5 { struct NodeB5 *f0; u8 pad4[6]; u16 f0a; struct NodeB5 *f0c; } NodeB5;
    NodeB5 *p = *(NodeB5 **)av1_s73rn_g_00441188;
    while (p != NULL) {
        NodeB5 *c;
        p->f0a |= 4U;
        c = p->f0c;
        while (c != NULL) {
            c->f0a |= 2U;
            c = c->f0;
        }
        p = p->f0;
    }
    av1_s73rn_c_002b80e0_vp(av1_s73rn_g_0042cdb0);
#endif
}

void *av1_s73rn_0028ba08(u8 *node_p) {
#if !defined(__mips__)
    u8 *g = av1_s73rn_g_00441178;
    AV1_WR_PTR32(g, 0x34, node_p);
    if (node_p == NULL) { return NULL; }
    if (AV1_RD_U16(node_p, 8) != AV1_RD_U16(g, 0x38)) {
        do {
            u8 *cur = AV1_RD_PTR32(g, 0x34);
            u8 *nxt = AV1_RD_PTR32(cur, 0);
            AV1_WR_PTR32(g, 0x34, nxt);
            if (nxt == NULL) { return NULL; }
        } while (AV1_RD_U16(AV1_RD_PTR32(g, 0x34), 8) != AV1_RD_U16(g, 0x38));
    }
    {
        u8 *cur = AV1_RD_PTR32(g, 0x34);
        if (cur != NULL) {
            AV1_WR_PTR32(g, 0x34, AV1_RD_PTR32(cur, 0));
            return AV1_RD_PTR32(cur, 4);
        }
    }
    return NULL;
#else
    typedef struct NodeBA { struct NodeBA *f0; void *f4; u16 f8; } NodeBA;
    typedef struct { u8 pad0[0x34]; NodeBA *f34; u16 f38; } G441178;
    G441178 *g = (G441178 *)av1_s73rn_g_00441178;
    NodeBA *n = (NodeBA *)node_p;
    NodeBA *cur;
    g->f34 = n;
    if (n == NULL) { return NULL; }
    if (n->f8 != g->f38) {
        do {
            NodeBA *nxt = g->f34->f0;
            g->f34 = nxt;
            if (nxt == NULL) { return NULL; }
        } while (g->f34->f8 != g->f38);
    }
    cur = g->f34;
    if (cur != NULL) {
        g->f34 = cur->f0;
        return cur->f4;
    }
    return NULL;
#endif
}

s32 av1_s73rn_0028bc20(void *a0, u32 a1, void *a2, void *a3, void *t0, void *t1, void *t2, void *t3) {
#if !defined(__mips__)
    u8 *g = av1_s73rn_g_00441178;
    u8 *p = AV1_RD_PTR32(g, 0x10);
    while (p != NULL && AV1_RD_PTR32(p, 4) != a0) {
        p = AV1_RD_PTR32(p, 0);
    }
    if (p != NULL) {
        AV1_WR_PTR32(g, 0x58, t3);
        AV1_WR_U16(g, 0x40, (u16)a1);
        AV1_WR_PTR32(g, 0x44, a2);
        AV1_WR_PTR32(g, 0x48, a3);
        AV1_WR_PTR32(g, 0x4c, t0);
        AV1_WR_PTR32(g, 0x50, t1);
        AV1_WR_PTR32(g, 0x54, t2);
        return av1_s73rn_c_0028bac8_ip(AV1_RD_PTR32(p, 0x0c));
    }
    return 0;
#else
    typedef struct NodeBC { struct NodeBC *f0; void *f4; u32 f8; void *f0c; } NodeBC;
    typedef struct {
        u8 pad0[0x10]; NodeBC *f10; u8 pad14[0x2c];
        u16 f40; u16 p42; void *f44; void *f48; void *f4c; void *f50; void *f54; void *f58;
    } G441178;
    G441178 *g = (G441178 *)av1_s73rn_g_00441178;
    NodeBC *p = g->f10;
    while (p != NULL && p->f4 != a0) {
        p = p->f0;
    }
    if (p != NULL) {
        g->f58 = t3;
        g->f40 = (u16)a1;
        g->f44 = a2;
        g->f48 = a3;
        g->f4c = t0;
        g->f50 = t1;
        g->f54 = t2;
        return av1_s73rn_c_0028bac8_ip(p->f0c);
    }
    return 0;
#endif
}

void *av1_s73rn_0028c1f8(void *a0, void *a1, void *a2, void *a3, void *t0, void *t1) {
    void *res;
    av1_s73rn_c_0028db08_vpp(a1, a2);
    av1_s73rn_c_00220980_vi(17);
    res = av1_s73rn_c_0028c4e0_p4(a0, a3, t0, t1);
    av1_s73rn_c_00220ae0_vi(17);
    return res;
}

void *av1_s73rn_0028c280(void *a0) {
#if !defined(__mips__)
    u8 *p = (u8 *)av1_s73rn_c_0028ba78_pi(12);
    while (p != NULL) {
        if (av1_s73rn_c_0028c420_ipp(a0, AV1_OFF(p, 17)) != 0) { return p; }
        p = (u8 *)av1_s73rn_c_0028baa0_pv();
    }
    return NULL;
#else
    u8 *p = (u8 *)av1_s73rn_c_0028ba78_pi(12);
    while (p != NULL) {
        if (av1_s73rn_c_0028c420_ipp(a0, p + 17) != 0) { return p; }
        p = (u8 *)av1_s73rn_c_0028baa0_pv();
    }
    return NULL;
#endif
}

void *av1_s73rn_0028c2f0(void *a0, void *a1) {
#if !defined(__mips__)
    u8 *p = (u8 *)av1_s73rn_c_0028ba78_pi(12);
    while (p != NULL) {
        if (av1_s73rn_c_0028bc20_i8(p, 0xfffeU, NULL, a0, a1, NULL, NULL, NULL) != 0) {
            return AV1_OFF(p, 17);
        }
        p = (u8 *)av1_s73rn_c_0028baa0_pv();
    }
    return NULL;
#else
    u8 *p = (u8 *)av1_s73rn_c_0028ba78_pi(12);
    while (p != NULL) {
        if (av1_s73rn_c_0028bc20_i8(p, 0xfffeU, NULL, a0, a1, NULL, NULL, NULL) != 0) {
            return p + 17;
        }
        p = (u8 *)av1_s73rn_c_0028baa0_pv();
    }
    return NULL;
#endif
}

void *av1_s73rn_0028c380(void *a0, void *a1) {
#if !defined(__mips__)
    u8 *p = (u8 *)av1_s73rn_c_0028ba78_pi(12);
    void *out = NULL;
    while (p != NULL && av1_s73rn_c_0028be20_ipp(AV1_OFF(p, 17), a0) != 0) {
        p = (u8 *)av1_s73rn_c_0028baa0_pv();
    }
    if (p != NULL) {
        av1_s73rn_c_0028bc20_i8(p, 0xfffeU, NULL, NULL, a1, NULL, NULL, &out);
        return out;
    }
    return NULL;
#else
    u8 *p = (u8 *)av1_s73rn_c_0028ba78_pi(12);
    void *out;
    while (p != NULL) {
        if (av1_s73rn_c_0028be20_ipp(p + 17, a0) == 0) { break; }
        p = (u8 *)av1_s73rn_c_0028baa0_pv();
    }
    if (p == NULL) { return NULL; }
    av1_s73rn_c_0028bc20_i8(p, 0xfffeU, NULL, NULL, a1, NULL, NULL, &out);
    return out;
#endif
}

void *av1_s73rn_0028d648(u16 a0, void *a1, void *a2) {
    void *p = av1_s73rn_c_0028ba78_pi(12);
    while (p != NULL) {
        if (av1_s73rn_c_0028bc20_i8(p, (u32)a0, a1, NULL, NULL, NULL, a2, NULL) != 0) {
            return p;
        }
        p = av1_s73rn_c_0028baa0_pv();
    }
    return NULL;
}

void av1_s73rn_0028d940(u8 *obj, u32 a1) {
#if !defined(__mips__)
    if (obj != NULL) {
        u16 tmp = 0U;
        AV1_WR_U32(obj, 0x10, (AV1_RD_U32(obj, 0x10) & 0xfffffffeU) | (a1 & 1U));
        if (av1_s73rn_c_0028bc20_i8(obj, 0xfffeU, NULL, NULL, &tmp, NULL, NULL, NULL) != 0) {
            do {
                if (tmp == 130U || tmp == 134U) {
                    av1_s73rn_c_00253cf0_vp(&tmp);
                }
            } while (av1_s73rn_c_0028bca0_iv() != 0);
        }
    }
#else
    typedef struct { u8 pad0[0x10]; u32 f10; } Obj;
    Obj *o = (Obj *)obj;
    u16 tmp;
    if (o == NULL) { return; }
    o->f10 = (o->f10 & 0xfffffffeU) | (a1 & 1U);
    if (av1_s73rn_c_0028bc20_i8(o, 0xfffeU, NULL, NULL, &tmp, NULL, NULL, NULL) != 0) {
        do {
            if (tmp == 130U || tmp == 134U) {
                av1_s73rn_c_00253cf0_vp(&tmp);
            }
        } while (av1_s73rn_c_0028bca0_iv() != 0);
    }
#endif
}

s32 av1_s73rn_0028de80(s32 a0, s32 a1) {
#if !defined(__mips__)
    if (a1 != 0) {
        AV1_WR_U32(av1_s73rn_g_00441214, 0, 0U);
        return 1;
    }
    if (a0 == 1) {
        u8 *g = av1_s73rn_g_00441200;
        u8 *p14 = AV1_RD_PTR32(g, 0x14);
        if (p14 != NULL) { av1_s73rn_c_0021d098_vp(p14); }
        AV1_WR_PTR32(g, 0x14, NULL);
    } else {
        u8 *g = av1_s73rn_g_00441200;
        if ((AV1_RD_U32(g, 0) & 8U) == 0U) {
            u8 *p14 = AV1_RD_PTR32(g, 0x14);
            u8 *p18 = AV1_RD_PTR32(g, 0x18);
            av1_s73rn_c_0021ccd8_vpu(p14, (u32)(p18 - p14));
        }
    }
    return 1;
#else
    typedef struct { u32 f0; u8 pad4[0x10]; u8 *f14; u8 *f18; } G441200;
    if (a1 != 0) {
        *(u32 *)av1_s73rn_g_00441214 = 0U;
        return 1;
    }
    if (a0 == 1) {
        G441200 *g = (G441200 *)av1_s73rn_g_00441200;
        if (g->f14 != NULL) { av1_s73rn_c_0021d098_vp(g->f14); }
        g->f14 = NULL;
    } else {
        G441200 *g = (G441200 *)av1_s73rn_g_00441200;
        if ((g->f0 & 8U) == 0U) {
            av1_s73rn_c_0021ccd8_vpu(g->f14, (u32)(g->f18 - g->f14));
        }
    }
    return 1;
#endif
}

u32 av1_s73rn_0028e0b0(void) {
#if !defined(__mips__)
    u8 *p = (u8 *)av1_s73rn_c_0028d5c0_i4(96, av1_s73rn_str_00429a40, AV1_RD_PTR32(av1_s73rn_g_00444360, 0), 0);
    u32 n = 0U;
    if (p != NULL) {
        n = (u32)(((u32)AV1_RD_U8(p, 1) << 8) | (u32)AV1_RD_U8(p, 0)) << 2;
    }
    return n + (((n ^ 0x0fU) + 1U) & 0x0fU);
#else
    u8 *p = (u8 *)av1_s73rn_c_0028d5c0_i4(96, av1_s73rn_str_00429a40, *(void **)av1_s73rn_g_00444360, 0);
    u32 n = 0U;
    if (p != NULL) {
        n = (u32)(((u32)p[1] << 8) | (u32)p[0]) << 2;
    }
    return n + (((n ^ 0x0fU) + 1U) & 0x0fU);
#endif
}

u8 *av1_s73rn_0028f798(u8 *obj) {
#if !defined(__mips__)
    if (obj != NULL) {
        u8 *sub = AV1_OFF(obj, 0x18);
        AV1_WR_PTR32(obj, 0x18, av1_s73rn_c_0021d208_pu(128U));
        AV1_WR_U32(sub, 0x0c, 32U);
        AV1_WR_U32(sub, 8, 32U);
        AV1_WR_U8(sub, 0x11, 0U);
        AV1_WR_U32(sub, 4, 0U);
        AV1_WR_U8(sub, 0x10, 0U);
        AV1_WR_U32(obj, 4, 0U);
        AV1_WR_U32(obj, 0x0c, 0U);
        AV1_WR_U32(obj, 0x10, 0U);
        AV1_WR_U32(obj, 8, 0U);
        AV1_WR_U32(obj, 0, 0U);
        AV1_WR_U8(obj, 0x2c, 0U);
        AV1_WR_U32(obj, 0x14, 0U);
        AV1_WR_U32(obj, 0x30, 0U);
        AV1_WR_U8(obj, 0x34, 0U);
    }
    return obj;
#else
    typedef struct { void *f0; u32 f4; u32 f8; u32 f0c; u8 f10; u8 f11; } Sub;
    typedef struct {
        u32 f0; u32 f4; u32 f8; u32 f0c; u32 f10; u32 f14;
        Sub sub;
        u8 f2c; u8 pad2d[3]; u32 f30; u8 f34;
    } Obj;
    Obj *o = (Obj *)obj;
    Sub *s = &o->sub;
    s->f0 = av1_s73rn_c_0021d208_pu(128U);
    s->f0c = 32U;
    s->f8 = 32U;
    s->f11 = 0U;
    s->f4 = 0U;
    s->f10 = 0U;
    o->f4 = 0U;
    o->f0c = 0U;
    o->f10 = 0U;
    o->f8 = 0U;
    o->f0 = 0U;
    o->f2c = 0U;
    o->f14 = 0U;
    o->f30 = 0U;
    o->f34 = 0U;
    return obj;
#endif
}

u8 *av1_s73rn_0028ff30(u8 *obj, const char *name) {
#if !defined(__mips__)
    if (obj != NULL) {
        u32 n = AV1_RD_U32(obj, 0);
        u32 i;
        for (i = 0U; i < n; i++) {
            u8 *e = AV1_RD_PTR32(AV1_RD_PTR32(obj, 0x14), (s32)(i * 4U));
            if (e != NULL && name != NULL && av1_s73rn_c_003811d0_ipp((const char *)AV1_OFF(e, 0x74), name) == 0) {
                return e;
            }
        }
    }
    return NULL;
#else
    typedef struct { u32 n; u8 pad4[0x10]; u8 **arr; } Obj;
    Obj *o = (Obj *)obj;
    u32 i;
    for (i = 0U; i < o->n; i++) {
        u8 *e = o->arr[i];
        if (e != NULL && name != NULL && av1_s73rn_c_003811d0_ipp((const char *)(e + 0x74), name) == 0) {
            return e;
        }
    }
    return NULL;
#endif
}

u8 *av1_s73rn_002974b0(u8 *obj, s32 n, u32 a2) {
#if !defined(__mips__)
    if (obj != NULL) {
        AV1_WR_U32(obj, 0, a2);
        AV1_WR_S32(obj, 8, n);
        if (n > 0) {
            AV1_WR_PTR32(obj, 0x0c, av1_s73rn_c_0021d208_pu((u32)(n * 176)));
        } else {
            AV1_WR_PTR32(obj, 0x0c, NULL);
        }
        AV1_WR_U32(obj, 4, 0U);
        AV1_WR_U8(obj, 0x10, 0U);
    }
    return obj;
#else
    typedef struct { u32 f0; u32 f4; s32 f8; void *f0c; u8 f10; } Obj;
    Obj *o = (Obj *)obj;
    o->f0 = a2;
    o->f8 = n;
    if (n <= 0) {
        o->f0c = NULL;
    } else {
        u8 *buf = (u8 *)av1_s73rn_c_0021d208_pu((u32)(n * 176));
        s32 i = n - 1;
        while (i != -1) { i--; }
        o->f0c = buf;
    }
    o->f4 = 0U;
    o->f10 = 0U;
    return obj;
#endif
}

void av1_s73rn_00297738(u8 *obj, void *a1) {
#if !defined(__mips__)
    if (obj != NULL) {
        s32 n = AV1_RD_S32(obj, 4);
        s32 i;
        for (i = 0; i < n; i++) {
            av1_s73rn_c_002ae3e8_vpup(AV1_OFF(AV1_RD_PTR32(obj, 0x0c), i * 176), 0U, a1);
        }
    }
#else
    typedef struct { u8 pad0[4]; s32 n; u8 pad8[4]; u8 *arr; } Obj;
    Obj *o = (Obj *)obj;
    s32 i;
    for (i = 0; i < o->n; i++) {
        av1_s73rn_c_002ae3e8_vpup(o->arr + i * 176, 0U, a1);
    }
#endif
}

void av1_s73rn_002977b0(u8 *obj, void *a1) {
#if !defined(__mips__)
    if (obj != NULL) {
        s32 n = AV1_RD_S32(obj, 4);
        s32 i;
        for (i = 0; i < n; i++) {
            av1_s73rn_c_002ae788_vppu(AV1_OFF(AV1_RD_PTR32(obj, 0x0c), i * 176), a1, 0U);
        }
    }
#else
    typedef struct { u8 pad0[4]; s32 n; u8 pad8[4]; u8 *arr; } Obj;
    Obj *o = (Obj *)obj;
    s32 i;
    for (i = 0; i < o->n; i++) {
        av1_s73rn_c_002ae788_vppu(o->arr + i * 176, a1, 0U);
    }
#endif
}


/* ---- Wave 3 Batch 2: Non-script Renderer / Scene (100..160 B) ---- */
extern u8 av1_s73rn_g_00440c8c[];
extern u8 av1_s73rn_g_004412dc[];
extern u8 av1_s73rn_g_00441310[];
extern u8 av1_s73rn_g_00441338[];
extern u8 av1_s73rn_g_00441368[];
extern const f32 av1_s73rn_ro_0042b864;

extern void av1_s73rn_c_0028df88_vpp(void *a0, void *a1);
extern void av1_s73rn_c_0028e020_vpp(void *a0, void *a1); /* also av1_s73rn_0028e020 */
extern void av1_s73rn_c_002912a0_vp(void *p);
#if defined(__mips__)
extern void av1_s73rn_c_00292a90_vp4(void *a0, void *a1, void *a2, ...);
#else
extern void av1_s73rn_c_00292a90_vp4(void *a0, void *a1, void *a2, s32 a3);
#endif
extern void av1_s73rn_c_00297138_vpp(void *a0, void *a1);
extern void av1_s73rn_c_00297228_vp(void *p);
extern f32 av1_s73rn_c_0037cbc8_ff(f32 x);
extern void av1_s73rn_c_00298878_ipp(void *a0, void *a1);
extern void av1_s73rn_c_00298910_vpp(void *a0, void *a1);
extern void *av1_s73rn_c_0021f320_pp(void *p);
extern void av1_s73rn_c_0021f390_vpp(void *a0, void *a1);
extern void av1_s73rn_c_0021f1c8_vpp(void *a0, void *a1);
extern void av1_s73rn_c_0029d018_vpp(void *a0, void *a1);
extern s32 av1_s73rn_c_0029d8a0_iu(u32 x);
extern void av1_s73rn_c_002a0990_vp(void *p);
extern void av1_s73rn_c_00396cb8_vp(void *p);
extern s32 av1_s73rn_c_00380bf0_ippu(const void *a, const void *b, u32 n);
extern void av1_s73rn_c_00257e78_vp(void *p);
extern void av1_s73rn_c_002a08b0_vv(void);
extern void av1_s73rn_c_002a0cf8_vv(void);
extern void av1_s73rn_c_002a0a68_vpp(void *a0, void *a1);
extern void av1_s73rn_c_0021d2b8_vp(void *p);
extern void av1_s73rn_c_00380e38_vpui(void *dst, u32 c, u32 n);
extern u8 *av1_s73rn_0028e020(u8 *a0, u32 a1);

#if !defined(__mips__)
static s32 av1_s73rn_df08_host(void *a0, u8 *a1, void *a2, void *a3) {
    av1_s73rn_c_0028df88_vpp(a0, a1);
    if (a1 != NULL) {
        u16 f = (u16)((((u16)AV1_RD_U8(a1, 3) << 8) | (u16)AV1_RD_U8(a1, 2)) & 0xfffeU);
        AV1_WR_U8(a1, 2, (u8)(f & 0xffU));
        AV1_WR_U8(a1, 3, (u8)(f >> 8));
        AV1_WR_PTR32(a3, 0, AV1_RD_PTR32(a1, 4));
    }
    AV1_WR_PTR32(a2, 0, a0);
    return 1;
}
#else
typedef struct OPENTAK_PACKED {
    u8 pad0[2];
    u16 flags;
    void *f4;
} Av1S73RnSubDF08;

static __inline__ s32 av1_s73rn_df08_ps2(void *a0, void *a1, void **a2, void **a3) {
    Av1S73RnSubDF08 *s = (Av1S73RnSubDF08 *)a1;
    void *p = a0;
    av1_s73rn_c_0028df88_vpp(p, s);
    s->flags &= 0xfffeU;
    *a2 = p;
    *a3 = s->f4;
    return 1;
}
#endif

#define AV1_S73RN_DEF_DF08(ADDR) \
    s32 av1_s73rn_##ADDR(void *a0, void *a1, void **a2, void **a3) { \
        return av1_s73rn_df08_host(a0, (u8 *)a1, a2, a3); \
    }

#if defined(__mips__)
#undef AV1_S73RN_DEF_DF08
#define AV1_S73RN_DEF_DF08(ADDR) \
    s32 av1_s73rn_##ADDR(void *a0, void *a1, void **a2, void **a3) { \
        return av1_s73rn_df08_ps2(a0, a1, a2, a3); \
    }
#endif

AV1_S73RN_DEF_DF08(0028df08)
AV1_S73RN_DEF_DF08(0029a2a0)
AV1_S73RN_DEF_DF08(0029a320)
AV1_S73RN_DEF_DF08(0029a850)
AV1_S73RN_DEF_DF08(0029ab50)
AV1_S73RN_DEF_DF08(0029abd0)
AV1_S73RN_DEF_DF08(0029ac50)
AV1_S73RN_DEF_DF08(0029acd0)
AV1_S73RN_DEF_DF08(0029af18)
AV1_S73RN_DEF_DF08(0029b3d8)

u8 *av1_s73rn_0028e020(u8 *a0, u32 a1) {
#if !defined(__mips__)
    u32 idx = a1 & 0x00ffffffU;
    if (a0 != NULL) {
        u16 f = (u16)(((u16)AV1_RD_U8(a0, 3) << 8) | (u16)AV1_RD_U8(a0, 2));
        u32 mode = f & 3U;
        if (mode == 1U) {
            return AV1_RD_PTR32(a0, (s32)(idx * 4U + 4U));
        }
        if (mode == 2U) {
            u32 stride = AV1_RD_U32(a0, 4);
            u32 hdr = ((f & 8U) != 0U) ? 16U : 8U;
            return AV1_OFF(a0, (s32)(hdr + idx * stride));
        }
    }
    return NULL;
#else
    typedef struct OPENTAK_PACKED {
        u8 pad0[2];
        u16 flags;
        u8 *arr[1];
    } Obj;
    Obj *o = (Obj *)a0;
    if (o != NULL) {
        u32 f = o->flags;
        u32 idx = a1 & 0x00ffffffU;
        if ((f & 3U) == 1U) {
            return o->arr[idx];
        }
        if ((f & 3U) == 2U) {
            u32 stride = (u32)o->arr[0];
            u32 hdr = ((f & 8U) != 0U) ? 16U : 8U;
            return a0 + hdr + idx * stride;
        }
    }
    return NULL;
#endif
}

void av1_s73rn_00297838(u8 *obj) {
#if !defined(__mips__)
    if (obj != NULL) {
        s32 n = AV1_RD_S32(obj, 4);
        s32 i;
        for (i = 0; i < n; i++) {
            av1_s73rn_c_002912a0_vp(AV1_RD_PTR32(AV1_RD_PTR32(obj, 0x0c), i * 176 + 0x78));
        }
    }
#else
    typedef struct { u8 pad0[0x78]; void *f78; u8 pad7c[0x34]; } Entry;
    typedef struct { u8 pad0[4]; s32 n; u8 pad8[4]; Entry *arr; } Obj;
    Obj *o = (Obj *)obj;
    s32 i;
    for (i = 0; i < o->n; i++) {
        av1_s73rn_c_002912a0_vp(o->arr[i].f78);
    }
#endif
}

void av1_s73rn_002979e0(u8 *obj, void *a1, void *a2) {
#if !defined(__mips__)
    if (obj != NULL) {
        s32 n = AV1_RD_S32(obj, 4);
        s32 i;
        av1_s73rn_c_00292a90_vp4(AV1_RD_PTR32(AV1_RD_PTR32(obj, 0x0c), 0x78), a1, a2, 0);
        for (i = 0; i < n; i++) {
            av1_s73rn_c_00292a90_vp4(AV1_RD_PTR32(AV1_RD_PTR32(obj, 0x0c), 0x78), a1, a2, 1);
        }
    }
#else
    typedef struct { u8 pad0[0x78]; void *f78; u8 pad7c[0x34]; } Entry;
    typedef struct { u8 pad0[4]; s32 n; u8 pad8[4]; Entry *arr; } Obj;
    Obj *o = (Obj *)obj;
    s32 i;
    av1_s73rn_c_00292a90_vp4(o->arr->f78, a1, a2);
    for (i = 0; i < o->n; i++) {
        av1_s73rn_c_00292a90_vp4(o->arr->f78, a1, a2, 1);
    }
#endif
}

void av1_s73rn_00297a70(u8 *obj, void *a1) {
#if !defined(__mips__)
    if (obj != NULL) {
        s32 n = AV1_RD_S32(obj, 4);
        s32 i;
        for (i = 0; i < n; i++) {
            av1_s73rn_c_00297138_vpp(AV1_RD_PTR32(AV1_RD_PTR32(obj, 0x0c), i * 176 + 0x78), a1);
        }
    }
#else
    typedef struct { u8 pad0[0x78]; void *f78; u8 pad7c[0x34]; } Entry;
    typedef struct { u8 pad0[4]; s32 n; u8 pad8[4]; Entry *arr; } Obj;
    Obj *o = (Obj *)obj;
    s32 i;
    for (i = 0; i < o->n; i++) {
        av1_s73rn_c_00297138_vpp(o->arr[i].f78, a1);
    }
#endif
}

void av1_s73rn_00297c10(u8 *obj) {
#if !defined(__mips__)
    if (obj != NULL) {
        s32 n = AV1_RD_S32(obj, 4);
        s32 i;
        for (i = 0; i < n; i++) {
            av1_s73rn_c_00297228_vp(AV1_RD_PTR32(AV1_RD_PTR32(obj, 0x0c), i * 176 + 0x78));
        }
    }
#else
    typedef struct { u8 pad0[0x78]; void *f78; u8 pad7c[0x34]; } Entry;
    typedef struct { u8 pad0[4]; s32 n; u8 pad8[4]; Entry *arr; } Obj;
    Obj *o = (Obj *)obj;
    s32 i;
    for (i = 0; i < o->n; i++) {
        av1_s73rn_c_00297228_vp(o->arr[i].f78);
    }
#endif
}

f32 av1_s73rn_00298228(f32 x) {
    f32 v;
#if !defined(__mips__)
    v = (x > 0.0f) ? x : 0.0f;
#else
    __asm__("sqrt.s %0, %1" : "=f"(v) : "f"(x));
#endif
    if (v < -1.0f) {
        v = -1.0f;
    } else if (1.0f < v) {
        v = 1.0f;
    }
    return av1_s73rn_c_0037cbc8_ff(v) * av1_s73rn_ro_0042b864;
}

void av1_s73rn_002982c8(u8 *obj, u32 flags) {
#if !defined(__mips__)
    if (obj != NULL) {
        u8 *p0 = AV1_RD_PTR32(obj, 0);
        u8 *p4 = AV1_RD_PTR32(obj, 4);
        u8 *c;
        if (p0 != NULL) { AV1_WR_PTR32(p0, 4, p4); }
        p4 = AV1_RD_PTR32(obj, 4);
        if (p4 != NULL) { AV1_WR_PTR32(p4, 0, AV1_RD_PTR32(obj, 0)); }
        c = AV1_RD_PTR32(obj, 8);
        while (c != NULL) {
            u8 *nxt = AV1_RD_PTR32(c, 8);
            av1_s73rn_c_0021d2b8_vp(c);
            c = nxt;
        }
        if ((flags & 1U) != 0U) { av1_s73rn_c_0021d2b8_vp(obj); }
    }
#else
    typedef struct Node { struct Node *f0; struct Node *f4; struct Node *f8; } Node;
    Node *o = (Node *)obj;
    Node *c;
    if (o->f0 != NULL) { o->f0->f4 = o->f4; }
    if (o->f4 != NULL) { o->f4->f0 = o->f0; }
    c = o->f8;
    while (c != NULL) {
        Node *cur = c;
        c = c->f8;
        av1_s73rn_c_0021d2b8_vp(cur);
    }
    if ((flags & 1U) != 0U) { av1_s73rn_c_0021d2b8_vp(o); }
#endif
}

void av1_s73rn_00298910(u8 *obj, void *key) {
#if !defined(__mips__)
    if (obj != NULL) {
        u8 *p = AV1_RD_PTR32(obj, 8);
        while (p != NULL) {
            if (AV1_RD_PTR32(p, 0) == key) {
                u8 *p4 = AV1_RD_PTR32(p, 4);
                u8 *p8 = AV1_RD_PTR32(p, 8);
                if (AV1_RD_PTR32(obj, 8) == p) { AV1_WR_PTR32(obj, 8, p8); }
                if (p4 != NULL) { AV1_WR_PTR32(p4, 8, p8); }
                if (p8 != NULL) { AV1_WR_PTR32(p8, 4, p4); }
                av1_s73rn_c_0021d2b8_vp(p);
                AV1_WR_S32(obj, 0x18, AV1_RD_S32(obj, 0x18) - 1);
                return;
            }
            p = AV1_RD_PTR32(p, 8);
        }
    }
#else
    typedef struct Node { void *f0; struct Node *f4; struct Node *f8; } Node;
    typedef struct { u8 pad0[8]; Node *f8; u8 padc[12]; s32 f18; } Obj;
    Obj *o = (Obj *)obj;
    Node *p = o->f8;
    while (p != NULL) {
        if (p->f0 == key) {
            if (p == o->f8) { o->f8 = p->f8; }
            if (p->f4 != NULL) { p->f4->f8 = p->f8; }
            if (p->f8 != NULL) { p->f8->f4 = p->f4; }
            av1_s73rn_c_0021d2b8_vp(p);
            o->f18--;
            return;
        }
        p = p->f8;
    }
#endif
}

void *av1_s73rn_00298bb0(void *a0, u8 *a1, s32 a2) {
#if !defined(__mips__)
    u8 *p = (u8 *)av1_s73rn_c_0028d5c0_i4(256, av1_s73rn_str_00429a40, a0, 0);
    if (a0 != NULL && p != NULL) {
        if (a1 != NULL) {
            u8 *sub = AV1_OFF(p, 12);
            AV1_WR_PTR32(a1, 0x16c + a2 * 4, sub);
            AV1_WR_PTR32(a1, 0x168, sub);
        }
        return a0;
    }
    return NULL;
#else
    typedef struct { u8 pad0[0x168]; void *f168; void *f16c[4]; } Obj;
    u8 *p = (u8 *)av1_s73rn_c_0028d5c0_i4(256, av1_s73rn_str_00429a40, a0, 0);
    if (a0 == NULL || p == NULL) { return NULL; }
    if (a1 != NULL) {
        Obj *o = (Obj *)a1;
        void *sub = p + 12;
        o->f16c[a2] = sub;
        o->f168 = sub;
    }
    return a0;
#endif
}

void av1_s73rn_00299f78(u8 *arr_p, u8 *src) {
#if !defined(__mips__)
    s32 i;
    s32 cleared = 0;
    for (i = 0; i < 2; i++) {
        u8 *cur = AV1_OFF(arr_p, i * 4);
        if (cleared == 0) {
            AV1_WR_PTR32(cur, 0, av1_s73rn_0028e020(src, AV1_RD_U32(cur, 0)));
        } else {
            AV1_WR_PTR32(cur, 0, NULL);
        }
        if (AV1_RD_F32(cur, 8) == 1000000000.0f) { cleared = 1; }
    }
#else
    typedef struct { void *f0; u32 f4; f32 f8; } Entry;
    s32 i = 1;
    s32 cleared = 0;
    Entry *p = (Entry *)arr_p;
    f32 limit = 1000000000.0f;
    do {
        if (cleared == 0) {
            p->f0 = av1_s73rn_0028e020(src, (u32)p->f0);
        } else {
            p->f0 = NULL;
        }
        if (p->f8 == limit) { cleared = 1; }
        i--;
        p = (Entry *)((u8 *)p + 4);
    } while (i >= 0);
#endif
}

void av1_s73rn_0029a610(u8 *obj, u8 *src) {
#if !defined(__mips__)
    if (obj != NULL) {
        s32 n = AV1_RD_S32(obj, 0);
        s32 i;
        for (i = 0; i < n; i++) {
            u8 *p = AV1_OFF(obj, 4 + i * 16);
            if ((AV1_RD_U8(p, 0x0d) & 2U) == 0U) {
                AV1_WR_PTR32(p, 0, av1_s73rn_0028e020(src, AV1_RD_U32(p, 0)));
            }
        }
    }
#else
    typedef struct { void *f0; u8 pad4[9]; u8 f0d; u8 pad0e[2]; } Entry;
    typedef struct { s32 n; Entry arr[1]; } Obj;
    Obj *o = (Obj *)obj;
    s32 i;
    for (i = 0; i < o->n; i++) {
        Entry *p = o->arr + i;
        if ((p->f0d & 2U) == 0U) {
            p->f0 = av1_s73rn_0028e020(src, (u32)p->f0);
        }
    }
#endif
}

void *av1_s73rn_0029b5c0(void) {
#if !defined(__mips__)
    u8 *g = av1_s73rn_g_00440c80;
    u8 *p;
    if (AV1_RD_PTR32(g, 0) == NULL) { return NULL; }
    p = (u8 *)av1_s73rn_c_0021f320_pp(g);
    if (p != NULL) {
        u16 id = AV1_RD_U16(g, 0x1c);
        AV1_WR_U16(g, 0x1c, (u16)(id + 1U));
        AV1_WR_U16(p, 2, id);
        if (AV1_RD_U32(p, 0) == 0U) {
            u16 id2 = AV1_RD_U16(g, 0x1c);
            AV1_WR_U16(g, 0x1c, (u16)(id2 + 1U));
            AV1_WR_U16(p, 2, id2);
        }
        av1_s73rn_c_0021f390_vpp(AV1_OFF(g, 0x0c), p);
        AV1_WR_U16(p, 0x44, 0U);
    }
    return p;
#else
    typedef struct { u32 f0; u8 pad4[0x40]; u16 f44; u8 pad46[10]; } Item80;
    typedef struct {
        void *f0; u8 pad4[8]; u8 f0c[12]; Item80 *f18; u16 f1c;
    } G;
    G *g = (G *)av1_s73rn_g_00440c80;
    Item80 *p;
    u16 id;
    if (g->f0 == NULL) { return NULL; }
    p = (Item80 *)av1_s73rn_c_0021f320_pp(g);
    *(u16 *)p = (u16)(p - g->f18);
    id = g->f1c;
    g->f1c = (u16)(id + 1U);
    *(u16 *)((u8 *)p + 2) = id;
    if (p->f0 == 0U) {
        u16 id2 = g->f1c;
        g->f1c = (u16)(id2 + 1U);
        *(u16 *)((u8 *)p + 2) = id2;
    }
    av1_s73rn_c_0021f390_vpp(g->f0c, p);
    p->f44 = 0U;
    return p;
#endif
}

void av1_s73rn_0029b6b8(void *key, void *arg) {
#if !defined(__mips__)
    u8 *p = AV1_RD_PTR32(av1_s73rn_g_00440c8c, 0);
    while (p != NULL) {
        if (AV1_RD_PTR32(p, 8) == key) {
            av1_s73rn_c_0029d018_vpp(AV1_RD_PTR32(p, 0), arg);
        }
        p = AV1_RD_PTR32(p, 4);
    }
#else
    typedef struct Node { void *f0; struct Node *f4; void *f8; } Node;
    Node *p = *(Node **)av1_s73rn_g_00440c8c;
    while (p != NULL) {
        if (p->f8 == key) { av1_s73rn_c_0029d018_vpp(p->f0, arg); }
        p = p->f4;
    }
#endif
}

void av1_s73rn_0029d640(void) {
#if !defined(__mips__)
    u8 *g = av1_s73rn_g_004412d0;
    u8 *p18;
    u8 *p28;
    av1_s73rn_0029d760();
    p18 = AV1_RD_PTR32(g, 0x18);
    if (p18 != NULL) { av1_s73rn_c_0021d098_vp(p18); }
    p28 = AV1_RD_PTR32(g, 0x28);
    if (p28 != NULL) { av1_s73rn_c_0021d098_vp(p28); }
    av1_s73rn_c_00380e38_vpui(g, 0U, 52U);
#else
    typedef struct { u8 pad0[0x18]; void *f18; u8 pad1c[12]; void *f28; } G;
    G *g;
    av1_s73rn_0029d760();
    g = (G *)av1_s73rn_g_004412d0;
    if (g->f18 != NULL) { av1_s73rn_c_0021d098_vp(g->f18); }
    if (g->f28 != NULL) { av1_s73rn_c_0021d098_vp(g->f28); }
    av1_s73rn_c_00380e38_vpui(g, 0U, 52U);
#endif
}

u32 av1_s73rn_0029d810(void) {
#if !defined(__mips__)
    u8 *g = av1_s73rn_g_004412d0;
    u16 cur = AV1_RD_U16(g, 0x26);
    if (cur > 0x9fffU) {
        AV1_WR_U8(g, 0x24, 1U);
        AV1_WR_U16(g, 0x26, 0x9000U);
    }
    while (av1_s73rn_c_0029d8a0_iu((u32)AV1_RD_U16(g, 0x26)) != 0) {
        AV1_WR_U16(g, 0x26, (u16)(AV1_RD_U16(g, 0x26) + 1U));
    }
    cur = AV1_RD_U16(g, 0x26);
    AV1_WR_U16(g, 0x26, (u16)(cur + 1U));
    return (u32)cur;
#else
    typedef struct { u8 pad0[0x24]; u8 f24; u8 p25; u16 f26; } G;
    G *g = (G *)av1_s73rn_g_004412d0;
    u16 cur;
    if (g->f26 > 0x9fffU) {
        g->f24 = 1U;
        g->f26 = 0x9000U;
    }
    while (av1_s73rn_c_0029d8a0_iu((u32)g->f26) != 0) {
        g->f26++;
    }
    cur = g->f26;
    g->f26 = (u16)(cur + 1U);
    return (u32)cur;
#endif
}

u32 av1_s73rn_0029f7c0(void *unused, u32 mask) {
#if !defined(__mips__)
    u8 *g = av1_s73rn_g_004412d0;
    u8 *p = AV1_RD_PTR32(g, 0x0c);
    (void)unused;
    AV1_WR_U32(g, 0x2c, 0U);
    while (p != NULL) {
        u16 f2 = AV1_RD_U16(p, 2);
        if ((f2 & 0x200U) != 0U && (f2 & mask) != 0U) {
            u32 cnt = AV1_RD_U32(g, 0x2c);
            AV1_WR_PTR32(AV1_RD_PTR32(g, 0x28), (s32)(cnt * 4U), p);
            AV1_WR_U32(g, 0x2c, cnt + 1U);
        }
        p = AV1_RD_PTR32(p, 0x84);
    }
    return AV1_RD_U32(g, 0x2c);
#else
    typedef struct Node { u16 f0; u16 f2; u8 pad4[0x80]; struct Node *f84; } Node;
    typedef struct { u8 pad0[0x0c]; Node *f0c; u8 pad10[0x18]; Node **f28; u32 f2c; } G;
    G *g = (G *)av1_s73rn_g_004412d0;
    Node *p = g->f0c;
    (void)unused;
    g->f2c = 0U;
    while (p != NULL) {
        if ((p->f2 & 0x200U) != 0U && (p->f2 & mask) != 0U) {
            g->f28[g->f2c++] = p;
        }
        p = p->f84;
    }
    return g->f2c;
#endif
}

void av1_s73rn_0029ff00(u8 *obj) {
#if !defined(__mips__)
    if (obj != NULL) {
        if (AV1_RD_U8(obj, 1) == 8U) {
            u8 *p54 = AV1_RD_PTR32(obj, 0x54);
            u8 *p58;
            if (p54 != NULL) { av1_s73rn_c_002a0f28_vp(p54); AV1_WR_PTR32(obj, 0x54, NULL); }
            p58 = AV1_RD_PTR32(obj, 0x58);
            if (p58 != NULL) { av1_s73rn_c_002a0f28_vp(p58); AV1_WR_PTR32(obj, 0x58, NULL); }
        }
        AV1_WR_U32(obj, 4, 0U);
        AV1_WR_U16(obj, 2, 0U);
        av1_s73rn_c_0021f1c8_vpp(av1_s73rn_g_004412dc, obj);
        av1_s73rn_c_0021f390_vpp(av1_s73rn_g_004412d0, obj);
    }
#else
    typedef struct { u8 f0; u8 f1; u16 f2; u32 f4; u8 pad8[0x4c]; void *f54; void *f58; } Obj;
    Obj *o = (Obj *)obj;
    if (o->f1 == 8U) {
        if (o->f54 != NULL) { av1_s73rn_c_002a0f28_vp(o->f54); o->f54 = NULL; }
        if (o->f58 != NULL) { av1_s73rn_c_002a0f28_vp(o->f58); o->f58 = NULL; }
    }
    o->f4 = 0U;
    o->f2 = 0U;
    av1_s73rn_c_0021f1c8_vpp(av1_s73rn_g_004412dc, o);
    av1_s73rn_c_0021f390_vpp(av1_s73rn_g_004412d0, o);
#endif
}

void av1_s73rn_002a01f0(const u8 *src_p) {
#if !defined(__mips__)
    u8 *g = av1_s73rn_g_00441338;
    s32 i;
    for (i = 0; i < 3; i++) {
        AV1_WR_U32(g, i * 4, AV1_RD_U32(src_p, i * 4));
    }
    for (i = 0; i < 3; i++) {
        AV1_WR_F32(g, i * 4, AV1_RD_F32(g, i * 4) * 2.0f);
    }
    av1_s73rn_c_002a0990_vp(g);
    {
        u8 buf[12];
        for (i = 0; i < 12; i++) { buf[i] = g[i]; }
        av1_s73rn_c_00396cb8_vp(buf);
    }
#else
    typedef struct OPENTAK_PACKED { u64 f0; u32 f8; } P12;
    typedef struct { f32 x, y, z; } V3;
    P12 local;
    *(P12 *)av1_s73rn_g_00441338 = *(const P12 *)src_p;
    ((V3 *)av1_s73rn_g_00441338)->x += ((V3 *)av1_s73rn_g_00441338)->x;
    ((V3 *)av1_s73rn_g_00441338)->y += ((V3 *)av1_s73rn_g_00441338)->y;
    ((V3 *)av1_s73rn_g_00441338)->z += ((V3 *)av1_s73rn_g_00441338)->z;
    av1_s73rn_c_002a0990_vp(av1_s73rn_g_00441338);
    local = *(P12 *)av1_s73rn_g_00441338;
    av1_s73rn_c_00396cb8_vp(&local);
#endif
}

s32 av1_s73rn_002a0528(u32 id, const u8 *src_p) {
#if !defined(__mips__)
    u8 *g = av1_s73rn_g_00441308;
    u8 *e = AV1_OFF(AV1_RD_PTR32(g, 4), (s32)((id & 0xffffU) * 128U));
    if (AV1_RD_U32(e, 0x50) == id) {
        if (av1_s73rn_c_00380bf0_ippu(AV1_OFF(e, 0x28), src_p, 12U) != 0) {
            s32 i;
            for (i = 0; i < 3; i++) {
                AV1_WR_U32(e, 0x28 + i * 4, AV1_RD_U32(src_p, i * 4));
            }
            AV1_WR_U8(g, 0x4c, 1U);
        }
        return 1;
    }
    return 0;
#else
    typedef struct OPENTAK_PACKED { u64 f0; u32 f8; } P12;
    typedef struct { u8 pad0[0x28]; P12 f28; u8 pad34[0x1c]; u32 f50; u8 pad54[0x2c]; } Item128;
    typedef struct { u32 f0; Item128 *f4; u8 pad8[0x44]; u8 f4c; } G;
    G *g = (G *)av1_s73rn_g_00441308;
    Item128 *e = &g->f4[(u16)id];
    if (e->f50 != id) { return 0; }
    if (av1_s73rn_c_00380bf0_ippu(&e->f28, src_p, 12U) != 0) {
        e->f28 = *(const P12 *)src_p;
        g->f4c = 1U;
    }
    return 1;
#endif
}

void av1_s73rn_002a06f0(void) {
#if !defined(__mips__)
    u8 *g = av1_s73rn_g_00441308;
    u8 *p = AV1_RD_PTR32(g, 0x14);
    while (p != NULL) {
        u8 *cur = p;
        p = AV1_RD_PTR32(p, 0);
        if ((AV1_RD_U32(cur, 0x10) & 4U) != 0U) {
            av1_s73rn_c_00257e78_vp(AV1_OFF(cur, 0x10));
            av1_s73rn_c_0021f1c8_vpp(AV1_OFF(g, 0x14), cur);
            av1_s73rn_c_0021f390_vpp(AV1_OFF(g, 0x0c), cur);
        }
    }
    av1_s73rn_c_002a08b0_vv();
    av1_s73rn_c_002a0cf8_vv();
#else
    typedef struct Node { struct Node *f0; u8 pad4[0x0c]; u32 f10; } Node;
    typedef struct { u8 pad0[0x0c]; u8 f0c[8]; Node *f14; } G;
    G *g = (G *)av1_s73rn_g_00441308;
    Node *p = g->f14;
    while (p != NULL) {
        Node *cur = p;
        p = p->f0;
        if ((cur->f10 & 4U) != 0U) {
            av1_s73rn_c_00257e78_vp(&cur->f10);
            av1_s73rn_c_0021f1c8_vpp(&g->f14, cur);
            av1_s73rn_c_0021f390_vpp(g->f0c, cur);
        }
    }
    av1_s73rn_c_002a08b0_vv();
    av1_s73rn_c_002a0cf8_vv();
#endif
}

void *av1_s73rn_002a0830(void) {
#if !defined(__mips__)
    u8 *g = av1_s73rn_g_00441308;
    u8 *p = (u8 *)av1_s73rn_c_0021f320_pp(AV1_OFF(g, 8));
    if (p != NULL) {
        u16 id = AV1_RD_U16(g, 0x2c);
        AV1_WR_U16(g, 0x2c, (u16)(id + 1U));
        AV1_WR_U16(p, 0x52, id);
        if (AV1_RD_U32(p, 0x50) == 0U) {
            u16 id2 = AV1_RD_U16(g, 0x2c);
            AV1_WR_U16(g, 0x2c, (u16)(id2 + 1U));
            AV1_WR_U16(p, 0x52, id2);
        }
    }
    return p;
#else
    typedef struct { u8 pad0[0x50]; u32 f50; u8 pad54[0x2c]; } Item128;
    typedef struct { u32 f0; Item128 *f4; u8 f8[0x24]; u16 f2c; } G;
    G *g = (G *)av1_s73rn_g_00441308;
    Item128 *p = (Item128 *)av1_s73rn_c_0021f320_pp(g->f8);
    u16 id;
    if (p == NULL) { return NULL; }
    *(u16 *)&p->f50 = (u16)(p - g->f4);
    id = g->f2c;
    g->f2c = (u16)(id + 1U);
    *(u16 *)((u8 *)&p->f50 + 2) = id;
    if (p->f50 == 0U) {
        u16 id2 = g->f2c;
        g->f2c = (u16)(id2 + 1U);
        *(u16 *)((u8 *)&p->f50 + 2) = id2;
    }
    return p;
#endif
}

void av1_s73rn_002a09e0(void *arg) {
#if !defined(__mips__)
    u8 *g = av1_s73rn_g_00441308;
    if (AV1_RD_U8(g, 0x4d) != 0U) {
        u8 *p = AV1_RD_PTR32(g, 0x14);
        while (p != NULL) {
            u32 f = AV1_RD_U32(p, 0x10);
            if ((f & 1U) != 0U && (f & 8U) == 8U) {
                av1_s73rn_c_002a0a68_vpp(p, arg);
            }
            p = AV1_RD_PTR32(p, 0);
        }
    }
#else
    typedef struct Node { struct Node *f0; u8 pad4[0x0c]; u32 f10; } Node;
    typedef struct { u8 pad0[0x14]; Node *f14; u8 pad18[0x35]; u8 f4d; } G;
    G *g = (G *)av1_s73rn_g_00441308;
    if (g->f4d != 0U) {
        Node *p = g->f14;
        while (p != NULL) {
            u32 f = p->f10;
            if ((f & 1U) != 0U && (f & 8U) == 8U) {
                av1_s73rn_c_002a0a68_vpp(p, arg);
            }
            p = p->f0;
        }
    }
#endif
}

void *av1_s73rn_002a0ec0(void *arg) {
#if !defined(__mips__)
    u8 *g = av1_s73rn_g_00441368;
    u8 *p = (u8 *)av1_s73rn_c_0021f320_pp(g);
    if (p != NULL) {
        av1_s73rn_c_0021f390_vpp(AV1_OFF(g, 0x0c), p);
        AV1_WR_PTR32(p, 0, arg);
    }
    return p;
#else
    typedef struct { void *f0; } Item;
    u8 *g = av1_s73rn_g_00441368;
    Item *p = (Item *)av1_s73rn_c_0021f320_pp(g);
    if (p != NULL) {
        av1_s73rn_c_0021f390_vpp(g + 0x0c, p);
        p->f0 = arg;
    }
    return p;
#endif
}

/* ==== Wave 3 Batch 3 & Batch 4 ==== */

extern u8 av1_s73rn_g_00440d10[];
extern u8 av1_s73rn_g_00440f30[];
extern u8 av1_s73rn_g_00441148[];
extern u8 av1_s73rn_g_004413a8[];
extern u8 av1_s73rn_g_00441550[];
extern u8 av1_s73rn_ro_003e6f80[];
extern u8 av1_s73rn_ro_003e6f98[];
extern u8 av1_s73rn_ro_003e6fb0[];
extern const char av1_s73rn_str_00429fb0[];
extern const char av1_s73rn_str_00429fb8[];
extern const char av1_s73rn_str_0042a0a0[];
extern const char av1_s73rn_str_0042a0b8[];

extern void av1_s73rn_c_002178f0_pv(void *p); /* note: returns void * */
extern void *av1_s73rn_c_002178f0_pp(void *p);
extern void av1_s73rn_c_0021d348_vp(void *p);
extern void av1_s73rn_c_0021f030_vpi(void *p, s32 v);
extern void av1_s73rn_c_0021f078_vppii(void *a0, void *a1, s32 a2, s32 a3);
extern void av1_s73rn_c_00250410_vp(void *p);
extern void av1_s73rn_c_0025d288_vpi(void *p, s32 v);
extern void av1_s73rn_c_00286bd8_vppi(void *a0, const char *s, s32 n);
extern void av1_s73rn_c_00289478_vp(void *p);
extern void av1_s73rn_c_0028a440_vpp(void *a0, void *a1);
extern void av1_s73rn_c_00298cc0_vp(void *p);
extern s32 av1_s73rn_c_002a16d8_ipi(void *a0, s32 a1);
extern u8 *av1_s73rn_c_002a1658_pppi(void *a0, const char *a1, s32 a2);
extern s32 av1_s73rn_c_002a27b8_ippp(void *a0, void *a1, void *a2);
extern s32 av1_s73rn_c_002a2980_ip(void *p);
extern s32 av1_s73rn_c_002a44c8_iu(u32 id);
extern s32 av1_s73rn_c_002a8c98_iu(u32 id);
extern void av1_s73rn_c_002a8d58_vp(void *p);
extern void av1_s73rn_c_002a8da8_vp(void *p);
extern void av1_s73rn_c_002aabd0_vp(void *p);
extern void av1_s73rn_c_002aac90_vp(void *p);
extern void av1_s73rn_c_002ac190_vpp(void *a0, void *a1);
extern void av1_s73rn_c_002adda0_vp(void *p);
extern void *av1_s73rn_c_002ae118_pp(void *p);
extern u32 av1_s73rn_c_002ae318_upp(void *a0, void *a1);
extern void *av1_s73rn_c_002aedc0_pp(void *p);
extern void av1_s73rn_c_002b04a0_vppf(void *a0, void *a1, f32 f);
extern void av1_s73rn_c_002b2e78_vv(void);
extern void av1_s73rn_c_002b33d0_vv(void);
extern void av1_s73rn_c_002b44f0_vp(void *p);
extern void av1_s73rn_c_002b4798_v4f(void *a0, void *a1, void *a2, void *a3, f32 f);
extern void av1_s73rn_c_002b5280_vpi(void *p, s32 v);
extern void av1_s73rn_c_002c5170_vpp(void *a0, void *a1);
extern void av1_s73rn_c_002c8df0_vppi(void *a0, void *a1, s32 v);
extern void av1_s73rn_c_002cba18_vp(void *p);
extern s32 av1_s73rn_c_002cd8e8_ii(s32 a0);
extern void av1_s73rn_c_00380ef8_ppp(char *dst, const char *src);
extern void av1_s73rn_c_0038131c_ppp(char *dst, const char *src);
extern s32 av1_s73rn_c_003821d0_fmt(char *dst, const char *fmt, ...);

u8 *av1_s73rn_002a15c0(u8 *obj, const char *name);
s32 av1_s73rn_002aa0b8(u32 id);
void *av1_s73rn_002b13f0(void);
void av1_s73rn_002b4460(void *a0);
void av1_s73rn_002b79a8(u8 *obj);
void av1_s73rn_002cba98(u8 *obj);

s32 av1_s73rn_002a0f70(s32 n) {
#if !defined(__mips__)
    u8 *g = av1_s73rn_g_00441380;
    av1_s73rn_c_00380e38_vpui(g, 0U, 32U);
    if (n != 0) {
        void *buf = av1_s73rn_c_0021ca78_puii((u32)(n * 1008), 16, 0);
        AV1_WR_S32(g, 0, n);
        AV1_WR_PTR32(g, 4, buf);
        av1_s73rn_c_0021f030_vpi(AV1_OFF(g, 8), 0);
        av1_s73rn_c_0021f078_vppii(AV1_OFF(g, 8), AV1_RD_PTR32(g, 4), AV1_RD_S32(g, 0), 1008);
        av1_s73rn_c_0021f030_vpi(AV1_OFF(g, 0x14), 0);
    }
    return 1;
#else
    typedef struct { s32 f0; void *f4; u8 f8[0x0c]; u8 f14[0x0c]; } G;
    G *g = (G *)av1_s73rn_g_00441380;
    av1_s73rn_c_00380e38_vpui(g, 0U, 32U);
    if (n != 0) {
        void *buf;
        s32 count;
        g->f0 = n;
        buf = av1_s73rn_c_0021ca78_puii((u32)(n * 1008), 16, 0);
        g->f4 = buf;
        av1_s73rn_c_0021f030_vpi(g->f8, 0);
        count = g->f0;
        av1_s73rn_c_0021f078_vppii(g->f8, g->f4, count, 1008);
        av1_s73rn_c_0021f030_vpi(g->f14, 0);
    }
    return 1;
#endif
}

void *av1_s73rn_002a13b8(void *arg) {
#if !defined(__mips__)
    u8 *g = av1_s73rn_g_004413a8;
    u8 *p = (u8 *)av1_s73rn_c_0021f320_pp(g);
    if (p != NULL) {
        av1_s73rn_c_0021f390_vpp(AV1_OFF(g, 0x0c), p);
        AV1_WR_PTR32(p, 4, arg);
        return p;
    }
    return NULL;
#else
    typedef struct { void *f0; void *f4; } Item;
    u8 *g = av1_s73rn_g_004413a8;
    Item *p = (Item *)av1_s73rn_c_0021f320_pp(g);
    if (p == NULL) {
        return NULL;
    }
    av1_s73rn_c_0021f390_vpp(g + 0x0c, p);
    p->f4 = arg;
    return p;
#endif
}

void *av1_s73rn_002a1498(u8 *obj, const char *name) {
#if !defined(__mips__)
    if (name != NULL && (s32)(intptr_t)name != -1 && av1_s73rn_c_00381438_up(name) != 0U) {
        u8 *p = AV1_RD_PTR32(obj, 0);
        while (p != NULL) {
            if (av1_s73rn_c_003811d0_ipp(name, (const char *)AV1_OFF(p, 8)) == 0) {
                return AV1_RD_PTR32(p, 4);
            }
            p = AV1_RD_PTR32(p, 0);
        }
        return AV1_RD_PTR32(av1_s73rn_002a15c0(obj, name), 4);
    }
    return AV1_RD_PTR32(obj, 0x0c);
#else
    typedef struct Node { struct Node *f0; void *f4; char f8[1]; } Node;
    typedef struct { Node *f0; u32 f4; u32 f8; void *f0c; } Obj;
    Obj *o = (Obj *)obj;
    Node *p = o->f0;
    if (name != NULL) {
        if ((s32)name == -1) {
            return o->f0c;
        }
        if (av1_s73rn_c_00381438_up(name) != 0U) {
            while (p != NULL) {
                if (av1_s73rn_c_003811d0_ipp(name, p->f8) == 0) {
                    return p->f4;
                }
                p = p->f0;
            }
            return ((Node *)av1_s73rn_002a15c0(obj, name))->f4;
        }
    }
    return o->f0c;
#endif
}

void av1_s73rn_002a1538(u8 *obj) {
#if !defined(__mips__)
    u8 *p = AV1_RD_PTR32(obj, 0);
    while (p != NULL) {
        u8 *next = AV1_RD_PTR32(p, 0);
        av1_s73rn_c_0021d098_vp(p);
        p = next;
    }
    AV1_WR_PTR32(obj, 0, NULL);
    AV1_WR_S32(obj, 0x10, AV1_RD_S32(obj, 4));
#else
    typedef struct Node { struct Node *f0; } Node;
    typedef struct { Node *f0; s32 f4; u32 f8; u32 f0c; s32 f10; } Obj;
    Obj *o = (Obj *)obj;
    Node *p = o->f0;
    while (p != NULL) {
        Node *next = p->f0;
        av1_s73rn_c_0021d098_vp(p);
        p = next;
    }
    o->f0 = NULL;
    o->f10 = o->f4;
#endif
}

u8 *av1_s73rn_002a15c0(u8 *obj, const char *name) {
#if !defined(__mips__)
    s32 id = AV1_RD_S32(obj, 0x10);
    s32 done = 0;
    while (done == 0) {
        if (av1_s73rn_c_002a16d8_ipi(obj, id) != 0) {
            id++;
        } else {
            done = 1;
        }
    }
    if (id <= AV1_RD_S32(obj, 8)) {
        AV1_WR_S32(obj, 0x10, id + 1);
        return av1_s73rn_c_002a1658_pppi(obj, name, id);
    }
    return NULL;
#else
    typedef struct { void *f0; s32 f4; s32 f8; void *f0c; s32 f10; } Obj;
    Obj *o = (Obj *)obj;
    s32 id = o->f10;
    s32 done = 0;
    while (done == 0) {
        if (av1_s73rn_c_002a16d8_ipi(o, id) != 0) {
            id++;
        } else {
            done = 1;
        }
    }
    if (id <= o->f8) {
        o->f10 = id + 1;
        return av1_s73rn_c_002a1658_pppi(o, name, id);
    }
    return NULL;
#endif
}

void av1_s73rn_002a2c40(void *a0) {
#if !defined(__mips__)
    u8 *g = av1_s73rn_g_00440d10;
    s32 idx = -1;
    u8 *p;
    if (a0 != NULL) {
        idx = av1_s73rn_c_002a2980_ip(a0);
        if (idx == 3) {
            return;
        }
    }
    p = AV1_RD_PTR32(g, 0xcc);
    while (p != NULL) {
        u8 *cur = p;
        p = AV1_RD_PTR32(p, 0xc0);
        if (a0 == NULL || AV1_RD_S32(cur, 8) == idx) {
            av1_s73rn_002aa0b8(AV1_RD_U32(cur, 0));
        }
    }
#else
    typedef struct Node { u32 f0; u32 f4; s32 f8; u8 pad[0xb4]; struct Node *fc0; } Node;
    typedef struct { u8 pad[0xcc]; Node *fcc; } G;
    G *g = (G *)av1_s73rn_g_00440d10;
    s32 idx = -1;
    Node *p;
    if (a0 != NULL) {
        idx = av1_s73rn_c_002a2980_ip(a0);
        if (idx == 3) {
            return;
        }
    }
    p = g->fcc;
    while (p != NULL) {
        Node *cur = p;
        p = p->fc0;
        if (a0 == NULL || cur->f8 == idx) {
            av1_s73rn_002aa0b8(cur->f0);
        }
    }
#endif
}

void av1_s73rn_002a3328(void) {
#if !defined(__mips__)
    u8 *g = av1_s73rn_g_00440d10;
    u8 *p = AV1_RD_PTR32(g, 0xe8);
    while (p != NULL) {
        av1_s73rn_c_002aac90_vp(p);
        p = AV1_RD_PTR32(p, 0);
    }
    av1_s73rn_c_0021f030_vpi(AV1_OFF(g, 0xdc), 0);
    av1_s73rn_c_0021f078_vppii(AV1_OFF(g, 0xdc), AV1_RD_PTR32(g, 0xd8), AV1_RD_S32(g, 8), 144);
    av1_s73rn_c_0021f030_vpi(AV1_OFF(g, 0xe8), 0);
#else
    typedef struct Node { struct Node *f0; } Node;
    typedef struct { u8 pad0[8]; s32 f8; u8 pad0c[0xcc]; void *fd8; u8 fdc[0x0c]; Node *fe8; } G;
    G *g = (G *)av1_s73rn_g_00440d10;
    Node *p = g->fe8;
    while (p != NULL) {
        av1_s73rn_c_002aac90_vp(p);
        p = p->f0;
    }
    av1_s73rn_c_0021f030_vpi(g->fdc, 0);
    av1_s73rn_c_0021f078_vppii(g->fdc, g->fd8, g->f8, 144);
    av1_s73rn_c_0021f030_vpi(&g->fe8, 0);
#endif
}

void av1_s73rn_002a36a8(void) {
#if !defined(__mips__)
    u8 *g = av1_s73rn_g_00440d10;
    u8 *p = AV1_RD_PTR32(g, 0xcc);
    while (p != NULL) {
        u8 *cur = p;
        p = AV1_RD_PTR32(p, 0xc0);
        if ((AV1_RD_U8(g, 0x135) == 0U || (AV1_RD_U32(cur, 4) & 0x20000U) != 0U) &&
            (AV1_RD_U32(cur, 4) & 0x40U) != 0U) {
            av1_s73rn_c_002a8da8_vp(cur);
        }
    }
#else
    typedef struct Node { u32 f0; u32 f4; u8 pad8[0xb8]; struct Node *fc0; } Node;
    typedef struct { u8 pad0[0xcc]; Node *fcc; u8 pad_d0[0x65]; u8 f135; } G;
    G *g = (G *)av1_s73rn_g_00440d10;
    Node *p = g->fcc;
    while (p != NULL) {
        Node *cur = p;
        p = p->fc0;
        if ((g->f135 == 0U || (cur->f4 & 0x20000U) != 0U) && (cur->f4 & 0x40U) != 0U) {
            av1_s73rn_c_002a8da8_vp(cur);
        }
    }
#endif
}

u32 av1_s73rn_002a4438(void) {
#if !defined(__mips__)
    u8 *g = av1_s73rn_g_00440d10;
    if (AV1_RD_U16(g, 0x132) > 0x9fffU) {
        AV1_WR_U8(g, 0x130, 1U);
        AV1_WR_U16(g, 0x132, 0x9000U);
    }
    while (av1_s73rn_c_002a44c8_iu(AV1_RD_U16(g, 0x132)) != 0) {
        AV1_WR_U16(g, 0x132, (u16)(AV1_RD_U16(g, 0x132) + 1U));
    }
    {
        u16 id = AV1_RD_U16(g, 0x132);
        AV1_WR_U16(g, 0x132, (u16)(id + 1U));
        return (u32)id;
    }
#else
    typedef struct { u8 pad0[0x130]; u8 f130; u8 pad131; u16 f132; } G;
    G *g = (G *)av1_s73rn_g_00440d10;
    if (g->f132 > 0x9fffU) {
        g->f130 = 1U;
        g->f132 = 0x9000U;
    }
    while (av1_s73rn_c_002a44c8_iu(g->f132) != 0) {
        g->f132++;
    }
    return g->f132++;
#endif
}

s32 av1_s73rn_002a8b38(u32 id) {
#if !defined(__mips__)
    u8 *base = AV1_RD_PTR32(av1_s73rn_g_00440d10, 0xbc);
    u8 *e = AV1_OFF(base, (s32)((id & 0xffffU) * 304U));
    if (AV1_RD_U32(e, 0) != id) { return 0; }
    if (av1_s73rn_c_002a8c98_iu(id) != 0) { return 0; }
    AV1_WR_U32(e, 4, AV1_RD_U32(e, 4) | 0x40U);
    av1_s73rn_c_002a8d58_vp(e);
    return 1;
#else
    typedef struct { u32 id; u32 f4; u8 pad[304 - 8]; } Entry;
    typedef struct { u8 pad[0xbc]; Entry *fbc; } G;
    Entry *e = &((G *)av1_s73rn_g_00440d10)->fbc[(u16)id];
    if (e->id != id) { return 0; }
    if (av1_s73rn_c_002a8c98_iu(e->id) != 0) { return 0; }
    e->f4 |= 0x40U;
    av1_s73rn_c_002a8d58_vp(e);
    return 1;
#endif
}

s32 av1_s73rn_002a8ba0(u32 id) {
#if !defined(__mips__)
    u8 *base = AV1_RD_PTR32(av1_s73rn_g_00440d10, 0xbc);
    u8 *e = AV1_OFF(base, (s32)((id & 0xffffU) * 304U));
    if (AV1_RD_U32(e, 0) != id) { return 0; }
    if (av1_s73rn_c_002a8c98_iu(id) != 0) { return 0; }
    AV1_WR_U32(e, 4, AV1_RD_U32(e, 4) & ~0x40U);
    return 1;
#else
    typedef struct { u32 id; u32 f4; u8 pad[304 - 8]; } Entry;
    typedef struct { u8 pad[0xbc]; Entry *fbc; } G;
    Entry *e = &((G *)av1_s73rn_g_00440d10)->fbc[(u16)id];
    if (e->id != id) { return 0; }
    if (av1_s73rn_c_002a8c98_iu(e->id) != 0) { return 0; }
    e->f4 &= ~0x40U;
    return 1;
#endif
}

s32 av1_s73rn_002a8cd0(u32 id, s32 a1, f32 f12) {
#if !defined(__mips__)
    u8 *base = AV1_RD_PTR32(av1_s73rn_g_00440d10, 0xbc);
    u8 *e = AV1_OFF(base, (s32)((id & 0xffffU) * 304U));
    if (AV1_RD_U32(e, 0) != id) { return 0; }
    if ((AV1_RD_U32(e, 4) & 7U) == 5U) {
        av1_s73rn_c_002aabd0_vp(e);
    } else {
        if (a1 == 0) { AV1_WR_F32(e, 0xb4, f12); }
        if (f12 < AV1_RD_F32(e, 0x74)) {
            AV1_WR_F32(e, 0x74, f12);
        } else {
            AV1_WR_F32(e, 0x78, f12);
        }
    }
    return 1;
#else
    typedef struct { u32 id; u32 f4; u8 pad8[0x6c]; f32 f74; f32 f78; u8 pad7c[0x38]; f32 fb4; u8 padb8[304 - 0xb8]; } Entry;
    typedef struct { u8 pad[0xbc]; Entry *fbc; } G;
    Entry *e = &((G *)av1_s73rn_g_00440d10)->fbc[(u16)id];
    if (e->id != id) { return 0; }
    if ((e->f4 & 7U) == 5U) {
        av1_s73rn_c_002aabd0_vp(e);
    } else {
        if (a1 == 0) { e->fb4 = f12; }
        if (f12 >= e->f74) {
            e->f78 = f12;
        } else {
            e->f74 = f12;
        }
    }
    return 1;
#endif
}

s32 av1_s73rn_002aa0b8(u32 id) {
#if !defined(__mips__)
    u8 *g = av1_s73rn_g_00440d10;
    u8 *e = AV1_OFF(AV1_RD_PTR32(g, 0xbc), (s32)((id & 0xffffU) * 304U));
    if (AV1_RD_U32(e, 0) != id) { return 0; }
    if ((AV1_RD_U32(e, 4) & 0x200U) != 0U) {
        av1_s73rn_c_0021d098_vp(AV1_RD_PTR32(e, 0xd0));
        AV1_WR_PTR32(e, 0xd0, NULL);
    }
    AV1_WR_U32(e, 0, 0U);
    av1_s73rn_c_0021f1c8_vpp(AV1_OFF(g, 0xcc), e);
    av1_s73rn_c_0021f390_vpp(AV1_OFF(g, 0xc0), e);
    return 1;
#else
    typedef struct { u32 id; u32 f4; u8 pad8[0xc8]; void *fd0; u8 padd4[304 - 0xd4]; } Entry;
    typedef struct { u8 pad[0xbc]; Entry *fbc; u8 fc0[0x0c]; u8 fcc[0x0c]; } G;
    G *g = (G *)av1_s73rn_g_00440d10;
    Entry *e = &g->fbc[(u16)id];
    if (e->id != id) { return 0; }
    if ((e->f4 & 0x200U) != 0U) {
        av1_s73rn_c_0021d098_vp(e->fd0);
        e->fd0 = NULL;
    }
    e->id = 0U;
    av1_s73rn_c_0021f1c8_vpp(g->fcc, e);
    av1_s73rn_c_0021f390_vpp(g->fc0, e);
    return 1;
#endif
}

void av1_s73rn_002abd00(void) {
#if !defined(__mips__)
    u8 *g = av1_s73rn_g_004413d8;
    u8 *p;
    av1_s73rn_002ac0c0();
    p = AV1_RD_PTR32(g, 4);
    while (p != NULL) {
        AV1_WR_U32(p, 0xc8, 0U);
        p = AV1_RD_PTR32(p, 0);
    }
    AV1_WR_U8(g, 0x24, 1U);
#else
    typedef struct Node { struct Node *f0; u8 pad4[0xc4]; u32 fc8; } Node;
    typedef struct { u32 f0; Node *f4; u8 pad8[0x1c]; u8 f24; } G;
    G *g = (G *)av1_s73rn_g_004413d8;
    Node *p;
    av1_s73rn_002ac0c0();
    p = g->f4;
    while (p != NULL) {
        p->fc8 = 0U;
        p = p->f0;
    }
    g->f24 = 1U;
#endif
}

void av1_s73rn_002ac110(u8 *a0) {
#if !defined(__mips__)
    u8 *g = av1_s73rn_g_004413d8;
    if (AV1_RD_U8(g, 0x24) != 0U && AV1_RD_PTR32(g, 0x10) != NULL) {
        u8 *p;
        av1_s73rn_c_0028a440_vpp(AV1_OFF(a0, 0xb0), AV1_OFF(a0, 0x880));
        p = AV1_RD_PTR32(g, 0x10);
        while (p != NULL) {
            av1_s73rn_c_002ac190_vpp(p, a0);
            p = AV1_RD_PTR32(p, 0);
        }
    }
#else
    typedef struct Node { struct Node *f0; } Node;
    typedef struct { u8 pad0[0x10]; Node *f10; u8 pad14[0x10]; u8 f24; } G;
    G *g = (G *)av1_s73rn_g_004413d8;
    if (g->f24 != 0U && g->f10 != NULL) {
        Node *p;
        av1_s73rn_c_0028a440_vpp(a0 + 0xb0, a0 + 0x880);
        p = g->f10;
        while (p != NULL) {
            av1_s73rn_c_002ac190_vpp(p, a0);
            p = p->f0;
        }
    }
#endif
}

void *av1_s73rn_002ac560(void) {
#if !defined(__mips__)
    u8 *g = av1_s73rn_g_004413d8;
    u8 *p = (u8 *)av1_s73rn_c_0021f320_pp(AV1_OFF(g, 4));
    if (p == NULL) { return NULL; }
    AV1_WR_U16(p, 0xc8, (u16)(((s32)(p - AV1_RD_PTR32(g, 0))) / 208));
    AV1_WR_U16(p, 0xca, AV1_RD_U16(g, 0x1c));
    AV1_WR_U16(g, 0x1c, (u16)(AV1_RD_U16(g, 0x1c) + 1U));
    if (AV1_RD_U32(p, 0xc8) == 0U) {
        AV1_WR_U16(p, 0xca, AV1_RD_U16(g, 0x1c));
        AV1_WR_U16(g, 0x1c, (u16)(AV1_RD_U16(g, 0x1c) + 1U));
    }
    AV1_WR_U32(p, 4, 0U);
    AV1_WR_U32(p, 0x18, 0U);
    return p;
#else
    typedef struct {
        u32 f0;
        u32 f4;
        u8 pad8[0x10];
        u32 f18;
        u8 pad1c[0xac];
        union {
            struct { u16 idx; u16 gen; } s;
            u32 full;
        } fc8;
        u8 padcc[208 - 0xcc];
    } Item208;
    typedef struct { Item208 *f0; u8 f4[0x18]; u16 f1c; } G;
    G *g = (G *)av1_s73rn_g_004413d8;
    Item208 *p = (Item208 *)av1_s73rn_c_0021f320_pp(g->f4);
    if (p == NULL) { return NULL; }
    p->fc8.s.idx = (u16)(p - g->f0);
    p->fc8.s.gen = g->f1c++;
    if (p->fc8.full == 0U) {
        p->fc8.s.gen = g->f1c++;
    }
    p->f4 = 0U;
    p->f18 = 0U;
    return p;
#endif
}

void av1_s73rn_002adbc8(void) {
#if !defined(__mips__)
    u8 *g = av1_s73rn_g_00440f30;
    if (AV1_RD_PTR32(g, 0) != NULL) {
        av1_s73rn_c_0021d098_vp(AV1_RD_PTR32(g, 0));
    }
    if (AV1_RD_PTR32(g, 0x24) != NULL) {
        av1_s73rn_c_0021d098_vp(AV1_RD_PTR32(g, 0x24));
    }
    if (AV1_RD_PTR32(g, 0x38) != NULL && AV1_RD_PTR32(g, 0x38) != AV1_RD_PTR32(g, 0x60)) {
        av1_s73rn_c_0021d098_vp(AV1_RD_PTR32(g, 0x38));
    }
    if (AV1_RD_PTR32(g, 0x60) != NULL) {
        av1_s73rn_c_0021d098_vp(AV1_RD_PTR32(g, 0x60));
    }
    av1_s73rn_c_00380e38_vpui(g, 0U, 0xa0U);
#else
    typedef struct { void *f0; u8 pad4[0x20]; void *f24; u8 pad28[0x10]; void *f38; u8 pad3c[0x24]; void *f60; } G;
    G *g = (G *)av1_s73rn_g_00440f30;
    if (g->f0 != NULL) { av1_s73rn_c_0021d098_vp(g->f0); }
    if (g->f24 != NULL) { av1_s73rn_c_0021d098_vp(g->f24); }
    if (g->f38 != NULL && g->f38 != g->f60) { av1_s73rn_c_0021d098_vp(g->f38); }
    if (g->f60 != NULL) { av1_s73rn_c_0021d098_vp(g->f60); }
    av1_s73rn_c_00380e38_vpui(g, 0U, 0xa0U);
#endif
}

void *av1_s73rn_002adcb0(void *a0, void *a1, u16 a2) {
#if !defined(__mips__)
    u8 *p = (u8 *)av1_s73rn_c_002aedc0_pp(a0);
    if (p != NULL) {
        av1_s73rn_c_0021f390_vpp(av1_s73rn_g_00440f40, p);
        AV1_WR_PTR32(p, 0x90c, a1);
        AV1_WR_U16(p, 0x910, a2);
        AV1_WR_PTR32(p, 8, a0);
        av1_s73rn_c_00250410_vp(AV1_OFF(p, 0x10));
        AV1_WR_U32(p, 0x8d0, 0U);
        AV1_WR_U8(p, 0x912, 0U);
        AV1_WR_U8(p, 0x913, 0U);
        av1_s73rn_c_002adda0_vp(AV1_RD_PTR32(p, 4));
        return AV1_RD_PTR32(p, 4);
    }
    return NULL;
#else
    typedef struct {
        u32 f0; void *f4; void *f8; u32 f0c; u8 f10[0x8c0];
        u32 f8d0; u8 pad8d4[0x38]; void *f90c; u16 f910; u8 f912; u8 f913;
    } Obj;
    Obj *p = (Obj *)av1_s73rn_c_002aedc0_pp(a0);
    if (p != NULL) {
        av1_s73rn_c_0021f390_vpp(av1_s73rn_g_00440f40, p);
        p->f90c = a1;
        p->f910 = a2;
        p->f8 = a0;
        av1_s73rn_c_00250410_vp(p->f10);
        p->f8d0 = 0U;
        p->f912 = 0U;
        p->f913 = 0U;
        av1_s73rn_c_002adda0_vp(p->f4);
        return p->f4;
    }
    return NULL;
#endif
}

s32 av1_s73rn_002aea88(void *a0, void *a1) {
#if !defined(__mips__)
    if (a1 != NULL) {
        u8 *sub = (u8 *)av1_s73rn_c_002ae118_pp(a1);
        if (sub == NULL || AV1_RD_PTR32(sub, 0x8d0) == NULL) {
            return 0;
        }
        return av1_s73rn_c_002ae318_upp(a0, a1) != 0U;
    } else {
        u8 *p = AV1_RD_PTR32(av1_s73rn_g_00440f40, 0);
        while (p != NULL) {
            if (av1_s73rn_002aea88(a0, AV1_RD_PTR32(p, 4)) == 1) {
                return 1;
            }
            p = AV1_RD_PTR32(p, 0);
        }
    }
    return 0;
#else
    typedef struct Node { struct Node *f0; void *f4; } Node;
    typedef struct { u8 pad[0x8d0]; void *f8d0; } Sub;
    if (a1 != NULL) {
        Sub *sub = (Sub *)av1_s73rn_c_002ae118_pp(a1);
        if (sub == NULL || sub->f8d0 == NULL) {
            return 0;
        }
        return av1_s73rn_c_002ae318_upp(a0, a1) != 0U;
    } else {
        Node *p = *(Node **)av1_s73rn_g_00440f40;
        while (p != NULL) {
            if (av1_s73rn_002aea88(a0, p->f4) == 1) {
                return 1;
            }
            p = p->f0;
        }
    }
    return 0;
#endif
}

void *av1_s73rn_002aee68(void *arg) {
#if !defined(__mips__)
    u8 *sub = (u8 *)av1_s73rn_c_002ae118_pp(arg);
    if (sub != NULL) {
        s32 n = AV1_RD_S32(sub, 0x28);
        s32 i;
        u8 *base = AV1_RD_PTR32(sub, 0x24);
        for (i = 0; i < n; i++) {
            u8 *e = AV1_OFF(base, i * 24);
            if ((AV1_RD_S32(e, 0x14) & (s32)0x80000000U) == 0) {
                av1_s73rn_c_00298cc0_vp(e);
                AV1_WR_U32(e, 0x14, AV1_RD_U32(e, 0x14) | 0x80000000U);
                return e;
            }
        }
    }
    return NULL;
#else
    typedef struct { u8 pad0[0x14]; s32 f14; } Entry24;
    typedef struct { u8 pad0[0x24]; u8 *f24; s32 f28; } Sub;
    Sub *sub = (Sub *)av1_s73rn_c_002ae118_pp(arg);
    if (sub != NULL && sub->f28 > 0) {
        s32 i = 0;
        s32 off = 0;
        for (; i < sub->f28; i++, off += 24) {
            Entry24 *e = (Entry24 *)(sub->f24 + off);
            if (e->f14 >= 0) {
                av1_s73rn_c_00298cc0_vp(e);
                e = (Entry24 *)(sub->f24 + off);
                e->f14 |= (s32)0x80000000U;
                return sub->f24 + off;
            }
        }
    }
    return NULL;
#endif
}

void *av1_s73rn_002b03c0(void *a0, void *a1, f32 scale) {
#if !defined(__mips__)
    u8 *p = (u8 *)av1_s73rn_002b13f0();
    if (p == NULL) { return NULL; }
    av1_s73rn_c_0021f390_vpp(av1_s73rn_g_00441158, p);
    AV1_WR_PTR32(p, 4, a0);
    AV1_WR_U32(p, 0x18, 0U);
    if (a1 != NULL) {
        av1_s73rn_c_002b04a0_vppf(AV1_RD_PTR32(p, 0xa0), a1, scale);
    }
    return AV1_RD_PTR32(p, 0xa0);
#else
    typedef struct { u32 f0; void *f4; u8 pad8[0x10]; u32 f18; u8 pad1c[0x84]; void *fa0; } Item;
    Item *p = (Item *)av1_s73rn_002b13f0();
    if (p == NULL) { return NULL; }
    av1_s73rn_c_0021f390_vpp(av1_s73rn_g_00441158, p);
    p->f4 = a0;
    p->f18 = 0U;
    if (a1 != NULL) {
        av1_s73rn_c_002b04a0_vppf(p->fa0, a1, scale);
    }
    return p->fa0;
#endif
}

void *av1_s73rn_002b13f0(void) {
#if !defined(__mips__)
    u8 *g = av1_s73rn_g_00441148;
    u8 *p = (u8 *)av1_s73rn_c_0021f320_pp(AV1_OFF(g, 4));
    if (p == NULL) { return NULL; }
    AV1_WR_U16(p, 0xa0, (u16)(((s32)(p - AV1_RD_PTR32(g, 0))) / 176));
    AV1_WR_U16(p, 0xa2, AV1_RD_U16(g, 0x1c));
    AV1_WR_U16(g, 0x1c, (u16)(AV1_RD_U16(g, 0x1c) + 1U));
    if (AV1_RD_U32(p, 0xa0) == 0U) {
        AV1_WR_U16(p, 0xa2, AV1_RD_U16(g, 0x1c));
        AV1_WR_U16(g, 0x1c, (u16)(AV1_RD_U16(g, 0x1c) + 1U));
    }
    AV1_WR_U32(p, 4, 0U);
    AV1_WR_U32(p, 0x18, 0U);
    return p;
#else
    typedef struct {
        u32 f0;
        u32 f4;
        u8 pad8[0x10];
        u32 f18;
        u8 pad1c[0x84];
        union {
            struct { u16 idx; u16 gen; } s;
            u32 full;
        } fa0;
        u8 pada4[176 - 0xa4];
    } Item176;
    typedef struct { Item176 *f0; u8 f4[0x18]; u16 f1c; } G;
    G *g = (G *)av1_s73rn_g_00441148;
    Item176 *p = (Item176 *)av1_s73rn_c_0021f320_pp(g->f4);
    if (p == NULL) { return NULL; }
    p->fa0.s.idx = (u16)(p - g->f0);
    p->fa0.s.gen = g->f1c++;
    if (p->fa0.full == 0U) {
        p->fa0.s.gen = g->f1c++;
    }
    p->f4 = 0U;
    p->f18 = 0U;
    return p;
#endif
}

void *av1_s73rn_002b16c0(void) {
#if !defined(__mips__)
    u8 *g = av1_s73rn_g_00441408;
    s32 i;
    av1_s73rn_c_002b2e78_vv();
    AV1_WR_U32(g, 0x28, 0U);
    AV1_WR_U32(g, 0x2c, 0U);
    av1_s73rn_c_00380e38_vpui(AV1_OFF(g, 0xf4), 0U, 0x50U);
    av1_s73rn_c_002b33d0_vv();
    for (i = 39; i >= 0; i--) {
        AV1_WR_U32(g, 0x50 + i * 4, 0U);
    }
    AV1_WR_U8(g, 0xf0, 0U);
    return g;
#else
    typedef struct { u8 pad0[0x28]; u32 f28; u32 f2c; u8 pad30[0x20]; u32 arr[40]; u8 ff0; u8 ff4[0x50]; } G;
    G *g = (G *)av1_s73rn_g_00441408;
    s32 i;
    av1_s73rn_c_002b2e78_vv();
    g->f28 = 0U;
    g->f2c = 0U;
    av1_s73rn_c_00380e38_vpui(g->ff4, 0U, 0x50U);
    av1_s73rn_c_002b33d0_vv();
    for (i = 39; i >= 0; i--) {
        g->arr[i] = 0U;
    }
    g->ff0 = 0U;
    return g;
#endif
}

void *av1_s73rn_002b2ed0(void) {
#if !defined(__mips__)
    u8 *g = av1_s73rn_g_00441408;
    u8 *p = (u8 *)av1_s73rn_c_002178f0_pp(AV1_OFF(g, 8));
    if (p == NULL) { return NULL; }
    AV1_WR_U16(p, 0x18, (u16)(((s32)(p - AV1_RD_PTR32(g, 4))) / 176));
    AV1_WR_U16(p, 0x1a, AV1_RD_U16(g, 0x30));
    AV1_WR_U16(g, 0x30, (u16)(AV1_RD_U16(g, 0x30) + 1U));
    if (AV1_RD_U32(p, 0x18) == 0U) {
        AV1_WR_U16(p, 0x1a, AV1_RD_U16(g, 0x30));
        AV1_WR_U16(g, 0x30, (u16)(AV1_RD_U16(g, 0x30) + 1U));
    }
    return p;
#else
    typedef struct {
        u8 pad0[0x18];
        union {
            struct { u16 idx; u16 gen; } s;
            u32 full;
        } f18;
        u8 pad1c[176 - 0x1c];
    } Item176;
    typedef struct { u32 f0; Item176 *f4; u8 f8[0x28]; u16 f30; } G;
    G *g = (G *)av1_s73rn_g_00441408;
    Item176 *p = (Item176 *)av1_s73rn_c_002178f0_pp(g->f8);
    if (p == NULL) { return NULL; }
    p->f18.s.idx = (u16)(p - g->f4);
    p->f18.s.gen = g->f30++;
    if (p->f18.full == 0U) {
        p->f18.s.gen = g->f30++;
    }
    return p;
#endif
}

void av1_s73rn_002b4120(void) {
#if !defined(__mips__)
    u8 *g = av1_s73rn_g_00441550;
    u8 *p;
    av1_s73rn_c_002b44f0_vp(NULL);
    av1_s73rn_002b4460(NULL);
    av1_s73rn_c_00380e38_vpui(AV1_OFF(g, 0x2c), 0U, 0x28U);
    p = AV1_RD_PTR32(g, 0);
    av1_s73rn_c_00289478_vp(AV1_OFF(p, 0x4c));
    while (p != NULL) {
        AV1_WR_U32(p, 0, 0U);
        p = AV1_RD_PTR32(p, 4);
    }
#else
    typedef struct Node { u32 f0; struct Node *f4; u8 pad8[0x44]; u8 f4c[1]; } Node;
    typedef struct { Node *f0; u8 pad4[0x28]; u8 f2c[0x28]; } G;
    G *g = (G *)av1_s73rn_g_00441550;
    Node *p;
    av1_s73rn_c_002b44f0_vp(NULL);
    av1_s73rn_002b4460(NULL);
    av1_s73rn_c_00380e38_vpui(g->f2c, 0U, 0x28U);
    p = g->f0;
    av1_s73rn_c_00289478_vp(p->f4c);
    while (p != NULL) {
        p->f0 = 0U;
        p = p->f4;
    }
#endif
}

void av1_s73rn_002b4460(void *a0) {
#if !defined(__mips__)
    u8 *g = av1_s73rn_g_00441550;
    s32 idx = -1;
    u8 *p;
    if (a0 != NULL) {
        idx = av1_s73rn_c_002a2980_ip(a0);
        if (idx == 3) { return; }
    }
    p = AV1_RD_PTR32(g, 0x0c);
    while (p != NULL) {
        u8 *cur = p;
        p = AV1_RD_PTR32(p, 4);
        if (a0 == NULL || AV1_RD_S32(cur, 0x0c) == idx) {
            av1_s73rn_002b79a8(cur);
        }
    }
#else
    typedef struct Node { u32 f0; struct Node *f4; u32 f8; s32 f0c; } Node;
    typedef struct { u8 pad0[0x0c]; Node *f0c; } G;
    G *g = (G *)av1_s73rn_g_00441550;
    s32 idx = -1;
    Node *p;
    if (a0 != NULL) {
        idx = av1_s73rn_c_002a2980_ip(a0);
        if (idx == 3) { return; }
    }
    p = g->f0c;
    while (p != NULL) {
        Node *cur = p;
        p = p->f4;
        if (a0 == NULL || cur->f0c == idx) {
            av1_s73rn_002b79a8((u8 *)cur);
        }
    }
#endif
}

s32 av1_s73rn_002b4728(void *a0, void *a1, void *a2, f32 scale) {
    void *p0 = NULL;
    void *p1 = NULL;
    if (av1_s73rn_c_002a27b8_ippp(a0, &p0, &p1) != 0) {
        av1_s73rn_c_002b4798_v4f(p0, p1, a1, a2, scale);
    }
    return 0;
}

void av1_s73rn_002b4e00(u8 *node) {
#if !defined(__mips__)
    u8 *list = AV1_RD_PTR32(av1_s73rn_g_00441550, 0x28);
    u8 *f0 = AV1_RD_PTR32(node, 0);
    u8 *f4 = AV1_RD_PTR32(node, 4);
    if (AV1_RD_PTR32(list, 0) == node) {
        AV1_WR_PTR32(list, 0, f4);
    } else {
        AV1_WR_PTR32(f0, 4, f4);
    }
    if (AV1_RD_PTR32(list, 4) == node) {
        AV1_WR_PTR32(list, 4, f0);
    } else {
        AV1_WR_PTR32(f4, 0, f0);
    }
    AV1_WR_PTR32(node, 0, NULL);
    AV1_WR_PTR32(node, 4, NULL);
    AV1_WR_S32(list, 0x0c, AV1_RD_S32(list, 0x0c) - 1);
    if (node != NULL) {
        av1_s73rn_c_002b5280_vpi(node, 2);
        AV1_WR_PTR32(node, 0, AV1_RD_PTR32(list, 0x10));
        AV1_WR_PTR32(list, 0x10, node);
    }
#else
    typedef struct Node { struct Node *f0; struct Node *f4; } Node;
    typedef struct { Node *f0; Node *f4; u32 f8; s32 f0c; Node *f10; } List;
    typedef struct { u8 pad0[0x28]; List *f28; } G;
    Node *n = (Node *)node;
    List *list = ((G *)av1_s73rn_g_00441550)->f28;
    if (list->f0 == n) {
        list->f0 = n->f4;
    } else {
        n->f0->f4 = n->f4;
    }
    if (list->f4 == n) {
        list->f4 = n->f0;
    } else {
        n->f4->f0 = n->f0;
    }
    n->f0 = NULL;
    n->f4 = NULL;
    list->f0c--;
    if (n != NULL) {
        av1_s73rn_c_002b5280_vpi(n, 2);
        n->f0 = list->f10;
        list->f10 = n;
    }
#endif
}

void av1_s73rn_002b79a8(u8 *obj) {
#if !defined(__mips__)
    u8 *g = av1_s73rn_g_00441550;
    u8 *f44 = AV1_RD_PTR32(obj, 0x44);
    u8 *f48;
    if (f44 != NULL) {
        u8 *vt = AV1_RD_PTR32(f44, 0x18);
        Av1S73RnAnyFn fn = AV1_RD_FN32(vt, 0x0c);
        s16 d = AV1_RD_S16(vt, 8);
        if (fn != NULL) {
            ((void (*)(void *, s32))fn)(AV1_OFF(f44, (s32)d), 3);
        }
        AV1_WR_PTR32(obj, 0x44, NULL);
    }
    f48 = AV1_RD_PTR32(obj, 0x48);
    if (f48 != NULL) {
        av1_s73rn_c_0025d288_vpi(f48, 3);
        AV1_WR_PTR32(obj, 0x48, NULL);
    }
    av1_s73rn_c_0021d098_vp(AV1_RD_PTR32(obj, 0x34));
    AV1_WR_PTR32(obj, 0x34, NULL);
    AV1_WR_U32(obj, 0, 0U);
    av1_s73rn_c_0021f1c8_vpp(AV1_OFF(g, 0x0c), obj);
    av1_s73rn_c_0021f390_vpp(g, obj);
#else
    typedef struct { u8 pad0[8]; s16 d; u16 p; void (*fn)(void *, s32); } Vt;
    typedef struct { u8 pad0[0x18]; Vt *vt; } Sub;
    typedef struct { u32 f0; u8 pad4[0x30]; void *f34; u8 pad38[0x0c]; Sub *f44; void *f48; } Obj;
    Obj *o = (Obj *)obj;
    u8 *g = av1_s73rn_g_00441550;
    if (o->f44 != NULL) {
        Vt *vt = o->f44->vt;
        vt->fn((u8 *)o->f44 + vt->d, 3);
        o->f44 = NULL;
    }
    if (o->f48 != NULL) {
        av1_s73rn_c_0025d288_vpi(o->f48, 3);
        o->f48 = NULL;
    }
    av1_s73rn_c_0021d098_vp(o->f34);
    o->f34 = NULL;
    o->f0 = 0U;
    av1_s73rn_c_0021f1c8_vpp(g + 0x0c, o);
    av1_s73rn_c_0021f390_vpp(g, o);
#endif
}

void av1_s73rn_002b7ee0(u8 *a0, u8 *a1, f32 t) {
#if !defined(__mips__)
    s32 i;
    for (i = 0; i < 3; i++) {
        u8 b = AV1_RD_U8(a0, 0xec + i);
        u8 a = AV1_RD_U8(a0, 0xe8 + i);
        AV1_WR_U8(a1, i, (u8)(b + (s32)(t * (f32)(a - b))));
    }
#else
    typedef struct { u8 pad0[0xe8]; u8 a[4]; u8 b[4]; } Obj;
    Obj *o = (Obj *)a0;
    a1[0] = (u8)(o->b[0] + (s32)(t * (f32)(o->a[0] - o->b[0])));
    a1[1] = (u8)(o->b[1] + (s32)(t * (f32)(o->a[1] - o->b[1])));
    a1[2] = (u8)(o->b[2] + (s32)(t * (f32)(o->a[2] - o->b[2])));
#endif
}

s32 av1_s73rn_002c43c0(u8 *obj, const char *s) {
#if !defined(__mips__)
    char *old = (char *)AV1_RD_PTR32(obj, 0);
    if (old != NULL) {
        av1_s73rn_c_0021d348_vp(old);
    }
    AV1_WR_PTR32(obj, 0, NULL);
    if (s != NULL) {
        char *dst = (char *)av1_s73rn_c_0021d208_pu(av1_s73rn_c_00381438_up(s) + 2U);
        AV1_WR_PTR32(obj, 0, dst);
        if (dst == NULL) { return 0; }
        av1_s73rn_c_0038131c_ppp(dst, s);
    }
    return 1;
#else
    typedef struct { char *f0; } Obj;
    Obj *o = (Obj *)obj;
    if (o->f0 != NULL) {
        av1_s73rn_c_0021d348_vp(o->f0);
    }
    o->f0 = NULL;
    if (s != NULL) {
        o->f0 = (char *)av1_s73rn_c_0021d208_pu(av1_s73rn_c_00381438_up(s) + 2U);
        if (o->f0 == NULL) { return 0; }
        av1_s73rn_c_0038131c_ppp(o->f0, s);
    }
    return 1;
#endif
}

char *av1_s73rn_002c5088(u8 *a0, char *dst, u32 val) {
    char buf[16];
#if !defined(__mips__)
    av1_s73rn_c_0038131c_ppp(dst, (const char *)AV1_OFF(a0, 0x14));
#else
    av1_s73rn_c_0038131c_ppp(dst, (const char *)(a0 + 0x14));
#endif
    if (val == 0U) {
        av1_s73rn_c_003821d0_fmt(buf, av1_s73rn_str_00429fb0);
    } else {
        av1_s73rn_c_003821d0_fmt(buf, av1_s73rn_str_00429fb8, val);
    }
    av1_s73rn_c_00380ef8_ppp(dst, buf);
    return dst;
}

void av1_s73rn_002c5100(void *a0, u8 *a1) {
#if !defined(__mips__)
    u32 n;
    u32 i;
    av1_s73rn_c_002c5170_vpp(a0, a1);
    n = AV1_RD_U32(a1, 0x90);
    for (i = 0U; i < n; i++) {
        av1_s73rn_c_002c5170_vpp(a0, a1);
    }
#else
    typedef struct { u8 pad0[0x90]; u32 f90; } Obj;
    u32 n;
    u32 i;
    av1_s73rn_c_002c5170_vpp(a0, a1);
    n = ((Obj *)a1)->f90;
    for (i = 0U; i < n; i++) {
        av1_s73rn_c_002c5170_vpp(a0, a1);
    }
#endif
}

void av1_s73rn_002c5950(u8 *obj, u32 flags) {
#if !defined(__mips__)
    u8 *p = AV1_RD_PTR32(obj, 0);
    while (p != NULL) {
        u8 *cur = p;
        p = AV1_RD_PTR32(p, 0x20);
        if (cur != NULL) {
            u8 *vt = AV1_RD_PTR32(cur, 0x18);
            Av1S73RnAnyFn fn = AV1_RD_FN32(vt, 0x0c);
            s16 d = AV1_RD_S16(vt, 8);
            if (fn != NULL) {
                ((void (*)(void *, s32))fn)(AV1_OFF(cur, (s32)d), 3);
            }
        }
    }
    if ((flags & 1U) != 0U) {
        av1_s73rn_c_0021d2b8_vp(obj);
    }
#else
    typedef struct { u8 pad0[8]; s16 d; u16 p; void (*fn)(void *, s32); } Vt;
    typedef struct Node { u8 pad0[0x18]; Vt *vt; u32 f1c; struct Node *f20; } Node;
    typedef struct { Node *f0; } Obj;
    Node *p = ((Obj *)obj)->f0;
    while (p != NULL) {
        Node *cur = p;
        p = p->f20;
        if (cur != NULL) {
            Vt *vt = cur->vt;
            vt->fn((u8 *)cur + vt->d, 3);
        }
    }
    if ((flags & 1U) != 0U) {
        av1_s73rn_c_0021d2b8_vp(obj);
    }
#endif
}

void av1_s73rn_002c60a0(u8 *obj) {
#if !defined(__mips__)
    u8 *arr = AV1_RD_PTR32(obj, 8);
    if (arr != NULL) {
        s32 n = AV1_RD_S32(obj, 0);
        s32 i;
        for (i = 0; i < n; i++) {
            u8 *elem = AV1_RD_PTR32(arr, i * 8);
            if (elem != NULL) {
                av1_s73rn_c_0021d348_vp(elem);
            }
        }
        av1_s73rn_c_0021d348_vp(AV1_RD_PTR32(obj, 8));
        AV1_WR_S32(obj, 0, 0);
        AV1_WR_PTR32(obj, 8, NULL);
    }
#else
    typedef struct { void *f0; u32 f4; } Elem;
    typedef struct { s32 f0; u32 f4; Elem *f8; } Obj;
    Obj *o = (Obj *)obj;
    if (o->f8 != NULL) {
        s32 i;
        for (i = 0; i < o->f0; i++) {
            void *p = o->f8[i].f0;
            if (p != NULL) {
                av1_s73rn_c_0021d348_vp(p);
            }
        }
        if (o->f8 != NULL) {
            av1_s73rn_c_0021d348_vp(o->f8);
        }
        o->f8 = NULL;
        o->f0 = 0;
    }
#endif
}

void av1_s73rn_002c6b30(u8 *obj, const char *s, s32 len) {
#if !defined(__mips__)
    void *sub = AV1_RD_PTR32(obj, 0x0c);
    av1_s73rn_c_00286bd8_vppi(sub, av1_s73rn_str_0042a0b8, 1);
    av1_s73rn_c_00286bd8_vppi(AV1_RD_PTR32(obj, 0x0c), s, len);
    av1_s73rn_c_00286bd8_vppi(AV1_RD_PTR32(obj, 0x0c), av1_s73rn_str_0042a0a0, 1);
#else
    typedef struct { u8 pad0[0x0c]; void *f0c; } Obj;
    Obj *o = (Obj *)obj;
    av1_s73rn_c_00286bd8_vppi(o->f0c, av1_s73rn_str_0042a0b8, 1);
    av1_s73rn_c_00286bd8_vppi(o->f0c, s, len);
    av1_s73rn_c_00286bd8_vppi(o->f0c, av1_s73rn_str_0042a0a0, 1);
#endif
}

s32 av1_s73rn_002c6ba0(u8 *a0, char *s, char **out_a2, char **out_a3) {
    (void)a0;
    if (s[0] != '~') {
        return 0;
    }
    *out_a2 = s + 1;
    *out_a3 = NULL;
    {
        s32 i = 1;
        while (s[i] != '\0') {
            if (s[i] == ':') {
                s[i] = '\0';
                *out_a3 = s + i + 1;
                break;
            }
            i++;
        }
    }
    return (*out_a3 != NULL);
}

s32 av1_s73rn_002c9af8(u8 *a0, u8 *a1) {
#if !defined(__mips__)
    void *ctx;
    Av1S73RnAnyFn fn;
    av1_s73rn_c_002c8df0_vppi(a0, a1, 0);
    ctx = AV1_RD_PTR32(a1, 0x28);
    fn = AV1_RD_FN32(a1, 0x24);
    if (fn != NULL) { ((void (*)(void *, void *))fn)(ctx, AV1_RD_PTR32(a0, 0x28)); }
    ctx = AV1_RD_PTR32(a1, 0x28);
    fn = AV1_RD_FN32(a1, 0x24);
    if (fn != NULL) { ((void (*)(void *, void *))fn)(ctx, AV1_RD_PTR32(a0, 0x24)); }
    ctx = AV1_RD_PTR32(a1, 0x28);
    fn = AV1_RD_FN32(a1, 0x24);
    if (fn != NULL) { ((void (*)(void *, void *))fn)(ctx, a0); }
    return 0;
#else
    typedef struct { u8 pad0[0x24]; void (*fn)(void *, void *); void *ctx; } Obj;
    Obj *o0 = (Obj *)a0;
    Obj *o1 = (Obj *)a1;
    av1_s73rn_c_002c8df0_vppi(a0, a1, 0);
    o1->fn(o1->ctx, o0->ctx);
    o1->fn(o1->ctx, (void *)o0->fn);
    o1->fn(o1->ctx, o0);
    return 0;
#endif
}

void *av1_s73rn_002c9b68(s32 a0, s32 a1, u32 a2, u32 a3, u8 *t0) {
#if !defined(__mips__)
    Av1S73RnAnyFn alloc_fn = AV1_RD_FN32(t0, 0x20);
    u8 *p = NULL;
    if (alloc_fn != NULL) {
        p = (u8 *)((void *(*)(void *, s32, s32))alloc_fn)(AV1_RD_PTR32(t0, 0x28), 1, 28);
    }
    if (p != NULL) {
        AV1_WR_U8(p, 0x10, (u8)a0);
        AV1_WR_U8(p, 0x11, (u8)a1);
        AV1_WR_U32(p, 0x14, a2);
        AV1_WR_U32(p, 0x18, a3);
        AV1_WR_U32(p, 0, 0U);
    }
    return p;
#else
    typedef struct { u8 pad0[0x20]; void *(*alloc)(void *, s32, s32); u32 f24; void *ctx; } T0;
    typedef struct { u32 f0; u8 pad4[0x0c]; u8 f10; u8 f11; u8 pad12[2]; u32 f14; u32 f18; } Node;
    T0 *ctx = (T0 *)t0;
    Node *p = (Node *)ctx->alloc(ctx->ctx, 1, 28);
    if (p != NULL) {
        p->f10 = (u8)a0;
        p->f11 = (u8)a1;
        p->f14 = a2;
        p->f18 = a3;
        p->f0 = 0U;
    }
    return p;
#endif
}

s32 av1_s73rn_002ca898(u8 *obj) {
#if !defined(__mips__)
    u8 *sub;
    Av1S73RnAnyFn fn;
    if (obj == NULL) { return -2; }
    sub = AV1_RD_PTR32(obj, 0x1c);
    if (sub == NULL) { return -2; }
    fn = AV1_RD_FN32(obj, 0x24);
    if (fn == NULL) { return -2; }
    if (AV1_RD_PTR32(sub, 0x14) != NULL) {
        av1_s73rn_002c9af8(AV1_RD_PTR32(sub, 0x14), obj);
        fn = AV1_RD_FN32(obj, 0x24);
    }
    if (fn != NULL) {
        ((void (*)(void *, void *))fn)(AV1_RD_PTR32(obj, 0x28), AV1_RD_PTR32(obj, 0x1c));
    }
    AV1_WR_PTR32(obj, 0x1c, NULL);
    return 0;
#else
    typedef struct Sub { u8 pad0[0x14]; u8 *f14; } Sub;
    typedef struct { u8 pad0[0x1c]; Sub *f1c; u32 f20; void (*fn)(void *, void *); void *ctx; } Obj;
    Obj *o = (Obj *)obj;
    if (o != NULL && o->f1c != NULL && o->fn != NULL) {
        if (o->f1c->f14 != NULL) {
            av1_s73rn_002c9af8(o->f1c->f14, (u8 *)o);
        }
        o->fn(o->ctx, o->f1c);
        o->f1c = NULL;
        return 0;
    }
    return -2;
#endif
}

void av1_s73rn_002cba20(u8 *obj) {
#if !defined(__mips__)
    av1_s73rn_c_002cba18_vp(obj);
    AV1_WR_U16(obj, 0x16b0, 0U);
    AV1_WR_U32(obj, 0x16b4, 0U);
    AV1_WR_PTR32(obj, 0xb10, AV1_OFF(obj, 0x8c));
    AV1_WR_PTR32(obj, 0xb18, av1_s73rn_ro_003e6f80);
    AV1_WR_PTR32(obj, 0xb1c, AV1_OFF(obj, 0x980));
    AV1_WR_PTR32(obj, 0xb24, av1_s73rn_ro_003e6f98);
    AV1_WR_PTR32(obj, 0xb28, AV1_OFF(obj, 0xa74));
    AV1_WR_PTR32(obj, 0xb30, av1_s73rn_ro_003e6fb0);
    AV1_WR_S32(obj, 0x16ac, 8);
    av1_s73rn_002cba98(obj);
#else
    typedef struct {
        u8 pad0[0x8c]; u8 f8c[0x8f4]; u8 f980[0xf4]; u8 fa74[0x9c];
        void *fb10; u32 fb14; void *fb18; void *fb1c; u32 fb20; void *fb24; void *fb28; u32 fb2c; void *fb30;
        u8 padb34[0xb78]; s32 f16ac; u16 f16b0; u16 pad16b2; u32 f16b4;
    } Obj;
    Obj *o = (Obj *)obj;
    av1_s73rn_c_002cba18_vp(o);
    o->f16b0 = 0U;
    o->f16b4 = 0U;
    o->fb10 = o->f8c;
    o->fb18 = av1_s73rn_ro_003e6f80;
    o->fb1c = o->f980;
    o->fb24 = av1_s73rn_ro_003e6f98;
    o->fb28 = o->fa74;
    o->fb30 = av1_s73rn_ro_003e6fb0;
    o->f16ac = 8;
    av1_s73rn_002cba98(obj);
#endif
}

void av1_s73rn_002cba98(u8 *obj) {
#if !defined(__mips__)
    s32 i;
    for (i = 285; i >= 0; i--) { AV1_WR_U16(obj, 0x8c + i * 4, 0U); }
    for (i = 29; i >= 0; i--) { AV1_WR_U16(obj, 0x980 + i * 4, 0U); }
    for (i = 18; i >= 0; i--) { AV1_WR_U16(obj, 0xa74 + i * 4, 0U); }
    AV1_WR_U32(obj, 0x1698, 0U);
    AV1_WR_U16(obj, 0x48c, 1U);
    AV1_WR_U32(obj, 0x16a4, 0U);
    AV1_WR_U32(obj, 0x16a0, 0U);
    AV1_WR_U32(obj, 0x16a8, 0U);
#else
    typedef struct { u16 a; u16 b; } Pair;
    typedef struct {
        u8 pad0[0x8c]; Pair f8c[286];
        u8 pad504[0x47c]; Pair f980[30];
        u8 pad9f8[0x7c]; Pair fa74[19];
        u8 padac0[0xbd8]; u32 f1698; u32 f169c; u32 f16a0; u32 f16a4; u32 f16a8;
    } Obj;
    Obj *o = (Obj *)obj;
    s32 i;
    for (i = 285; i >= 0; i--) { o->f8c[i].a = 0U; }
    for (i = 29; i >= 0; i--) { o->f980[i].a = 0U; }
    for (i = 18; i >= 0; i--) { o->fa74[i].a = 0U; }
    o->f1698 = 0U;
    *(u16 *)(obj + 0x48c) = 1U;
    o->f16a4 = 0U;
    o->f16a0 = 0U;
    o->f16a8 = 0U;
#endif
}

void av1_s73rn_002cbee8(u8 *obj, s32 n, const u16 *src) {
#if !defined(__mips__)
    u16 arr[16];
    u16 sum = 0U;
    s32 i;
    arr[0] = 0U;
    for (i = 0; i < 15; i++) {
        sum = (u16)((sum + src[i]) << 1);
        arr[i + 1] = sum;
    }
    for (i = 0; i <= n; i++) {
        u8 *cur = AV1_OFF(obj, i * 4);
        u16 l = AV1_RD_U16(cur, 2);
        if (l != 0U) {
            u16 v = arr[l];
            arr[l] = (u16)(v + 1U);
            AV1_WR_U16(cur, 0, (u16)av1_s73rn_c_002cd8e8_ii((s32)v));
        }
    }
#else
    typedef struct { u16 f0; u16 f2; } Node;
    u16 arr[16];
    u16 sum = 0U;
    s32 i;
    Node *p = (Node *)obj;
    for (i = 1; i <= 15; i++) {
        sum = (u16)((sum + src[i - 1]) << 1);
        arr[i] = sum;
    }
    for (i = 0; i <= n; i++, p++) {
        u16 l = p->f2;
        if (l != 0U) {
            u16 v = arr[l];
            arr[l] = (u16)(v + 1U);
            p->f0 = (u16)av1_s73rn_c_002cd8e8_ii((s32)v);
        }
    }
#endif
}

void av1_s73rn_002cd848(u8 *obj) {
#if !defined(__mips__)
    s32 i;
    u32 sum_b = 0U;
    u32 sum_a = 0U;
    for (i = 0; i < 7; i++) {
        sum_a += AV1_RD_U16(obj, 0x8c + i * 4);
    }
    for (; i < 128; i++) {
        sum_b += AV1_RD_U16(obj, 0x8c + i * 4);
    }
    for (; i < 256; i++) {
        sum_a += AV1_RD_U16(obj, 0x8c + i * 4);
    }
    AV1_WR_U8(obj, 0x1c, (u8)((sum_b >> 2) >= sum_a));
#else
    typedef struct { u16 f0; u16 f2; } Pair;
    typedef struct { u8 pad0[0x1c]; u8 f1c; u8 pad1d[0x6f]; Pair f8c[256]; } Obj;
    Obj *o = (Obj *)obj;
    s32 i;
    u32 sum_b = 0U;
    u32 sum_a = 0U;
    for (i = 0; i < 7; i++) { sum_a += o->f8c[i].f0; }
    for (; i < 128; i++) { sum_b += o->f8c[i].f0; }
    for (; i < 256; i++) { sum_a += o->f8c[i].f0; }
    o->f1c = (u8)((sum_b >> 2) >= sum_a);
#endif
}

void av1_s73rn_002cd918(u8 *obj) {
#if !defined(__mips__)
    s32 bits = AV1_RD_S32(obj, 0x16b4);
    u8 *buf = AV1_RD_PTR32(obj, 8);
    if (bits == 16) {
        s32 pos = AV1_RD_S32(obj, 0x14);
        AV1_WR_U8(buf, pos, (u8)AV1_RD_U16(obj, 0x16b0));
        AV1_WR_S32(obj, 0x14, pos + 1);
        AV1_WR_U8(buf, pos + 1, (u8)(AV1_RD_U16(obj, 0x16b0) >> 8));
        AV1_WR_S32(obj, 0x14, pos + 2);
        AV1_WR_S32(obj, 0x16b4, 0);
        AV1_WR_U16(obj, 0x16b0, 0U);
    } else if (bits >= 8) {
        s32 pos = AV1_RD_S32(obj, 0x14);
        AV1_WR_U8(buf, pos, (u8)AV1_RD_U16(obj, 0x16b0));
        AV1_WR_S32(obj, 0x14, pos + 1);
        AV1_WR_U16(obj, 0x16b0, (u16)(AV1_RD_U16(obj, 0x16b0) >> 8));
        AV1_WR_S32(obj, 0x16b4, bits - 8);
    }
#else
    typedef struct { u8 pad0[8]; u8 *f8; u32 f0c; u32 f10; s32 f14; u8 pad18[0x1698]; u16 f16b0; u16 p; s32 f16b4; } Obj;
    Obj *o = (Obj *)obj;
    if (o->f16b4 == 16) {
        o->f8[o->f14++] = (u8)o->f16b0;
        o->f8[o->f14++] = (u8)(o->f16b0 >> 8);
        o->f16b0 = 0U;
        o->f16b4 = 0;
    } else if (o->f16b4 >= 8) {
        o->f8[o->f14++] = (u8)o->f16b0;
        o->f16b0 >>= 8;
        o->f16b4 -= 8;
    }
#endif
}

void av1_s73rn_002cd9b8(u8 *obj) {
#if !defined(__mips__)
    s32 bits = AV1_RD_S32(obj, 0x16b4);
    u8 *buf = AV1_RD_PTR32(obj, 8);
    if (bits >= 9) {
        s32 pos = AV1_RD_S32(obj, 0x14);
        AV1_WR_U8(buf, pos, (u8)AV1_RD_U16(obj, 0x16b0));
        AV1_WR_S32(obj, 0x14, pos + 1);
        AV1_WR_U8(buf, pos + 1, (u8)(AV1_RD_U16(obj, 0x16b0) >> 8));
        AV1_WR_S32(obj, 0x14, pos + 2);
    } else if (bits > 0) {
        s32 pos = AV1_RD_S32(obj, 0x14);
        AV1_WR_U8(buf, pos, (u8)AV1_RD_U16(obj, 0x16b0));
        AV1_WR_S32(obj, 0x14, pos + 1);
    }
    AV1_WR_S32(obj, 0x16b4, 0);
    AV1_WR_U16(obj, 0x16b0, 0U);
#else
    typedef struct { u8 pad0[8]; u8 *f8; u32 f0c; u32 f10; s32 f14; u8 pad18[0x1698]; u16 f16b0; u16 p; s32 f16b4; } Obj;
    Obj *o = (Obj *)obj;
    if (o->f16b4 >= 9) {
        o->f8[o->f14++] = (u8)o->f16b0;
        o->f8[o->f14++] = (u8)(o->f16b0 >> 8);
    } else if (o->f16b4 > 0) {
        o->f8[o->f14++] = (u8)o->f16b0;
    }
    o->f16b0 = 0U;
    o->f16b4 = 0;
#endif
}

/* ==== Wave 4 Tiny Leaf Batch (<=96B) ==== */

extern u8 av1_s73rn_g_0042ad84[];
extern u8 av1_s73rn_g_00439c78[];
extern u8 av1_s73rn_g_0044111c[];
extern u8 av1_s73rn_g_0044129c[];
extern s32 av1_s73rn_c_002ad0c0_iv(void);
extern void av1_s73rn_c_002c48b0_v8(void *a0, void *a1, void *a2, void *a3, void *t0, u32 t1, void *t2, u32 t3);

void av1_s73rn_002848f8(u8 *obj, f32 d2) {
#if !defined(__mips__)
    f32 r = AV1_RD_F32(obj, 0x170);
    if (d2 < r * r) {
        AV1_WR_F32(obj, 0x8c, AV1_RD_F32(obj, 0x130) * AV1_RD_F32(obj, 0x134));
    }
#else
    typedef struct { u8 pad0[0x8c]; f32 f8c; u8 pad90[0xa0]; f32 f130; f32 f134; u8 pad138[0x38]; f32 f170; } Obj;
    Obj *o = (Obj *)obj;
    f32 r = o->f170;
    if (d2 < r * r) {
        o->f8c = o->f130 * o->f134;
    }
#endif
}

void av1_s73rn_0028d600(u16 a0, void *a1, void *a2) {
#if !defined(__mips__)
    av1_s73rn_c_0028bc20_i8(AV1_RD_PTR32(av1_s73rn_g_0044129c, 0), (u32)a0, a1, NULL, NULL, NULL, a2, NULL);
#else
    av1_s73rn_c_0028bc20_i8(*(void **)av1_s73rn_g_0044129c, (u32)a0, a1, NULL, NULL, NULL, a2, NULL);
#endif
}

void av1_s73rn_002979a0(u8 *obj, void *val) {
#if !defined(__mips__)
    s32 n = AV1_RD_S32(obj, 4);
    u8 *arr = AV1_RD_PTR32(obj, 0x0c);
    s32 i;
    for (i = 0; i < n; i++) {
        AV1_WR_PTR32(AV1_RD_PTR32(arr, i * 176 + 0x78), 0x40, val);
    }
#else
    typedef struct { u8 pad0[0x40]; void *f40; } Sub;
    typedef struct { u8 pad0[0x78]; Sub *f78; u8 pad7c[0x34]; } Entry;
    typedef struct { u32 f0; s32 f4; u32 f8; Entry *fc; } Obj;
    Obj *o = (Obj *)obj;
    s32 i;
    for (i = 0; i < o->f4; i++) {
        o->fc[i].f78->f40 = val;
    }
#endif
}

void av1_s73rn_00298cf8(u8 *node) {
#if !defined(__mips__)
    u8 *head = AV1_RD_PTR32(node, 0x0c);
    if (AV1_RD_PTR32(head, 4) == node) {
        AV1_WR_PTR32(head, 4, AV1_RD_PTR32(node, 8));
    } else {
        u8 *p = AV1_RD_PTR32(head, 8);
        while (p != NULL && AV1_RD_PTR32(p, 8) != node) {
            p = AV1_RD_PTR32(p, 8);
        }
        if (p != NULL) {
            AV1_WR_PTR32(p, 8, AV1_RD_PTR32(node, 8));
        }
    }
    AV1_WR_PTR32(node, 0x0c, NULL);
#else
    typedef struct Node { u32 f0; struct Node *f4; struct Node *f8; struct Node *fc; } Node;
    Node *n = (Node *)node;
    Node *head = n->fc;
    if (n == head->f4) {
        head->f4 = n->f8;
    } else {
        Node *p = head->f8;
        if (p != n) {
            do {
                p = p->f8;
            } while (p != n);
        }
        p->f8 = n->f8;
    }
    n->fc = NULL;
#endif
}

u8 *av1_s73rn_00299bb0(u8 *obj) {
#if !defined(__mips__)
    if (AV1_RD_U8(obj, 0) == 11U) {
        return AV1_OFF(obj, 0x94 + AV1_RD_S32(obj, 0x94));
    }
    return AV1_OFF(AV1_RD_PTR32(obj, 0x90), AV1_RD_S32(obj, 0x8c) * 8);
#else
    typedef struct { u8 f0; u8 pad1[0x8b]; s32 f8c; u8 *f90; u8 f94[1]; } Obj;
    Obj *o = (Obj *)obj;
    if (o->f0 == 11U) {
        return o->f94 + *(s32 *)o->f94;
    }
    return o->f90 + o->f8c * 8;
#endif
}

u32 av1_s73rn_00299cc0(u32 mask) {
    u32 best_len = 0U;
#if !defined(__mips__)
    (void)best_len;
#endif
    u32 cur_len = 0U;
    u32 best_start = 0U;
    u32 in_run = 0U;
    u32 i;
    for (i = 0U; i < 32U; i++) {
        if ((mask & 1U) == 0U) {
            if (in_run == 0U) {
                best_start = cur_len;
                in_run = 1U;
            }
            best_len++;
        } else {
            if (in_run != 0U) {
                cur_len = (u16)(cur_len + 1U);
                best_start = (u16)(i + 1U);
            }
        }
        mask >>= 1;
    }
    return best_start;
}

void av1_s73rn_002a0158(void) {
#if !defined(__mips__)
    u8 buf[12];
    av1_s73rn_c_00396cb8_vp(buf);
    av1_s73rn_002a0640();
#else
    typedef struct OPENTAK_PACKED { u64 f0; u32 f8; } P12;
    P12 tmp = *(P12 *)av1_s73rn_g_00439c78;
    av1_s73rn_c_00396cb8_vp(&tmp);
    av1_s73rn_002a0640();
#endif
}

void av1_s73rn_002a06a0(void) {
#if !defined(__mips__)
    u8 *g = av1_s73rn_g_00441338;
    AV1_WR_U64(g, 0x0c, AV1_RD_U64(g, 0));
    AV1_WR_U32(g, 0x14, AV1_RD_U32(g, 8));
#else
    typedef struct OPENTAK_PACKED { u64 f0; u32 f8; } P12;
    P12 *arr = (P12 *)av1_s73rn_g_00441338;
    arr[1] = arr[0];
#endif
}

void av1_s73rn_002a0cf8(void) {
#if !defined(__mips__)
    u8 *g = av1_s73rn_g_00441308;
    u8 *p = AV1_RD_PTR32(g, 0x14);
    AV1_WR_U8(g, 0x4d, 0U);
    while (p != NULL) {
        u32 f = AV1_RD_U32(p, 0x10);
        if ((f & 8U) != 0U && (f & 1U) != 0U) {
            AV1_WR_U8(g, 0x4d, 1U);
            return;
        }
        p = AV1_RD_PTR32(p, 0);
    }
#else
    typedef struct Node { struct Node *f0; u8 pad4[0x0c]; u32 f10; } Node;
    typedef struct { u8 pad0[0x14]; Node *f14; u8 pad18[0x35]; u8 f4d; } G;
    G *g = (G *)av1_s73rn_g_00441308;
    Node *p = g->f14;
    g->f4d = 0U;
    while (p != NULL) {
        u32 f = p->f10;
        if ((f & 8U) != 0U && (f & 1U) != 0U) {
            g->f4d = 1U;
            return;
        }
        p = p->f0;
    }
#endif
}

s32 av1_s73rn_002a2980(void *a0) {
#if !defined(__mips__)
    u8 *g = av1_s73rn_g_00440d10;
    s32 i;
    for (i = 0; i < 3; i++) {
        if (a0 == AV1_RD_PTR32(g, 0x114 + i * 4)) {
            return i;
        }
    }
    return 3;
#else
    typedef struct { u8 pad0[0x114]; void *arr[3]; } G;
    G *g = (G *)av1_s73rn_g_00440d10;
    s32 i = 0;
    if (a0 == g->arr[0]) { return 0; }
    for (i = 1; i < 3; i++) {
        if (a0 == g->arr[i]) { break; }
    }
    return i;
#endif
}

u32 av1_s73rn_002ad0b0(void) {
#if !defined(__mips__)
    return (u32)(AV1_RD_U8(av1_s73rn_g_0044111c, 0) >> 7);
#else
    typedef struct { u32 pad : 7; u32 bit : 1; } Bits;
    return ((Bits *)av1_s73rn_g_0044111c)->bit;
#endif
}

s32 av1_s73rn_002ad0e8(void) {
#if !defined(__mips__)
    if ((AV1_RD_U32(av1_s73rn_g_0044111c, 0) & 0x40U) == 0U) {
        return av1_s73rn_c_002ad0c0_iv() != 0;
    }
    return 0;
#else
    if ((*(u32 *)av1_s73rn_g_0044111c & 0x40U) == 0U) {
        return av1_s73rn_c_002ad0c0_iv() != 0;
    }
    return 0;
#endif
}

void av1_s73rn_002adc60(void) {
#if !defined(__mips__)
    u8 *g = av1_s73rn_g_00440f30;
    s32 i;
    AV1_WR_S32(g, 0x3c, 0);
    for (i = 0; i < 4; i++) {
        s32 cnt = AV1_RD_S32(g, 0x3c);
        AV1_WR_PTR32(g, 0x40 + i * 4, AV1_OFF(AV1_RD_PTR32(g, 0x38), cnt * 4));
        AV1_WR_S32(g, 0x3c, cnt + AV1_RD_S32(g, 0x50 + i * 4));
    }
#else
    typedef struct { u8 pad0[0x38]; u32 *f38; s32 f3c; u32 *ptrs[4]; s32 cnts[4]; } G;
    G *g = (G *)av1_s73rn_g_00440f30;
    s32 i;
    g->f3c = 0;
    for (i = 0; i < 4; i++) {
        g->ptrs[i] = g->f38 + g->f3c;
        g->f3c += g->cnts[i];
    }
#endif
}

void av1_s73rn_002b0450(void *a0, void *a1) {
#if !defined(__mips__)
    u8 *g = av1_s73rn_g_00441148;
    if (AV1_RD_U8(g, 0x24) != 0U) {
        u8 *p = AV1_RD_PTR32(g, 0x10);
        while (p != NULL) {
            if (AV1_RD_PTR32(p, 4) == a0) {
                AV1_WR_PTR32(p, 4, a1);
            }
            p = AV1_RD_PTR32(p, 0);
        }
    }
#else
    typedef struct Node { struct Node *f0; void *f4; } Node;
    typedef struct { u8 pad0[0x10]; Node *f10; u8 pad14[0x10]; u8 f24; } G;
    G *g = (G *)av1_s73rn_g_00441148;
    if (g->f24 != 0U) {
        Node *p = g->f10;
        while (p != NULL) {
            if (p->f4 == a0) {
                p->f4 = a1;
            }
            p = p->f0;
        }
    }
#endif
}

void av1_s73rn_002b25f0(void *a0) {
#if !defined(__mips__)
    u8 *g = av1_s73rn_g_00441408;
    s32 i;
    if (AV1_RD_PTR32(g, 0x28) == a0) {
        AV1_WR_PTR32(g, 0x28, NULL);
        AV1_WR_U32(g, 0x2c, 0U);
    }
    for (i = 19; i >= 0; i--) {
        if (AV1_RD_PTR32(g, 0xf4 + i * 4) == a0) {
            AV1_WR_PTR32(g, 0xf4 + i * 4, NULL);
        }
    }
#else
    typedef struct { u8 pad0[0x28]; void *f28; u32 f2c; u8 pad30[0xc4]; void *ff4[20]; } G;
    G *g = (G *)av1_s73rn_g_00441408;
    s32 i;
    if (a0 == g->f28) {
        g->f28 = NULL;
        g->f2c = 0U;
    }
    for (i = 0; i < 20; i++) {
        if (g->ff4[i] == a0) {
            g->ff4[i] = NULL;
        }
    }
#endif
}

s32 av1_s73rn_002b8bc0(void *a0) {
#if !defined(__mips__)
    u8 *head = AV1_RD_PTR32(av1_s73rn_g_0042ad84, 0);
    u8 *p = AV1_RD_PTR32(head, 0x14);
    while (p != NULL) {
        if (AV1_RD_PTR32(p, 0) == a0) {
            return 1;
        }
        p = AV1_RD_PTR32(p, 0x14);
    }
    return 0;
#else
    typedef struct Node { void *f0; u8 pad4[0x10]; struct Node *f14; } Node;
    Node *head = *(Node **)av1_s73rn_g_0042ad84;
    Node *p = NULL;
    while (1) {
        p = (p == NULL) ? head->f14 : p->f14;
        if (p == NULL) { break; }
        if (p->f0 == a0) { return 1; }
    }
    return 0;
#endif
}

s32 av1_s73rn_002be098(u8 *obj, s32 idx) {
#if !defined(__mips__)
    u8 *sub = AV1_RD_PTR32(obj, 0xf0 + idx * 4);
    s8 top = AV1_RD_S8(sub, 8);
    u8 *types = AV1_RD_PTR32(sub, 0x34);
    u8 *vals = AV1_RD_PTR32(sub, 0x30);
    u8 t = AV1_RD_U8(types, (s32)top);
    s32 res = (t == 2U) ? (s32)AV1_RD_F32(vals, (s32)top * 4) : AV1_RD_S32(vals, (s32)top * 4);
    AV1_WR_U8(sub, 8, (u8)(AV1_RD_U8(sub, 8) - 1U));
    return res;
#else
    typedef union { s32 i; f32 f; } Val;
    typedef struct { u8 pad0[8]; u8 f8; u8 pad9[0x27]; Val *f30; u8 *f34; } Sub;
    typedef struct { u8 pad0[0xf0]; Sub *f0[1]; } Obj;
    Sub *sub = ((Obj *)obj)->f0[idx];
    s8 top = (s8)sub->f8;
    Val *v = &sub->f30[top];
    s32 res;
    if (sub->f34[top] == 2U) {
        res = (s32)v->f;
    } else {
        res = v->i;
    }
    sub->f8--;
    return res;
#endif
}

f32 av1_s73rn_002be0f8(u8 *obj, s32 idx) {
#if !defined(__mips__)
    u8 *sub = AV1_RD_PTR32(obj, 0xf0 + idx * 4);
    s8 top = AV1_RD_S8(sub, 8);
    u8 *types = AV1_RD_PTR32(sub, 0x34);
    u8 *vals = AV1_RD_PTR32(sub, 0x30);
    u8 t = AV1_RD_U8(types, (s32)top);
    f32 res = (t == 1U) ? (f32)AV1_RD_S32(vals, (s32)top * 4) : AV1_RD_F32(vals, (s32)top * 4);
    AV1_WR_U8(sub, 8, (u8)(AV1_RD_U8(sub, 8) - 1U));
    return res;
#else
    typedef union { s32 i; f32 f; } Val;
    typedef struct { u8 pad0[8]; u8 f8; u8 pad9[0x27]; Val *f30; u8 *f34; } Sub;
    typedef struct { u8 pad0[0xf0]; Sub *f0[1]; } Obj;
    Sub *sub = ((Obj *)obj)->f0[idx];
    s8 top = (s8)sub->f8;
    Val *v = &sub->f30[top];
    f32 res;
    if (sub->f34[top] == 1U) {
        res = (f32)v->i;
    } else {
        res = v->f;
    }
    sub->f8--;
    return res;
#endif
}

void av1_s73rn_002c4638(u8 *a0, void *a1, void *a2, void *a3, u16 t0, void *t1, u16 t2) {
#if !defined(__mips__)
    av1_s73rn_c_002c48b0_v8(a0, AV1_RD_PTR32(a0, 0), a1, a2, a3, (u32)t0, t1, (u32)t2);
#else
    av1_s73rn_c_002c48b0_v8(a0, *(void **)a0, a1, a2, a3, (u32)t0, t1, (u32)t2);
#endif
}

/* ==== Wave 4 Main Batch (164..216B) ==== */

extern u8 av1_s73rn_g_0042a028[];
extern u8 av1_s73rn_g_004291a8[];
extern u8 av1_s73rn_g_0042a0c8[];
extern u8 av1_s73rn_g_00440c80[];
extern u8 av1_s73rn_g_0044117c[];
extern u8 av1_s73rn_g_004412a8[];
extern u8 av1_s73rn_g_004412d0[];
extern u8 av1_s73rn_g_00441308[];
extern u8 av1_s73rn_g_00441408[];
extern u8 av1_s73rn_ro_00411c60[];
extern u8 av1_s73rn_ro_00412058[];
extern u8 av1_s73rn_vt_0041ff90[];
extern const char av1_s73rn_str_00429678[];
extern const char av1_s73rn_str_00429680[];

extern void av1_s73rn_c_00217798_vpp(void *a0, void *a1);
extern void av1_s73rn_c_00217960_vpp(void *a0, void *a1);
extern void av1_s73rn_c_00217a18_vppp(void *a0, void *a1, void *a2);
extern void av1_s73rn_c_0021af68_vpi(void *p, s32 v);
extern void av1_s73rn_c_00257e10_vp(void *p);
extern void av1_s73rn_c_002873f0_vpp(void *a0, void *a1);
extern s32 av1_s73rn_c_00287410_ipp(void *a0, void *a1);
extern void av1_s73rn_c_0028b400_vv(void);
extern void av1_s73rn_c_0028b628_v8(void *a0, u32 a1, void *a2, u32 a3, s32 t0, s32 t1, s32 t2, s32 t3);
extern void av1_s73rn_c_0028b9a8_vp(void *p);
extern void av1_s73rn_c_0028b9d0_vp(void *p);
extern void av1_s73rn_c_00297df0_vpp(void *a0, void *a1);
extern void av1_s73rn_c_00298d60_ipp(void *a0, void *a1);
extern void av1_s73rn_c_00298f80_vp(void *p);
extern void av1_s73rn_c_00299be8_p5(void *a0, void *a1, void *a2, void *a3, void *t0);
extern void av1_s73rn_c_0029ff90_vp(void *p);
extern void av1_s73rn_c_002a05c0_vp(void *p);
extern void av1_s73rn_c_002a08b0_vv(void);
extern void av1_s73rn_c_002a0f28_vp(void *p);
extern void av1_s73rn_c_002a1420_vp(void *p);
extern s32 av1_s73rn_c_002a2768_ippp(void *a0, void *a1, void *a2);
extern s32 av1_s73rn_c_002a86f0_i9(void *a0, void *a1, void *a2, void *a3, void *t0, void *t1, void *t2, void *t3, u32 s0, s32 s1);
extern void av1_s73rn_c_002ae948_vpi(void *p, s32 v);
extern void av1_s73rn_c_002b7c70_vpi(void *p, s32 v);
extern void av1_s73rn_c_002c59d0_pppi(void *a0, const char *s, s32 n);
extern void *av1_s73rn_c_002c59d0_pppi_r(void *a0, const char *s, s32 n);
extern void av1_s73rn_c_002c5a80_vpp(void *a0, void *a1);
extern void av1_s73rn_c_002c5a90_vp(void *p);
extern void *av1_s73rn_c_0028bc20_p8(void *a0, u32 a1, void *a2, void *a3, void *t0, void *t1, void *t2, void *t3);
extern void *av1_s73rn_c_0028baa0_pv(void);
extern char *av1_s73rn_c_00381908_pppu(char *dst, const char *src, u32 n);
extern void av1_s73rn_c_002c5b28_vppp(void *a0, const char *a1, void *a2);
extern void *av1_s73rn_c_002c7188_ppp(void *a0, void *a1, void *a2);
extern void av1_s73rn_c_002cbf80_vpp(void *a0, void *a1);
extern void av1_s73rn_c_002cc270_vppi(void *a0, void *a1, s32 v);
extern void av1_s73rn_c_002cda38_vppi(void *a0, void *a1, void *a2, s32 v);
extern s32 av1_s73rn_c_00385298_ipp(const char *a, const char *b);
extern void av1_s73rn_c_0038b6e0_vi(s32 mode);

void av1_s73rn_0028b8c8(void *a0, void *a1);
void *av1_s73rn_0028bd78(u16 a0, const void *a1);
void *av1_s73rn_002c4e70(void *a0, u8 *a1, void *a2);
void *av1_s73rn_002c4fe0(void *a0, u8 *a1, void *a2);

void *av1_s73rn_00282368(u8 *out_ptr, const char *name) {
#if !defined(__mips__)
    void *ctx = AV1_RD_PTR32(av1_s73rn_g_0042a028, 0);
    u8 *p = (u8 *)av1_s73rn_c_002c59d0_pppi_r(ctx, name, 240);
    if (p == NULL) {
        p = (u8 *)av1_s73rn_c_0021d158_pi(276);
        av1_s73rn_c_002c5a90_vp(p);
        AV1_WR_PTR32(p, 0x18, av1_s73rn_vt_0041ff90);
        av1_s73rn_c_002c5b28_vppp(p, name, av1_s73rn_g_004291a8);
        av1_s73rn_c_002c5a80_vpp(ctx, p);
    }
    AV1_WR_PTR32(out_ptr, 0, AV1_OFF(p, 36));
    return out_ptr;
#else
    typedef struct { u8 pad0[0x18]; const void *vt; u8 pad1c[8]; u8 f24[1]; } Obj;
    void *ctx = *(void **)av1_s73rn_g_0042a028;
    Obj *p = (Obj *)av1_s73rn_c_002c59d0_pppi_r(ctx, name, 240);
    if (p == NULL) {
        p = (Obj *)av1_s73rn_c_0021d158_pi(276);
        av1_s73rn_c_002c5a90_vp(p);
        p->vt = av1_s73rn_vt_0041ff90;
        av1_s73rn_c_002c5b28_vppp(p, name, av1_s73rn_g_004291a8);
        av1_s73rn_c_002c5a80_vpp(ctx, p);
    }
    *(void **)out_ptr = p->f24;
    return out_ptr;
#endif
}

s32 av1_s73rn_00286b00(u8 *obj, s32 val, s32 mode) {
#if !defined(__mips__)
    av1_s73rn_c_00286ab0_vp(obj);
    if (mode == 1) {
        s32 nv = AV1_RD_S32(obj, 8) + val;
        if (AV1_RD_S32(obj, 8) < nv || nv < 0) { return 0; }
        AV1_WR_S32(obj, 0x0c, nv);
    } else if (mode < 2) {
        if (mode == 0) {
            s32 nv = AV1_RD_S32(obj, 0x0c) + val;
            if (AV1_RD_S32(obj, 8) < nv) { return 0; }
            AV1_WR_S32(obj, 0x0c, nv);
        } else {
            if (val < 0 || AV1_RD_S32(obj, 8) < val) { return 0; }
            AV1_WR_S32(obj, 0x0c, val);
        }
    } else {
        if (val < 0 || AV1_RD_S32(obj, 8) < val) { return 0; }
        AV1_WR_S32(obj, 0x0c, val);
    }
    if (AV1_RD_S32(obj, 0) == 0) {
        av1_s73rn_c_0021af68_vpi(AV1_RD_PTR32(obj, 0x10), AV1_RD_S32(obj, 0x0c));
    }
    return 1;
#else
    typedef struct { s32 f0; s32 f4; s32 f8; s32 f0c; void *f10; } Obj;
    Obj *o = (Obj *)obj;
    av1_s73rn_c_00286ab0_vp(o);
    if (mode == 1) {
        s32 nv = o->f8 + val;
        if (o->f8 < nv) { return 0; }
        if (nv < 0) { return 0; }
        o->f0c = nv;
    } else if (mode < 2 && mode == 0) {
        s32 nv = o->f0c + val;
        if (o->f8 < nv) { return 0; }
        o->f0c = nv;
    } else {
        if (val < 0 || o->f8 < val) { return 0; }
        o->f0c = val;
    }
    if (o->f0 == 0) {
        av1_s73rn_c_0021af68_vpi(o->f10, o->f0c);
    }
    return 1;
#endif
}

void *av1_s73rn_00286fa8(void *a0, void *a1, void *a2) {
#if !defined(__mips__)
    u8 *p;
    if (av1_s73rn_c_00287410_ipp(a0, a1) != 0) { return NULL; }
    if (a1 != NULL) {
        p = (u8 *)av1_s73rn_c_0021d158_pi(28);
        av1_s73rn_c_002866f8_pp(p);
        AV1_WR_PTR32(p, 0, a1);
        AV1_WR_PTR32(p, 8, a2);
        AV1_WR_U8(p, 4, 0U);
        AV1_WR_U32(p, 0x0c, 0U);
    } else {
        p = (u8 *)av1_s73rn_002867a0(a0, NULL, NULL);
    }
    if (p != NULL) {
        av1_s73rn_c_002873f0_vpp(p, a0);
        return p;
    }
    return NULL;
#else
    typedef struct { void *f0; u8 f4; u8 pad5[3]; void *f8; u32 f0c; } Item;
    Item *p;
    if (av1_s73rn_c_00287410_ipp(a0, a1) != 0) { return NULL; }
    if (a1 != NULL) {
        p = (Item *)av1_s73rn_c_002866f8_pp(av1_s73rn_c_0021d158_pi(28));
        p->f0 = a1;
        p->f8 = a2;
        p->f4 = 0U;
        p->f0c = 0U;
    } else {
        p = (Item *)av1_s73rn_002867a0(a0, NULL, NULL);
    }
    if (p != NULL) {
        av1_s73rn_c_002873f0_vpp(p, a0);
        return p;
    }
    return NULL;
#endif
}

char *av1_s73rn_00287708(char *dst, const char *dir, const char *name, const char *ext) {
    if (dir != NULL) {
        av1_s73rn_c_0038131c_ppp(dst, dir);
        if (dst[av1_s73rn_c_00381438_up(dst) - 1U] != '\\') {
            av1_s73rn_c_00380ef8_ppp(dst, av1_s73rn_str_00429678);
        }
    } else {
        dst[0] = '\0';
    }
    av1_s73rn_c_00380ef8_ppp(dst, name);
    if (ext != NULL) {
        if (av1_s73rn_00287628(dst) != 0) {
            av1_s73rn_002876a8(dst);
        }
        if (ext[0] != '.') {
            av1_s73rn_c_00380ef8_ppp(dst, av1_s73rn_str_00429680);
        }
        av1_s73rn_c_00380ef8_ppp(dst, ext);
    }
    return dst;
}

void *av1_s73rn_0028b748(void *a0, u16 a1) {
#if !defined(__mips__)
    u8 *g = av1_s73rn_g_0044117c;
    u8 *p = AV1_RD_PTR32(g, 0x0c);
    while (p != NULL && AV1_RD_PTR32(p, 4) != a0) {
        p = AV1_RD_PTR32(p, 0);
    }
    if (p != NULL) { return p; }
    p = (u8 *)av1_s73rn_c_0021f320_pp(g);
    if (p == NULL) {
        av1_s73rn_c_0028b400_vv();
        return NULL;
    }
    av1_s73rn_c_0021f390_vpp(AV1_OFF(g, 0x0c), p);
    AV1_WR_PTR32(p, 4, a0);
    AV1_WR_U16(p, 8, a1);
    AV1_WR_U16(p, 0x0a, 0U);
    av1_s73rn_c_0021f030_vpi(AV1_OFF(p, 0x0c), 0);
    return p;
#else
    typedef struct Node { struct Node *f0; void *f4; u16 f8; u16 fa; u8 fc[0x0c]; } Node;
    typedef struct { u8 f0[0x0c]; Node *fc; } G;
    G *g = (G *)av1_s73rn_g_0044117c;
    Node *p = g->fc;
    while (p != NULL && p->f4 != a0) {
        p = p->f0;
    }
    if (p != NULL) { return p; }
    p = (Node *)av1_s73rn_c_0021f320_pp(g);
    if (p == NULL) {
        av1_s73rn_c_0028b400_vv();
        return NULL;
    }
    av1_s73rn_c_0021f390_vpp(g->f0 + 0x0c, p);
    p->f4 = a0;
    p->f8 = a1;
    p->fa = 0U;
    av1_s73rn_c_0021f030_vpi(p->fc, 0);
    return p;
#endif
}

void av1_s73rn_0028b818(void *a0) {
#if !defined(__mips__)
    u8 *g = av1_s73rn_g_0044117c;
    u8 *p = AV1_RD_PTR32(g, 0x0c);
    while (p != NULL && AV1_RD_PTR32(p, 4) != a0) {
        p = AV1_RD_PTR32(p, 0);
    }
    if (p != NULL) {
        u8 *sub = AV1_RD_PTR32(p, 0x0c);
        while (sub != NULL) {
            av1_s73rn_0028b8c8(a0, AV1_RD_PTR32(sub, 4));
            sub = AV1_RD_PTR32(p, 0x0c);
        }
        av1_s73rn_c_0028b9a8_vp(p);
        av1_s73rn_c_0021f1c8_vpp(AV1_OFF(g, 0x0c), p);
        av1_s73rn_c_0021f390_vpp(g, p);
    }
#else
    typedef struct Sub { struct Sub *f0; void *f4; } Sub;
    typedef struct Node { struct Node *f0; void *f4; u32 f8; Sub *fc; } Node;
    typedef struct { u8 f0[0x0c]; Node *fc; } G;
    G *g = (G *)av1_s73rn_g_0044117c;
    Node *p = g->fc;
    while (p != NULL && p->f4 != a0) {
        p = p->f0;
    }
    if (p != NULL) {
        while (p->fc != NULL) {
            av1_s73rn_0028b8c8(a0, p->fc->f4);
        }
        av1_s73rn_c_0028b9a8_vp(p);
        av1_s73rn_c_0021f1c8_vpp(&g->fc, p);
        av1_s73rn_c_0021f390_vpp(g, p);
    }
#endif
}

void av1_s73rn_0028b8c8(void *a0, void *a1) {
#if !defined(__mips__)
    u8 *g = av1_s73rn_g_0044117c;
    u8 *p = AV1_RD_PTR32(g, 0x0c);
    while (p != NULL && AV1_RD_PTR32(p, 4) != a0) {
        p = AV1_RD_PTR32(p, 0);
    }
    if (p != NULL) {
        u8 *sub = AV1_RD_PTR32(p, 0x0c);
        while (sub != NULL && AV1_RD_PTR32(sub, 4) != a1) {
            sub = AV1_RD_PTR32(sub, 0);
        }
        if (sub != NULL) {
            if ((AV1_RD_U16(sub, 0x0a) & 1U) != 0U) {
                av1_s73rn_c_0021d098_vp(AV1_RD_PTR32(sub, 4));
            }
            av1_s73rn_c_0028b9d0_vp(sub);
            av1_s73rn_c_0021f1c8_vpp(AV1_OFF(p, 0x0c), sub);
            av1_s73rn_c_0021f390_vpp(AV1_OFF(g, 0x20), sub);
        }
    }
#else
    typedef struct Sub { struct Sub *f0; void *f4; u16 f8; u16 fa; } Sub;
    typedef struct Node { struct Node *f0; void *f4; u32 f8; Sub *fc; } Node;
    typedef struct { u8 f0[0x0c]; Node *fc; u8 pad10[0x10]; u8 f20[0x0c]; } G;
    G *g = (G *)av1_s73rn_g_0044117c;
    Node *p = g->fc;
    while (p != NULL && p->f4 != a0) {
        p = p->f0;
    }
    if (p != NULL) {
        Sub *sub = p->fc;
        while (sub != NULL && sub->f4 != a1) {
            sub = sub->f0;
        }
        if (sub != NULL) {
            if ((sub->fa & 1U) != 0U) {
                av1_s73rn_c_0021d098_vp(sub->f4);
            }
            av1_s73rn_c_0028b9d0_vp(sub);
            av1_s73rn_c_0021f1c8_vpp(&p->fc, sub);
            av1_s73rn_c_0021f390_vpp(g->f20, sub);
        }
    }
#endif
}

s32 av1_s73rn_0028bcc8(void *a0, u16 a1, const char *s) {
    if (av1_s73rn_0028bd78(a1, s) == NULL) {
        char *buf = (char *)av1_s73rn_c_0021ca78_puii(av1_s73rn_c_00381438_up(s) + 1U, 16, 0);
        av1_s73rn_c_0038131c_ppp(buf, s);
        av1_s73rn_c_0028b628_v8(a0, (u32)a1, buf, 0xfffdU, 1, 0, (s32)(av1_s73rn_c_00381438_up(s) + 1U), 0);
    }
    return 1;
}

void *av1_s73rn_0028bd78(u16 a0, const void *a1) {
    void *p = av1_s73rn_c_0028ba78_pi((s32)a0);
    while (p != NULL) {
        void *next = av1_s73rn_c_0028bc20_p8(p, 0xfffdU, NULL, NULL, NULL, NULL, NULL, NULL);
        while (next != NULL) {
            if (av1_s73rn_c_0028be20_ipp((void *)(const char *)a1, next) == 0) {
                return p;
            }
            next = AV1_S73_I2VP((s32)av1_s73rn_c_0028bca0_iv());
        }
        p = av1_s73rn_c_0028baa0_pv();
    }
    return NULL;
}

s32 av1_s73rn_0028c420(const char *a0, const char *a1) {
    char buf[256];
    u32 len0;
    u32 len1;
    av1_s73rn_c_00381908_pppu(buf, a0, 256U);
    {
        s32 i = 0;
        while (buf[i] != '\0' && i < 256) {
            if (buf[i] == '/') {
                buf[i] = '\\';
            }
            i++;
        }
    }
    len0 = av1_s73rn_c_00381438_up(buf);
    len1 = (a1[255] != '\0') ? 256U : av1_s73rn_c_00381438_up(a1);
    if (len1 < len0) { return 0; }
    return av1_s73rn_c_00385390_ippu(buf, a1 + (len1 - len0), len0) == 0;
}

void av1_s73rn_0028dd98(s32 delta) {
#if !defined(__mips__)
    u8 *g = av1_s73rn_g_00441200;
    u32 flags = AV1_RD_U32(g, 0);
    if ((flags & 2U) != 0U) {
        u8 *p18 = AV1_RD_PTR32(g, 0x18);
        s32 rem = AV1_RD_S32(g, 0x1c) - delta;
        av1_s73rn_c_00380c84_pppu(p18, AV1_OFF(p18, delta), (u32)rem);
        av1_s73rn_c_0038b6e0_vi(0);
        if ((AV1_RD_U32(g, 0) & 8U) != 0U) {
            s32 n = (AV1_RD_S32(g, 0x1c) - delta) + (s32)(p18 - AV1_RD_PTR32(g, 0x14));
            if (n != 0) {
                av1_s73rn_c_0021ccd8_vpu(AV1_RD_PTR32(g, 0x14), (u32)n);
            }
        }
    } else {
        AV1_WR_PTR32(g, 0x18, AV1_OFF(AV1_RD_PTR32(g, 0x18), delta));
    }
    AV1_WR_S32(g, 0x1c, AV1_RD_S32(g, 0x1c) - delta);
#else
    typedef struct { u32 f0; u8 pad4[0x10]; u8 *f14; u8 *f18; s32 f1c; } G;
    G *g = (G *)av1_s73rn_g_00441200;
    if ((g->f0 & 2U) != 0U) {
        av1_s73rn_c_00380c84_pppu(g->f18, g->f18 + delta, (u32)(g->f1c - delta));
        av1_s73rn_c_0038b6e0_vi(0);
        if ((g->f0 & 8U) != 0U) {
            s32 n = (g->f18 - g->f14) + (g->f1c - delta);
            if (n != 0) {
                av1_s73rn_c_0021ccd8_vpu(g->f14, (u32)n);
            }
        }
    } else {
        g->f18 += delta;
    }
    g->f1c -= delta;
#endif
}

void *av1_s73rn_0028e218(u8 *target) {
#if !defined(__mips__)
    u8 *p = (u8 *)av1_s73rn_c_0028d5c0_i4(0x60, av1_s73rn_str_00429a40, AV1_RD_PTR32(av1_s73rn_g_00444360, 0), 0);
    if (p != NULL) {
        u16 n = (u16)(((u16)AV1_RD_U8(p, 1) << 8) | (u16)AV1_RD_U8(p, 0));
        u32 i;
        for (i = 0U; i < (u32)n; i++) {
            if (av1_s73rn_0028e020(p, i) == target) {
                return AV1_RD_PTR32(target, 0x9c);
            }
        }
    }
    return NULL;
#else
    typedef struct OPENTAK_PACKED { u16 n; } Hdr;
    u8 *p = (u8 *)av1_s73rn_c_0028d5c0_i4(0x60, av1_s73rn_str_00429a40, *(void **)av1_s73rn_g_00444360, 0);
    if (p != NULL) {
        u32 i;
        for (i = 0U; i < ((Hdr *)p)->n; i++) {
            if (target == av1_s73rn_0028e020(p, i)) {
                return *(void **)(target + 0x9c);
            }
        }
    }
    return NULL;
#endif
}

void av1_s73rn_00297cf0(u8 *obj, s32 n, void *a2) {
#if !defined(__mips__)
    u8 *arr = AV1_RD_PTR32(obj, 8);
    s32 i;
    if (arr != NULL) {
        av1_s73rn_c_0021d348_vp(arr);
    }
    if (n <= 0) {
        AV1_WR_S32(obj, 4, 0);
        AV1_WR_PTR32(obj, 8, NULL);
    }
    AV1_WR_S32(obj, 4, n);
    arr = (u8 *)av1_s73rn_c_0021d208_pu((u32)(n * 4));
    AV1_WR_PTR32(obj, 8, arr);
    for (i = 0; i < AV1_RD_S32(obj, 4); i++) {
        AV1_WR_U32(arr, i * 4, 0U);
    }
    av1_s73rn_c_00297df0_vpp(obj, a2);
#else
    typedef struct { u32 f0; s32 f4; u32 *f8; } Obj;
    Obj *o = (Obj *)obj;
    s32 i;
    if (o->f8 != NULL) {
        av1_s73rn_c_0021d348_vp(o->f8);
    }
    if (n <= 0) {
        o->f4 = 0;
        o->f8 = NULL;
    }
    o->f4 = n;
    o->f8 = (u32 *)av1_s73rn_c_0021d208_pu((u32)(n * 4));
    for (i = 0; i < o->f4; i++) {
        o->f8[i] = 0U;
    }
    av1_s73rn_c_00297df0_vpp(o, a2);
#endif
}

void av1_s73rn_0029b158(u8 *node, u8 *arr) {
#if !defined(__mips__)
    u8 *d8 = AV1_RD_PTR32(node, 0xd8);
    u8 idx = AV1_RD_U8(d8, 0xc8);
    if (idx < 32U) {
        u8 *cur = AV1_RD_PTR32(arr, (s32)idx * 8 + 4);
        if (cur == NULL) {
            AV1_WR_PTR32(arr, (s32)idx * 8 + 4, node);
        } else {
            while (AV1_RD_PTR32(cur, 0xc4) != NULL) {
                cur = AV1_RD_PTR32(cur, 0xc4);
            }
            AV1_WR_PTR32(cur, 0xc4, node);
        }
    }
    if (AV1_RD_PTR32(node, 0xc8) != NULL) {
        av1_s73rn_0029b158(AV1_RD_PTR32(node, 0xc8), arr);
    }
    if (AV1_RD_PTR32(node, 0xcc) != NULL) {
        av1_s73rn_0029b158(AV1_RD_PTR32(node, 0xcc), arr);
    }
#else
    typedef struct { u8 pad0[0xc8]; u8 fc8; } Sub;
    typedef struct Node { u8 pad0[0xc4]; struct Node *fc4; struct Node *fc8; struct Node *fcc; u8 pad_d0[8]; Sub *fd8; } Node;
    typedef struct { u32 f0; Node *head; } Slot;
    Node *n = (Node *)node;
    Slot *slots = (Slot *)arr;
    Sub *d8 = n->fd8;
    if (d8->fc8 < 32U) {
        Slot *s = &slots[d8->fc8];
        if (s->head == NULL) {
            s->head = n;
        } else {
            Node *cur = s->head;
            while (cur->fc4 != NULL) {
                cur = cur->fc4;
            }
            cur->fc4 = n;
        }
    }
    if (n->fc8 != NULL) {
        av1_s73rn_0029b158((u8 *)n->fc8, arr);
    }
    if (n->fcc != NULL) {
        av1_s73rn_0029b158((u8 *)n->fcc, arr);
    }
#endif
}

s32 av1_s73rn_0029b458(s32 n) {
#if !defined(__mips__)
    u8 *g = av1_s73rn_g_00440c80;
    av1_s73rn_c_00380e38_vpui(g, 0U, 80U);
    if (n != 0) {
        s32 i;
        AV1_WR_S32(g, 0x20, n);
        AV1_WR_PTR32(g, 0x18, av1_s73rn_c_0021ca78_puii((u32)(n * 80), 16, 0));
        av1_s73rn_c_0021f030_vpi(g, 4);
        av1_s73rn_c_0021f078_vppii(g, AV1_RD_PTR32(g, 0x18), AV1_RD_S32(g, 0x20), 80);
        av1_s73rn_c_0021f030_vpi(AV1_OFF(g, 0x0c), 4);
        for (i = 0; i < AV1_RD_S32(g, 0x20); i++) {
            u8 *e = AV1_OFF(AV1_RD_PTR32(g, 0x18), i * 80);
            AV1_WR_U32(e, 0, 0U);
            AV1_WR_U16(e, 0x44, 0U);
        }
    }
    return 1;
#else
    typedef struct { u32 f0; u8 pad4[0x40]; u16 f44; u8 pad46[80 - 0x46]; } Item80;
    typedef struct { u8 f0[0x0c]; u8 f0c[0x0c]; Item80 *f18; u32 f1c; s32 f20; } G;
    G *g = (G *)av1_s73rn_g_00440c80;
    av1_s73rn_c_00380e38_vpui(g, 0U, 80U);
    if (n != 0) {
        s32 i;
        g->f20 = n;
        g->f18 = (Item80 *)av1_s73rn_c_0021ca78_puii((u32)(n * 80), 16, 0);
        av1_s73rn_c_0021f030_vpi(g->f0, 4);
        av1_s73rn_c_0021f078_vppii(g->f0, g->f18, g->f20, 80);
        av1_s73rn_c_0021f030_vpi(g->f0c, 4);
        for (i = 0; i < g->f20; i++) {
            g->f18[i].f0 = 0U;
            g->f18[i].f44 = 0U;
        }
    }
    return 1;
#endif
}

void av1_s73rn_0029cf48(u8 *obj) {
#if !defined(__mips__)
    u32 kind = AV1_RD_U16(obj, 0x44) & 7U;
    u8 *g = av1_s73rn_g_00440c80;
    if (kind == 2U) {
        av1_s73rn_002aa0b8(AV1_RD_U32(obj, 0x48));
        AV1_WR_PTR32(obj, 0x48, NULL);
    } else if (kind < 3U) {
        if (kind == 1U) {
            av1_s73rn_c_002ae948_vpi(AV1_OFF(AV1_RD_PTR32(obj, 0x48), 16), 0);
            av1_s73rn_c_002a1420_vp(AV1_RD_PTR32(obj, 0x48));
            AV1_WR_PTR32(obj, 0x48, NULL);
        }
    } else if (kind == 4U) {
        av1_s73rn_c_0029ff90_vp(AV1_RD_PTR32(obj, 0x48));
        AV1_WR_PTR32(obj, 0x48, NULL);
    }
    AV1_WR_U32(obj, 0, 0U);
    AV1_WR_U16(obj, 0x44, 0U);
    av1_s73rn_c_0021f1c8_vpp(AV1_OFF(g, 0x0c), obj);
    av1_s73rn_c_0021f390_vpp(g, obj);
#else
    typedef struct { u32 f0; u8 pad4[0x40]; u16 f44; u16 p; u8 *f48; } Obj;
    Obj *o = (Obj *)obj;
    u32 kind = o->f44 & 7U;
    u8 *g = av1_s73rn_g_00440c80;
    if (kind == 2U) {
        av1_s73rn_002aa0b8((u32)o->f48);
        o->f48 = NULL;
    } else if (kind < 3U && kind == 1U) {
        av1_s73rn_c_002ae948_vpi(o->f48 + 16, 0);
        av1_s73rn_c_002a1420_vp(o->f48);
        o->f48 = NULL;
    } else if (kind == 4U) {
        av1_s73rn_c_0029ff90_vp(o->f48);
        o->f48 = NULL;
    }
    o->f0 = 0U;
    o->f44 = 0U;
    av1_s73rn_c_0021f1c8_vpp(g + 0x0c, o);
    av1_s73rn_c_0021f390_vpp(g, o);
#endif
}

s32 av1_s73rn_0029d140(s32 n) {
#if !defined(__mips__)
    u8 *g = av1_s73rn_g_004412a8;
    av1_s73rn_c_00380e38_vpui(g, 0U, 36U);
    if (n != 0) {
        s32 i;
        AV1_WR_PTR32(g, 0x18, av1_s73rn_c_0021ca78_puii((u32)(n * 44), 16, 0));
        av1_s73rn_c_0021f030_vpi(g, 40);
        av1_s73rn_c_0021f078_vppii(g, AV1_RD_PTR32(g, 0x18), n, 44);
        av1_s73rn_c_0021f030_vpi(AV1_OFF(g, 0x0c), 40);
        AV1_WR_PTR32(g, 0x1c, av1_s73rn_c_0021ca78_puii((u32)(n * 4), 16, 0));
        for (i = 0; i < n; i++) {
            u8 *e = AV1_OFF(AV1_RD_PTR32(g, 0x18), i * 44);
            AV1_WR_U8(e, 0, 8U);
            AV1_WR_U8(e, 1, 0U);
            AV1_WR_U16(e, 2, 0U);
        }
    }
    return 1;
#else
    typedef struct { u8 f0; u8 f1; u16 f2; u8 pad4[44 - 4]; } Item44;
    typedef struct { u8 f0[0x0c]; u8 f0c[0x0c]; Item44 *f18; void *f1c; } G;
    G *g = (G *)av1_s73rn_g_004412a8;
    av1_s73rn_c_00380e38_vpui(g, 0U, 36U);
    if (n != 0) {
        g->f18 = (Item44 *)av1_s73rn_c_0021ca78_puii((u32)(n * 44), 16, 0);
        av1_s73rn_c_0021f030_vpi(g->f0, 40);
        av1_s73rn_c_0021f078_vppii(g->f0, g->f18, n, 44);
        av1_s73rn_c_0021f030_vpi(g->f0c, 40);
        g->f1c = av1_s73rn_c_0021ca78_puii((u32)(n * 4), 16, 0);
        if (n > 0) {
            Item44 *p = g->f18;
            s32 rem = n;
            do {
                p->f0 = 8U;
                p->f1 = 0U;
                p->f2 = 0U;
                p++;
                rem--;
            } while (rem != 0);
        }
    }
    return 1;
#endif
}

void *av1_s73rn_0029d6a8(u16 a0) {
#if !defined(__mips__)
    u8 *g = av1_s73rn_g_004412d0;
    u8 *p = (u8 *)av1_s73rn_c_0021f320_pp(g);
    if (p == NULL) { return NULL; }
    AV1_WR_U16(p, 4, (u16)(((s32)(p - AV1_RD_PTR32(g, 0x18))) / 136));
    AV1_WR_U16(p, 6, AV1_RD_U16(g, 0x1c));
    AV1_WR_U16(g, 0x1c, (u16)(AV1_RD_U16(g, 0x1c) + 1U));
    if (AV1_RD_U32(p, 4) == 0U) {
        AV1_WR_U16(p, 6, AV1_RD_U16(g, 0x1c));
        AV1_WR_U16(g, 0x1c, (u16)(AV1_RD_U16(g, 0x1c) + 1U));
    }
    av1_s73rn_c_0021f390_vpp(AV1_OFF(g, 0x0c), p);
    AV1_WR_U16(p, 8, a0);
    AV1_WR_U16(p, 2, 0x200U);
    return p;
#else
    typedef struct { u16 f0; u16 f2; union { struct { u16 idx; u16 gen; } s; u32 full; } f4; u16 f8; u8 pad_a[136 - 0x0a]; } Item136;
    typedef struct { u8 f0[0x0c]; u8 f0c[0x0c]; Item136 *f18; u16 f1c; } G;
    G *g = (G *)av1_s73rn_g_004412d0;
    Item136 *p = (Item136 *)av1_s73rn_c_0021f320_pp(g);
    if (p == NULL) { return NULL; }
    p->f4.s.idx = (u16)(p - g->f18);
    p->f4.s.gen = g->f1c++;
    if (p->f4.full == 0U) {
        p->f4.s.gen = g->f1c++;
    }
    av1_s73rn_c_0021f390_vpp(g->f0c, p);
    p->f8 = a0;
    p->f2 = 0x200U;
    return p;
#endif
}

void av1_s73rn_002a0780(void) {
#if !defined(__mips__)
    u8 *g = av1_s73rn_g_00441308;
    u8 *p = AV1_RD_PTR32(g, 0x14);
    while (p != NULL) {
        u8 *cur = p;
        p = AV1_RD_PTR32(p, 0);
        if ((AV1_RD_U32(cur, 0x10) & 4U) != 0U) {
            av1_s73rn_c_002a05c0_vp(AV1_RD_PTR32(cur, 0x50));
        }
    }
    while (AV1_RD_PTR32(g, 0x20) != NULL) {
        u8 *q = AV1_RD_PTR32(g, 0x20);
        av1_s73rn_c_0021f1c8_vpp(AV1_OFF(g, 0x20), q);
        av1_s73rn_c_0021f390_vpp(AV1_OFF(g, 0x14), q);
        av1_s73rn_c_00257e10_vp(AV1_OFF(q, 0x10));
    }
    av1_s73rn_c_002a08b0_vv();
#else
    typedef struct Node { struct Node *f0; u8 pad4[0x0c]; u32 f10; u8 pad14[0x3c]; void *f50; } Node;
    typedef struct { u8 pad0[0x14]; Node *f14; u8 pad18[8]; Node *f20; } G;
    G *g = (G *)av1_s73rn_g_00441308;
    Node *p = g->f14;
    while (p != NULL) {
        Node *cur = p;
        p = p->f0;
        if ((cur->f10 & 4U) != 0U) {
            av1_s73rn_c_002a05c0_vp(cur->f50);
        }
    }
    while (g->f20 != NULL) {
        Node *q = g->f20;
        av1_s73rn_c_0021f1c8_vpp(&g->f20, q);
        av1_s73rn_c_0021f390_vpp(&g->f14, q);
        av1_s73rn_c_00257e10_vp((u8 *)q + 0x10);
    }
    av1_s73rn_c_002a08b0_vv();
#endif
}

void av1_s73rn_002a2cd0(u16 a0, void *a1) {
#if !defined(__mips__)
    u8 *g = av1_s73rn_g_00440d10;
    s32 idx = -1;
    u8 *p;
    if (a1 != NULL) {
        idx = av1_s73rn_002a2980(a1);
        if (idx == 3) { return; }
    }
    p = AV1_RD_PTR32(g, 0xcc);
    while (p != NULL) {
        u8 *cur = p;
        p = AV1_RD_PTR32(p, 0xc0);
        if (AV1_RD_U16(cur, 0xc4) == a0 && (a1 == NULL || AV1_RD_S32(cur, 8) == idx)) {
            av1_s73rn_002aa0b8(AV1_RD_U32(cur, 0));
        }
    }
#else
    typedef struct Node { u32 f0; u32 f4; s32 f8; u8 pad0c[0xb4]; struct Node *fc0; u16 fc4; } Node;
    typedef struct { u8 pad0[0xcc]; Node *fcc; } G;
    G *g = (G *)av1_s73rn_g_00440d10;
    s32 idx = -1;
    Node *p;
    if (a1 != NULL) {
        idx = av1_s73rn_002a2980(a1);
        if (idx == 3) { return; }
    }
    p = g->fcc;
    while (p != NULL) {
        Node *cur = p;
        p = p->fc0;
        if (cur->fc4 == a0 && (a1 == NULL || cur->f8 == idx)) {
            av1_s73rn_002aa0b8(cur->f0);
        }
    }
#endif
}

void *av1_s73rn_002a2d78(u16 a0) {
#if !defined(__mips__)
    u8 *g = av1_s73rn_g_00440d10;
    u8 *p = (u8 *)av1_s73rn_c_0021f320_pp(AV1_OFF(g, 0xc0));
    if (p == NULL) { return NULL; }
    AV1_WR_U32(p, 4, 0U);
    AV1_WR_U16(p, 0, (u16)(((s32)(p - AV1_RD_PTR32(g, 0xbc))) / 304));
    AV1_WR_U16(p, 2, AV1_RD_U16(g, 0xfc));
    AV1_WR_U16(g, 0xfc, (u16)(AV1_RD_U16(g, 0xfc) + 1U));
    if (AV1_RD_U32(p, 0) == 0U) {
        AV1_WR_U16(p, 2, AV1_RD_U16(g, 0xfc));
        AV1_WR_U16(g, 0xfc, (u16)(AV1_RD_U16(g, 0xfc) + 1U));
    }
    AV1_WR_U16(p, 0xc4, a0);
    av1_s73rn_c_0021f390_vpp(AV1_OFF(g, 0xcc), p);
    return p;
#else
    typedef struct {
        union { struct { u16 idx; u16 gen; } s; u32 full; } f0;
        u32 f4; u8 pad8[0xbc]; u16 fc4; u8 pad_c6[304 - 0xc6];
    } Item304;
    typedef struct { u8 pad0[0xbc]; Item304 *fbc; u8 fc0[0x0c]; u8 fcc[0x0c]; u8 padd8[0x24]; u16 ffc; } G;
    G *g = (G *)av1_s73rn_g_00440d10;
    Item304 *p = (Item304 *)av1_s73rn_c_0021f320_pp(g->fc0);
    if (p == NULL) { return NULL; }
    p->f4 = 0U;
    p->f0.s.idx = (u16)(p - g->fbc);
    p->f0.s.gen = g->ffc++;
    if (p->f0.full == 0U) {
        p->f0.s.gen = g->ffc++;
    }
    p->fc4 = a0;
    av1_s73rn_c_0021f390_vpp(g->fcc, p);
    return p;
#endif
}

s32 av1_s73rn_002a8638(void *a0, void *a1, void *a2, void *a3, void *t0, void *t1, void *t2, u16 t3, s32 s0_arg) {
    void *p0 = NULL;
    void *p1 = NULL;
    if (av1_s73rn_c_002a2768_ippp(a0, &p0, &p1) != 0) {
        return av1_s73rn_c_002a86f0_i9(p0, p1, a1, a2, a3, t0, t1, t2, (u32)t3, s0_arg);
    }
    return 0;
}

s32 av1_s73rn_002abc28(s32 n) {
#if !defined(__mips__)
    u8 *g = av1_s73rn_g_004413d8;
    u8 *p;
    av1_s73rn_c_00380e38_vpui(g, 0U, 44U);
    AV1_WR_S32(g, 0x20, n);
    AV1_WR_PTR32(g, 0, av1_s73rn_c_0021ca78_puii((u32)(n * 208), 16, 0));
    av1_s73rn_c_0021f030_vpi(AV1_OFF(g, 4), 0);
    av1_s73rn_c_0021f078_vppii(AV1_OFF(g, 4), AV1_RD_PTR32(g, 0), AV1_RD_S32(g, 0x20), 208);
    av1_s73rn_c_0021f030_vpi(AV1_OFF(g, 0x10), 0);
    p = AV1_RD_PTR32(g, 4);
    while (p != NULL) {
        AV1_WR_U32(p, 0xc8, 0U);
        p = AV1_RD_PTR32(p, 0);
    }
    AV1_WR_U8(g, 0x24, 1U);
    return 1;
#else
    typedef struct Node { struct Node *f0; u8 pad4[0xc4]; u32 fc8; } Node;
    typedef struct { void *f0; Node *f4; u8 pad8[8]; u8 f10[0x10]; s32 f20; u8 f24; } G;
    G *g = (G *)av1_s73rn_g_004413d8;
    Node *p;
    av1_s73rn_c_00380e38_vpui(av1_s73rn_g_004413d8, 0U, 44U);
    g->f20 = n;
    g->f0 = av1_s73rn_c_0021ca78_puii((u32)(n * 208), 16, 0);
    av1_s73rn_c_0021f030_vpi(&g->f4, 0);
    av1_s73rn_c_0021f078_vppii(&g->f4, g->f0, g->f20, 208);
    av1_s73rn_c_0021f030_vpi(g->f10, 0);
    p = g->f4;
    while (p != NULL) {
        p->fc8 = 0U;
        p = p->f0;
    }
    g->f24 = 1U;
    return 1;
#endif
}

void av1_s73rn_002adeb8(const s32 *arr) {
#if !defined(__mips__)
    u8 *g = av1_s73rn_g_00440f30;
    s32 changed = 0;
    s32 sum = 0;
    s32 i;
    for (i = 0; i < 4; i++) {
        s32 cur = AV1_RD_S32(g, 0x50 + i * 4);
        if (cur < arr[i]) {
            cur = arr[i];
            AV1_WR_S32(g, 0x50 + i * 4, cur);
            changed = 1;
        }
        sum += cur;
    }
    if (changed != 0) {
        u8 *f38 = AV1_RD_PTR32(g, 0x38);
        if (f38 != NULL && f38 != AV1_RD_PTR32(g, 0x60)) {
            av1_s73rn_c_0021d098_vp(f38);
        }
        {
            u32 bytes = (u32)(sum * 4);
            void *buf = av1_s73rn_c_0021ca78_puii(bytes, 16, 0);
            AV1_WR_PTR32(g, 0x38, buf);
            av1_s73rn_c_00380e38_vpui(buf, 0U, bytes);
            av1_s73rn_002adc60();
        }
    }
#else
    typedef struct { u8 pad0[0x38]; void *f38; u8 pad3c[0x14]; s32 cnts[4]; void *f60; } G;
    G *g = (G *)av1_s73rn_g_00440f30;
    s32 changed = 0;
    s32 sum = 0;
    s32 i;
    for (i = 0; i < 4; i++) {
        if (g->cnts[i] < arr[i]) {
            g->cnts[i] = arr[i];
            changed = 1;
        }
        sum += g->cnts[i];
    }
    if (changed != 0) {
        if (g->f38 != NULL && g->f38 != g->f60) {
            av1_s73rn_c_0021d098_vp(g->f38);
        }
        sum *= 4;
        g->f38 = av1_s73rn_c_0021ca78_puii((u32)sum, 16, 0);
        av1_s73rn_c_00380e38_vpui(g->f38, 0U, (u32)sum);
        av1_s73rn_002adc60();
    }
#endif
}

s32 av1_s73rn_002ae318(void *a0, void *a1) {
#if !defined(__mips__)
    u8 *sub = (u8 *)av1_s73rn_c_002ae118_pp(a1);
    if (sub != NULL) {
        if (AV1_RD_PTR32(sub, 0x8d0) != NULL &&
            (av1_s73rn_c_00298d60_ipp(AV1_RD_PTR32(sub, 0x8d0), a0), 0)) {
            return 1;
        }
        {
            u8 *d4 = AV1_RD_PTR32(sub, 0x8d4);
            if (d4 != NULL) {
                u16 n = (u16)(((u16)AV1_RD_U8(d4, 1) << 8) | (u16)AV1_RD_U8(d4, 0));
                u32 i;
                for (i = 0U; i < (u32)n; i++) {
                    av1_s73rn_0028e020(d4, i);
                }
            }
        }
    }
    return 0;
#else
    typedef struct OPENTAK_PACKED { u16 n; } Hdr;
    typedef struct { u8 pad0[0x8d0]; void *f8d0; u8 *f8d4; } Sub;
    Sub *sub = (Sub *)av1_s73rn_c_002ae118_pp(a1);
    if (sub != NULL && sub->f8d0 != NULL) {
        if (av1_s73rn_c_00298d60_ipp(sub->f8d0, a0), 0) {
            return 1;
        }
    }
    return 0;
#endif
}

void *av1_s73rn_002aedc0(void) {
#if !defined(__mips__)
    u8 *g = av1_s73rn_g_00440f30;
    u8 *p = (u8 *)av1_s73rn_c_0021f320_pp(AV1_OFF(g, 4));
    if (p == NULL) { return NULL; }
    av1_s73rn_c_00380e38_vpui(p, 0U, 2416U);
    AV1_WR_U16(p, 4, (u16)(((s32)(p - AV1_RD_PTR32(g, 0))) / 2416));
    AV1_WR_U16(p, 6, AV1_RD_U16(g, 0x20));
    AV1_WR_U16(g, 0x20, (u16)(AV1_RD_U16(g, 0x20) + 1U));
    if (AV1_RD_U32(p, 4) == 0U) {
        AV1_WR_U16(p, 6, AV1_RD_U16(g, 0x20));
        AV1_WR_U16(g, 0x20, (u16)(AV1_RD_U16(g, 0x20) + 1U));
    }
    return p;
#else
    typedef struct { u32 f0; union { struct { u16 idx; u16 gen; } s; u32 full; } f4; u8 pad8[2416 - 8]; } Item2416;
    typedef struct { Item2416 *f0; u8 f4[0x1c]; u16 f20; } G;
    G *g = (G *)av1_s73rn_g_00440f30;
    Item2416 *p = (Item2416 *)av1_s73rn_c_0021f320_pp(g->f4);
    if (p == NULL) { return NULL; }
    av1_s73rn_c_00380e38_vpui(p, 0U, 2416U);
    p->f4.s.idx = (u16)(p - g->f0);
    p->f4.s.gen = g->f20++;
    if (p->f4.full == 0U) {
        p->f4.s.gen = g->f20++;
    }
    return p;
#endif
}

s32 av1_s73rn_002b0130(s32 n) {
#if !defined(__mips__)
    u8 *g = av1_s73rn_g_00441148;
    u8 *p;
    av1_s73rn_c_00380e38_vpui(g, 0U, 48U);
    AV1_WR_S32(g, 0x20, n);
    AV1_WR_PTR32(g, 0, av1_s73rn_c_0021ca78_puii((u32)(n * 176), 16, 0));
    av1_s73rn_c_0021f030_vpi(AV1_OFF(g, 4), 0);
    av1_s73rn_c_0021f078_vppii(AV1_OFF(g, 4), AV1_RD_PTR32(g, 0), AV1_RD_S32(g, 0x20), 176);
    av1_s73rn_c_0021f030_vpi(AV1_OFF(g, 0x10), 0);
    p = AV1_RD_PTR32(g, 4);
    while (p != NULL) {
        AV1_WR_U32(p, 0xa0, 0U);
        p = AV1_RD_PTR32(p, 0);
    }
    AV1_WR_U8(g, 0x24, 1U);
    return 1;
#else
    typedef struct Node { struct Node *f0; u8 pad4[0x9c]; u32 fa0; } Node;
    typedef struct { void *f0; Node *f4; u8 pad8[8]; u8 f10[0x10]; s32 f20; u8 f24; } G;
    G *g = (G *)av1_s73rn_g_00441148;
    Node *p;
    av1_s73rn_c_00380e38_vpui(av1_s73rn_g_00441148, 0U, 48U);
    g->f20 = n;
    g->f0 = av1_s73rn_c_0021ca78_puii((u32)(n * 176), 16, 0);
    av1_s73rn_c_0021f030_vpi(&g->f4, 0);
    av1_s73rn_c_0021f078_vppii(&g->f4, g->f0, g->f20, 176);
    av1_s73rn_c_0021f030_vpi(g->f10, 0);
    p = g->f4;
    while (p != NULL) {
        p->fa0 = 0U;
        p = p->f0;
    }
    g->f24 = 1U;
    return 1;
#endif
}

s32 av1_s73rn_002b2aa8(u32 id, u32 *out_flags, void **out1, void **out2, void **out3) {
#if !defined(__mips__)
    u8 *base = AV1_RD_PTR32(av1_s73rn_g_00441408, 4);
    u8 *e = AV1_OFF(base, (s32)((id & 0xffffU) * 176U));
    u32 f;
    if (AV1_RD_U32(e, 0x18) != id) { return 0; }
    f = AV1_RD_U32(e, 8);
    if (out_flags != NULL) { *out_flags = f; }
    if (out1 != NULL) {
        *out1 = ((f & 1U) != 0U) ? AV1_RD_PTR32(e, 0x70) : AV1_OFF(e, 0x30);
    }
    if (out2 != NULL) {
        *out2 = ((f & 2U) != 0U) ? AV1_RD_PTR32(e, 0x94) : AV1_OFF(e, 0x74);
    }
    if (out3 != NULL) {
        *out3 = ((f & 4U) != 0U) ? AV1_RD_PTR32(e, 0x98) : AV1_OFF(e, 0x98);
    }
    return 1;
#else
    typedef struct {
        u8 pad0[8]; u32 f8; u8 pad0c[0x0c]; u32 f18; u8 pad1c[0x14];
        u8 f30[0x40]; void *f70; u8 f74[0x20]; void *f94; void *f98; u8 pad9c[176 - 0x9c];
    } Item176;
    typedef struct { u32 f0; Item176 *f4; } G;
    Item176 *e = &((G *)av1_s73rn_g_00441408)->f4[(u16)id];
    if (e->f18 != id) { return 0; }
    if (out_flags != NULL) { *out_flags = e->f8; }
    if (out1 != NULL) {
        if ((e->f8 & 1U) != 0U) { *out1 = e->f70; } else { *out1 = e->f30; }
    }
    if (out2 != NULL) {
        if ((e->f8 & 2U) != 0U) { *out2 = e->f94; } else { *out2 = e->f74; }
    }
    if (out3 != NULL) {
        if ((e->f8 & 4U) != 0U) { *out3 = e->f98; } else { *out3 = &e->f98; }
    }
    return 1;
#endif
}

void av1_s73rn_002b2f60(void) {
#if !defined(__mips__)
    u8 *g = av1_s73rn_g_00441408;
    u8 *p = AV1_RD_PTR32(g, 0x18);
    while (p != NULL) {
        u8 *cur = p;
        p = AV1_RD_PTR32(p, 0);
        if ((AV1_RD_U32(cur, 8) & 0x40U) != 0U) {
            av1_s73rn_c_00217798_vpp(AV1_OFF(g, 0x18), cur);
            av1_s73rn_c_00217960_vpp(AV1_OFF(g, 0x18), cur);
        } else {
            u8 *prev = AV1_RD_PTR32(cur, 4);
            while (prev != NULL && (AV1_RD_U32(prev, 8) & 0x40U) == 0U &&
                   AV1_RD_U16(cur, 0x14) < AV1_RD_U16(prev, 0x14)) {
                av1_s73rn_c_00217a18_vppp(AV1_OFF(g, 0x18), prev, cur);
                prev = AV1_RD_PTR32(cur, 4);
            }
        }
    }
#else
    typedef struct Node { struct Node *f0; struct Node *f4; u32 f8; u8 pad0c[8]; u16 f14; } Node;
    typedef struct { u8 pad0[0x18]; Node *f18; } G;
    G *g = (G *)av1_s73rn_g_00441408;
    Node *p = g->f18;
    while (p != NULL) {
        Node *cur = p;
        p = p->f0;
        if ((cur->f8 & 0x40U) != 0U) {
            av1_s73rn_c_00217798_vpp(&g->f18, cur);
            av1_s73rn_c_00217960_vpp(&g->f18, cur);
        } else {
            Node *prev = cur->f4;
            while (prev != NULL && (prev->f8 & 0x40U) == 0U && cur->f14 < prev->f14) {
                av1_s73rn_c_00217a18_vppp(&g->f18, prev, cur);
                prev = cur->f4;
            }
        }
    }
#endif
}

void av1_s73rn_002b63e8(u8 *obj) {
#if !defined(__mips__)
    u32 f = AV1_RD_U32(obj, 8);
    if ((f & 0x10U) == 0U) {
        u8 *g = av1_s73rn_g_00441550;
        s32 n;
        s32 i;
        u8 *arr;
        AV1_WR_U32(obj, 8, f | 0x10U);
        {
            u32 seq = AV1_RD_U32(g, 0xa4);
            AV1_WR_U32(obj, 0x14, seq);
            AV1_WR_U32(g, 0xa4, seq + 1U);
        }
        n = AV1_RD_S32(obj, 0x40);
        arr = AV1_RD_PTR32(obj, 0x44);
        for (i = 0; i < n; i++) {
            u16 idx = AV1_RD_U16(arr, i * 4);
            u8 *e = AV1_OFF(AV1_RD_PTR32(g, 0x18), (s32)((u32)idx * 140U));
            if ((AV1_RD_U16(e, 8) & 4U) != 0U) {
                av1_s73rn_c_002b7c70_vpi(AV1_RD_PTR32(e, 0), 0);
            }
        }
    }
#else
    typedef struct { void *f0; u8 pad4[4]; u16 f8; u8 pada[140 - 0x0a]; } Item140;
    typedef struct { u8 pad0[0x18]; Item140 *f18; u8 pad1c[0x88]; u32 fa4; } G;
    typedef struct { u32 f0; u32 f4; u32 f8; u32 f0c; u32 f10; u32 f14; u8 pad18[0x28]; s32 f40; u32 *f44; } Obj;
    Obj *o = (Obj *)obj;
    if ((o->f8 & 0x10U) == 0U) {
        G *g = (G *)av1_s73rn_g_00441550;
        s32 i;
        o->f8 |= 0x10U;
        o->f14 = g->fa4++;
        for (i = 0; i < o->f40; i++) {
            Item140 *e = &g->f18[(u16)o->f44[i]];
            if ((e->f8 & 4U) != 0U) {
                av1_s73rn_c_002b7c70_vpi(e->f0, 0);
            }
        }
    }
#endif
}

#if defined(__mips__)
typedef struct { void *f0; u32 f4; u8 f8; u8 pad9[3]; u32 f0c; } Av1S73RnSub3BC0;
static __inline__ void av1_s73rn_init_sub16(Av1S73RnSub3BC0 *s) {
    s->f4 = 0U;
    s->f0 = NULL;
    s->f8 = 1U;
    s->f0c = 0U;
}
#endif

u8 *av1_s73rn_002c3bc0(u8 *obj) {
#if !defined(__mips__)
    s32 offs[7] = { 0x114, 0x124, 0x134, 0x144, 0x154, 0x174, 0x184 };
    s32 i;
    for (i = 0; i < 7; i++) {
        s32 o = offs[i];
        AV1_WR_PTR32(obj, o, NULL);
        AV1_WR_U32(obj, o + 4, 0U);
        AV1_WR_U8(obj, o + 8, 1U);
        AV1_WR_U32(obj, o + 12, 0U);
    }
    for (i = 0; i < 5; i++) { AV1_WR_U32(obj, i * 4, 0U); }
    AV1_WR_U32(obj, 0x168, 0U);
    AV1_WR_U32(obj, 0x16c, 0U);
    return obj;
#else
    typedef struct {
        u32 f0; u32 f4; u32 f8; u32 f0c; u32 f10; u8 pad14[0x100];
        Av1S73RnSub3BC0 f114; Av1S73RnSub3BC0 f124; Av1S73RnSub3BC0 f134;
        Av1S73RnSub3BC0 f144; Av1S73RnSub3BC0 f154;
        u32 f164; u32 f168; u32 f16c; u32 f170;
        Av1S73RnSub3BC0 f174; Av1S73RnSub3BC0 f184;
    } Obj;
    Obj *o = (Obj *)obj;
    av1_s73rn_init_sub16(&o->f114);
    av1_s73rn_init_sub16(&o->f124);
    av1_s73rn_init_sub16(&o->f134);
    av1_s73rn_init_sub16(&o->f144);
    av1_s73rn_init_sub16(&o->f154);
    av1_s73rn_init_sub16(&o->f174);
    av1_s73rn_init_sub16(&o->f184);
    o->f0 = 0U; o->f4 = 0U; o->f8 = 0U; o->f0c = 0U; o->f10 = 0U;
    o->f168 = 0U; o->f16c = 0U;
    return obj;
#endif
}

void *av1_s73rn_002c4db0(u8 *obj, void *a1, void *a2) {
#if !defined(__mips__)
    u8 *p = (u8 *)av1_s73rn_c_0028d5c0_i4(0x60, (const char *)a2, AV1_RD_PTR32(obj, 0x10), 0);
    if (p != NULL) {
        void *res = av1_s73rn_002c4e70(obj, p, a1);
        if (res != NULL) { return res; }
    }
    p = AV1_RD_PTR32(obj, 0x114);
    while (p != NULL) {
        u8 *sub = (u8 *)av1_s73rn_c_0028d5c0_i4(0x60, (const char *)a2, AV1_RD_PTR32(p, 0x110), 0);
        if (sub != NULL) {
            void *res = av1_s73rn_002c4e70(obj, sub, a1);
            if (res != NULL) { return res; }
        }
        p = AV1_RD_PTR32(p, 4);
    }
    return NULL;
#else
    typedef struct Node { u32 f0; struct Node *f4; u8 pad8[0x108]; void *f110; } Node;
    typedef struct { u8 pad0[0x10]; void *f10; u8 pad14[0x100]; Node *f114; } Obj;
    Obj *o = (Obj *)obj;
    u8 *p = (u8 *)av1_s73rn_c_0028d5c0_i4(0x60, (const char *)a2, o->f10, 0);
    Node *cur;
    if (p != NULL) {
        void *res = av1_s73rn_002c4e70(o, p, a1);
        if (res != NULL) { return res; }
    }
    cur = o->f114;
    while (cur != NULL) {
        p = (u8 *)av1_s73rn_c_0028d5c0_i4(0x60, (const char *)a2, cur->f110, 0);
        if (p != NULL) {
            void *res = av1_s73rn_002c4e70(o, p, a1);
            if (res != NULL) { return res; }
        }
        cur = cur->f4;
    }
    return NULL;
#endif
}

void *av1_s73rn_002c4e70(void *a0, u8 *a1, void *a2) {
#if !defined(__mips__)
    u16 n = (u16)(((u16)AV1_RD_U8(a1, 1) << 8) | (u16)AV1_RD_U8(a1, 0));
    u32 i;
    (void)a0;
    for (i = 0U; i < (u32)n; i++) {
        u8 *e = av1_s73rn_0028e020(a1, i);
        if (av1_s73rn_c_00385298_ipp((const char *)a2, (const char *)AV1_OFF(AV1_RD_PTR32(e, 0x94), 32)) == 0) {
            return e;
        }
    }
    return NULL;
#else
    typedef struct OPENTAK_PACKED { u16 n; } Hdr;
    typedef struct { u8 pad0[0x94]; const char *f94; } Entry;
    u32 i;
    (void)a0;
    for (i = 0U; i < ((Hdr *)a1)->n; i++) {
        Entry *e = (Entry *)av1_s73rn_0028e020(a1, i);
        if (av1_s73rn_c_00385298_ipp((const char *)a2, e->f94 + 32) == 0) {
            return e;
        }
    }
    return NULL;
#endif
}

void *av1_s73rn_002c4f20(u8 *obj, void *a1, void *a2) {
#if !defined(__mips__)
    u8 *p = (u8 *)av1_s73rn_c_0028d5c0_i4(0x201, (const char *)a2, AV1_RD_PTR32(obj, 0x10), 0);
    if (p != NULL) {
        void *res = av1_s73rn_002c4fe0(obj, p, a1);
        if (res != NULL) { return res; }
    }
    p = AV1_RD_PTR32(obj, 0x114);
    while (p != NULL) {
        u8 *sub = (u8 *)av1_s73rn_c_0028d5c0_i4(0x201, (const char *)a2, AV1_RD_PTR32(p, 0x110), 0);
        if (sub != NULL) {
            void *res = av1_s73rn_002c4fe0(obj, sub, a1);
            if (res != NULL) { return res; }
        }
        p = AV1_RD_PTR32(p, 4);
    }
    return NULL;
#else
    typedef struct Node { u32 f0; struct Node *f4; u8 pad8[0x108]; void *f110; } Node;
    typedef struct { u8 pad0[0x10]; void *f10; u8 pad14[0x100]; Node *f114; } Obj;
    Obj *o = (Obj *)obj;
    u8 *p = (u8 *)av1_s73rn_c_0028d5c0_i4(0x201, (const char *)a2, o->f10, 0);
    Node *cur;
    if (p != NULL) {
        void *res = av1_s73rn_002c4fe0(o, p, a1);
        if (res != NULL) { return res; }
    }
    cur = o->f114;
    while (cur != NULL) {
        p = (u8 *)av1_s73rn_c_0028d5c0_i4(0x201, (const char *)a2, cur->f110, 0);
        if (p != NULL) {
            void *res = av1_s73rn_002c4fe0(o, p, a1);
            if (res != NULL) { return res; }
        }
        cur = cur->f4;
    }
    return NULL;
#endif
}

void *av1_s73rn_002c4fe0(void *a0, u8 *a1, void *a2) {
#if !defined(__mips__)
    u16 n = (u16)(((u16)AV1_RD_U8(a1, 1) << 8) | (u16)AV1_RD_U8(a1, 0));
    u32 i;
    (void)a0;
    for (i = 0U; i < (u32)n; i++) {
        u8 *e = av1_s73rn_0028e020(a1, i);
        if (av1_s73rn_c_00385298_ipp((const char *)a2, (const char *)AV1_OFF(e, 12)) == 0) {
            return e;
        }
    }
    return NULL;
#else
    typedef struct OPENTAK_PACKED { u16 n; } Hdr;
    typedef struct { u8 pad0[12]; char f0c[1]; } Entry;
    u32 i;
    (void)a0;
    for (i = 0U; i < ((Hdr *)a1)->n; i++) {
        Entry *e = (Entry *)av1_s73rn_0028e020(a1, i);
        if (av1_s73rn_c_00385298_ipp((const char *)a2, e->f0c) == 0) {
            return e;
        }
    }
    return NULL;
#endif
}

u8 *av1_s73rn_002c7210(void *a0, void *a1, u8 *a2, void *a3) {
#if !defined(__mips__)
    u8 *p = (u8 *)av1_s73rn_c_002c7188_ppp((u8 *)a3 - 20, AV1_OFF(a2, 20), a1);
    av1_s73rn_c_00380e38_vpui(a2, 0U, 20U);
    AV1_WR_PTR32(a2, 4, a1);
    AV1_WR_U32(a2, 0, av1_s73rn_c_002878b0_upuu((const char *)a0, (u32)(uintptr_t)a1, 0U)); /* NOTE */
    AV1_WR_PTR32(a2, 8, p);
    AV1_WR_U32(a2, 0x0c, av1_s73rn_c_002878b0_upuu((const char *)a0, (u32)(uintptr_t)a1, 0U));
    AV1_WR_U32(a2, 0x10, av1_s73rn_c_002878b0_upuu((const char *)AV1_OFF(a2, 20), (u32)(uintptr_t)p, 0U));
    return AV1_OFF(p, 20);
#else
    typedef struct { u32 f0; void *f4; void *f8; u32 f0c; u32 f10; u8 f14[1]; } Node;
    Node *n = (Node *)a2;
    u8 *p = (u8 *)av1_s73rn_c_002c7188_ppp((u8 *)a3 - 20, n->f14, a1);
    av1_s73rn_c_00380e38_vpui(n, 0U, 20U);
    n->f0 = *(u32 *)av1_s73rn_g_0042a0c8;
    n->f4 = a1;
    n->f0c = av1_s73rn_c_002878b0_upuu((const char *)a0, (u32)a1, 0U);
    n->f8 = p;
    n->f10 = av1_s73rn_c_002878b0_upuu((const char *)n->f14, (u32)p, 0U);
    return p + 20;
#endif
}

void av1_s73rn_002c7d48(u8 *obj) {
#if !defined(__mips__)
    u8 *buf = AV1_RD_PTR32(obj, 0x3c);
    s32 n44 = AV1_RD_S32(obj, 0x44);
    AV1_WR_S32(obj, 0x34, AV1_RD_S32(obj, 0x24) * 2);
    AV1_WR_U16(buf, n44 * 2 - 2, 0U);
    av1_s73rn_c_00380e38_vpui(buf, 0U, (u32)((n44 - 1) * 2));
    {
        s32 idx = AV1_RD_S32(obj, 0x7c);
        u8 *ro = AV1_OFF(av1_s73rn_ro_00411c60, idx * 12);
        AV1_WR_S32(obj, 0x58, 2);
        AV1_WR_S32(obj, 0x40, 0);
        AV1_WR_S32(obj, 0x64, 0);
        AV1_WR_S32(obj, 0x54, 0);
        AV1_WR_S32(obj, 0x78, (s32)AV1_RD_U16(ro, 2));
        AV1_WR_S32(obj, 0x84, (s32)AV1_RD_U16(ro, 0));
        AV1_WR_S32(obj, 0x88, (s32)AV1_RD_U16(ro, 4));
        AV1_WR_S32(obj, 0x74, (s32)AV1_RD_U16(ro, 6));
        AV1_WR_S32(obj, 0x6c, 0);
        AV1_WR_S32(obj, 0x70, 2);
        AV1_WR_S32(obj, 0x60, 0);
    }
#else
    typedef struct { u16 f0; u16 f2; u16 f4; u16 f6; u32 f8; } Ro12;
    typedef struct {
        u8 pad0[0x24]; s32 f24; u8 pad28[0x0c]; s32 f34; u32 f38; u16 *f3c; s32 f40; s32 f44;
        u8 pad48[0x0c]; s32 f54; s32 f58; u32 f5c; s32 f60; s32 f64; u32 f68; s32 f6c; s32 f70; s32 f74; s32 f78; s32 f7c;
        u32 f80; s32 f84; s32 f88;
    } Obj;
    Obj *o = (Obj *)obj;
    const Ro12 *r;
    o->f34 = o->f24 * 2;
    o->f3c[o->f44 - 1] = 0U;
    av1_s73rn_c_00380e38_vpui(o->f3c, 0U, (u32)((o->f44 - 1) * 2));
    r = &((const Ro12 *)av1_s73rn_ro_00411c60)[o->f7c];
    o->f58 = 2;
    o->f40 = 0;
    o->f64 = 0;
    o->f54 = 0;
    o->f78 = (s32)r->f2;
    o->f84 = (s32)r->f0;
    o->f88 = (s32)r->f4;
    o->f74 = (s32)r->f6;
    o->f6c = 0;
    o->f70 = 2;
    o->f60 = 0;
#endif
}

s32 av1_s73rn_002cc980(u8 *obj) {
#if !defined(__mips__)
    s32 i = 18;
    av1_s73rn_c_002cc270_vppi(obj, AV1_OFF(obj, 0x8c), AV1_RD_S32(obj, 0xb14));
    av1_s73rn_c_002cc270_vppi(obj, AV1_OFF(obj, 0x980), AV1_RD_S32(obj, 0xb20));
    av1_s73rn_c_002cbf80_vpp(obj, AV1_OFF(obj, 0xb28));
    while (i >= 3) {
        u8 idx = AV1_RD_U8(av1_s73rn_ro_00412058, i);
        if (AV1_RD_U16(obj, 0xa76 + (s32)idx * 4) != 0U) {
            break;
        }
        i--;
    }
    AV1_WR_S32(obj, 0x16a0, AV1_RD_S32(obj, 0x16a0) + 14 + (i + 1) * 3);
    return i;
#else
    typedef struct { u16 a; u16 len; } Pair;
    typedef struct {
        u8 pad0[0x8c]; u8 f8c[0x8f4]; u8 f980[0xf4]; Pair fa74[19];
        u8 padac0[0x50]; u32 fb10; s32 fb14; u32 fb18; u32 fb1c; s32 fb20; u32 fb24; u8 fb28[0x10];
        u8 padb38[0xb68]; s32 f16a0;
    } Obj;
    Obj *o = (Obj *)obj;
    s32 i;
    av1_s73rn_c_002cc270_vppi(o, o->f8c, o->fb14);
    av1_s73rn_c_002cc270_vppi(o, o->f980, o->fb20);
    av1_s73rn_c_002cbf80_vpp(o, o->fb28);
    i = 18;
    if (o->fa74[av1_s73rn_ro_00412058[18]].len == 0U) {
        i = 17;
        while (i >= 3 && o->fa74[av1_s73rn_ro_00412058[i]].len == 0U) {
            i--;
        }
    }
    o->f16a0 += 14 + (i + 1) * 3;
    return i;
#endif
}

void av1_s73rn_002ccd50(u8 *obj, void *a1, void *a2, s32 bits) {
#if !defined(__mips__)
    s32 cur = AV1_RD_S32(obj, 0x16b4);
    u16 buf = AV1_RD_U16(obj, 0x16b0);
    if (cur > 13) {
        u16 nw = (u16)(buf | (u16)(bits << cur));
        u8 *dst = AV1_RD_PTR32(obj, 8);
        s32 pos = AV1_RD_S32(obj, 0x14);
        AV1_WR_U16(obj, 0x16b0, nw);
        AV1_WR_U8(dst, pos, (u8)nw);
        AV1_WR_S32(obj, 0x14, pos + 1);
        AV1_WR_U8(dst, pos + 1, (u8)(nw >> 8));
        AV1_WR_S32(obj, 0x14, pos + 2);
        cur = AV1_RD_S32(obj, 0x16b4);
        AV1_WR_S32(obj, 0x16b4, cur - 13);
        AV1_WR_U16(obj, 0x16b0, (u16)(((s32)(u16)bits) >> (16 - cur)));
    } else {
        AV1_WR_U16(obj, 0x16b0, (u16)(buf | (u16)(bits << cur)));
        AV1_WR_S32(obj, 0x16b4, cur + 3);
    }
    av1_s73rn_c_002cda38_vppi(obj, a1, a2, 1);
#else
    typedef struct { u8 pad0[8]; u8 *f8; u32 f0c; u32 f10; s32 f14; u8 pad18[0x1698]; u16 f16b0; u16 p; s32 f16b4; } Obj;
    Obj *o = (Obj *)obj;
    s32 cur = o->f16b4;
    if (cur > 13) {
        o->f16b0 |= (u16)(bits << cur);
        o->f8[o->f14++] = (u8)o->f16b0;
        o->f8[o->f14++] = (u8)(o->f16b0 >> 8);
        o->f16b4 -= 13;
        o->f16b0 = (u16)((s32)(u16)bits >> (16 - o->f16b4 - 13));
    } else {
        o->f16b0 |= (u16)(bits << cur);
        o->f16b4 = cur + 3;
    }
    av1_s73rn_c_002cda38_vppi(o, a1, a2, 1);
#endif
}

/* ==== Wave 4 Extra Clean Batch ==== */

extern u8 av1_s73rn_g_00429c00[];
extern void av1_s73rn_c_00254ec0_vpp(void *a0, void *a1);
extern void av1_s73rn_c_002a1108_vp(void *p);
extern s32 av1_s73rn_c_002a27e0_ippp(void *a0, void *a1, void *a2);
extern void *av1_s73rn_c_002a43f8_ppp(void *a0, void *a1);
extern s32 av1_s73rn_002c5220(u8 *a0, u8 *head_ptr, u32 val);

void av1_s73rn_002b1480(u8 *obj, s32 idx);

void *av1_s73rn_0028e2d0(void *target) {
#if !defined(__mips__)
    u8 *p = (u8 *)av1_s73rn_c_0028d5c0_i4(0x60, av1_s73rn_str_00429a40, AV1_RD_PTR32(av1_s73rn_g_00444360, 0), 0);
    if (p != NULL) {
        u16 n = (u16)(((u16)AV1_RD_U8(p, 1) << 8) | (u16)AV1_RD_U8(p, 0));
        u32 i;
        for (i = 0U; i < (u32)n; i++) {
            u8 *e = av1_s73rn_0028e020(p, i);
            if (AV1_RD_PTR32(e, 0x9c) == target) {
                return e;
            }
        }
    }
    return NULL;
#else
    typedef struct OPENTAK_PACKED { u16 n; } Hdr;
    typedef struct { u8 pad0[0x9c]; void *f9c; } Entry;
    u8 *p = (u8 *)av1_s73rn_c_0028d5c0_i4(0x60, av1_s73rn_str_00429a40, *(void **)av1_s73rn_g_00444360, 0);
    if (p != NULL) {
        u32 i;
        for (i = 0U; i < ((Hdr *)p)->n; i++) {
            Entry *e = (Entry *)av1_s73rn_0028e020(p, i);
            if (target == e->f9c) {
                return e;
            }
        }
    }
    return NULL;
#endif
}

void av1_s73rn_002b02f8(void) {
#if !defined(__mips__)
    u8 *g = av1_s73rn_g_00441148;
    u8 *p = AV1_RD_PTR32(g, 0x10);
    while (p != NULL) {
        s32 n = AV1_RD_S32(p, 0x18);
        s32 i;
        for (i = 0; i < n; i++) {
            av1_s73rn_002b1480(p, i);
        }
        p = AV1_RD_PTR32(p, 0);
    }
    if (AV1_RD_PTR32(g, 0) != NULL) {
        av1_s73rn_c_0021d098_vp(AV1_RD_PTR32(g, 0));
    }
    av1_s73rn_c_00380e38_vpui(g, 0U, 48U);
#else
    typedef struct Node { struct Node *f0; u8 pad4[0x14]; s32 f18; } Node;
    typedef struct { void *f0; u8 pad4[0x0c]; Node *f10; } G;
    Node *p = ((G *)av1_s73rn_g_00441148)->f10;
    while (p != NULL) {
        s32 i;
        for (i = 0; i < p->f18; i++) {
            av1_s73rn_002b1480((u8 *)p, i);
        }
        p = p->f0;
    }
    if (((G *)av1_s73rn_g_00441148)->f0 != NULL) {
        av1_s73rn_c_0021d098_vp(((G *)av1_s73rn_g_00441148)->f0);
    }
    av1_s73rn_c_00380e38_vpui(av1_s73rn_g_00441148, 0U, 48U);
#endif
}

void av1_s73rn_002b1480(u8 *obj, s32 idx) {
#if !defined(__mips__)
    u8 *p;
    p = AV1_RD_PTR32(obj, 0x90 + idx * 4);
    if (p != NULL) { av1_s73rn_c_00254ec0_vpp(NULL, p); AV1_WR_PTR32(obj, 0x90 + idx * 4, NULL); }
    p = AV1_RD_PTR32(obj, 0x1c + idx * 4);
    if (p != NULL) { av1_s73rn_c_002a1108_vp(p); AV1_WR_PTR32(obj, 0x1c + idx * 4, NULL); }
    p = AV1_RD_PTR32(obj, 0x70 + idx * 4);
    if (p != NULL) { av1_s73rn_c_002a0f28_vp(p); AV1_WR_PTR32(obj, 0x70 + idx * 4, NULL); }
    p = AV1_RD_PTR32(obj, 0x80 + idx * 4);
    if (p != NULL) { av1_s73rn_c_002a0f28_vp(p); AV1_WR_PTR32(obj, 0x80 + idx * 4, NULL); }
#else
    typedef struct {
        u8 pad0[0x1c]; void *f1c[4]; u8 pad2c[0x44];
        void *f70[4]; void *f80[4]; void *f90[4];
    } Obj;
    Obj *o = (Obj *)obj;
    if (o->f90[idx] != NULL) { av1_s73rn_c_00254ec0_vpp(NULL, o->f90[idx]); o->f90[idx] = NULL; }
    if (o->f1c[idx] != NULL) { av1_s73rn_c_002a1108_vp(o->f1c[idx]); o->f1c[idx] = NULL; }
    if (o->f70[idx] != NULL) { av1_s73rn_c_002a0f28_vp(o->f70[idx]); o->f70[idx] = NULL; }
    if (o->f80[idx] != NULL) { av1_s73rn_c_002a0f28_vp(o->f80[idx]); o->f80[idx] = NULL; }
#endif
}

void *av1_s73rn_002b43a0(void) {
#if !defined(__mips__)
    u8 *g = av1_s73rn_g_00441550;
    u8 *p;
    if (AV1_RD_PTR32(g, 0) == NULL) { return NULL; }
    p = (u8 *)av1_s73rn_c_0021f320_pp(g);
    AV1_WR_U16(p, 0, (u16)(((s32)(p - AV1_RD_PTR32(g, 0x18))) / 140));
    AV1_WR_U16(p, 2, AV1_RD_U16(g, 0x1c));
    AV1_WR_U16(g, 0x1c, (u16)(AV1_RD_U16(g, 0x1c) + 1U));
    if (AV1_RD_U32(p, 0) == 0U) {
        AV1_WR_U16(p, 2, AV1_RD_U16(g, 0x1c));
        AV1_WR_U16(g, 0x1c, (u16)(AV1_RD_U16(g, 0x1c) + 1U));
    }
    av1_s73rn_c_0021f390_vpp(AV1_OFF(g, 0x0c), p);
    AV1_WR_U16(p, 8, 0U);
    AV1_WR_U32(p, 0x48, 0U);
    AV1_WR_U32(p, 0x44, 0U);
    AV1_WR_U32(p, 0x10, 0U);
    AV1_WR_U32(p, 0x20, 0U);
    AV1_WR_U32(p, 0x24, 0U);
    AV1_WR_U32(p, 0x28, 0U);
    av1_s73rn_c_00289478_vp(AV1_OFF(p, 0x4c));
    return p;
#else
    typedef struct {
        union { struct { u16 idx; u16 gen; } s; u32 full; } f0;
        u32 f4; u16 f8; u16 fa; u32 fc; u32 f10; u8 pad14[0x0c];
        u32 f20; u32 f24; u32 f28; u8 pad2c[0x18];
        u32 f44; u32 f48; u8 f4c[140 - 0x4c];
    } Item140;
    typedef struct { Item140 *f0; u8 pad4[8]; u8 f0c[0x0c]; Item140 *f18; u16 f1c; } G;
    G *g = (G *)av1_s73rn_g_00441550;
    Item140 *p;
    if (g->f0 == NULL) { return NULL; }
    p = (Item140 *)av1_s73rn_c_0021f320_pp(g);
    p->f0.s.idx = (u16)(p - g->f18);
    p->f0.s.gen = g->f1c++;
    if (p->f0.full == 0U) {
        p->f0.s.gen = g->f1c++;
    }
    av1_s73rn_c_0021f390_vpp(g->f0c, p);
    p->f8 = 0U;
    p->f48 = 0U;
    p->f44 = 0U;
    p->f10 = 0U;
    p->f20 = 0U;
    p->f24 = 0U;
    p->f28 = 0U;
    av1_s73rn_c_00289478_vp(p->f4c);
    return p;
#endif
}

s32 av1_s73rn_002b4ea0(void *a0, void *a1) {
#if !defined(__mips__)
    void *p0 = NULL;
    void *p1 = NULL;
    if (av1_s73rn_c_002a27e0_ippp(a0, &p0, &p1) != 0) {
        void *res = av1_s73rn_c_002a43f8_ppp(p0, p1);
        u8 *g = av1_s73rn_g_00441550;
        s32 i;
        for (i = 0; i < 10; i++) {
            if (AV1_RD_PTR32(g, 0x2c + i * 4) == NULL) {
                AV1_WR_PTR32(g, 0x2c + i * 4, res);
                AV1_WR_PTR32(g, 0x54 + i * 4, a1);
                AV1_WR_U32(g, 0x7c + i * 4, 0U);
                return 1;
            }
        }
    }
    return 0;
#else
    typedef struct { u8 pad0[0x2c]; void *f2c[10]; void *f54[10]; u32 f7c[10]; } G;
    void *p0 = NULL;
    void *p1 = NULL;
    if (av1_s73rn_c_002a27e0_ippp(a0, &p0, &p1) != 0) {
        void *res = av1_s73rn_c_002a43f8_ppp(p0, p1);
        G *g = (G *)av1_s73rn_g_00441550;
        s32 i;
        for (i = 0; i < 10; i++) {
            if (g->f2c[i] == NULL) {
                g->f2c[i] = res;
                g->f54[i] = a1;
                g->f7c[i] = 0U;
                return 1;
            }
        }
    }
    return 0;
#endif
}

void av1_s73rn_002c5170(u8 *obj, u8 *src) {
#if !defined(__mips__)
    u32 val = AV1_RD_U32(src, 0x8c);
    if (val != AV1_RD_U32(av1_s73rn_g_00429c00, 0)) {
        u8 *list = AV1_OFF(obj, 0x124);
        if (av1_s73rn_002c5220(obj, list, val) == 0) {
            u8 *n = (u8 *)av1_s73rn_c_0021d158_pi(288);
            u8 *head = AV1_RD_PTR32(list, 0);
            AV1_WR_PTR32(n, 0x10c, src);
            AV1_WR_U32(n, 0x108, val);
            AV1_WR_U32(n, 0x110, 0U);
            if (head == NULL) {
                AV1_WR_PTR32(list, 4, n);
                AV1_WR_PTR32(list, 0, n);
                AV1_WR_PTR32(n, 0, NULL);
                AV1_WR_PTR32(n, 4, NULL);
            } else {
                AV1_WR_PTR32(n, 4, head);
                AV1_WR_PTR32(n, 0, NULL);
                AV1_WR_PTR32(head, 0, n);
                AV1_WR_PTR32(list, 0, n);
            }
            AV1_WR_S32(list, 0x0c, AV1_RD_S32(list, 0x0c) + 1);
        }
    }
#else
    typedef struct Node { struct Node *f0; struct Node *f4; u8 pad8[0x100]; u32 f108; void *f10c; u32 f110; } Node;
    typedef struct { Node *f0; Node *f4; u32 f8; s32 f0c; } List;
    typedef struct { u8 pad0[0x124]; List f124; } Obj;
    typedef struct { u8 pad0[0x8c]; u32 f8c; } Src;
    u32 sentinel = *(u32 *)av1_s73rn_g_00429c00;
    u32 val = ((Src *)src)->f8c;
    if (val != sentinel) {
        Obj *o = (Obj *)obj;
        List *list = &o->f124;
        if (av1_s73rn_002c5220(obj, (u8 *)list, val) == 0) {
            Node *n = (Node *)av1_s73rn_c_0021d158_pi(288);
            Node *head = list->f0;
            n->f10c = src;
            n->f108 = val;
            n->f110 = 0U;
            if (head == NULL) {
                list->f4 = n;
                list->f0 = n;
                n->f4 = NULL;
                n->f0 = NULL;
            } else {
                n->f4 = head;
                n->f0 = NULL;
                head->f0 = n;
                list->f0 = n;
            }
            list->f0c++;
        }
    }
#endif
}

s32 av1_s73rn_002c6268(u8 *obj, const char *s, s32 len) {
#if !defined(__mips__)
    s32 idx = AV1_RD_S32(obj, 0);
    u8 *arr = AV1_RD_PTR32(obj, 8);
    char *dst = (char *)av1_s73rn_c_0021d208_pu((u32)(len + 1));
    AV1_WR_PTR32(arr, idx * 8, dst);
    if (dst == NULL) { return 0; }
    av1_s73rn_c_00381908_pppu(dst, s, (u32)len);
    dst[len] = '\0';
    AV1_WR_U8(arr, idx * 8 + 4, 0U);
    AV1_WR_S32(obj, 0, idx + 1);
    return 1;
#else
    typedef struct { char *f0; u8 f4; u8 pad5[3]; } Elem;
    typedef struct { s32 f0; u32 f4; Elem *f8; } Obj;
    Obj *o = (Obj *)obj;
    o->f8[o->f0].f0 = (char *)av1_s73rn_c_0021d208_pu((u32)(len + 1));
    if (o->f8[o->f0].f0 != NULL) {
        av1_s73rn_c_00381908_pppu(o->f8[o->f0].f0, s, (u32)len);
        o->f8[o->f0].f0[len] = '\0';
        o->f8[o->f0].f4 = 0U;
        o->f0++;
        return 1;
    }
    return 0;
#endif
}

/* Wave 5 Batch 1 */
extern u8 av1_s73rn_vt_00410240[];
extern u8 av1_s73rn_g_0044121c[];
extern u8 av1_s73rn_g_0042cddc[];
extern u8 av1_s73rn_g_004410f8[];
extern u8 av1_s73rn_ro_003e5b60[];
extern u8 av1_s73rn_g_004410b0[];
extern const char av1_s73rn_str_00429f60[];
extern const char av1_s73rn_str_00429f88[];

extern char *av1_s73rn_c_0038102c_ppi(const char *s, s32 c);
extern char *av1_s73rn_c_00385460_ppi(const char *s, s32 c);
extern u32 av1_s73rn_c_0029d810_u(void);
extern u32 av1_s73rn_c_002a4438_u(void);
extern void av1_s73rn_c_0025d340_vp(void *p);
extern void av1_s73rn_c_0025d350_vp(void *p);
extern u32 av1_s73rn_c_00254670_u(void);
extern void *av1_s73rn_c_002541a0_pu(u32 a0);
extern void av1_s73rn_c_0024d578_viii(s32 a0, s32 a1, s32 a2);
extern void av1_s73rn_c_0024d7e0_vii(s32 a0, s32 a1);
extern s32 av1_s73rn_c_0025ac28_iui(u32 a0, s32 a1);
extern void av1_s73rn_c_0028e390_vp(void *p);
extern void av1_s73rn_c_0028e3a0_vp(void *p);
extern s32 av1_s73rn_c_002a8b38_ip(void *p);
extern s32 av1_s73rn_c_002a8ba0_ip(void *p);
extern void av1_s73rn_c_0029ffd0_vp(void *p);
extern void av1_s73rn_c_002b1480_vpi(void *p, s32 idx);
extern void av1_s73rn_c_002cd9b8_vp(void *p);

void av1_s73rn_00282768(u8 *obj, s32 flags) {
#if !defined(__mips__)
    s32 i;
    s32 n8;
    s32 nc;
    u8 *arr;
    u8 *p;
    if (obj == NULL) {
        return;
    }
    AV1_WR_PTR32(obj, 0, av1_s73rn_vt_00410240);
    av1_s73rn_c_0021d2b8_vp(AV1_RD_PTR32(obj, 0x18));
    n8 = AV1_RD_S32(obj, 8);
    for (i = 0; i < n8; i++) {
        arr = (u8 *)AV1_RD_PTR32(obj, 0x10);
        if (arr != NULL) {
            av1_s73rn_c_0021d2b8_vp(AV1_RD_PTR32(arr, (u32)i * 4U));
        }
    }
    p = (u8 *)AV1_RD_PTR32(obj, 0x10);
    if (p != NULL) {
        av1_s73rn_c_0021d348_vp(p);
    }
    nc = AV1_RD_S32(obj, 0x0c);
    AV1_WR_PTR32(obj, 0x10, NULL);
    AV1_WR_S32(obj, 8, 0);
    for (i = 0; i < nc; i++) {
        arr = (u8 *)AV1_RD_PTR32(obj, 0x14);
        if (arr != NULL) {
            av1_s73rn_c_0021d2b8_vp(AV1_RD_PTR32(arr, (u32)i * 4U));
        }
    }
    p = (u8 *)AV1_RD_PTR32(obj, 0x14);
    if (p != NULL) {
        av1_s73rn_c_0021d348_vp(p);
    }
    AV1_WR_PTR32(obj, 0x14, NULL);
    AV1_WR_S32(obj, 0x0c, 0);
    p = (u8 *)AV1_RD_PTR32(obj, 4);
    if (p != NULL) {
        av1_s73rn_c_0021d348_vp(p);
        AV1_WR_PTR32(obj, 4, NULL);
    }
    if ((flags & 1) != 0) {
        av1_s73rn_c_0021d2b8_vp(obj);
    }
#else
    typedef struct {
        u8 *f0;
        void *f4;
        s32 f8;
        s32 f0c;
        void **f10;
        void **f14;
        void *f18;
    } Obj;
    Obj *o = (Obj *)obj;
    s32 i = 0;
    o->f0 = av1_s73rn_vt_00410240;
    av1_s73rn_c_0021d2b8_vp(o->f18);
    if (o->f8 > 0) {
        do {
            av1_s73rn_c_0021d2b8_vp(o->f10[i]);
            i++;
        } while (i < o->f8);
    }
    if (o->f10 != NULL) {
        av1_s73rn_c_0021d348_vp(o->f10);
    }
    o->f10 = NULL;
    o->f8 = 0;
    i = 0;
    if (o->f0c > 0) {
        do {
            av1_s73rn_c_0021d2b8_vp(o->f14[i]);
            i++;
        } while (i < o->f0c);
    }
    if (o->f14 != NULL) {
        av1_s73rn_c_0021d348_vp(o->f14);
    }
    o->f14 = NULL;
    o->f0c = 0;
    if (o->f4 != NULL) {
        av1_s73rn_c_0021d348_vp(o->f4);
        o->f4 = NULL;
    }
    if ((flags & 1) != 0) {
        av1_s73rn_c_0021d2b8_vp(o);
    }
#endif
}

u8 *av1_s73rn_0028cea8(const char *path, void *a1) {
#if !defined(__mips__)
    u8 *o = (u8 *)av1_s73rn_c_0021ca78_puii(276U, 16, 0);
    u32 f10;
    char *p;
    if (o == NULL) {
        return NULL;
    }
    AV1_WR_PTR32(o, 4, a1);
    AV1_WR_PTR32(o, 8, NULL);
    AV1_WR_S32(o, 0x0c, a1 != NULL ? AV1_RD_S32(av1_s73rn_g_0044121c, 0) : 0);
    f10 = AV1_RD_U32(o, 0x10);
    f10 &= ~1U;
    f10 &= ~2U;
    f10 &= ~4U;
    AV1_WR_U32(o, 0x10, f10);
    av1_s73rn_c_00381908_pppu((char *)(o + 0x11), path != NULL ? path : "", 256U);
    AV1_WR_U8(o, 0x110, 0U);
    p = av1_s73rn_c_0038102c_ppi((const char *)(o + 0x11), '/');
    while (p != NULL) {
        *p = '\\';
        p = av1_s73rn_c_0038102c_ppi(p, '/');
    }
    AV1_WR_U16(o, 0, (u16)av1_s73rn_c_0029d810_u());
    AV1_WR_U16(o, 2, (u16)av1_s73rn_c_002a4438_u());
    return o;
#else
    typedef struct {
        u16 f0;
        u16 f2;
        void *f4;
        void *f8;
        s32 f0c;
        u32 f10;
        u8 pad14[3];
        char f17[256];
    } Obj;
    /* Wait: f10 is at 0x10 (4 bytes), so char array starts at 0x11 if f10 is 1 byte?! No, 0x10..0x13 is u32 f10, wait 0x11 in assembly! */
    typedef struct {
        u16 f0;
        u16 f2;
        void *f4;
        void *f8;
        s32 f0c;
        u32 f10;
    } Hdr;
    u8 *raw = (u8 *)av1_s73rn_c_0021ca78_puii(276U, 16, 0);
    Hdr *o = (Hdr *)raw;
    char *s = (char *)(raw + 17);
    char *p;
    o->f4 = a1;
    o->f8 = NULL;
    o->f0c = (a1 != NULL) ? *(s32 *)av1_s73rn_g_0044121c : 0;
    o->f10 &= ~1U;
    o->f10 &= ~2U;
    o->f10 &= ~4U;
    av1_s73rn_c_00381908_pppu(s, path, 256U);
    raw[272] = 0;
    for (p = av1_s73rn_c_0038102c_ppi(s, '/'); p != NULL; p = av1_s73rn_c_0038102c_ppi(p, '/')) {
        *p = '\\';
    }
    o->f0 = (u16)av1_s73rn_c_0029d810_u();
    o->f2 = (u16)av1_s73rn_c_002a4438_u();
    return raw;
#endif
}

void av1_s73rn_00297138(u8 *obj, u32 val) {
#if !defined(__mips__)
    u8 *f4;
    u32 n;
    u32 i;
    if (obj == NULL) {
        return;
    }
    f4 = (u8 *)AV1_RD_PTR32(obj, 4);
    if (f4 == NULL) {
        return;
    }
    n = AV1_RD_U16(f4, 0x32);
    for (i = 0U; i < n; i++) {
        u8 *arr18 = (u8 *)AV1_RD_PTR32(f4, 0x18);
        u8 *arr14 = (u8 *)AV1_RD_PTR32(obj, 0x14);
        u8 *elem = arr14 != NULL ? (u8 *)AV1_RD_PTR32(arr14, i * 4U) : NULL;
        u32 cnt;
        u32 j;
        if (arr18 == NULL || elem == NULL) {
            continue;
        }
        av1_s73rn_c_0025d340_vp(elem);
        cnt = AV1_RD_U16(arr18 + i * 24U, 0x14);
        for (j = 0U; j < cnt; j++) {
            u8 *p2 = arr14 != NULL ? (u8 *)AV1_RD_PTR32(arr14, i * 4U) : NULL;
            u8 *buf;
            s32 stride;
            s32 off54;
            if (p2 == NULL) {
                break;
            }
            buf = (u8 *)AV1_RD_PTR32(p2, 0x28);
            stride = AV1_RD_S32(p2, 0x2c);
            off54 = AV1_RD_S32(p2, 0x54);
            if (buf != NULL) {
                AV1_WR_U32(buf, (u32)(stride * (s32)j + off54), val);
            }
        }
        av1_s73rn_c_0025d350_vp(elem);
        f4 = (u8 *)AV1_RD_PTR32(obj, 4);
        if (f4 == NULL) {
            break;
        }
        n = AV1_RD_U16(f4, 0x32);
    }
#else
    typedef struct { u8 pad0[20]; u16 f14; u16 pad16; } Elem;
    typedef struct { u8 pad0[24]; Elem *f18; u8 pad1c[22]; u16 f32; } Desc;
    typedef struct { u8 pad0[40]; u8 *f28; s32 f2c; u8 pad30[36]; s32 f54; } Buf;
    typedef struct { u32 f0; Desc *f4; u8 pad8[12]; Buf **f14; } Obj;
    Obj *o = (Obj *)obj;
    u32 i;
    for (i = 0U; i < o->f4->f32; i++) {
        u32 cnt;
        u32 j;
        av1_s73rn_c_0025d340_vp(o->f14[i]);
        cnt = o->f4->f18[i].f14;
        for (j = 0U; j < cnt; j++) {
            Buf *b = o->f14[i];
            *(u32 *)(b->f28 + j * (u32)b->f2c + b->f54) = val;
        }
        av1_s73rn_c_0025d350_vp(o->f14[i]);
    }
#endif
}

s32 av1_s73rn_00299ac8(u32 a0, u32 a1) {
#if !defined(__mips__)
    u8 *p;
    s32 s0;
    if (a0 == 0xffffffffU) {
        return (s32)av1_s73rn_c_00254670_u();
    }
    if (a1 == 0xffffffffU) {
        return (s32)a0;
    }
    p = (u8 *)av1_s73rn_c_002541a0_pu(a0);
    if (p == NULL) {
        return 0;
    }
    av1_s73rn_c_0024d578_viii(0, 1, AV1_RD_S16(p, 0));
    av1_s73rn_c_0024d7e0_vii(0, 3);
    av1_s73rn_c_0024d578_viii(0, 3, (s32)AV1_RD_U8(p, 4));
    av1_s73rn_c_0024d7e0_vii(0, 4);
    av1_s73rn_c_0024d578_viii(0, 4, (s32)AV1_RD_U8(p, 5));
    av1_s73rn_c_0024d7e0_vii(0, 5);
    av1_s73rn_c_0024d578_viii(0, 5, (s32)AV1_RD_U8(p, 6));
    s0 = AV1_RD_S16(p, 0);
    if (av1_s73rn_c_0025ac28_iui(AV1_RD_U16(p, 0), 16) != 0) {
        AV1_WR_S32(av1_s73rn_g_0042cddc, 0, AV1_RD_S16(p, 0));
    }
    return s0;
#else
    typedef struct {
        s16 f0;
        u8 pad2[2];
        u8 f4;
        u8 f5;
        u8 f6;
    } Item;
    Item *p;
    s32 s0;
    if (a0 == 0xffffffffU) {
        return (s32)av1_s73rn_c_00254670_u();
    }
    if (a1 == 0xffffffffU) {
        return (s32)a0;
    }
    p = (Item *)av1_s73rn_c_002541a0_pu(a0);
    av1_s73rn_c_0024d578_viii(0, 1, p->f0);
    av1_s73rn_c_0024d7e0_vii(0, 3);
    av1_s73rn_c_0024d578_viii(0, 3, p->f4);
    av1_s73rn_c_0024d7e0_vii(0, 4);
    av1_s73rn_c_0024d578_viii(0, 4, p->f5);
    av1_s73rn_c_0024d7e0_vii(0, 5);
    av1_s73rn_c_0024d578_viii(0, 5, p->f6);
    s0 = p->f0;
    if (av1_s73rn_c_0025ac28_iui((u16)p->f0, 16) != 0) {
        *(s32 *)av1_s73rn_g_0042cddc = p->f0;
    }
    return s0;
#endif
}

void av1_s73rn_0029d018(u32 id, s32 flag) {
#if !defined(__mips__)
    u8 *base = (u8 *)AV1_RD_PTR32(av1_s73rn_g_00440c80, 0x18);
    u8 *e;
    u16 f44;
    if (base == NULL) {
        return;
    }
    e = base + (id & 0xffffU) * 80U;
    if (AV1_RD_U32(e, 0) != id) {
        return;
    }
    f44 = AV1_RD_U16(e, 0x44);
    if ((u32)flag == (((u32)(f44 >> 3) ^ 1U) & 1U)) {
        return;
    }
    if (flag != 0) {
        f44 &= 0xfff7U;
    } else {
        f44 |= 8U;
    }
    AV1_WR_U16(e, 0x44, f44);
    switch (AV1_RD_U16(e, 0x44) & 7U) {
        case 1U:
            if (flag != 0) {
                av1_s73rn_c_0028e390_vp(AV1_OFF(AV1_RD_PTR32(e, 0x48), 16));
            } else {
                av1_s73rn_c_0028e3a0_vp(AV1_OFF(AV1_RD_PTR32(e, 0x48), 16));
            }
            break;
        case 2U:
            if (flag != 0) {
                av1_s73rn_c_002a8b38_ip(AV1_RD_PTR32(e, 0x48));
            } else {
                av1_s73rn_c_002a8ba0_ip(AV1_RD_PTR32(e, 0x48));
            }
            break;
        case 4U:
            av1_s73rn_c_0029ffd0_vp(AV1_RD_PTR32(e, 0x48));
            break;
        default:
            break;
    }
#else
    typedef struct {
        u32 f0;
        u8 pad4[64];
        u16 f44;
        u16 pad46;
        u8 *f48;
        u8 pad4c[4];
    } Elem;
    Elem *base = *(Elem **)(av1_s73rn_g_00440c80 + 0x18);
    Elem *e = &base[id & 0xffffU];
    u16 f44;
    if (e->f0 != id) {
        return;
    }
    f44 = e->f44;
    if ((u32)flag == (((u32)(f44 >> 3) ^ 1U) & 1U)) {
        return;
    }
    if (flag != 0) {
        e->f44 = (u16)(f44 & 0xfff7U);
    } else {
        e->f44 = (u16)(f44 | 8U);
    }
    switch (e->f44 & 7U) {
        case 1:
            if (flag != 0) {
                av1_s73rn_c_0028e390_vp(e->f48 + 16);
            } else {
                av1_s73rn_c_0028e3a0_vp(e->f48 + 16);
            }
            break;
        case 2:
            if (flag != 0) {
                av1_s73rn_c_002a8b38_ip(e->f48);
            } else {
                av1_s73rn_c_002a8ba0_ip(e->f48);
            }
            break;
        case 4:
            av1_s73rn_c_0029ffd0_vp(e->f48);
            break;
        default:
            break;
    }
#endif
}

s32 av1_s73rn_0029d4e8(s32 count) {
#if !defined(__mips__)
    u8 *s = av1_s73rn_g_004412d0;
    u8 *arr;
    s32 i;
    av1_s73rn_c_00380e38_vpui(s, 0U, 52U);
    AV1_WR_U8(s, 0x24, 0U);
    AV1_WR_U16(s, 0x26, 0x9000U);
    if (count != 0) {
        AV1_WR_S32(s, 0x20, count);
        arr = (u8 *)av1_s73rn_c_0021ca78_puii((u32)(count * 136), 16, 0);
        AV1_WR_PTR32(s, 0x18, arr);
        av1_s73rn_c_0021f030_vpi(s, 132);
        av1_s73rn_c_0021f078_vppii(s, AV1_RD_PTR32(s, 0x18), AV1_RD_S32(s, 0x20), 136);
        av1_s73rn_c_0021f030_vpi(s + 0x0c, 132);
        AV1_WR_PTR32(s, 0x28, av1_s73rn_c_0021ca78_puii((u32)(AV1_RD_S32(s, 0x20) << 2), 16, 0));
        arr = (u8 *)AV1_RD_PTR32(s, 0x18);
        if (arr != NULL) {
            for (i = 0; i < AV1_RD_S32(s, 0x20); i++) {
                u8 *e = arr + (u32)i * 136U;
                AV1_WR_U8(e, 0, 2U);
                AV1_WR_U8(e, 1, 0U);
                AV1_WR_U16(e, 2, 0U);
                AV1_WR_U32(e, 4, 0U);
            }
        }
    }
    return 1;
#else
    typedef struct { u8 f0; u8 f1; u16 f2; u32 f4; u8 pad8[128]; } Elem;
    typedef struct {
        u8 f0[12];
        u8 f0c[12];
        Elem *f18;
        u32 f1c;
        s32 f20;
        u8 f24;
        u8 pad25;
        u16 f26;
        void *f28;
        u8 pad2c[8];
    } Obj;
    Obj *s = (Obj *)av1_s73rn_g_004412d0;
    av1_s73rn_c_00380e38_vpui(s, 0U, 52U);
    s->f24 = 0U;
    s->f26 = 0x9000U;
    if (count != 0) {
        s32 i;
        s->f20 = count;
        s->f18 = (Elem *)av1_s73rn_c_0021ca78_puii((u32)(count * 136), 16, 0);
        av1_s73rn_c_0021f030_vpi(s, 132);
        av1_s73rn_c_0021f078_vppii(s, s->f18, s->f20, 136);
        av1_s73rn_c_0021f030_vpi(s->f0c, 132);
        s->f28 = av1_s73rn_c_0021ca78_puii((u32)(s->f20 << 2), 16, 0);
        for (i = 0; i < s->f20; i++) {
            s->f18[i].f0 = 2U;
            s->f18[i].f1 = 0U;
            s->f18[i].f2 = 0U;
            s->f18[i].f4 = 0U;
        }
    }
    return 1;
#endif
}

u8 *av1_s73rn_002a0058(s32 count) {
#if !defined(__mips__)
    u8 *s = av1_s73rn_g_00441308;
    u8 *p;
    av1_s73rn_c_00380e38_vpui(s, 0U, 84U);
    AV1_WR_S32(s, 0, count);
    AV1_WR_PTR32(s, 4, av1_s73rn_c_0021ca78_puii((u32)(count << 7), 16, 0));
    av1_s73rn_c_0021f030_vpi(s + 8, 0);
    av1_s73rn_c_0021f078_vppii(s + 8, AV1_RD_PTR32(s, 4), AV1_RD_S32(s, 0), 128);
    av1_s73rn_c_0021f030_vpi(s + 0x14, 0);
    av1_s73rn_c_0021f030_vpi(s + 0x20, 0);
    for (p = (u8 *)AV1_RD_PTR32(s, 8); p != NULL; p = (u8 *)AV1_RD_PTR32(p, 0)) {
        AV1_WR_U32(p, 0x50, 0U);
    }
    AV1_WR_F32(s, 0x38, 0.2f);
    AV1_WR_F32(s, 0x48, 1.0f);
    AV1_WR_U8(s, 0x4c, 0U);
    AV1_WR_F32(s, 0x30, 0.2f);
    AV1_WR_F32(s, 0x34, 0.2f);
    return s;
#else
    typedef struct Node { struct Node *f0; u8 pad4[76]; u32 f50; u8 pad54[44]; } Node;
    typedef struct {
        s32 f0;
        Node *f4;
        Node *f8;
        u8 f0c[8];
        u8 f14[12];
        u8 f20[12];
        u8 pad2c[4];
        f32 f30;
        f32 f34;
        f32 f38;
        u8 pad3c[12];
        f32 f48;
        u8 f4c;
        u8 pad4d[7];
    } Obj;
    Obj *s = (Obj *)av1_s73rn_g_00441308;
    Node *p;
    av1_s73rn_c_00380e38_vpui(s, 0U, 84U);
    s->f0 = count;
    s->f4 = (Node *)av1_s73rn_c_0021ca78_puii((u32)(count << 7), 16, 0);
    av1_s73rn_c_0021f030_vpi(&s->f8, 0);
    av1_s73rn_c_0021f078_vppii(&s->f8, s->f4, s->f0, 128);
    av1_s73rn_c_0021f030_vpi(s->f14, 0);
    av1_s73rn_c_0021f030_vpi(s->f20, 0);
    for (p = s->f8; p != NULL; p = p->f0) {
        p->f50 = 0U;
    }
    s->f38 = 0.2f;
    s->f48 = 1.0f;
    s->f4c = 0U;
    s->f30 = 0.2f;
    s->f34 = 0.2f;
    return (u8 *)s;
#endif
}

void av1_s73rn_002ac5f0(void) {
#if !defined(__mips__)
    memcpy(av1_s73rn_g_004410f8, av1_s73rn_ro_003e5b60, 76U);
    av1_s73rn_c_00380e38_vpui(av1_s73rn_g_004410b0, 0U, 72U);
#else
    typedef struct { u8 d[76]; } S76;
    *(S76 *)av1_s73rn_g_004410f8 = *(const S76 *)av1_s73rn_ro_003e5b60;
    av1_s73rn_c_00380e38_vpui(av1_s73rn_g_004410b0, 0U, 72U);
#endif
}

void av1_s73rn_002b08b0(u32 id, void *val) {
#if !defined(__mips__)
    u8 *base = (u8 *)AV1_RD_PTR32(av1_s73rn_g_00441148, 0);
    u8 *e;
    s32 n;
    s32 i;
    if (base == NULL) {
        return;
    }
    e = base + (id & 0xffffU) * 176U;
    if (AV1_RD_U32(e, 0xa0) != id) {
        return;
    }
    n = AV1_RD_S32(e, 0x18);
    for (i = 0; i < n; i++) {
        if (AV1_RD_PTR32(e, 8U + (u32)i * 4U) == val) {
            break;
        }
    }
    if (i != n) {
        av1_s73rn_c_002b1480_vpi(e, i);
        n = AV1_RD_S32(e, 0x18);
        if (i < n - 1) {
            av1_s73rn_c_00380c84_pppu(e + 8U + (u32)i * 4U, e + 12U + (u32)i * 4U, (u32)((n - (i + 1)) << 2));
        }
        AV1_WR_S32(e, 0x18, n - 1);
    }
#else
    typedef struct {
        u8 pad0[8];
        void *f8[4];
        s32 f18;
        u8 pad1c[132];
        u32 fa0;
        u8 pada4[12];
    } Elem;
    Elem *base = *(Elem **)av1_s73rn_g_00441148;
    Elem *e = &base[id & 0xffffU];
    s32 i;
    if (e->fa0 != id) {
        return;
    }
    for (i = 0; i < e->f18; i++) {
        if (e->f8[i] == val) {
            break;
        }
    }
    if (i != e->f18) {
        av1_s73rn_c_002b1480_vpi(e, i);
        if (i < e->f18 - 1) {
            av1_s73rn_c_00380c84_pppu(&e->f8[i], &e->f8[i + 1], (u32)((e->f18 - (i + 1)) << 2));
        }
        e->f18--;
    }
#endif
}

s32 av1_s73rn_002b2448(void *arg) {
#if !defined(__mips__)
    u8 *g = av1_s73rn_g_00441408;
    void *v;
    s32 i;
    if (AV1_RD_PTR32(g, 0x2c) == arg) {
        return 1;
    }
    v = av1_s73rn_c_0028d5c0_i4(130, av1_s73rn_str_00429a40, arg, 0);
    if (v == NULL) {
        v = av1_s73rn_c_0028d5c0_i4(134, av1_s73rn_str_00429a40, arg, 0);
        if (v == NULL) {
            goto done;
        }
    }
    for (i = 0; i < 20; i++) {
        if (AV1_RD_PTR32(g, 0xf4U + (u32)i * 4U) == v) {
            break;
        }
    }
    if (i == 20 || AV1_RD_PTR32(g, 0xf4U + (u32)i * 4U) != v) {
        for (i = 0; i < 20; i++) {
            if (AV1_RD_PTR32(g, 0xf4U + (u32)i * 4U) == NULL) {
                AV1_WR_PTR32(g, 0xf4U + (u32)i * 4U, v);
                break;
            }
        }
    }
done:
    AV1_WR_PTR32(g, 0x2c, arg);
    AV1_WR_PTR32(g, 0x28, v);
    return v != NULL;
#else
    typedef struct {
        u8 pad0[40];
        void *f28;
        void *f2c;
        u8 pad30[196];
        void *ff4[20];
    } G;
    G *g = (G *)av1_s73rn_g_00441408;
    void *v;
    s32 i;
    if (g->f2c == arg) {
        return 1;
    }
    v = av1_s73rn_c_0028d5c0_i4(130, av1_s73rn_str_00429a40, arg, 0);
    if (v == NULL) {
        v = av1_s73rn_c_0028d5c0_i4(134, av1_s73rn_str_00429a40, arg, 0);
        if (v == NULL) {
            goto done;
        }
    }
    for (i = 0; i < 20; i++) {
        if (g->ff4[i] == v) {
            break;
        }
    }
    if (g->ff4[i] != v) {
        for (i = 0; i < 20; i++) {
            if (g->ff4[i] == NULL) {
                g->ff4[i] = v;
                break;
            }
        }
    }
done:
    g->f2c = arg;
    g->f28 = v;
    return v != NULL;
#endif
}

s32 av1_s73rn_002c4438(u8 *obj, const char *s) {
#if !defined(__mips__)
    u32 n;
    char *dst;
    char *f4;
    if (obj == NULL) {
        return 0;
    }
    AV1_WR_PTR32(obj, 8, AV1_RD_PTR32(obj, 4));
    AV1_WR_PTR32(obj, 4, AV1_RD_PTR32(obj, 0));
    if (s == NULL) {
        return 1;
    }
    if (s[0] == '\0') {
        return 1;
    }
    f4 = (char *)AV1_RD_PTR32(obj, 4);
    n = av1_s73rn_c_00381438_up(f4 != NULL ? f4 : "") + av1_s73rn_c_00381438_up(s);
    dst = (char *)av1_s73rn_c_0021d208_pu(n + 2U);
    AV1_WR_PTR32(obj, 0, dst);
    if (dst == NULL) {
        return 0;
    }
    av1_s73rn_c_0038131c_ppp(dst, f4 != NULL ? f4 : "");
    av1_s73rn_c_00380ef8_ppp(dst, s);
    n = av1_s73rn_c_00381438_up(dst);
    if (n != 0U && dst[n - 1U] != '\\' && dst[n - 1U] != '/') {
        av1_s73rn_c_00380ef8_ppp(dst, av1_s73rn_str_00429f60);
    }
    return 1;
#else
    typedef struct { char *f0; char *f4; char *f8; } Obj;
    Obj *o = (Obj *)obj;
    u32 n;
    o->f8 = o->f4;
    o->f4 = o->f0;
    if (s == NULL) {
        return 1;
    }
    if (s[0] == '\0') {
        return 1;
    }
    n = av1_s73rn_c_00381438_up(o->f4) + av1_s73rn_c_00381438_up(s);
    o->f0 = (char *)av1_s73rn_c_0021d208_pu(n + 2U);
    if (o->f0 == NULL) {
        return 0;
    }
    av1_s73rn_c_0038131c_ppp(o->f0, o->f4);
    av1_s73rn_c_00380ef8_ppp(o->f0, s);
    if (o->f0[av1_s73rn_c_00381438_up(o->f0) - 1U] != '\\' && o->f0[av1_s73rn_c_00381438_up(o->f0) - 1U] != '/') {
        av1_s73rn_c_00380ef8_ppp(o->f0, av1_s73rn_str_00429f60);
    }
    return 1;
#endif
}

char *av1_s73rn_002c4a70(char *dst, const char *dir, const char *name, const char *ext) {
#if !defined(__mips__)
    u32 n;
    char *q;
    if (dst == NULL) {
        return NULL;
    }
    if (dir != NULL) {
        av1_s73rn_c_0038131c_ppp(dst, dir);
        n = av1_s73rn_c_00381438_up(dst);
        if (n != 0U && dst[n - 1U] != '\\') {
            av1_s73rn_c_00380ef8_ppp(dst, av1_s73rn_str_00429f60);
        }
    } else {
        dst[0] = '\0';
    }
    if (name != NULL) {
        av1_s73rn_c_00380ef8_ppp(dst, name);
        if (ext != NULL) {
            const char *p = av1_s73rn_c_00385460_ppi(name, '\\');
            if (av1_s73rn_c_0038102c_ppi(p != NULL ? p : name, '.') == NULL) {
                av1_s73rn_c_00380ef8_ppp(dst, av1_s73rn_str_00429f88);
                av1_s73rn_c_00380ef8_ppp(dst, ext);
            }
        }
    }
    for (q = dst; *q != '\0'; q++) {
        if (*q == '/') {
            *q = '\\';
        }
    }
    return dst;
#else
    char *q;
    if (dir != NULL) {
        av1_s73rn_c_0038131c_ppp(dst, dir);
        if (av1_s73rn_c_00381438_up(dst) != 0U && dst[av1_s73rn_c_00381438_up(dst) - 1U] != '\\') {
            av1_s73rn_c_00380ef8_ppp(dst, av1_s73rn_str_00429f60);
        }
    } else {
        dst[0] = '\0';
    }
    av1_s73rn_c_00380ef8_ppp(dst, name);
    if (ext != NULL) {
        const char *p = av1_s73rn_c_00385460_ppi(name, '\\');
        if (av1_s73rn_c_0038102c_ppi(p != NULL ? p : name, '.') == NULL) {
            av1_s73rn_c_00380ef8_ppp(dst, av1_s73rn_str_00429f88);
            av1_s73rn_c_00380ef8_ppp(dst, ext);
        }
    }
    for (q = dst; *q != '\0'; q++) {
        if (*q == '/') {
            *q = '\\';
        }
    }
    return dst;
#endif
}

void av1_s73rn_002cda38(u8 *obj, const u8 *buf, s32 len, s32 header) {
#if !defined(__mips__)
    u8 *f8;
    u32 pos;
    if (obj == NULL) {
        return;
    }
    av1_s73rn_c_002cd9b8_vp(obj);
    AV1_WR_S32(obj, 0x16ac, 8);
    f8 = (u8 *)AV1_RD_PTR32(obj, 8);
    if (f8 == NULL) {
        return;
    }
    if (header != 0) {
        pos = AV1_RD_U32(obj, 0x14);
        AV1_WR_U8(f8, pos, (u8)len);
        AV1_WR_U32(obj, 0x14, pos + 1U);
        pos = AV1_RD_U32(obj, 0x14);
        AV1_WR_U8(f8, pos, (u8)((u32)len >> 8));
        AV1_WR_U32(obj, 0x14, pos + 1U);
        pos = AV1_RD_U32(obj, 0x14);
        AV1_WR_U8(f8, pos, (u8)(~(u32)len));
        AV1_WR_U32(obj, 0x14, pos + 1U);
        pos = AV1_RD_U32(obj, 0x14);
        AV1_WR_U8(f8, pos, (u8)((~(u32)len) >> 8));
        AV1_WR_U32(obj, 0x14, pos + 1U);
    }
    if (buf != NULL) {
        while (len-- != 0) {
            pos = AV1_RD_U32(obj, 0x14);
            AV1_WR_U8(f8, pos, *buf++);
            AV1_WR_U32(obj, 0x14, pos + 1U);
        }
    }
#else
    typedef struct {
        u8 pad0[8];
        u8 *f8;
        u8 padc[8];
        u32 f14;
        u8 pad18[5780];
        s32 f16ac;
    } Obj;
    Obj *o = (Obj *)obj;
    av1_s73rn_c_002cd9b8_vp(o);
    o->f16ac = 8;
    if (header != 0) {
        o->f8[o->f14++] = (u8)len;
        o->f8[o->f14++] = (u8)((u32)len >> 8);
        o->f8[o->f14++] = (u8)(~(u32)len);
        o->f8[o->f14++] = (u8)((~(u32)len) >> 8);
    }
    while (len-- != 0) {
        o->f8[o->f14++] = *buf++;
    }
#endif
}

