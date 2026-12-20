#include "ps2_types.h"

/* Tak 1 (SLUS-20519) Sprint 7.2 Renderer / Scene / Scripts (-O2 -G0 -fno-common). */

#if !defined(__mips__)
#include <string.h>
extern void av1_s72rn_ptr32_write(void *base, s32 off, const void *val);
extern void *av1_s72rn_ptr32_read(const void *base, s32 off);
extern void *av1_s72rn_ptr_read(const void *base, s32 off);
static inline s32 av1_s72rn_rd_s32(const void *base, s32 off) {
    s32 v = 0;
    if (base != NULL) { memcpy(&v, (const u8 *)base + (s64)off, sizeof(v)); }
    return v;
}
static inline u32 av1_s72rn_rd_u32(const void *base, s32 off) {
    u32 v = 0U;
    if (base != NULL) { memcpy(&v, (const u8 *)base + (s64)off, sizeof(v)); }
    return v;
}
static inline f32 av1_s72rn_rd_f32(const void *base, s32 off) {
    f32 v = 0.0f;
    if (base != NULL) { memcpy(&v, (const u8 *)base + (s64)off, sizeof(v)); }
    return v;
}
static inline u16 av1_s72rn_rd_u16(const void *base, s32 off) {
    u16 v = 0U;
    if (base != NULL) { memcpy(&v, (const u8 *)base + (s64)off, sizeof(v)); }
    return v;
}
static inline u8 av1_s72rn_rd_u8(const void *base, s32 off) {
    u8 v = 0U;
    if (base != NULL) { memcpy(&v, (const u8 *)base + (s64)off, sizeof(v)); }
    return v;
}
static inline void av1_s72rn_wr_s32(void *base, s32 off, s32 v) {
    if (base != NULL) { memcpy((u8 *)base + (s64)off, &v, sizeof(v)); }
}
static inline void av1_s72rn_wr_u32(void *base, s32 off, u32 v) {
    if (base != NULL) { memcpy((u8 *)base + (s64)off, &v, sizeof(v)); }
}
static inline void av1_s72rn_wr_f32(void *base, s32 off, f32 v) {
    if (base != NULL) { memcpy((u8 *)base + (s64)off, &v, sizeof(v)); }
}
static inline void av1_s72rn_wr_u16(void *base, s32 off, u16 v) {
    if (base != NULL) { memcpy((u8 *)base + (s64)off, &v, sizeof(v)); }
}
static inline void av1_s72rn_wr_u8(void *base, s32 off, u8 v) {
    if (base != NULL) { memcpy((u8 *)base + (s64)off, &v, sizeof(v)); }
}
#define AV1_S72RN_RD_PTR32(b, o)    ((u8 *)av1_s72rn_ptr32_read((b), (o)))
#define AV1_S72RN_WR_PTR32(b, o, v) av1_s72rn_ptr32_write((b), (o), (v))
#define AV1_S72RN_RD_PTR(b, o)      ((u8 *)av1_s72rn_ptr_read((b), (o)))
#define AV1_S72RN_RD_S32(b, o)      av1_s72rn_rd_s32((b), (o))
#define AV1_S72RN_RD_U32(b, o)      av1_s72rn_rd_u32((b), (o))
#define AV1_S72RN_RD_F32(b, o)      av1_s72rn_rd_f32((b), (o))
#define AV1_S72RN_RD_U16(b, o)      av1_s72rn_rd_u16((b), (o))
#define AV1_S72RN_RD_U8(b, o)       av1_s72rn_rd_u8((b), (o))
#define AV1_S72RN_WR_S32(b, o, v)   av1_s72rn_wr_s32((b), (o), (v))
#define AV1_S72RN_WR_U32(b, o, v)   av1_s72rn_wr_u32((b), (o), (v))
#define AV1_S72RN_WR_F32(b, o, v)   av1_s72rn_wr_f32((b), (o), (v))
#define AV1_S72RN_WR_U16(b, o, v)   av1_s72rn_wr_u16((b), (o), (v))
#define AV1_S72RN_WR_U8(b, o, v)    av1_s72rn_wr_u8((b), (o), (v))
#else
typedef struct {
    u8 pad0[0x14];
    u32 f14;
    u8 pad18[8];
    u32 *f20;
    u8 pad24[4];
    u32 *f28;
    u32 *f2c;
    u8 pad30[8];
    s32 f38;
} Av1S72RnScriptSub;

typedef void (*Av1S72RnOpCb)(void *, u32);

typedef struct {
    u8 pad0[8];
    s8 sp0;
    s8 sp1;
    u16 f0a;
    u32 f0c;
    u32 f10;
    s32 f14;
    u8 pad18[4];
    Av1S72RnScriptSub *sub;
    Av1S72RnOpCb *f20;
    u32 *f24;
    u32 *arr28;
    u8 *arr2c;
    u32 *arr30;
    u8 *arr34;
    u32 *arr38;
} Av1S72RnScriptObj;

typedef struct {
    u8 pad0[0xf0];
    Av1S72RnScriptObj *objs[4];
    u32 pad100;
    u32 flags;
    u8 f108[20];
    u8 f11c[20];
} Av1S72RnScriptCtx;

#define S72_ADV_PC(obj, pc) if ((obj) != NULL && (obj)->sub->f38 != 0) { (*(pc))++; }
#define S72_F_AT(p) (*(f32 *)(p))
#define S72_TO_F32(v) (*(f32 *)&(v))
#endif

extern u32 av1_s72rn_c_002c18e8_up(void *p);
extern u32 av1_s72rn_c_002c1950_upp(void *p, void *q);
extern s32 av1_s72rn_c_002c5ee0_ipii(void *p, s32 a, s32 b);
extern f32 av1_s72rn_c_002c5fe8_fp(void *p);
extern u32 av1_s72rn_c_002126d0_uf(f32 x);
extern void av1_s72rn_c_002c1858_vpf(void *p, f32 f);
extern u32 av1_s72rn_c_00381438_up(const char *s);
extern u32 av1_s72rn_c_002878b0_upuu(const char *s, u32 len, u32 seed);
extern u8 av1_s72rn_g_0042cdf0[];
extern u8 av1_s72rn_g_0044111c[];
extern u8 av1_s72rn_g_00441344[];
extern u8 av1_s72rn_g_00441568[];
extern u8 av1_s72rn_g_00440c98[];
extern u8 av1_s72rn_g_0044140c[];
extern u8 av1_s72rn_g_00440dcc[];
extern u8 av1_s72rn_g_004412e8[];
extern void av1_s72rn_c_002c1478_vpui(void *a0, u32 a1, s32 a2);

#if !defined(__mips__)
static inline u8 *av1_s72rn_script_step(u8 *ctx_p, s32 idx, u8 **pc_p) {
    u8 *obj = (ctx_p != NULL) ? AV1_S72RN_RD_PTR32(ctx_p, 0xf0 + idx * 4) : NULL;
    if (obj != NULL) {
        u8 *sub = AV1_S72RN_RD_PTR32(obj, 0x1c);
        if (sub != NULL && AV1_S72RN_RD_S32(sub, 0x38) != 0 && pc_p != NULL) {
            u8 *pc = AV1_S72RN_RD_PTR(pc_p, 0);
            if (pc != NULL) { AV1_S72RN_WR_PTR32(pc_p, 0, pc + 4); }
        }
    }
    return obj;
}
#endif

/* ---- Script VM opcodes ---- */

s32 av1_s72rn_002ba0e8(u8 *ctx_p, s32 idx, u8 **pc_p) {
#if !defined(__mips__)
    (void)av1_s72rn_script_step(ctx_p, idx, pc_p);
    if (ctx_p != NULL) {
        u8 *obj = AV1_S72RN_RD_PTR32(ctx_p, 0xf0 + idx * 4);
        if (obj != NULL) {
            AV1_S72RN_WR_U32(obj, 0x14, (av1_s72rn_c_002c18e8_up(ctx_p + 0x108) != 0U) ? 1U : 0U);
        }
    }
    return 0;
#else
    Av1S72RnScriptCtx *ctx = (Av1S72RnScriptCtx *)ctx_p;
    u32 **pc = (u32 **)pc_p;
    Av1S72RnScriptObj *obj = ctx->objs[idx];
    S72_ADV_PC(obj, pc);
    if (av1_s72rn_c_002c18e8_up(ctx->f108) != 0U) {
        ctx->objs[idx]->f14 = 1;
    } else {
        ctx->objs[idx]->f14 = 0;
    }
    return 0;
#endif
}

s32 av1_s72rn_002bb5b0(u8 *ctx_p, s32 idx, u8 **pc_p) {
#if !defined(__mips__)
    u8 *obj = av1_s72rn_script_step(ctx_p, idx, pc_p);
    if (obj != NULL && pc_p != NULL) {
        u8 *pc = AV1_S72RN_RD_PTR(pc_p, 0);
        if (pc != NULL) {
            u32 val = AV1_S72RN_RD_U32(pc, 0);
            s8 sp;
            u8 *a30 = AV1_S72RN_RD_PTR32(obj, 0x30);
            u8 *a34 = AV1_S72RN_RD_PTR32(obj, 0x34);
            AV1_S72RN_WR_PTR32(pc_p, 0, pc + 4);
            sp = (s8)((s8)AV1_S72RN_RD_U8(obj, 8) + 1);
            AV1_S72RN_WR_U8(obj, 8, (u8)sp);
            AV1_S72RN_WR_U8(a34, sp, 1U);
            AV1_S72RN_WR_U32(a30, sp * 4, val);
        }
    }
    return 0;
#else
    Av1S72RnScriptCtx *ctx = (Av1S72RnScriptCtx *)ctx_p;
    u32 **pc = (u32 **)pc_p;
    Av1S72RnScriptObj *obj = ctx->objs[idx];
    u32 val;
    S72_ADV_PC(obj, pc);
    {
        u32 *p = *pc;
        val = *p;
        *pc = p + 1;
    }
    obj->arr34[++obj->sp0] = 1U;
    S72_F_AT(&obj->arr30[obj->sp0]) = S72_TO_F32(val);
    return 0;
#endif
}

s32 av1_s72rn_002bb638(u8 *ctx_p, s32 idx, u8 **pc_p) {
#if !defined(__mips__)
    u8 *obj = av1_s72rn_script_step(ctx_p, idx, pc_p);
    if (obj != NULL && pc_p != NULL) {
        u8 *pc = AV1_S72RN_RD_PTR(pc_p, 0);
        if (pc != NULL) {
            f32 val = AV1_S72RN_RD_F32(pc, 0);
            s8 sp;
            u8 *a30 = AV1_S72RN_RD_PTR32(obj, 0x30);
            u8 *a34 = AV1_S72RN_RD_PTR32(obj, 0x34);
            AV1_S72RN_WR_PTR32(pc_p, 0, pc + 4);
            sp = (s8)((s8)AV1_S72RN_RD_U8(obj, 8) + 1);
            AV1_S72RN_WR_U8(obj, 8, (u8)sp);
            AV1_S72RN_WR_U8(a34, sp, 2U);
            AV1_S72RN_WR_F32(a30, sp * 4, val);
        }
    }
    return 0;
#else
    Av1S72RnScriptCtx *ctx = (Av1S72RnScriptCtx *)ctx_p;
    u32 **pc = (u32 **)pc_p;
    Av1S72RnScriptObj *obj = ctx->objs[idx];
    f32 val;
    S72_ADV_PC(obj, pc);
    {
        f32 *p = (f32 *)*pc;
        val = *p;
        *pc = (u32 *)(p + 1);
    }
    obj->arr34[++obj->sp0] = 2U;
    S72_F_AT(&obj->arr30[obj->sp0]) = val;
    return 0;
#endif
}

s32 av1_s72rn_002bda58(u8 *ctx_p, s32 idx, u8 **pc_p) {
#if !defined(__mips__)
    u8 *obj = av1_s72rn_script_step(ctx_p, idx, pc_p);
    if (obj != NULL && pc_p != NULL) {
        u8 *pc = AV1_S72RN_RD_PTR(pc_p, 0);
        if (pc != NULL) {
            u32 val = AV1_S72RN_RD_U32(pc, 0);
            s8 sp1 = (s8)((s8)AV1_S72RN_RD_U8(obj, 9) + 1);
            u8 *a38 = AV1_S72RN_RD_PTR32(obj, 0x38);
            AV1_S72RN_WR_PTR32(pc_p, 0, pc + 4);
            AV1_S72RN_WR_U8(obj, 9, (u8)sp1);
            AV1_S72RN_WR_U32(a38, sp1 * 4, val);
        }
    }
    return 0;
#else
    Av1S72RnScriptCtx *ctx = (Av1S72RnScriptCtx *)ctx_p;
    u32 **pc = (u32 **)pc_p;
    Av1S72RnScriptObj *obj = ctx->objs[idx];
    u32 val;
    if (obj != NULL) {
        if (obj->sub->f38 != 0) { (*pc)++; }
    }
    {
        u32 *p = *pc;
        val = *p;
        *pc = p + 1;
    }
    obj->arr38[++obj->sp1] = val;
    return 0;
#endif
}

s32 av1_s72rn_002bddd8(u8 *ctx_p, s32 idx, u8 **pc_p) {
#if !defined(__mips__)
    u8 *obj = av1_s72rn_script_step(ctx_p, idx, pc_p);
    if (obj != NULL) {
        s8 sp = (s8)AV1_S72RN_RD_U8(obj, 8);
        u8 *a30 = AV1_S72RN_RD_PTR32(obj, 0x30);
        u32 val = AV1_S72RN_RD_U32(a30, sp * 4);
        u16 f0a;
        AV1_S72RN_WR_U8(obj, 8, (u8)(sp - 1));
        f0a = AV1_S72RN_RD_U16(obj, 0xa);
        AV1_S72RN_WR_U16(obj, 0xa, (u16)((f0a & 0xffU) + (val & 0xffffff00U)));
    }
    return 0;
#else
    Av1S72RnScriptCtx *ctx = (Av1S72RnScriptCtx *)ctx_p;
    u32 **pc = (u32 **)pc_p;
    Av1S72RnScriptObj *obj = ctx->objs[idx];
    s32 val;
    Av1S72RnScriptObj *o2;
    S72_ADV_PC(obj, pc);
    val = (s32)obj->arr30[obj->sp0--];
    o2 = ctx->objs[idx];
    o2->f0a = (u16)((o2->f0a & 0xff) + (val & -256));
    return 0;
#endif
}

/* ---- Simple leaf & handle-table functions ---- */

void av1_s72rn_0028e6a0(u8 *obj, u32 *out) {
#if !defined(__mips__)
    u32 v = AV1_S72RN_RD_U32(obj, 0x78);
    if ((AV1_S72RN_RD_U16(obj, 2) & 4U) != 0U) {
        AV1_S72RN_WR_U32(out, 0, 0U);
        AV1_S72RN_WR_U32(out, 4, v);
    } else {
        AV1_S72RN_WR_U32(out, 4, 0U);
        AV1_S72RN_WR_U32(out, 0, v);
    }
#else
    if ((*(u16 *)(obj + 2) & 4U) != 0U) {
        u32 v = *(u32 *)(obj + 0x78);
        out[0] = 0U;
        out[1] = v;
    } else {
        u32 v = *(u32 *)(obj + 0x78);
        out[1] = 0U;
        out[0] = v;
    }
#endif
}

void av1_s72rn_002b7d08(u32 handle, u32 val) {
#if !defined(__mips__)
    u8 *tbl = AV1_S72RN_RD_PTR32(av1_s72rn_g_00441568, 0);
    if (tbl != NULL) {
        u8 *e = tbl + (handle & 0xffffU) * 140U;
        if (AV1_S72RN_RD_U32(e, 0) == handle) { AV1_S72RN_WR_U32(e, 0x80, val); }
    }
#else
    u8 *e = *(u8 **)av1_s72rn_g_00441568 + (handle & 0xffffU) * 140U;
    if (*(u32 *)e == handle) { *(u32 *)(e + 0x80) = val; }
#endif
}

u32 av1_s72rn_002cd8e8(u32 x, s32 n) {
    u32 r = 0U;
    do {
        r |= (x & 1U);
        r <<= 1;
        x >>= 1;
        n--;
    } while (n > 0);
    return r >> 1;
}

void av1_s72rn_0028eed8(u8 *obj, s32 on) {
#if !defined(__mips__)
    if (on != 0) {
        AV1_S72RN_WR_U8(obj, 1, AV1_S72RN_RD_U8(obj, 1) | 0x12U);
        AV1_S72RN_WR_U16(obj, 2, AV1_S72RN_RD_U16(obj, 2) | 0x1400U);
    } else {
        AV1_S72RN_WR_U8(obj, 1, AV1_S72RN_RD_U8(obj, 1) & 0xedU);
        AV1_S72RN_WR_U16(obj, 2, AV1_S72RN_RD_U16(obj, 2) & 0xebffU);
    }
#else
    if (on != 0) {
        *(u8 *)(obj + 1) |= 0x12U;
        *(u16 *)(obj + 2) |= 0x1400U;
    } else {
        *(u8 *)(obj + 1) &= 0xedU;
        *(u16 *)(obj + 2) &= 0xebffU;
    }
#endif
}

#if defined(__mips__)
#define S72_FIND_OR_RET(e, tbl_loc, stride, id_off, handle, ret_fail) \
    u8 *(e) = *(u8 **)(tbl_loc) + ((handle) & 0xffffU) * (stride); \
    if (*(u32 *)((e) + (id_off)) != (handle)) { return (ret_fail); }
#endif

u32 av1_s72rn_0029d110(u32 handle) {
#if !defined(__mips__)
    u8 *tbl = AV1_S72RN_RD_PTR32(av1_s72rn_g_00440c98, 0);
    if (tbl != NULL) {
        u8 *e = tbl + (handle & 0xffffU) * 80U;
        if (AV1_S72RN_RD_U32(e, 0) == handle) { return AV1_S72RN_RD_U32(e, 0x48); }
    }
    return 0U;
#else
    S72_FIND_OR_RET(e, av1_s72rn_g_00440c98, 80U, 0U, handle, 0U)
    return *(u32 *)(e + 0x48);
#endif
}

u32 av1_s72rn_002b2b50(u32 handle) {
#if !defined(__mips__)
    u8 *tbl = AV1_S72RN_RD_PTR32(av1_s72rn_g_0044140c, 0);
    if (tbl != NULL) {
        u8 *e = tbl + (handle & 0xffffU) * 176U;
        if (AV1_S72RN_RD_U32(e, 0x18) == handle) { return AV1_S72RN_RD_U16(e, 0x10); }
    }
    return 0U;
#else
    S72_FIND_OR_RET(e, av1_s72rn_g_0044140c, 176U, 0x18U, handle, 0U)
    return *(u16 *)(e + 0x10);
#endif
}

u32 av1_s72rn_002b2bf0(u32 handle) {
#if !defined(__mips__)
    u8 *tbl = AV1_S72RN_RD_PTR32(av1_s72rn_g_0044140c, 0);
    if (tbl != NULL) {
        u8 *e = tbl + (handle & 0xffffU) * 176U;
        if (AV1_S72RN_RD_U32(e, 0x18) == handle) { return AV1_S72RN_RD_U16(e, 0x14); }
    }
    return 0U;
#else
    S72_FIND_OR_RET(e, av1_s72rn_g_0044140c, 176U, 0x18U, handle, 0U)
    return *(u16 *)(e + 0x14);
#endif
}

u32 av1_s72rn_002aa210(u32 handle, f32 val) {
#if !defined(__mips__)
    u8 *tbl = AV1_S72RN_RD_PTR32(av1_s72rn_g_00440dcc, 0);
    if (tbl != NULL) {
        u8 *e = tbl + (handle & 0xffffU) * 304U;
        if (AV1_S72RN_RD_U32(e, 0) == handle) {
            AV1_S72RN_WR_F32(e, 0x98, val);
            return 1U;
        }
    }
    return 0U;
#else
    S72_FIND_OR_RET(e, av1_s72rn_g_00440dcc, 304U, 0U, handle, 0U)
    *(f32 *)(e + 0x98) = val;
    return 1U;
#endif
}

u32 av1_s72rn_002b2c20(u32 handle, u32 val) {
#if !defined(__mips__)
    u8 *tbl = AV1_S72RN_RD_PTR32(av1_s72rn_g_0044140c, 0);
    if (tbl != NULL) {
        u8 *e = tbl + (handle & 0xffffU) * 176U;
        if (AV1_S72RN_RD_U32(e, 0x18) == handle) {
            AV1_S72RN_WR_U32(e, 8, val);
            return 1U;
        }
    }
    return 0U;
#else
    S72_FIND_OR_RET(e, av1_s72rn_g_0044140c, 176U, 0x18U, handle, 0U)
    *(u32 *)(e + 8) = val;
    return 1U;
#endif
}

u32 av1_s72rn_002a8c98(u32 handle) {
#if !defined(__mips__)
    u8 *tbl = AV1_S72RN_RD_PTR32(av1_s72rn_g_00440dcc, 0);
    if (tbl != NULL) {
        u8 *e = tbl + (handle & 0xffffU) * 304U;
        if (AV1_S72RN_RD_U32(e, 0) == handle) { return (AV1_S72RN_RD_U8(e, 4) >> 7) & 1U; }
    }
    return 0U;
#else
    typedef struct { u32 h; u8 b0 : 7; u8 b7 : 1; u8 pad[304 - 5]; } EntA8c98;
    EntA8c98 *e = (*(EntA8c98 **)av1_s72rn_g_00440dcc) + (handle & 0xffffU);
    if (e->h != handle) { return 0U; }
    return e->b7;
#endif
}

u32 av1_s72rn_002aa140(u32 handle, u32 val, f32 f) {
#if !defined(__mips__)
    u8 *tbl = AV1_S72RN_RD_PTR32(av1_s72rn_g_00440dcc, 0);
    if (tbl != NULL) {
        u8 *e = tbl + (handle & 0xffffU) * 304U;
        if (AV1_S72RN_RD_U32(e, 0) == handle) {
            AV1_S72RN_WR_U32(e, 0xa0, val);
            AV1_S72RN_WR_F32(e, 0x9c, f);
            return 1U;
        }
    }
    return 0U;
#else
    S72_FIND_OR_RET(e, av1_s72rn_g_00440dcc, 304U, 0U, handle, 0U)
    *(f32 *)(e + 0x9c) = f;
    *(u32 *)(e + 0xa0) = val;
    return 1U;
#endif
}

u32 av1_s72rn_002b2b80(u32 handle) {
#if !defined(__mips__)
    u8 *tbl = AV1_S72RN_RD_PTR32(av1_s72rn_g_0044140c, 0);
    if (tbl != NULL) {
        u8 *e = tbl + (handle & 0xffffU) * 176U;
        if (AV1_S72RN_RD_U32(e, 0x18) == handle) { return AV1_S72RN_RD_U32(e, 0x20); }
    }
    return 0xffffffffU;
#else
    typedef struct { u8 pad0[0x18]; u32 h; u32 pad1; u32 val; u8 pad2[0xb0 - 0x24]; } EntB2b80;
    EntB2b80 *e = (EntB2b80 *)(*(u8 **)av1_s72rn_g_0044140c + (handle & 0xffffU) * 0xb0U);
    if (e->h == handle) { return e->val; }
    return 0xffffffffU;
#endif
}

u32 av1_s72rn_002b2bb8(u32 handle, u16 val) {
#if !defined(__mips__)
    u8 *tbl = AV1_S72RN_RD_PTR32(av1_s72rn_g_0044140c, 0);
    if (tbl != NULL) {
        u8 *e = tbl + (handle & 0xffffU) * 176U;
        if (AV1_S72RN_RD_U32(e, 0x18) == handle) {
            AV1_S72RN_WR_U16(e, 0x14, val);
            return 1U;
        }
    }
    return 0U;
#else
    S72_FIND_OR_RET(e, av1_s72rn_g_0044140c, 176U, 0x18U, handle, 0U)
    *(u16 *)(e + 0x14) = val;
    return 1U;
#endif
}

u32 av1_s72rn_002b2c58(u32 handle, u8 val) {
#if !defined(__mips__)
    u8 *tbl = AV1_S72RN_RD_PTR32(av1_s72rn_g_0044140c, 0);
    if (tbl != NULL) {
        u8 *e = tbl + (handle & 0xffffU) * 176U;
        if (AV1_S72RN_RD_U32(e, 0x18) == handle) {
            AV1_S72RN_WR_U8(e, 0x1c, val);
            return 1U;
        }
    }
    return 0U;
#else
    S72_FIND_OR_RET(e, av1_s72rn_g_0044140c, 176U, 0x18U, handle, 0U)
    *(u8 *)(e + 0x1c) = val;
    return 1U;
#endif
}

u32 av1_s72rn_002a8c08(u32 handle) {
#if !defined(__mips__)
    u8 *tbl = AV1_S72RN_RD_PTR32(av1_s72rn_g_00440dcc, 0);
    if (tbl != NULL) {
        u8 *e = tbl + (handle & 0xffffU) * 304U;
        if (AV1_S72RN_RD_U32(e, 0) == handle) { return (AV1_S72RN_RD_U32(e, 4) >> 6) & 1U; }
    }
    return 0U;
#else
    S72_FIND_OR_RET(e, av1_s72rn_g_00440dcc, 304U, 0U, handle, 0U)
    return ((*(s32 *)(e + 4)) >> 6) & 1;
#endif
}

u32 av1_s72rn_002a8c48(u32 handle) {
#if !defined(__mips__)
    u8 *tbl = AV1_S72RN_RD_PTR32(av1_s72rn_g_00440dcc, 0);
    if (tbl != NULL) {
        u8 *e = tbl + (handle & 0xffffU) * 304U;
        if (AV1_S72RN_RD_U32(e, 0) == handle) { return (AV1_S72RN_RD_U32(e, 4) >> 18) & 1U; }
    }
    return 0U;
#else
    S72_FIND_OR_RET(e, av1_s72rn_g_00440dcc, 304U, 0U, handle, 0U)
    return ((*(s32 *)(e + 4)) >> 18) & 1;
#endif
}

u32 av1_s72rn_002b2cd8(u32 handle) {
#if !defined(__mips__)
    u8 *tbl = AV1_S72RN_RD_PTR32(av1_s72rn_g_0044140c, 0);
    if (tbl != NULL) {
        u8 *e = tbl + (handle & 0xffffU) * 176U;
        if (AV1_S72RN_RD_U32(e, 0x18) == handle) {
            AV1_S72RN_WR_U32(e, 8, AV1_S72RN_RD_U32(e, 8) | 0x40U);
            return 1U;
        }
    }
    return 0U;
#else
    S72_FIND_OR_RET(e, av1_s72rn_g_0044140c, 176U, 0x18U, handle, 0U)
    *(u32 *)(e + 8) |= 0x40U;
    return 1U;
#endif
}

u32 av1_s72rn_002aa3b8(u32 handle) {
#if !defined(__mips__)
    u8 *tbl = AV1_S72RN_RD_PTR32(av1_s72rn_g_00440dcc, 0);
    if (tbl != NULL) {
        u8 *e = tbl + (handle & 0xffffU) * 304U;
        if (AV1_S72RN_RD_U32(e, 0) == handle) {
            AV1_S72RN_WR_U32(e, 4, AV1_S72RN_RD_U32(e, 4) | 0x20000U);
            return 1U;
        }
    }
    return 0U;
#else
    S72_FIND_OR_RET(e, av1_s72rn_g_00440dcc, 304U, 0U, handle, 0U)
    *(u32 *)(e + 4) |= 0x20000U;
    return 1U;
#endif
}

/* ---- Wave 1B externs ---- */
extern u8 av1_s72rn_g_00441178[];
extern u8 av1_s72rn_g_004412d0[];
extern u8 av1_s72rn_g_00440d10[];
extern u8 av1_s72rn_g_00440d1c[];
extern u8 av1_s72rn_g_0042ad84[];
extern u8 av1_s72rn_g_00441148[];
extern u8 av1_s72rn_g_00441308[];
extern u8 av1_s72rn_g_00440f30[];
extern u8 av1_s72rn_g_004412dc[];
extern u8 av1_s72rn_g_00440c80[];
extern u8 av1_s72rn_g_00440c8c[];
extern u8 av1_s72rn_g_00441360[];
extern u8 av1_s72rn_g_00441380[];
extern u8 av1_s72rn_g_004413a0[];
extern u8 av1_s72rn_g_004413d8[];
extern u8 av1_s72rn_g_00441158[];
extern u8 av1_s72rn_g_0044129c[];
extern u8 av1_s72rn_g_0043f9a0[];
extern u8 av1_s72rn_g_00441408[];
extern u8 av1_s72rn_g_004376a0[];
extern const char av1_s72rn_g_004294a0[];
extern u8 av1_s72rn_g_0042b988[];
extern u8 av1_s72rn_g_004283ac[];
extern const u8 av1_s72rn_vt_00411820[];
extern const u8 av1_s72rn_ro_0042a0c8[];
extern u8 av1_s72rn_g_002c33a8[];
extern u8 av1_s72rn_g_002c33f8[];

extern void av1_s72rn_c_002a2e30_v9u(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8);
extern void av1_s72rn_c_002a8638_v9u(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u16 a7, u32 a8);
extern void av1_s72rn_c_00218260_vp(void *p);
extern s32 av1_s72rn_c_002183c8_ip(void *p);
extern s32 av1_s72rn_c_00218490_ip(void *p);
extern f32 av1_s72rn_c_00349948_fp(void *p);
extern u32 av1_s72rn_c_002c5e70_up(void *p);
extern void av1_s72rn_c_00355698_vpi(void *p, s32 a1);
extern void av1_s72rn_c_00394920_vpi(void *p, s32 a1);
extern void av1_s72rn_c_00394918_vpi(void *p, s32 a1);
extern void av1_s72rn_c_0021d348_vp(void *p);
extern void av1_s72rn_c_0021d098_vp(void *p);
extern s32 av1_s72rn_c_002ad0c0_iv(void);
#if !defined(__mips__)
extern void av1_s72rn_c_003821d0_vpppp(void *dst, const void *fmt, void *a0, void *a1);
#else
extern int av1_s72rn_c_003821d0_vpppp(char *dst, const char *fmt, ...);
#endif
extern void av1_s72rn_c_0023e978_vp(void *p);
extern void av1_s72rn_c_0029cf48_vp(void *p);
extern void av1_s72rn_c_0029ff00_vp(void *p);
extern void av1_s72rn_c_002b79a8_vp(void *p);
extern void av1_s72rn_c_0022ba38_vpupppiii(void *a0, u32 a1, void *a2, void *a3, s32 a4, s32 a5, s32 a6);
extern void av1_s72rn_c_0022b4a0_vpupppiii(void *a0, u32 a1, void *a2, void *a3, s32 a4, s32 a5, s32 a6);
extern void av1_s72rn_c_0022bcd8_vpupppiii(void *a0, u32 a1, void *a2, void *a3, s32 a4, s32 a5, s32 a6);
extern u32 av1_s72rn_c_00384098_uv(void);
extern s32 av1_s72rn_c_002cdb38_ipppp(void *a0, void *a1, void *a2, void *a3);
extern s32 av1_s72rn_c_002c70b0_ippppi(void *a0, void *a1, void *a2, void *a3, s32 a4);
extern void av1_s72rn_c_0028bc20_vpuiiiiiii(void *a0, u32 a1, void *a2, s32 a3, s32 a4, s32 a5, void *a6, s32 a7);
extern void av1_s72rn_c_0034ed70_vp1(void *a0, void *a1, const void *a2, const void *a3, u32 a4, u32 a5);
extern void av1_s72rn_c_002c48b0_vpuppp(void *a0, u32 a1, u32 a2, u32 a3, u32 a4, u16 a5, u32 a6, u16 a7);
extern void av1_s72rn_c_0021b0d0_vpppp(void *a0, void *a1, void *a2, void *a3);
extern void av1_s72rn_c_002a0f28_vp(void *p);
extern void av1_s72rn_c_002a1108_vp(void *p);
extern void av1_s72rn_c_002a1420_vp(void *p);
extern void av1_s72rn_c_002a73b0_vp(void *p);
extern void av1_s72rn_c_002ac058_vu(u32 h);
extern s32 av1_s72rn_c_00380bf0_ippi(const void *a, const void *b, s32 n);
extern void *av1_s72rn_c_0028d5c0_puipp(u16 a0, void *a1, void *a2, void *a3);
extern void av1_s72rn_c_002a05c0_vu(u32 h);
extern void av1_s72rn_c_002b2da0_vu(u32 h);
extern void av1_s72rn_c_00287848_vp(void *p);
extern void av1_s72rn_c_002b04a0_vpfp(void *a0, f32 f, void *a2);

/* ---- Wave 1B leaf functions ---- */

u32 av1_s72rn_002b2c90(u32 handle) {
#if !defined(__mips__)
    u8 *tbl = AV1_S72RN_RD_PTR32(av1_s72rn_g_0044140c, 0);
    if (tbl != NULL) {
        u8 *e = tbl + (handle & 0xffffU) * 176U;
        if (AV1_S72RN_RD_U32(e, 0x18) == handle) {
            AV1_S72RN_WR_U32(e, 8, AV1_S72RN_RD_U32(e, 8) & ~0x40U);
            return 1U;
        }
    }
    return 0U;
#else
    S72_FIND_OR_RET(e, av1_s72rn_g_0044140c, 176U, 0x18U, handle, 0U)
    *(u32 *)(e + 8) &= ~0x40U;
    return 1U;
#endif
}

void av1_s72rn_0029ffd0(u32 handle, s32 on) {
#if !defined(__mips__)
    u8 *tbl = AV1_S72RN_RD_PTR32(av1_s72rn_g_004412e8, 0);
    if (tbl != NULL) {
        u8 *e = tbl + (handle & 0xffffU) * 136U;
        if (AV1_S72RN_RD_U32(e, 4) == handle) {
            if (on != 0) {
                AV1_S72RN_WR_U16(e, 2, AV1_S72RN_RD_U16(e, 2) | 0x200U);
            } else {
                AV1_S72RN_WR_U16(e, 2, AV1_S72RN_RD_U16(e, 2) & 0xfdffU);
            }
        }
    }
#else
    u8 *e = *(u8 **)av1_s72rn_g_004412e8 + (handle & 0xffffU) * 136U;
    if (*(u32 *)(e + 4) == handle) {
        if (on != 0) { *(u16 *)(e + 2) |= 0x200U; }
        else { *(u16 *)(e + 2) &= 0xfdffU; }
    }
#endif
}

void av1_s72rn_002b7c70(u32 handle, s32 on) {
#if !defined(__mips__)
    u8 *tbl = AV1_S72RN_RD_PTR32(av1_s72rn_g_00441568, 0);
    if (tbl != NULL) {
        u8 *e = tbl + (handle & 0xffffU) * 140U;
        if (AV1_S72RN_RD_U32(e, 0) == handle) {
            if (on != 0) {
                AV1_S72RN_WR_U16(e, 8, AV1_S72RN_RD_U16(e, 8) & 0xfffbU);
            } else {
                AV1_S72RN_WR_U16(e, 8, AV1_S72RN_RD_U16(e, 8) & 0xffefU);
            }
        }
    }
#else
    u8 *e = *(u8 **)av1_s72rn_g_00441568 + (handle & 0xffffU) * 140U;
    if (*(u32 *)e == handle) {
        if (on != 0) { *(u16 *)(e + 8) &= 0xfffbU; }
        else { *(u16 *)(e + 8) &= 0xffefU; }
    }
#endif
}

u8 *av1_s72rn_002b8c28(u32 a0) {
#if !defined(__mips__)
    u8 *g = AV1_S72RN_RD_PTR32(av1_s72rn_g_0042ad84, 0);
    u8 *p = (g != NULL) ? AV1_S72RN_RD_PTR32(g, 0x14) : NULL;
    u32 steps = 0U;
    while (p != NULL && steps < 4096U) {
        u8 *inner = AV1_S72RN_RD_PTR32(p, 0);
        if (inner != NULL && AV1_S72RN_RD_U32(inner, 0x160) == a0) { return inner; }
        p = AV1_S72RN_RD_PTR32(p, 0x14);
        steps++;
    }
    return NULL;
#else
    u8 *p = *(u8 **)(*(u8 **)av1_s72rn_g_0042ad84 + 0x14);
    while (p != NULL) {
        u8 *inner = *(u8 **)p;
        if (*(u32 *)(inner + 0x160) == a0) { return inner; }
        if (p != NULL) { p = *(u8 **)(p + 0x14); }
        else { p = *(u8 **)(*(u8 **)av1_s72rn_g_0042ad84 + 0x14); }
    }
    return NULL;
#endif
}

void av1_s72rn_002c38d8(u8 *list, u8 *node) {
#if !defined(__mips__)
    u8 *prev = AV1_S72RN_RD_PTR32(node, 8);
    u8 *next = AV1_S72RN_RD_PTR32(node, 12);
    if (prev != NULL) { AV1_S72RN_WR_PTR32(prev, 12, next); }
    if (next != NULL) { AV1_S72RN_WR_PTR32(next, 8, prev); }
    if (AV1_S72RN_RD_PTR32(list, 4) == node) { AV1_S72RN_WR_PTR32(list, 4, next); }
    AV1_S72RN_WR_PTR32(node, 12, NULL);
    AV1_S72RN_WR_PTR32(node, 8, NULL);
#else
    u8 *prev = *(u8 **)(node + 8);
    if (prev != NULL) { *(u8 **)(prev + 12) = *(u8 **)(node + 12); }
    {
        u8 *next = *(u8 **)(node + 12);
        if (next != NULL) { *(u8 **)(next + 8) = *(u8 **)(node + 8); }
    }
    if (*(u8 **)(list + 4) == node) { *(u8 **)(list + 4) = *(u8 **)(node + 12); }
    *(u8 **)(node + 8) = NULL;
    *(u8 **)(node + 12) = NULL;
#endif
}

void av1_s72rn_0028f318(u8 *a0, u8 *a1, s32 idx) {
#if !defined(__mips__)
    u8 *p = AV1_S72RN_RD_PTR32(a0, idx * 8 + 0x7c);
    if (p == NULL) {
        p = AV1_S72RN_RD_PTR32(a1, 0x68);
        if (p == NULL) { return; }
    }
    if ((AV1_S72RN_RD_U32(p, 0x1c) & 1U) != 0U && AV1_S72RN_RD_S32(p, 0x10) == 1) {
        AV1_S72RN_WR_PTR32(a0, idx * 4 + 4, p);
    }
#else
    typedef struct { u8 pad[0x10]; u32 f10; u8 pad2[8]; u32 f1c; } Ent8f318;
    typedef struct { u32 x; u32 y; } Pair8f318;
    typedef struct { u32 f00; Ent8f318 *arr[0x1e]; Pair8f318 pairs[1]; } S0_8f318;
    typedef struct { u8 pad[0x68]; Ent8f318 *f68; } S1_8f318;
    S0_8f318 *s0 = (S0_8f318 *)a0;
    S1_8f318 *s1 = (S1_8f318 *)a1;
    Ent8f318 *p = (Ent8f318 *)(s0->pairs[idx].x);
    if (p == NULL) {
        p = s1->f68;
        if (p == NULL) { return; }
    }
    if ((p->f1c & 1U) != 0U && p->f10 == 1U) {
        s0->arr[idx] = p;
    }
#endif
}

void av1_s72rn_002a0990(f32 *v) {
#if !defined(__mips__)
    if (v != NULL) {
        if (AV1_S72RN_RD_F32(v, 0) > 1.0f) { AV1_S72RN_WR_F32(v, 0, 1.0f); }
        if (AV1_S72RN_RD_F32(v, 4) > 1.0f) { AV1_S72RN_WR_F32(v, 4, 1.0f); }
        if (AV1_S72RN_RD_F32(v, 8) > 1.0f) { AV1_S72RN_WR_F32(v, 8, 1.0f); }
    }
#else
    if (v[0] > 1.0f) { v[0] = 1.0f; }
    if (v[1] > 1.0f) { v[1] = 1.0f; }
    if (v[2] > 1.0f) { v[2] = 1.0f; }
#endif
}

void av1_s72rn_002c5568(u8 *obj, s32 idx, u32 val) {
#if !defined(__mips__)
    s32 cnt;
    AV1_S72RN_WR_U32(obj, 0x3c + idx * 4, val);
    AV1_S72RN_WR_S32(obj, 0x38, 4);
    if (AV1_S72RN_RD_U32(obj, 0x48) != 0U) { return; }
    cnt = AV1_S72RN_RD_S32(obj, 0x38);
    while (cnt - 1 > 0 && AV1_S72RN_RD_U32(obj, 0x3c + (cnt - 2) * 4) == 0U) {
        cnt--;
        AV1_S72RN_WR_S32(obj, 0x38, cnt);
    }
#else
    typedef struct { u32 arr[3]; u32 f0c; } Sub5568;
    typedef struct { u8 pad[0x38]; s32 cnt; Sub5568 sub; } SC5568;
    SC5568 *s = (SC5568 *)obj;
    Sub5568 *sub = &s->sub;
    sub->arr[idx] = val;
    s->cnt = 4;
    if (s->sub.f0c == 0U) {
        while (--s->cnt > 0) {
            if (sub->arr[s->cnt - 1] != 0U) { break; }
        }
    }
#endif
}

void av1_s72rn_002893c0(u8 *ctx, s32 on, s32 target) {
#if !defined(__mips__)
    s32 i;
    for (i = 0; i < 4; i++) {
        u8 *obj = AV1_S72RN_RD_PTR32(ctx, 0xf0 + i * 4);
        if (obj == NULL) { break; }
        if (target == -1 || target == i) {
            if (on != 0) { AV1_S72RN_WR_U8(obj, 4, AV1_S72RN_RD_U8(obj, 4) | 8U); }
            else { AV1_S72RN_WR_U8(obj, 4, AV1_S72RN_RD_U8(obj, 4) & 0xf7U); }
        }
    }
#else
    u8 **p = (u8 **)(ctx + 0xf0);
    s32 i;
    for (i = 0; i < 4; i++) {
        u8 *obj = *p++;
        if (obj != NULL) {
            if (target == -1 || target == i) {
                if (on != 0) { *(u8 *)(obj + 4) |= 8U; }
                else { *(u8 *)(obj + 4) &= 0xf7U; }
            }
        }
    }
#endif
}

void av1_s72rn_00284620(u8 *obj, s32 x, s32 y, f32 val) {
#if !defined(__mips__)
    if (x >= 0 && x < AV1_S72RN_RD_S32(obj, 0x98) && y >= 0 && y < AV1_S72RN_RD_S32(obj, 0x9c)) {
        u8 *grid = AV1_S72RN_RD_PTR32(obj, 0x94);
        s32 idx = y * AV1_S72RN_RD_S32(obj, 0x98) + x;
        if ((AV1_S72RN_RD_U32(grid, idx * 240 + 0x48) & 1U) == 0U) {
            AV1_S72RN_WR_F32(grid, idx * 240 + 0xe0, val);
        }
    }
#else
    if (x >= 0 && x < *(s32 *)(obj + 0x98) && y >= 0 && y < *(s32 *)(obj + 0x9c)) {
        u8 *cell = *(u8 **)(obj + 0x94) + (y * *(s32 *)(obj + 0x98) + x) * 240;
        if ((*(u32 *)(cell + 0x48) & 1U) == 0U) {
            *(f32 *)(cell + 0xe0) = val;
        }
    }
#endif
}

void av1_s72rn_002c3848(u8 *list, u8 *node) {
#if !defined(__mips__)
    u8 *prev;
    u8 *next;
    u32 f14;
    if (AV1_S72RN_RD_PTR32(list, 0) == node) {
        AV1_S72RN_WR_PTR32(list, 0, AV1_S72RN_RD_PTR32(node, 4));
    }
    prev = AV1_S72RN_RD_PTR32(node, 0);
    if (prev != NULL) { AV1_S72RN_WR_PTR32(prev, 4, AV1_S72RN_RD_PTR32(node, 4)); }
    next = AV1_S72RN_RD_PTR32(node, 4);
    if (next != NULL) { AV1_S72RN_WR_PTR32(next, 0, AV1_S72RN_RD_PTR32(node, 0)); }
    f14 = AV1_S72RN_RD_U32(node, 0x14);
    if ((f14 & AV1_S72RN_RD_U32(list, 0x1c)) != 0U) {
        AV1_S72RN_WR_U32(list, 0x1c, AV1_S72RN_RD_U32(list, 0x1c) & ~f14);
    }
    AV1_S72RN_WR_U32(node, 0x14, 0U);
    AV1_S72RN_WR_U32(node, 0, 0U);
    AV1_S72RN_WR_U32(node, 4, 0U);
    AV1_S72RN_WR_U32(node, 0x10, 0U);
#else
    typedef struct SNode3848 { struct SNode3848 *prev; struct SNode3848 *next; u32 f08; u32 f0c; u32 f10; u32 f14; } SNode3848;
    typedef struct { SNode3848 *head; u8 pad[0x18]; u32 flags; } SList3848;
    SList3848 *sl = (SList3848 *)list;
    SNode3848 *n = (SNode3848 *)node;
    if (n == sl->head) { sl->head = n->next; }
    if (n->prev != NULL) { n->prev->next = n->next; }
    if (n->next != NULL) { n->next->prev = n->prev; }
    if ((n->f14 & sl->flags) != 0U) { sl->flags &= ~n->f14; }
    n->prev = NULL;
    n->next = NULL;
    n->f10 = 0U;
    n->f14 = 0U;
#endif
}

void *av1_s72rn_002c54a8(u8 *obj) {
#if !defined(__mips__)
    s32 i;
    AV1_S72RN_WR_PTR32(obj, 0, av1_s72rn_vt_00411820);
    for (i = 0; i < 4; i++) { AV1_S72RN_WR_U32(obj, 0x3c + i * 4, 0U); }
    AV1_S72RN_WR_U32(obj, 0x38, 0U);
    AV1_S72RN_WR_F32(obj, 4, 100.0f);
    for (i = 0; i < 6; i++) { AV1_S72RN_WR_U32(obj, 8 + i * 4, 0U); }
    return obj;
#else
    s32 i;
    *(const void **)obj = av1_s72rn_vt_00411820;
    for (i = 3; i >= 0; i--) { ((u32 *)obj)[0xf + i] = 0U; }
    *(u32 *)(obj + 0x38) = 0U;
    *(f32 *)(obj + 4) = 100.0f;
    for (i = 5; i >= 0; i--) { ((u32 *)obj)[2 + i] = 0U; }
    return obj;
#endif
}

void av1_s72rn_002b7bf8(u32 handle) {
#if !defined(__mips__)
    u8 *tbl = AV1_S72RN_RD_PTR32(av1_s72rn_g_00441568, 0);
    if (tbl != NULL) {
        u8 *e = tbl + (handle & 0xffffU) * 140U;
        if (AV1_S72RN_RD_U32(e, 0) == handle) {
            u16 f8 = AV1_S72RN_RD_U16(e, 8);
            if ((f8 & 0x94U) != 0x14U) {
                s32 cnt = AV1_S72RN_RD_S32(e, 0x38);
                s32 i;
                AV1_S72RN_WR_U16(e, 8, (u16)((f8 | 0x14U) & 0xff7fU));
                for (i = 0; i < cnt && i < 4096; i++) {
                    u8 *arr = AV1_S72RN_RD_PTR32(e, 0x34);
                    AV1_S72RN_WR_U32(arr, i * 64 + 0x34, 0U);
                }
            }
        }
    }
#else
    u8 *e = *(u8 **)av1_s72rn_g_00441568 + (handle & 0xffffU) * 140U;
    if (*(u32 *)e == handle) {
        u16 f8 = *(u16 *)(e + 8);
        if ((f8 & 0x94U) != 0x14U) {
            s32 i = 0;
            *(u16 *)(e + 8) = (u16)((f8 | 0x14U) & 0xff7fU);
            while (i < *(s32 *)(e + 0x38)) {
                *(u32 *)(*(u8 **)(e + 0x34) + i * 64 + 0x34) = 0U;
                i++;
            }
        }
    }
#endif
}

void av1_s72rn_002a7ce8(u8 *obj, f32 t) {
#if !defined(__mips__)
    u8 *sub = AV1_S72RN_RD_PTR32(obj, 0xc);
    f32 scale = AV1_S72RN_RD_F32(obj, 0x5c);
    s32 i;
    for (i = 0; i < 3; i++) {
        f32 a = AV1_S72RN_RD_F32(sub, 0x13c + i * 4);
        f32 b = AV1_S72RN_RD_F32(sub, 0x130 + i * 4);
        AV1_S72RN_WR_U8(obj, 0xa0 + i, (u8)(s32)(scale * (a + t * (b - a))));
    }
#else
    typedef struct { u8 pad[0x130]; f32 a[3]; f32 b[3]; } S3A7ce8;
    typedef struct { u8 pad[0xc]; S3A7ce8 *s3; u8 pad2[0x4c]; f32 f5c; u8 pad3[0x40]; u8 out[4]; } S0A7ce8;
    S0A7ce8 *s0 = (S0A7ce8 *)obj;
    S3A7ce8 *s3 = s0->s3;
    f32 scale = s0->f5c;
    f32 *pa = s3->a;
    f32 *pb = s3->b;
    s0->out[0] = (s8)(s32)(scale * (pb[0] + t * (pa[0] - pb[0])));
    s0->out[1] = (s8)(s32)(scale * (pb[1] + t * (pa[1] - pb[1])));
    s0->out[2] = (s8)(s32)(scale * (pb[2] + t * (pa[2] - pb[2])));
#endif
}

/* ---- Wave 1B 1-call functions ---- */

void av1_s72rn_002a2f48(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8) {
    av1_s72rn_c_002a2e30_v9u(a0, a1, a2, a3, a4, a5, a6, a7, a8);
}

void av1_s72rn_002a8610(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u16 a7, u32 a8) {
    av1_s72rn_c_002a8638_v9u(a0, a1, a2, a3, a4, a5, a6, a7, a8);
}

void av1_s72rn_002c12f0(u8 *obj) {
    av1_s72rn_c_002c1478_vpui(obj, 0xffffffffU, 0);
}

s32 av1_s72rn_002871d0(void **p) {
#if !defined(__mips__)
    void *v = AV1_S72RN_RD_PTR32(p, 0);
    if (v != NULL) {
        av1_s72rn_c_00218260_vp(v);
        return 1;
    }
    return 0;
#else
    if (*p != NULL) {
        av1_s72rn_c_00218260_vp(*p);
        return 1;
    }
    return 0;
#endif
}

s32 av1_s72rn_00287250(void **p) {
#if !defined(__mips__)
    void *v = AV1_S72RN_RD_PTR32(p, 0);
    if (v != NULL) { return av1_s72rn_c_002183c8_ip(v); }
    return 0;
#else
    s32 r;
    if (*p != NULL) {
        r = av1_s72rn_c_002183c8_ip(*p);
    } else {
        r = 0;
    }
    return r;
#endif
}

s32 av1_s72rn_00287280(void **p) {
#if !defined(__mips__)
    void *v = AV1_S72RN_RD_PTR32(p, 0);
    if (v != NULL) { return av1_s72rn_c_00218490_ip(v); }
    return 0;
#else
    s32 r;
    if (*p != NULL) {
        r = av1_s72rn_c_00218490_ip(*p);
    } else {
        r = 0;
    }
    return r;
#endif
}

void av1_s72rn_00288570(void **a0, void *a1) {
#if !defined(__mips__)
    if (a0 != NULL) { AV1_S72RN_WR_PTR32(a0, 0, a1); }
    else if (a1 != NULL) { av1_s72rn_c_00355698_vpi(a1, 3); }
#else
    if (a0 != NULL) { *a0 = a1; }
    else if (a1 != NULL) { av1_s72rn_c_00355698_vpi(a1, 3); }
#endif
}

void av1_s72rn_002a29c8(s32 idx) {
#if !defined(__mips__)
    void *p = AV1_S72RN_RD_PTR32(av1_s72rn_g_00440d10, 0x120 + idx * 4);
    if (p != NULL) { av1_s72rn_c_00394920_vpi(p, 0); }
#else
    typedef struct { u8 pad[0x120]; void *arr[64]; } G440d10S;
    extern G440d10S av1_s72rn_g_00440d10_s;
    void *p = av1_s72rn_g_00440d10_s.arr[idx];
    if (p != NULL) { av1_s72rn_c_00394920_vpi(p, 0); }
#endif
}

void av1_s72rn_002a2a00(s32 idx) {
#if !defined(__mips__)
    void *p = AV1_S72RN_RD_PTR32(av1_s72rn_g_00440d10, 0x120 + idx * 4);
    if (p != NULL) { av1_s72rn_c_00394918_vpi(p, 0); }
#else
    typedef struct { u8 pad[0x120]; void *arr[64]; } G440d10S;
    extern G440d10S av1_s72rn_g_00440d10_s;
    void *p = av1_s72rn_g_00440d10_s.arr[idx];
    if (p != NULL) { av1_s72rn_c_00394918_vpi(p, 0); }
#endif
}

void av1_s72rn_00297d98(u8 *obj) {
#if !defined(__mips__)
    void *p = AV1_S72RN_RD_PTR32(obj, 8);
    if (p != NULL) { av1_s72rn_c_0021d348_vp(p); }
    AV1_S72RN_WR_PTR32(obj, 8, NULL);
    AV1_S72RN_WR_PTR32(obj, 4, NULL);
#else
    if (*(void **)(obj + 8) != NULL) { av1_s72rn_c_0021d348_vp(*(void **)(obj + 8)); }
    *(void **)(obj + 4) = NULL;
    *(void **)(obj + 8) = NULL;
#endif
}

void *av1_s72rn_002826f0(const char *a0, s32 a1) {
#if !defined(__mips__)
    av1_s72rn_c_003821d0_vpppp(av1_s72rn_g_004376a0, av1_s72rn_g_004294a0,
                               (void *)(uintptr_t)(s64)a1, (void *)(uintptr_t)a0);
    return av1_s72rn_g_004376a0;
#else
    av1_s72rn_c_003821d0_vpppp((char *)av1_s72rn_g_004376a0, av1_s72rn_g_004294a0, a1, a0);
    return av1_s72rn_g_004376a0;
#endif
}

void av1_s72rn_00299e08(u8 *obj) {
#if !defined(__mips__)
    u8 *sub = AV1_S72RN_RD_PTR32(obj, 0x38);
    if (sub != NULL && AV1_S72RN_RD_F32(sub, 0x1c) < 10000.0f) { av1_s72rn_c_0023e978_vp(sub); }
#else
    u8 *sub = *(u8 **)(obj + 0x38);
    if (*(f32 *)(sub + 0x1c) < 10000.0f) { av1_s72rn_c_0023e978_vp(sub); }
#endif
}

void av1_s72rn_0029cf08(u32 handle) {
#if !defined(__mips__)
    u8 *tbl = AV1_S72RN_RD_PTR32(av1_s72rn_g_00440c98, 0);
    if (tbl != NULL) {
        u8 *e = tbl + (handle & 0xffffU) * 80U;
        if (AV1_S72RN_RD_U32(e, 0) == handle) { av1_s72rn_c_0029cf48_vp(e); }
    }
#else
    u8 *e = *(u8 **)av1_s72rn_g_00440c98 + (handle & 0xffffU) * 80U;
    if (*(u32 *)e == handle) { av1_s72rn_c_0029cf48_vp(e); }
#endif
}

void av1_s72rn_0029ff90(u32 handle) {
#if !defined(__mips__)
    u8 *tbl = AV1_S72RN_RD_PTR32(av1_s72rn_g_004412e8, 0);
    if (tbl != NULL) {
        u8 *e = tbl + (handle & 0xffffU) * 136U;
        if (AV1_S72RN_RD_U32(e, 4) == handle) { av1_s72rn_c_0029ff00_vp(e); }
    }
#else
    u8 *e = *(u8 **)av1_s72rn_g_004412e8 + (handle & 0xffffU) * 136U;
    if (*(u32 *)(e + 4) == handle) { av1_s72rn_c_0029ff00_vp(e); }
#endif
}

void av1_s72rn_002b33d0(void) {
#if !defined(__mips__)
    void *p = AV1_S72RN_RD_PTR32(av1_s72rn_g_00441408, 0x48);
    if (p != NULL) { av1_s72rn_c_0021d098_vp(p); }
    AV1_S72RN_WR_PTR32(av1_s72rn_g_00441408, 0x48, NULL);
    AV1_S72RN_WR_PTR32(av1_s72rn_g_00441408, 0x4c, NULL);
#else
    typedef struct { u8 pad[0x48]; void *f48; s32 f4c; } G441408S;
    extern G441408S av1_s72rn_g_00441408_s;
    G441408S *g = &av1_s72rn_g_00441408_s;
    if (g->f48 != NULL) {
        av1_s72rn_c_0021d098_vp(g->f48);
        g->f48 = NULL;
    }
    g->f4c = 0;
#endif
}

void av1_s72rn_002b7cb8(u32 handle) {
#if !defined(__mips__)
    u8 *tbl = AV1_S72RN_RD_PTR32(av1_s72rn_g_00441568, 0);
    if (tbl != NULL) {
        u8 *e = tbl + (handle & 0xffffU) * 140U;
        if (AV1_S72RN_RD_U32(e, 0) == handle) { av1_s72rn_c_002b79a8_vp(e); }
    }
#else
    u8 *e = *(u8 **)av1_s72rn_g_00441568 + (handle & 0xffffU) * 140U;
    if (*(u32 *)e == handle) { av1_s72rn_c_002b79a8_vp(e); }
#endif
}

void *av1_s72rn_002c5e30(void **obj, s32 val) {
#if !defined(__mips__)
    AV1_S72RN_WR_U32(obj, 0, (val == -1) ? av1_s72rn_c_00384098_uv() : (u32)val);
    return obj;
#else
    if (val == -1) {
        *(u32 *)obj = av1_s72rn_c_00384098_uv();
    } else {
        *(s32 *)obj = val;
    }
    return obj;
#endif
}

void *av1_s72rn_002c71d0(void *a0, void *a1, void *a2, void *a3) {
    void *out = a3;
    if (av1_s72rn_c_002cdb38_ipppp(a1, &out, a0, a2) != 0) { return NULL; }
    return out;
}

void *av1_s72rn_002c7188(void *a0, void *a1, void *a2, void *a3) {
    void *out = a3;
    if (av1_s72rn_c_002c70b0_ippppi(a1, &out, a0, a2, 9) != 0) { return NULL; }
    return out;
}

void av1_s72rn_00286ab0(u8 *obj) {
#if !defined(__mips__)
    if (AV1_S72RN_RD_PTR32(obj, 0x14) != NULL) {
        if (AV1_S72RN_RD_PTR32(obj, 0x18) != NULL) {
            av1_s72rn_c_0021b0d0_vpppp(AV1_S72RN_RD_PTR32(obj, 0x10),
                                       AV1_S72RN_RD_PTR32(obj, 0x14),
                                       AV1_S72RN_RD_PTR32(obj, 0x18), NULL);
        }
        AV1_S72RN_WR_PTR32(obj, 0x18, NULL);
    }
#else
    u8 *f14 = *(u8 **)(obj + 0x14);
    if (f14 != NULL) {
        u8 *f18 = *(u8 **)(obj + 0x18);
        if (f18 != NULL) {
            av1_s72rn_c_0021b0d0_vpppp(*(void **)(obj + 0x10), f14, f18, NULL);
        }
        *(void **)(obj + 0x18) = NULL;
    }
#endif
}

u32 av1_s72rn_002a7360(u32 handle, s32 clear) {
#if !defined(__mips__)
    u8 *tbl = AV1_S72RN_RD_PTR32(av1_s72rn_g_00440d1c, 0);
    if (tbl != NULL) {
        u8 *e = tbl + (handle & 0xffffU) * 196U;
        if (AV1_S72RN_RD_U32(e, 0) == handle) {
            if (clear == 0) { AV1_S72RN_WR_U32(e, 0xb4, 0U); }
            av1_s72rn_c_002a73b0_vp(e);
            return 1U;
        }
    }
    return 0U;
#else
    u8 *e = *(u8 **)av1_s72rn_g_00440d1c + (handle & 0xffffU) * 196U;
    if (*(u32 *)e != handle) { return 0U; }
    if (clear == 0) { *(u32 *)(e + 0xb4) = 0U; }
    av1_s72rn_c_002a73b0_vp(e);
    return 1U;
#endif
}

u32 av1_s72rn_002c7398(const u8 *p) {
#if !defined(__mips__)
    if (p == NULL) { return 0U; }
    if (av1_s72rn_c_00380bf0_ippi(p, av1_s72rn_ro_0042a0c8, 4) != 0) { return 0U; }
    return AV1_S72RN_RD_U32(p, 4);
#else
    if (p == NULL) { return 0U; }
    if (av1_s72rn_c_00380bf0_ippi(p, av1_s72rn_ro_0042a0c8, 4) != 0) { return 0U; }
    return *(const u32 *)(p + 4);
#endif
}

u32 av1_s72rn_0028b320(void *a0, u16 a1, void *a2) {
#if !defined(__mips__)
    u8 *p = (u8 *)av1_s72rn_c_0028d5c0_puipp(a1, a2, a0, NULL);
    return (p != NULL) ? (u32)AV1_S72RN_RD_U16(p, 0) : 0U;
#else
    typedef struct __attribute__((packed)) { u16 val; } PkU16;
    PkU16 *p = (PkU16 *)av1_s72rn_c_0028d5c0_puipp(a1, a2, a0, NULL);
    if (p != NULL) { return p->val; }
    return 0U;
#endif
}

void av1_s72rn_002877f0(s32 a0, u32 a1) {
#if !defined(__mips__)
    if (a1 == 0xffffU && a0 != 0) {
        AV1_S72RN_WR_F32(av1_s72rn_g_0043f9a0, 0x34, 0.95f);
        AV1_S72RN_WR_F32(av1_s72rn_g_0043f9a0, 0x38, 1.0f - 0.95f);
        AV1_S72RN_WR_S32(av1_s72rn_g_0043f9a0, 0x48, 100);
        av1_s72rn_c_00287848_vp(av1_s72rn_g_0043f9a0);
    }
#else
    if (a1 == 0xffffU && a0 != 0) {
        typedef struct { u8 pad[0x34]; f32 f34; f32 f38; u8 pad2[0xc]; s32 f48; } G43f9a0S;
        extern G43f9a0S av1_s72rn_g_0043f9a0_s;
        G43f9a0S *g = &av1_s72rn_g_0043f9a0_s;
        g->f34 = 0.95f;
        g->f38 = 1.0f - 0.95f;
        g->f48 = 100;
        av1_s72rn_c_00287848_vp(g);
    }
#endif
}

void av1_s72rn_0029b660(u32 a0) {
#if !defined(__mips__)
    u8 *p = AV1_S72RN_RD_PTR32(av1_s72rn_g_00440c8c, 0);
    u32 steps = 0U;
    while (p != NULL && steps < 4096U) {
        u8 *next = AV1_S72RN_RD_PTR32(p, 4);
        if (AV1_S72RN_RD_U32(p, 8) == a0) { av1_s72rn_c_0029cf48_vp(p); }
        p = next;
        steps++;
    }
#else
    u8 *p = *(u8 **)av1_s72rn_g_00440c8c;
    while (p != NULL) {
        u8 *cur = p;
        p = *(u8 **)(p + 4);
        if (*(u32 *)(cur + 8) == a0) { av1_s72rn_c_0029cf48_vp(cur); }
    }
#endif
}

void av1_s72rn_0029d7b8(u16 a0) {
#if !defined(__mips__)
    u8 *p = AV1_S72RN_RD_PTR32(av1_s72rn_g_004412dc, 0);
    u32 steps = 0U;
    while (p != NULL && steps < 4096U) {
        u8 *next = AV1_S72RN_RD_PTR32(p, 0x84);
        if (AV1_S72RN_RD_U16(p, 8) == a0) { av1_s72rn_c_0029ff00_vp(p); }
        p = next;
        steps++;
    }
#else
    u8 *p = *(u8 **)av1_s72rn_g_004412dc;
    while (p != NULL) {
        u8 *cur = p;
        p = *(u8 **)(p + 0x84);
        if (*(u16 *)(cur + 8) == a0) { av1_s72rn_c_0029ff00_vp(cur); }
    }
#endif
}

void av1_s72rn_002b0990(void *a0) {
#if !defined(__mips__)
    u8 *p = AV1_S72RN_RD_PTR32(av1_s72rn_g_00441158, 0);
    u32 steps = 0U;
    while (p != NULL && steps < 4096U) {
        av1_s72rn_c_002b04a0_vpfp(AV1_S72RN_RD_PTR32(p, 0xa0), 1.0f, a0);
        p = AV1_S72RN_RD_PTR32(p, 0);
        steps++;
    }
#else
    u8 *p = *(u8 **)av1_s72rn_g_00441158;
    while (p != NULL) {
        av1_s72rn_c_002b04a0_vpfp(*(void **)(p + 0xa0), 1.0f, a0);
        p = *(u8 **)p;
    }
#endif
}
