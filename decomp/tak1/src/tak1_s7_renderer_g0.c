#include "ps2_types.h"

/* Tak 1 (SLUS-20519) Sprint 7.1 Renderer / Scene / Scripts (-O2 -G0 -fno-common). */

#if !defined(__mips__)
#include <string.h>
extern u8 *av1_s7pr_ptr32_read(const void *slot);
extern void av1_s7pr_ptr32_write(void *slot, const void *ptr);
static inline u8 *av1_s7pr_rd_ptr64(const void *base, s32 off) {
    u8 *v; memcpy(&v, (const u8 *)base + off, sizeof(v)); return v;
}
static inline void av1_s7pr_wr_ptr64(void *base, s32 off, const void *p) {
    memcpy((u8 *)base + off, &p, sizeof(p));
}
static inline s32 av1_s7pr_rd_s32(const void *base, s32 off) {
    s32 v; memcpy(&v, (const u8 *)base + off, sizeof(v)); return v;
}
static inline u32 av1_s7pr_rd_u32(const void *base, s32 off) {
    u32 v; memcpy(&v, (const u8 *)base + off, sizeof(v)); return v;
}
static inline f32 av1_s7pr_rd_f32(const void *base, s32 off) {
    f32 v; memcpy(&v, (const u8 *)base + off, sizeof(v)); return v;
}
static inline void av1_s7pr_wr_u32(void *base, s32 off, u32 v) {
    memcpy((u8 *)base + off, &v, sizeof(v));
}
static inline void av1_s7pr_wr_f32(void *base, s32 off, f32 v) {
    memcpy((u8 *)base + off, &v, sizeof(v));
}
static inline s16 av1_s7pr_rd_s16(const void *base, s32 off) {
    s16 v; memcpy(&v, (const u8 *)base + off, sizeof(v)); return v;
}
static inline u16 av1_s7pr_rd_u16(const void *base, s32 off) {
    u16 v; memcpy(&v, (const u8 *)base + off, sizeof(v)); return v;
}
static inline void av1_s7pr_wr_u16(void *base, s32 off, u16 v) {
    memcpy((u8 *)base + off, &v, sizeof(v));
}
#define AV1_S7PR_RD_PTR32(b, o)    av1_s7pr_ptr32_read((const u8 *)(b) + (o))
#define AV1_S7PR_WR_PTR32(b, o, v) av1_s7pr_ptr32_write((u8 *)(b) + (o), (v))
#define AV1_S7PR_RD_PTR64(b, o)    av1_s7pr_rd_ptr64((b), (o))
#define AV1_S7PR_WR_PTR64(b, o, v) av1_s7pr_wr_ptr64((b), (o), (v))
#define AV1_S7PR_RD_S32(b, o)      av1_s7pr_rd_s32((b), (o))
#define AV1_S7PR_RD_U32(b, o)      av1_s7pr_rd_u32((b), (o))
#define AV1_S7PR_RD_F32(b, o)      av1_s7pr_rd_f32((b), (o))
#define AV1_S7PR_WR_U32(b, o, v)   av1_s7pr_wr_u32((b), (o), (v))
#define AV1_S7PR_WR_F32(b, o, v)   av1_s7pr_wr_f32((b), (o), (v))
#else
typedef struct Av1S7PrScriptSub1C {
    u8 pad0[0x20];
    u32 f20;
    u8 pad24[0x14];
    s32 f38;
} Av1S7PrScriptSub1C;
typedef struct Av1S7PrScriptObj {
    u8 pad0[8];
    s8 sp0;
    s8 sp1;
    s16 f0a;
    u32 f0c;
    u32 f10;
    s32 f14;
    u8 pad18[4];
    Av1S7PrScriptSub1C *sub;
    u32 *f20;
    u32 *f24;
    u32 *arr28;
    u8 *arr2c;
    u32 *arr30;
    u8 *arr34;
    u32 *arr38;
} Av1S7PrScriptObj;
typedef struct Av1S7PrSlot20 {
    u32 flags;
    u8 pad4[0x10];
} Av1S7PrSlot20;
typedef struct Av1S7PrScriptCtx {
    u8 pad0[0xf0];
    Av1S7PrScriptObj *objs[4];
    u32 pad100;
    u32 flags;
    u8 f108[8];
    Av1S7PrSlot20 slots[4];
} Av1S7PrScriptCtx;
#endif

extern u32 av1_s7pr_c_002c1660_up(void *);
extern u32 av1_s7pr_c_002c18e8_up(void *);
extern u32 av1_s7pr_c_002c1950_up(void *);

#if !defined(__mips__)
static inline u8 *av1_s7pr_script_step(u8 *ctx_p, s32 idx, u8 **pc_p) {
    u8 *obj = (ctx_p != NULL) ? AV1_S7PR_RD_PTR32(ctx_p, 0xf0 + idx * 4) : NULL;
    if (obj != NULL) {
        u8 *sub = AV1_S7PR_RD_PTR32(obj, 0x1c);
        if (sub != NULL && AV1_S7PR_RD_S32(sub, 0x38) != 0 && pc_p != NULL) {
            AV1_S7PR_WR_PTR64(pc_p, 0, AV1_S7PR_RD_PTR64(pc_p, 0) + 4);
        }
    }
    return obj;
}
#define AV1_S7PR_DEF_SP0_SUB(addr, d) \
    s32 av1_s7pr_##addr(u8 *ctx_p, s32 idx, u8 **pc_p) { \
        u8 *obj = av1_s7pr_script_step(ctx_p, idx, pc_p); \
        if (obj != NULL) { obj[8] = (u8)((s8)obj[8] + (d)); } \
        return 0; \
    }
#define AV1_S7PR_DEF_OP_CALL_F14(addr, cfn) \
    s32 av1_s7pr_##addr(u8 *ctx_p, s32 idx, u8 **pc_p) { \
        u8 *obj = av1_s7pr_script_step(ctx_p, idx, pc_p); \
        u32 r = cfn(ctx_p + 0x108); \
        if (obj != NULL) { AV1_S7PR_WR_U32(obj, 0x14, r); } \
        return 0; \
    }
#define AV1_S7PR_DEF_OP_DEREF_F32(addr, tag) \
    s32 av1_s7pr_##addr(u8 *ctx_p, s32 idx, u8 **pc_p) { \
        u8 *obj = av1_s7pr_script_step(ctx_p, idx, pc_p); \
        if (obj != NULL) { \
            s8 sp = (s8)obj[8]; \
            u8 *a30 = AV1_S7PR_RD_PTR32(obj, 0x30); \
            u8 *a34 = AV1_S7PR_RD_PTR32(obj, 0x34); \
            u8 *p = AV1_S7PR_RD_PTR32(a30, sp * 4); \
            a34[sp] = (tag); \
            AV1_S7PR_WR_F32(a30, sp * 4, AV1_S7PR_RD_F32(p, 0)); \
        } \
        return 0; \
    }
#define AV1_S7PR_DEF_OP_BR_F14(addr, cmp) \
    s32 av1_s7pr_##addr(u8 *ctx_p, s32 idx, u8 **pc_p) { \
        u8 *obj = av1_s7pr_script_step(ctx_p, idx, pc_p); \
        if (obj != NULL) { \
            s8 sp = (s8)obj[8]; \
            u8 *a30 = AV1_S7PR_RD_PTR32(obj, 0x30); \
            s32 val = AV1_S7PR_RD_S32(a30, sp * 4); \
            obj[8] = (u8)(sp - 1); \
            if (AV1_S7PR_RD_S32(obj, 0x14) cmp 0) { \
                u8 *sub = AV1_S7PR_RD_PTR32(obj, 0x1c); \
                u8 *base = (sub != NULL) ? AV1_S7PR_RD_PTR32(sub, 0x20) : NULL; \
                if (pc_p != NULL && base != NULL) { \
                    AV1_S7PR_WR_PTR64(pc_p, 0, base + (u32)val); \
                } \
            } \
        } \
        return 0; \
    }
#define AV1_S7PR_DEF_OP_POLL(addr, cfn) \
    s32 av1_s7pr_##addr(u8 *ctx_p, s32 idx, u8 **pc_p) { \
        u8 *obj = av1_s7pr_script_step(ctx_p, idx, pc_p); \
        if (cfn(ctx_p + 0x108) != 0U) { return 0; } \
        if (pc_p != NULL) { \
            AV1_S7PR_WR_PTR64(pc_p, 0, AV1_S7PR_RD_PTR64(pc_p, 0) - ((obj != NULL) ? 8 : 4)); \
        } \
        return 1; \
    }
#define AV1_S7PR_DEF_OP_JMP_COND(addr, cmp, val) \
    s32 av1_s7pr_##addr(u8 *ctx_p, s32 idx, u8 **pc_p) { \
        u8 *obj = av1_s7pr_script_step(ctx_p, idx, pc_p); \
        if (obj != NULL) { \
            u8 *a30 = AV1_S7PR_RD_PTR32(obj, 0x30); \
            s32 tgt = AV1_S7PR_RD_S32(a30, ((s8)obj[8]) * 4); \
            s32 cond = AV1_S7PR_RD_S32(a30, ((s8)obj[8] - 1) * 4); \
            obj[8] = (u8)((s8)obj[8] - 2); \
            if (cond cmp (val)) { \
                u8 *sub = AV1_S7PR_RD_PTR32(obj, 0x1c); \
                u8 *base = (sub != NULL) ? AV1_S7PR_RD_PTR32(sub, 0x20) : NULL; \
                if (pc_p != NULL && base != NULL) { \
                    AV1_S7PR_WR_PTR64(pc_p, 0, base + (u32)tgt); \
                } \
            } \
        } \
        return 0; \
    }
#define AV1_S7PR_DEF_OP_GOSUB_COND(addr, cmp, val) \
    s32 av1_s7pr_##addr(u8 *ctx_p, s32 idx, u8 **pc_p) { \
        u8 *obj = av1_s7pr_script_step(ctx_p, idx, pc_p); \
        if (obj != NULL) { \
            u8 *a30 = AV1_S7PR_RD_PTR32(obj, 0x30); \
            s32 tgt = AV1_S7PR_RD_S32(a30, ((s8)obj[8]) * 4); \
            s32 cond = AV1_S7PR_RD_S32(a30, ((s8)obj[8] - 1) * 4); \
            obj[8] = (u8)((s8)obj[8] - 2); \
            if (cond cmp (val)) { \
                u8 *a38 = AV1_S7PR_RD_PTR32(obj, 0x38); \
                u8 *sub = AV1_S7PR_RD_PTR32(obj, 0x1c); \
                u8 *base = (sub != NULL) ? AV1_S7PR_RD_PTR32(sub, 0x20) : NULL; \
                obj[9] = (u8)((s8)obj[9] + 1); \
                if (a38 != NULL && pc_p != NULL) { \
                    AV1_S7PR_WR_PTR32(a38, ((s8)obj[9]) * 4, AV1_S7PR_RD_PTR64(pc_p, 0)); \
                } \
                if (pc_p != NULL && base != NULL) { \
                    AV1_S7PR_WR_PTR64(pc_p, 0, base + (u32)tgt); \
                } \
            } \
        } \
        return 0; \
    }
#define AV1_S7PR_DEF_OP_SLOT_F14(addr, cfn) \
    s32 av1_s7pr_##addr(u8 *ctx_p, s32 idx, u8 **pc_p) { \
        u8 *obj = av1_s7pr_script_step(ctx_p, idx, pc_p); \
        if (obj != NULL) { \
            u8 *a30 = AV1_S7PR_RD_PTR32(obj, 0x30); \
            s32 slot_idx = AV1_S7PR_RD_S32(a30, ((s8)obj[8]) * 4); \
            obj[8] = (u8)((s8)obj[8] - 1); \
            AV1_S7PR_WR_U32(obj, 0x14, cfn(ctx_p + 0x108 + slot_idx * 20)); \
        } \
        return 0; \
    }
#define AV1_S7PR_DEF_OP_SLOT_POLL(addr, cfn) \
    s32 av1_s7pr_##addr(u8 *ctx_p, s32 idx, u8 **pc_p) { \
        u8 *obj = av1_s7pr_script_step(ctx_p, idx, pc_p); \
        s32 slot_idx = (obj != NULL) ? AV1_S7PR_RD_S32(AV1_S7PR_RD_PTR32(obj, 0x30), ((s8)obj[8]) * 4) : 0; \
        if (cfn(ctx_p + 0x108 + slot_idx * 20) != 0U) { \
            if (obj != NULL) { obj[8] = (u8)((s8)obj[8] - 1); } \
            return 0; \
        } \
        if (pc_p != NULL) { \
            AV1_S7PR_WR_PTR64(pc_p, 0, AV1_S7PR_RD_PTR64(pc_p, 0) - ((obj != NULL) ? 8 : 4)); \
        } \
        return 1; \
    }
#else
#define AV1_S7PR_DEF_SP0_SUB(addr, d) \
    s32 av1_s7pr_##addr(u8 *ctx_p, s32 idx, u8 **pc_p) { \
        Av1S7PrScriptCtx *ctx = (Av1S7PrScriptCtx *)ctx_p; \
        u32 **pc = (u32 **)pc_p; \
        Av1S7PrScriptObj *obj = ctx->objs[idx]; \
        if (obj != NULL && obj->sub->f38 != 0) { (*pc)++; } \
        obj->sp0 += (d); \
        return 0; \
    }
#define AV1_S7PR_DEF_OP_CALL_F14(addr, cfn) \
    s32 av1_s7pr_##addr(u8 *ctx_p, s32 idx, u8 **pc_p) { \
        Av1S7PrScriptCtx *ctx = (Av1S7PrScriptCtx *)ctx_p; \
        u32 **pc = (u32 **)pc_p; \
        Av1S7PrScriptObj *obj = ctx->objs[idx]; \
        if (obj != NULL && obj->sub->f38 != 0) { (*pc)++; } \
        ctx->objs[idx]->f14 = cfn(ctx->f108); \
        return 0; \
    }
#define AV1_S7PR_DEF_OP_DEREF_F32(addr, tag) \
    s32 av1_s7pr_##addr(u8 *ctx_p, s32 idx, u8 **pc_p) { \
        Av1S7PrScriptCtx *ctx = (Av1S7PrScriptCtx *)ctx_p; \
        u32 **pc = (u32 **)pc_p; \
        Av1S7PrScriptObj *obj = ctx->objs[idx]; \
        f32 *p; \
        if (obj != NULL && obj->sub->f38 != 0) { (*pc)++; } \
        p = (f32 *)obj->arr30[obj->sp0]; \
        obj->arr34[obj->sp0] = (tag); \
        ((f32 *)obj->arr30)[obj->sp0] = *p; \
        return 0; \
    }
#define AV1_S7PR_DEF_OP_BR_F14(addr, cmp) \
    s32 av1_s7pr_##addr(u8 *ctx_p, s32 idx, u8 **pc_p) { \
        Av1S7PrScriptCtx *ctx = (Av1S7PrScriptCtx *)ctx_p; \
        u32 **pc = (u32 **)pc_p; \
        Av1S7PrScriptObj *obj = ctx->objs[idx]; \
        s32 val; \
        Av1S7PrScriptObj *obj2; \
        if (obj != NULL && obj->sub->f38 != 0) { (*pc)++; } \
        val = (s32)obj->arr30[obj->sp0--]; \
        obj2 = ctx->objs[idx]; \
        if (obj2->f14 cmp 0) { \
            *pc = (u32 *)((obj2 != NULL ? obj2->sub->f20 : 0U) + val); \
        } \
        return 0; \
    }
#define AV1_S7PR_DEF_OP_POLL(addr, cfn) \
    s32 av1_s7pr_##addr(u8 *ctx_p, s32 idx, u8 **pc_p) { \
        Av1S7PrScriptCtx *ctx = (Av1S7PrScriptCtx *)ctx_p; \
        u32 **pc = (u32 **)pc_p; \
        Av1S7PrScriptObj *obj = ctx->objs[idx]; \
        s32 skipped = 0; \
        if (obj != NULL && obj->sub->f38 != 0) { skipped = 1; (*pc)++; } \
        if (cfn(ctx->f108) != 0U) { return 0; } \
        { \
            u32 *p = *pc; \
            *pc = p - 1; \
            if (skipped != 0) { *pc = p - 2; } \
        } \
        return 1; \
    }
#define AV1_S7PR_DEF_OP_JMP_COND(addr, cmp, val) \
    s32 av1_s7pr_##addr(u8 *ctx_p, s32 idx, u8 **pc_p) { \
        Av1S7PrScriptCtx *ctx = (Av1S7PrScriptCtx *)ctx_p; \
        u32 **pc = (u32 **)pc_p; \
        Av1S7PrScriptObj *obj = ctx->objs[idx]; \
        s32 target; \
        s32 cond; \
        if (obj != NULL && obj->sub->f38 != 0) { (*pc)++; } \
        target = (s32)obj->arr30[obj->sp0--]; \
        cond = (s32)obj->arr30[obj->sp0--]; \
        if (cond cmp (val)) { \
            Av1S7PrScriptObj *obj2 = ctx->objs[idx]; \
            *pc = (u32 *)((obj2 != NULL ? obj2->sub->f20 : 0U) + target); \
        } \
        return 0; \
    }
#define AV1_S7PR_DEF_OP_GOSUB_COND(addr, cmp, val) \
    s32 av1_s7pr_##addr(u8 *ctx_p, s32 idx, u8 **pc_p) { \
        Av1S7PrScriptCtx *ctx = (Av1S7PrScriptCtx *)ctx_p; \
        u32 **pc = (u32 **)pc_p; \
        Av1S7PrScriptObj *obj = ctx->objs[idx]; \
        s32 target; \
        s32 cond; \
        if (obj != NULL && obj->sub->f38 != 0) { (*pc)++; } \
        target = (s32)obj->arr30[obj->sp0--]; \
        cond = (s32)obj->arr30[obj->sp0--]; \
        if (cond cmp (val)) { \
            Av1S7PrScriptObj *obj2; \
            obj->arr38[++obj->sp1] = (u32)*pc; \
            obj2 = ctx->objs[idx]; \
            *pc = (u32 *)((obj2 != NULL ? obj2->sub->f20 : 0U) + target); \
        } \
        return 0; \
    }
#define AV1_S7PR_DEF_OP_SLOT_F14(addr, cfn) \
    s32 av1_s7pr_##addr(u8 *ctx_p, s32 idx, u8 **pc_p) { \
        Av1S7PrScriptCtx *ctx = (Av1S7PrScriptCtx *)ctx_p; \
        u32 **pc = (u32 **)pc_p; \
        Av1S7PrScriptObj *obj = ctx->objs[idx]; \
        s32 slot_idx; \
        if (obj != NULL && obj->sub->f38 != 0) { (*pc)++; } \
        slot_idx = (s32)obj->arr30[obj->sp0--]; \
        ctx->objs[idx]->f14 = cfn(ctx->f108 + slot_idx * 20); \
        return 0; \
    }
#define AV1_S7PR_DEF_OP_SLOT_POLL(addr, cfn) \
    s32 av1_s7pr_##addr(u8 *ctx_p, s32 idx, u8 **pc_p) { \
        Av1S7PrScriptCtx *ctx = (Av1S7PrScriptCtx *)ctx_p; \
        u32 **pc = (u32 **)pc_p; \
        Av1S7PrScriptObj *obj = ctx->objs[idx]; \
        s32 skipped = 0; \
        if (obj != NULL && obj->sub->f38 != 0) { skipped = 1; (*pc)++; } \
        if (cfn(ctx->f108 + (s32)obj->arr30[obj->sp0] * 20) != 0U) { \
            obj->sp0 -= 1; \
            return 0; \
        } \
        { \
            u32 *p = *pc; \
            *pc = p - 1; \
            if (skipped != 0) { *pc = p - 2; } \
        } \
        return 1; \
    }
#endif

AV1_S7PR_DEF_SP0_SUB(002b9c30, -3)
AV1_S7PR_DEF_SP0_SUB(002b9c78, -3)
AV1_S7PR_DEF_SP0_SUB(002ba408, -2)
AV1_S7PR_DEF_SP0_SUB(002ba450, -1)
AV1_S7PR_DEF_SP0_SUB(002ba498, -1)
AV1_S7PR_DEF_SP0_SUB(002ba550, -3)
AV1_S7PR_DEF_SP0_SUB(002ba598, -3)
AV1_S7PR_DEF_SP0_SUB(002ba5e0, -3)
AV1_S7PR_DEF_SP0_SUB(002ba660, -1)
AV1_S7PR_DEF_SP0_SUB(002ba6a8, -3)
AV1_S7PR_DEF_SP0_SUB(002ba6f0, -1)
AV1_S7PR_DEF_SP0_SUB(002ba738, -1)
AV1_S7PR_DEF_SP0_SUB(002ba780, -1)
AV1_S7PR_DEF_SP0_SUB(002ba870, -1)
AV1_S7PR_DEF_SP0_SUB(002ba8b8, -3)
AV1_S7PR_DEF_SP0_SUB(002ba900, -2)
AV1_S7PR_DEF_SP0_SUB(002ba948, -1)
AV1_S7PR_DEF_SP0_SUB(002bb268, -1)
AV1_S7PR_DEF_SP0_SUB(002bb2b0, -1)
AV1_S7PR_DEF_SP0_SUB(002bd060, -4)
AV1_S7PR_DEF_SP0_SUB(002bd4b0, -5)

s32 av1_s7pr_002ba330(u8 *ctx_p, s32 idx, u8 **pc_p) {
#if !defined(__mips__)
    u8 *obj = av1_s7pr_script_step(ctx_p, idx, pc_p);
    if (obj != NULL) {
        s8 sp = (s8)obj[8];
        u8 *a30 = AV1_S7PR_RD_PTR32(obj, 0x30);
        obj[8] = (u8)(sp - 1);
        AV1_S7PR_WR_U32(ctx_p, 0x104, AV1_S7PR_RD_U32(ctx_p, 0x104) | AV1_S7PR_RD_U32(a30, sp * 4));
    }
    return 0;
#else
    Av1S7PrScriptCtx *ctx = (Av1S7PrScriptCtx *)ctx_p;
    u32 **pc = (u32 **)pc_p;
    Av1S7PrScriptObj *obj = ctx->objs[idx];
    if (obj != NULL && obj->sub->f38 != 0) { (*pc)++; }
    ctx->flags |= obj->arr30[obj->sp0--];
    return 0;
#endif
}

AV1_S7PR_DEF_OP_CALL_F14(002bacc0, av1_s7pr_c_002c1660_up)
AV1_S7PR_DEF_OP_CALL_F14(002baf08, av1_s7pr_c_002c18e8_up)
AV1_S7PR_DEF_OP_CALL_F14(002bb0d8, av1_s7pr_c_002c1950_up)
AV1_S7PR_DEF_OP_DEREF_F32(002bb448, 1U)
AV1_S7PR_DEF_OP_DEREF_F32(002bb4c0, 1U)
AV1_S7PR_DEF_OP_DEREF_F32(002bb538, 2U)
AV1_S7PR_DEF_OP_BR_F14(002b9e18, !=)
AV1_S7PR_DEF_OP_BR_F14(002baaa0, !=)
AV1_S7PR_DEF_OP_BR_F14(002b9ea0, ==)
AV1_S7PR_DEF_OP_BR_F14(002b9f28, ==)
AV1_S7PR_DEF_OP_POLL(002ba2a8, av1_s7pr_c_002c18e8_up)
AV1_S7PR_DEF_OP_POLL(002ba7e8, av1_s7pr_c_002c1950_up)
AV1_S7PR_DEF_OP_JMP_COND(002bc718, ==, -1)
AV1_S7PR_DEF_OP_JMP_COND(002bc7c0, ==, 1)
AV1_S7PR_DEF_OP_JMP_COND(002bc868, !=, 1)
AV1_S7PR_DEF_OP_JMP_COND(002bc910, !=, -1)
AV1_S7PR_DEF_OP_GOSUB_COND(002bcb48, ==, -1)
AV1_S7PR_DEF_OP_GOSUB_COND(002bcc10, ==, 1)
AV1_S7PR_DEF_OP_GOSUB_COND(002bccd8, !=, 1)
AV1_S7PR_DEF_OP_GOSUB_COND(002bcda0, !=, -1)
AV1_S7PR_DEF_OP_SLOT_F14(002bd118, av1_s7pr_c_002c18e8_up)
AV1_S7PR_DEF_OP_SLOT_F14(002bd6b8, av1_s7pr_c_002c1660_up)
AV1_S7PR_DEF_OP_SLOT_POLL(002bd2a0, av1_s7pr_c_002c18e8_up)
AV1_S7PR_DEF_OP_SLOT_POLL(002bd4f8, av1_s7pr_c_002c1950_up)
/* Wave 2A: 52 additional 100%-matched Script VM functions */

extern void av1_s7pr_00288bb0(u8 *ctx_p, s32 slot);
extern s32 av1_s7pr_002bdf00(void *obj, u32 a1);
extern s32 av1_s7pr_002bdf10(void *obj, u32 a1);
extern void av1_s7pr_002be7c0(void *obj, s32 idx);
extern void av1_s7pr_c_0021d348_vp(void *p);
extern u32 av1_s7pr_strlen_00381438(const char *s);
extern void *av1_s7pr_0021ca78(u32 sz, s32 align, s32 zero);
extern char *av1_s7pr_strcpy_0038131c(char *dst, const char *src);
extern void av1_s7pr_002be028(u8 *ctx_p, s32 slot, void *p, s32 is4, s32 is3);

AV1_S7PR_DEF_OP_BR_F14(002ba990, <=)
AV1_S7PR_DEF_OP_BR_F14(002baa18, <)
AV1_S7PR_DEF_OP_BR_F14(002bab28, >=)
AV1_S7PR_DEF_OP_BR_F14(002babb0, >)
AV1_S7PR_DEF_OP_JMP_COND(002bc5d8, !=, 0)
AV1_S7PR_DEF_OP_JMP_COND(002bc678, ==, 0)
AV1_S7PR_DEF_OP_GOSUB_COND(002bc9b8, !=, 0)
AV1_S7PR_DEF_OP_GOSUB_COND(002bca80, ==, 0)

#if !defined(__mips__)
s32 av1_s7pr_002b8c70(u8 *ctx_p) {
    s32 i;
    s32 ret = 0;
    for (i = 0; i < 4; i++) {
        if (AV1_S7PR_RD_PTR32(ctx_p, 0xf0 + i * 4) != NULL) { ret = 1; }
    }
    return ret;
}

void av1_s7pr_002b8e48(u32 base, u8 *obj) {
    u8 *arr = AV1_S7PR_RD_PTR32(obj, 0x38);
    s32 i = (s8)obj[9];
    for (; i >= 0; i--) {
        AV1_S7PR_WR_U32(arr, i * 4, AV1_S7PR_RD_U32(arr, i * 4) - base);
    }
}

void av1_s7pr_002b8e88(u32 base, u8 *obj) {
    u8 *arr = AV1_S7PR_RD_PTR32(obj, 0x38);
    s32 i = (s8)obj[9];
    for (; i >= 0; i--) {
        AV1_S7PR_WR_U32(arr, i * 4, base + AV1_S7PR_RD_U32(arr, i * 4));
    }
}

s32 av1_s7pr_002b98c0(u8 *ctx_p, s32 idx, u8 **pc_p) {
    (void)av1_s7pr_script_step(ctx_p, idx, pc_p);
    av1_s7pr_00288bb0(ctx_p, 0);
    return 0;
}

s32 av1_s7pr_002bad38(u8 *ctx_p, s32 idx, u8 **pc_p) {
    u8 *obj;
    (void)av1_s7pr_script_step(ctx_p, idx, pc_p);
    obj = AV1_S7PR_RD_PTR32(ctx_p, 0xf0 + idx * 4);
    AV1_S7PR_WR_U32(obj, 0x14, (u32)(u16)av1_s7pr_rd_s16(obj, 0xa));
    return 0;
}

s32 av1_s7pr_002bc068(u8 *ctx_p, s32 idx, u8 **pc_p) {
    u8 *obj = av1_s7pr_script_step(ctx_p, idx, pc_p);
    s8 sp = (s8)obj[8];
    u8 *a30 = AV1_S7PR_RD_PTR32(obj, 0x30);
    AV1_S7PR_WR_U32(a30, sp * 4, ~AV1_S7PR_RD_U32(a30, sp * 4));
    return 0;
}

s32 av1_s7pr_002bcf78(u8 *ctx_p, s32 idx, u8 **pc_p) {
    u8 *obj = av1_s7pr_script_step(ctx_p, idx, pc_p);
    s8 sp1;
    u8 *a38;
    if (obj == NULL) { return 0; }
    sp1 = (s8)obj[9];
    a38 = AV1_S7PR_RD_PTR32(obj, 0x38);
    obj[9] = (u8)(sp1 - 1);
    if (pc_p != NULL && a38 != NULL) {
        AV1_S7PR_WR_PTR64(pc_p, 0, AV1_S7PR_RD_PTR32(a38, sp1 * 4));
    }
    return 0;
}

s32 av1_s7pr_002bda10(u8 *ctx_p, s32 idx, u8 **pc_p) {
    u8 *obj = av1_s7pr_script_step(ctx_p, idx, pc_p);
    obj[9] = (u8)((s8)obj[9] - 1);
    return 0;
}

u32 av1_s7pr_002be150(u8 *ctx_p, s32 idx, u8 *out_is_t4) {
    u8 *obj = AV1_S7PR_RD_PTR32(ctx_p, 0xf0 + idx * 4);
    s8 sp = (s8)obj[8];
    u8 *a34 = AV1_S7PR_RD_PTR32(obj, 0x34);
    u8 *a30 = AV1_S7PR_RD_PTR32(obj, 0x30);
    *out_is_t4 = (a34[sp] == 4U) ? 1U : 0U;
    obj[8] = (u8)(sp - 1);
    return AV1_S7PR_RD_U32(a30, sp * 4);
}

void av1_s7pr_002be330(u8 *ctx_p, s32 idx, s32 vidx) {
    u8 *obj = AV1_S7PR_RD_PTR32(ctx_p, 0xf0 + idx * 4);
    s8 sp = (s8)((s8)obj[8] + 1);
    u8 *a28 = AV1_S7PR_RD_PTR32(obj, 0x28);
    u8 *a2c = AV1_S7PR_RD_PTR32(obj, 0x2c);
    u8 *a30 = AV1_S7PR_RD_PTR32(obj, 0x30);
    u8 *a34 = AV1_S7PR_RD_PTR32(obj, 0x34);
    obj[8] = (u8)sp;
    AV1_S7PR_WR_F32(a30, sp * 4, AV1_S7PR_RD_F32(a28, vidx * 4));
    a34[sp] = a2c[vidx];
}

u8 *av1_s7pr_002be678(u8 *ctx_p, s32 idx, u32 arg) {
    u8 *obj = AV1_S7PR_RD_PTR32(ctx_p, 0xf0 + idx * 4);
    s32 vidx = av1_s7pr_002bdf10(obj, arg);
    return AV1_S7PR_RD_PTR32(obj, 0x28) + vidx * 4;
}

void av1_s7pr_002b8838(u8 *ctx_p, s32 idx, s32 vidx) {
    u8 *o1 = (ctx_p != NULL) ? AV1_S7PR_RD_PTR32(ctx_p, 0xf0 + idx * 4) : NULL;
    if (o1 != NULL) {
        u8 *sub = AV1_S7PR_RD_PTR32(o1, 0x1c);
        u8 *tbl = (sub != NULL) ? AV1_S7PR_RD_PTR32(sub, 0x20) : NULL;
        u32 val = (tbl != NULL) ? AV1_S7PR_RD_U32(tbl, vidx * 4) : 0U;
        AV1_S7PR_WR_PTR32(o1, 0x0c, (tbl != NULL) ? (tbl + val) : NULL);
        AV1_S7PR_WR_U32(o1, 0x10, 0U);
    }
}

s32 av1_s7pr_002b9cc0(u8 *ctx_p, s32 idx, u8 **pc_p) {
    u8 *obj = av1_s7pr_script_step(ctx_p, idx, pc_p);
    s8 sp;
    u8 *a30;
    u32 off;
    u8 *o2;
    u8 *sub;
    u8 *base;
    if (obj == NULL) { return 0; }
    sp = (s8)obj[8];
    a30 = AV1_S7PR_RD_PTR32(obj, 0x30);
    off = (a30 != NULL) ? AV1_S7PR_RD_U32(a30, sp * 4) : 0U;
    o2 = AV1_S7PR_RD_PTR32(ctx_p, 0xf0 + idx * 4);
    sub = (o2 != NULL) ? AV1_S7PR_RD_PTR32(o2, 0x1c) : NULL;
    base = (sub != NULL) ? AV1_S7PR_RD_PTR32(sub, 0x20) : NULL;
    obj[8] = (u8)(sp - 1);
    if (pc_p != NULL && base != NULL) {
        AV1_S7PR_WR_PTR64(pc_p, 0, base + off);
    }
    return 0;
}

s32 av1_s7pr_002b9fb0(u8 *ctx_p, s32 idx, u8 **pc_p) {
    u8 *obj = av1_s7pr_script_step(ctx_p, idx, pc_p);
    s8 sp = (s8)obj[8];
    u8 *a30 = AV1_S7PR_RD_PTR32(obj, 0x30);
    u16 v = (u16)AV1_S7PR_RD_U32(a30, sp * 4);
    obj[8] = (u8)(sp - 1);
    av1_s7pr_wr_u16(AV1_S7PR_RD_PTR32(ctx_p, 0xf0 + idx * 4), 0xa, v);
    return 0;
}

s32 av1_s7pr_002ba020(u8 *ctx_p, s32 idx, u8 **pc_p) {
    u8 *obj = (ctx_p != NULL) ? AV1_S7PR_RD_PTR32(ctx_p, 0xf0 + idx * 4) : NULL;
    s32 skipped = 0;
    if (obj != NULL) {
        u8 *sub = AV1_S7PR_RD_PTR32(obj, 0x1c);
        if (sub != NULL && AV1_S7PR_RD_S32(sub, 0x38) != 0 && pc_p != NULL) {
            skipped = 1;
            AV1_S7PR_WR_PTR64(pc_p, 0, AV1_S7PR_RD_PTR64(pc_p, 0) + 4);
        }
    }
    if ((AV1_S7PR_RD_U32(ctx_p, 0x104) & 0x01000000U) != 0U) {
        if (obj != NULL) { AV1_S7PR_WR_U32(obj, 0x14, 1U); }
        return 0;
    }
    if (pc_p != NULL) {
        AV1_S7PR_WR_PTR64(pc_p, 0, AV1_S7PR_RD_PTR64(pc_p, 0) - (skipped ? 8 : 4));
    }
    if (obj != NULL) { AV1_S7PR_WR_U32(obj, 0x14, 0U); }
    return 1;
}

s32 av1_s7pr_002ba398(u8 *ctx_p, s32 idx, u8 **pc_p) {
    u8 *obj = av1_s7pr_script_step(ctx_p, idx, pc_p);
    s8 sp = (s8)obj[8];
    u8 *a30 = AV1_S7PR_RD_PTR32(obj, 0x30);
    u32 v = AV1_S7PR_RD_U32(a30, sp * 4);
    obj[8] = (u8)(sp - 1);
    AV1_S7PR_WR_U32(ctx_p, 0x104, AV1_S7PR_RD_U32(ctx_p, 0x104) & ~v);
    return 0;
}

s32 av1_s7pr_002bad98(u8 *ctx_p, s32 idx, u8 **pc_p) {
    u8 *obj = av1_s7pr_script_step(ctx_p, idx, pc_p);
    s8 sp = (s8)obj[8];
    u8 *a30 = AV1_S7PR_RD_PTR32(obj, 0x30);
    s32 v = AV1_S7PR_RD_S32(a30, sp * 4);
    u8 *o2 = AV1_S7PR_RD_PTR32(ctx_p, 0xf0 + idx * 4);
    obj[8] = (u8)(sp - 1);
    AV1_S7PR_WR_U32(o2, 0x14, (u32)(AV1_S7PR_RD_S32(o2, 0x14) - v));
    return 0;
}

s32 av1_s7pr_002bae10(u8 *ctx_p, s32 idx, u8 **pc_p) {
    u8 *obj = av1_s7pr_script_step(ctx_p, idx, pc_p);
    s8 sp = (s8)obj[8];
    u8 *a30 = AV1_S7PR_RD_PTR32(obj, 0x30);
    u32 v = AV1_S7PR_RD_U32(a30, sp * 4);
    u8 *o2 = AV1_S7PR_RD_PTR32(ctx_p, 0xf0 + idx * 4);
    obj[8] = (u8)(sp - 1);
    AV1_S7PR_WR_U32(o2, 0x14, AV1_S7PR_RD_U32(ctx_p, 0x104) & v);
    return 0;
}

s32 av1_s7pr_002bae88(u8 *ctx_p, s32 idx, u8 **pc_p) {
    u8 *obj = av1_s7pr_script_step(ctx_p, idx, pc_p);
    s8 sp = (s8)obj[8];
    u8 *a30 = AV1_S7PR_RD_PTR32(obj, 0x30);
    s16 v = av1_s7pr_rd_s16(a30, sp * 4);
    u8 *o2 = AV1_S7PR_RD_PTR32(ctx_p, 0xf0 + idx * 4);
    obj[8] = (u8)(sp - 1);
    AV1_S7PR_WR_U32(o2, 0x14, ((av1_s7pr_rd_s16(o2, 0xa) & 0xff00) == v) ? 1U : 0U);
    return 0;
}

s32 av1_s7pr_002bb350(u8 *ctx_p, s32 idx, u8 **pc_p) {
    u8 *obj = av1_s7pr_script_step(ctx_p, idx, pc_p);
    s8 sp = (s8)((s8)obj[8] + 1);
    u8 *o2 = AV1_S7PR_RD_PTR32(ctx_p, 0xf0 + idx * 4);
    u8 *a30 = AV1_S7PR_RD_PTR32(obj, 0x30);
    u8 *a34 = AV1_S7PR_RD_PTR32(obj, 0x34);
    obj[8] = (u8)sp;
    a34[sp] = 1U;
    AV1_S7PR_WR_U32(a30, sp * 4, AV1_S7PR_RD_U32(o2, 0x14));
    return 0;
}

s32 av1_s7pr_002bb3d8(u8 *ctx_p, s32 idx, u8 **pc_p) {
    u8 *obj = av1_s7pr_script_step(ctx_p, idx, pc_p);
    s8 sp = (s8)obj[8];
    u8 *a30 = AV1_S7PR_RD_PTR32(obj, 0x30);
    u32 v = AV1_S7PR_RD_U32(a30, sp * 4);
    obj[8] = (u8)(sp - 1);
    AV1_S7PR_WR_U32(AV1_S7PR_RD_PTR32(ctx_p, 0xf0 + idx * 4), 0x14, v);
    return 0;
}

s32 av1_s7pr_002bb750(u8 *ctx_p, s32 idx, u8 **pc_p) {
    u8 *obj = av1_s7pr_script_step(ctx_p, idx, pc_p);
    s8 sp = (s8)obj[8];
    u8 *a30 = AV1_S7PR_RD_PTR32(obj, 0x30);
    u8 *a34 = AV1_S7PR_RD_PTR32(obj, 0x34);
    if (a34[sp] == 4U) {
        u8 *p = AV1_S7PR_RD_PTR32(a30, sp * 4);
        if (p != NULL) { av1_s7pr_c_0021d348_vp(p); }
    }
    AV1_S7PR_WR_U32(a30, sp * 4, 0U);
    obj[8] = (u8)(sp - 1);
    return 0;
}

s32 av1_s7pr_002bb800(u8 *ctx_p, s32 idx, u8 **pc_p) {
    u8 *obj = av1_s7pr_script_step(ctx_p, idx, pc_p);
    s8 sp = (s8)obj[8];
    u8 *a30 = AV1_S7PR_RD_PTR32(obj, 0x30);
    u8 *a34 = AV1_S7PR_RD_PTR32(obj, 0x34);
    s32 n = AV1_S7PR_RD_S32(a30, sp * 4);
    s8 top = (s8)(sp - 1);
    f32 ftmp = AV1_S7PR_RD_F32(a30, top * 4);
    u8 ttmp = a34[top];
    obj[8] = (u8)top;
    AV1_S7PR_WR_F32(a30, top * 4, AV1_S7PR_RD_F32(a30, (top - n) * 4));
    AV1_S7PR_WR_F32(a30, (top - n) * 4, ftmp);
    a34[top] = a34[top - n];
    a34[top - n] = ttmp;
    return 0;
}

s32 av1_s7pr_002bb8a8(u8 *ctx_p, s32 idx, u8 **pc_p) {
    u8 *obj = av1_s7pr_script_step(ctx_p, idx, pc_p);
    s8 sp = (s8)obj[8];
    u8 *a30 = AV1_S7PR_RD_PTR32(obj, 0x30);
    u8 *a34 = AV1_S7PR_RD_PTR32(obj, 0x34);
    s32 n = AV1_S7PR_RD_S32(a30, sp * 4);
    s8 top = (s8)(sp - 1);
    AV1_S7PR_WR_F32(a30, (top + 1) * 4, AV1_S7PR_RD_F32(a30, (top - n) * 4));
    a34[top + 1] = a34[top - n];
    obj[8] = (u8)(top + 1);
    return 0;
}

s32 av1_s7pr_002bb950(u8 *ctx_p, s32 idx, u8 **pc_p) {
    u8 *obj = av1_s7pr_script_step(ctx_p, idx, pc_p);
    u8 *pc = AV1_S7PR_RD_PTR64(pc_p, 0);
    u32 a1 = AV1_S7PR_RD_U32(pc, 0);
    u8 *a2c = AV1_S7PR_RD_PTR32(obj, 0x2c);
    u8 *a30 = AV1_S7PR_RD_PTR32(obj, 0x30);
    u8 *a34 = AV1_S7PR_RD_PTR32(obj, 0x34);
    s32 pval;
    s8 sp;
    AV1_S7PR_WR_PTR64(pc_p, 0, pc + 4);
    pval = av1_s7pr_002bdf00(obj, a1);
    sp = (s8)((s8)obj[8] + 1);
    obj[8] = (u8)sp;
    AV1_S7PR_WR_U32(a30, sp * 4, (u32)pval);
    a34[sp] = a2c[a1];
    return 0;
}

s32 av1_s7pr_002bba00(u8 *ctx_p, s32 idx, u8 **pc_p) {
    u8 *obj = av1_s7pr_script_step(ctx_p, idx, pc_p);
    u8 *pc = AV1_S7PR_RD_PTR64(pc_p, 0);
    u32 a1 = AV1_S7PR_RD_U32(pc, 0);
    u8 *a30 = AV1_S7PR_RD_PTR32(obj, 0x30);
    s8 sp;
    AV1_S7PR_WR_PTR64(pc_p, 0, pc + 4);
    (void)av1_s7pr_002bdf00(obj, a1);
    av1_s7pr_002be7c0(obj, (s32)a1);
    sp = (s8)obj[8];
    (void)AV1_S7PR_RD_F32(a30, sp * 4);
    obj[8] = (u8)(sp - 1);
    return 0;
}

#define AV1_S7PR_HOST_BIN(addr, op) \
s32 av1_s7pr_##addr(u8 *ctx_p, s32 idx, u8 **pc_p) { \
    u8 *obj = av1_s7pr_script_step(ctx_p, idx, pc_p); \
    s8 sp = (s8)obj[8]; \
    s8 nsp = (s8)(sp - 1); \
    u8 *a30 = AV1_S7PR_RD_PTR32(obj, 0x30); \
    u8 *a34 = AV1_S7PR_RD_PTR32(obj, 0x34); \
    u8 rt = a34[sp]; \
    u8 lt = a34[nsp]; \
    obj[8] = (u8)nsp; \
    if (rt == lt && rt == 1U) { \
        AV1_S7PR_WR_U32(a30, nsp * 4, (u32)(AV1_S7PR_RD_S32(a30, nsp * 4) op AV1_S7PR_RD_S32(a30, sp * 4))); \
        a34[nsp] = 1U; \
    } else { \
        f32 lf = (lt == 1U) ? (f32)AV1_S7PR_RD_S32(a30, nsp * 4) : AV1_S7PR_RD_F32(a30, nsp * 4); \
        f32 rf = (rt == 1U) ? (f32)AV1_S7PR_RD_S32(a30, sp * 4) : AV1_S7PR_RD_F32(a30, sp * 4); \
        AV1_S7PR_WR_F32(a30, nsp * 4, lf op rf); \
        a34[nsp] = 2U; \
    } \
    return 0; \
}
AV1_S7PR_HOST_BIN(002bbab0, +)
AV1_S7PR_HOST_BIN(002bbba0, -)
AV1_S7PR_HOST_BIN(002bbc90, *)

s32 av1_s7pr_002bc420(u8 *ctx_p, s32 idx, u8 **pc_p) {
    u8 *obj = av1_s7pr_script_step(ctx_p, idx, pc_p);
    s8 sp = (s8)obj[8];
    u8 *a30 = AV1_S7PR_RD_PTR32(obj, 0x30);
    u8 *a34 = AV1_S7PR_RD_PTR32(obj, 0x34);
    if (a34[sp] != 2U) {
        AV1_S7PR_WR_F32(a30, sp * 4, (f32)AV1_S7PR_RD_S32(a30, sp * 4));
        a34[sp] = 2U;
    }
    return 0;
}

s32 av1_s7pr_002bcee8(u8 *ctx_p, s32 idx, u8 **pc_p) {
    u8 *obj = av1_s7pr_script_step(ctx_p, idx, pc_p);
    s8 sp;
    s8 sp1;
    u8 *a30;
    u8 *a38;
    u32 off;
    u8 *sub;
    u8 *base;
    if (obj == NULL) { return 0; }
    sp = (s8)obj[8];
    sp1 = (s8)((s8)obj[9] + 1);
    a30 = AV1_S7PR_RD_PTR32(obj, 0x30);
    a38 = AV1_S7PR_RD_PTR32(obj, 0x38);
    off = (a30 != NULL) ? AV1_S7PR_RD_U32(a30, sp * 4) : 0U;
    sub = AV1_S7PR_RD_PTR32(obj, 0x1c);
    base = (sub != NULL) ? AV1_S7PR_RD_PTR32(sub, 0x20) : NULL;
    obj[8] = (u8)(sp - 1);
    obj[9] = (u8)sp1;
    if (a38 != NULL && pc_p != NULL) {
        AV1_S7PR_WR_PTR32(a38, sp1 * 4, AV1_S7PR_RD_PTR64(pc_p, 0));
    }
    if (pc_p != NULL && base != NULL) {
        AV1_S7PR_WR_PTR64(pc_p, 0, base + off);
    }
    return 0;
}

s32 av1_s7pr_002bcfd8(u8 *ctx_p, s32 idx, u8 **pc_p) {
    u8 *obj = av1_s7pr_script_step(ctx_p, idx, pc_p);
    s8 sp = (s8)obj[8];
    u8 *a30 = AV1_S7PR_RD_PTR32(obj, 0x30);
    f32 v = AV1_S7PR_RD_F32(a30, sp * 4);
    obj[8] = (u8)(sp - 1);
    AV1_S7PR_WR_U32(AV1_S7PR_RD_PTR32(ctx_p, 0xf0 + idx * 4), 0x10, (u32)(s32)(v * 300.0f + 0.5f));
    return 1;
}

s32 av1_s7pr_002bd0a8(u8 *ctx_p, s32 idx, u8 **pc_p) {
    u8 *obj = av1_s7pr_script_step(ctx_p, idx, pc_p);
    s8 sp = (s8)obj[8];
    u8 *a30 = AV1_S7PR_RD_PTR32(obj, 0x30);
    s32 s = AV1_S7PR_RD_S32(a30, sp * 4);
    obj[8] = (u8)(sp - 1);
    av1_s7pr_00288bb0(ctx_p, s);
    return 0;
}

s32 av1_s7pr_002bd5c0(u8 *ctx_p, s32 idx, u8 **pc_p) {
    u8 *obj = av1_s7pr_script_step(ctx_p, idx, pc_p);
    s8 sp = (s8)obj[8];
    u8 *a30 = AV1_S7PR_RD_PTR32(obj, 0x30);
    s32 s = AV1_S7PR_RD_S32(a30, sp * 4);
    s32 off = 0x110 + s * 20;
    obj[8] = (u8)(sp - 1);
    AV1_S7PR_WR_U32(ctx_p, off, AV1_S7PR_RD_U32(ctx_p, off) | 1U);
    return 0;
}

s32 av1_s7pr_002bd638(u8 *ctx_p, s32 idx, u8 **pc_p) {
    u8 *obj = av1_s7pr_script_step(ctx_p, idx, pc_p);
    s8 sp = (s8)obj[8];
    u8 *a30 = AV1_S7PR_RD_PTR32(obj, 0x30);
    s32 s = AV1_S7PR_RD_S32(a30, sp * 4);
    s32 off = 0x110 + s * 20;
    obj[8] = (u8)(sp - 1);
    AV1_S7PR_WR_U32(ctx_p, off, AV1_S7PR_RD_U32(ctx_p, off) & ~1U);
    return 0;
}

s32 av1_s7pr_002bdac0(u8 *ctx_p, s32 idx, u8 **pc_p) {
    u8 *obj = av1_s7pr_script_step(ctx_p, idx, pc_p);
    u8 *pc = AV1_S7PR_RD_PTR64(pc_p, 0);
    u32 v = AV1_S7PR_RD_U32(pc, 0);
    s8 sp1 = (s8)((s8)obj[9] + 1);
    u8 *a38 = AV1_S7PR_RD_PTR32(obj, 0x38);
    s32 ptrval;
    AV1_S7PR_WR_PTR64(pc_p, 0, pc + 4);
    ptrval = av1_s7pr_002bdf00(obj, v);
    obj[9] = (u8)sp1;
    AV1_S7PR_WR_U32(a38, sp1 * 4, (u32)ptrval);
    return 0;
}

s32 av1_s7pr_002bdb48(u8 *ctx_p, s32 idx, u8 **pc_p) {
    u8 *obj = av1_s7pr_script_step(ctx_p, idx, pc_p);
    u8 *pc = AV1_S7PR_RD_PTR64(pc_p, 0);
    u32 v = AV1_S7PR_RD_U32(pc, 0);
    s8 sp1 = (s8)obj[9];
    u8 *a38 = AV1_S7PR_RD_PTR32(obj, 0x38);
    AV1_S7PR_WR_PTR64(pc_p, 0, pc + 4);
    (void)av1_s7pr_002bdf00(obj, v);
    (void)AV1_S7PR_RD_F32(a38, sp1 * 4);
    obj[9] = (u8)(sp1 - 1);
    return 0;
}

s32 av1_s7pr_002bdce0(u8 *ctx_p, s32 idx, u8 **pc_p) {
    u8 *obj = av1_s7pr_script_step(ctx_p, idx, pc_p);
    s8 sp = (s8)obj[8];
    u8 *a30 = AV1_S7PR_RD_PTR32(obj, 0x30);
    u8 v = a30[sp * 4];
    u8 *o2 = AV1_S7PR_RD_PTR32(ctx_p, 0xf0 + idx * 4);
    u16 cur = av1_s7pr_rd_u16(o2, 0xa);
    obj[8] = (u8)(sp - 1);
    av1_s7pr_wr_u16(o2, 0xa, (u16)((cur & 0xff00U) + v));
    return 0;
}

s32 av1_s7pr_002bdd58(u8 *ctx_p, s32 idx, u8 **pc_p) {
    u8 *obj = av1_s7pr_script_step(ctx_p, idx, pc_p);
    s8 sp = (s8)((s8)obj[8] + 1);
    u8 *o2 = AV1_S7PR_RD_PTR32(ctx_p, 0xf0 + idx * 4);
    u8 *a30 = AV1_S7PR_RD_PTR32(obj, 0x30);
    u8 *a34 = AV1_S7PR_RD_PTR32(obj, 0x34);
    obj[8] = (u8)sp;
    AV1_S7PR_WR_U32(a30, sp * 4, (u32)o2[0xa]);
    a34[sp] = 1U;
    return 0;
}

s32 av1_s7pr_002bde58(u8 *ctx_p, s32 idx, u8 **pc_p) {
    u8 *obj = av1_s7pr_script_step(ctx_p, idx, pc_p);
    s8 sp = (s8)((s8)obj[8] + 1);
    u8 *o2 = AV1_S7PR_RD_PTR32(ctx_p, 0xf0 + idx * 4);
    u8 *a30 = AV1_S7PR_RD_PTR32(obj, 0x30);
    u8 *a34 = AV1_S7PR_RD_PTR32(obj, 0x34);
    s32 v = (s32)(av1_s7pr_rd_s16(o2, 0xa) & 0xff00);
    obj[8] = (u8)sp;
    AV1_S7PR_WR_U32(a30, sp * 4, (u32)v);
    a34[sp] = 1U;
    return 0;
}

void av1_s7pr_002be1a8(u8 *ctx_p, s32 idx, u32 arg) {
    u8 *obj = AV1_S7PR_RD_PTR32(ctx_p, 0xf0 + idx * 4);
    s32 vidx = av1_s7pr_002bdf10(obj, arg);
    if (vidx != -1) {
        s8 sp = (s8)obj[8];
        u8 *a28 = AV1_S7PR_RD_PTR32(obj, 0x28);
        u8 *a30 = AV1_S7PR_RD_PTR32(obj, 0x30);
        av1_s7pr_002be7c0(obj, vidx);
        AV1_S7PR_WR_F32(a28, vidx * 4, AV1_S7PR_RD_F32(a30, sp * 4));
        obj[8] = (u8)(sp - 1);
    }
}

void av1_s7pr_002be230(u8 *ctx_p, s32 idx, s32 vidx) {
    u8 *obj = AV1_S7PR_RD_PTR32(ctx_p, 0xf0 + idx * 4);
    s8 sp = (s8)obj[8];
    u8 *a28 = AV1_S7PR_RD_PTR32(obj, 0x28);
    u8 *a30 = AV1_S7PR_RD_PTR32(obj, 0x30);
    av1_s7pr_002be7c0(obj, vidx);
    AV1_S7PR_WR_F32(a28, vidx * 4, AV1_S7PR_RD_F32(a30, sp * 4));
    obj[8] = (u8)(sp - 1);
}

void av1_s7pr_002be2a0(u8 *ctx_p, s32 idx, u32 arg) {
    u8 *obj = AV1_S7PR_RD_PTR32(ctx_p, 0xf0 + idx * 4);
    s32 vidx = av1_s7pr_002bdf10(obj, arg);
    if (vidx != -1) {
        s8 sp = (s8)((s8)obj[8] + 1);
        u8 *a28 = AV1_S7PR_RD_PTR32(obj, 0x28);
        u8 *a2c = AV1_S7PR_RD_PTR32(obj, 0x2c);
        u8 *a30 = AV1_S7PR_RD_PTR32(obj, 0x30);
        u8 *a34 = AV1_S7PR_RD_PTR32(obj, 0x34);
        obj[8] = (u8)sp;
        AV1_S7PR_WR_F32(a30, sp * 4, AV1_S7PR_RD_F32(a28, vidx * 4));
        a34[sp] = a2c[vidx];
    }
}

void av1_s7pr_002be430(u8 *ctx_p, s32 idx, void *name, const char *str) {
    u32 len = av1_s7pr_strlen_00381438(str);
    char *buf = (char *)av1_s7pr_0021ca78(len + 1U, 16, 0);
    av1_s7pr_strcpy_0038131c(buf, str);
    av1_s7pr_002be028(ctx_p, idx, buf, 0, 1);
    av1_s7pr_002be1a8(ctx_p, idx, (u32)(uintptr_t)name);
}
#else
#define S7PR_ADV_PC(obj, pc) if ((obj) != NULL && (obj)->sub->f38 != 0) { (*(pc))++; }
#define S7PR_POP_SP0(obj) ((obj)->arr30[(obj)->sp0--])
#define S7PR_F_AT(p) (*(f32 *)(p))
#define S7PR_TO_F32(v) (*(f32 *)&(v))

s32 av1_s7pr_002b8c70(u8 *ctx_p) {
    Av1S7PrScriptCtx *ctx = (Av1S7PrScriptCtx *)ctx_p;
    Av1S7PrScriptObj **p = ctx->objs;
    s32 ret = 0;
    s32 one = 1;
    s32 i = 3;
    do {
        if (*p != NULL) ret = one;
        i--;
        p++;
    } while (i >= 0);
    return ret;
}

void av1_s7pr_002b8e48(u32 base, Av1S7PrScriptObj *obj) {
    u32 *arr = obj->arr38;
    s32 i = obj->sp1;
    if (i >= 0) {
        u32 *p = (u32 *)((i * 4) + (u32)arr);
        do {
            *p -= base;
            i--;
            p--;
        } while (i >= 0);
    }
}

void av1_s7pr_002b8e88(u32 base, Av1S7PrScriptObj *obj) {
    u32 *arr = obj->arr38;
    s32 i = obj->sp1;
    if (i >= 0) {
        u32 *p = (u32 *)((i * 4) + (u32)arr);
        do {
            *p = base + *p;
            i--;
            p--;
        } while (i >= 0);
    }
}

s32 av1_s7pr_002b98c0(u8 *ctx_p, s32 slot, u8 **pc_p) {
    Av1S7PrScriptCtx *ctx = (Av1S7PrScriptCtx *)ctx_p;
    u32 **pc = (u32 **)pc_p;
    Av1S7PrScriptObj *obj = ctx->objs[slot];
    S7PR_ADV_PC(obj, pc);
    av1_s7pr_00288bb0(ctx_p, 0);
    return 0;
}

s32 av1_s7pr_002bad38(u8 *ctx_p, s32 slot, u8 **pc_p) {
    Av1S7PrScriptCtx *ctx = (Av1S7PrScriptCtx *)ctx_p;
    u32 **pc = (u32 **)pc_p;
    Av1S7PrScriptObj *obj = ctx->objs[slot];
    S7PR_ADV_PC(obj, pc);
    ctx->objs[slot]->f14 = ctx->objs[slot]->f0a;
    ctx->objs[slot]->f14 = (u16)ctx->objs[slot]->f14;
    return 0;
}

s32 av1_s7pr_002bc068(u8 *ctx_p, s32 slot, u8 **pc_p) {
    Av1S7PrScriptCtx *ctx = (Av1S7PrScriptCtx *)ctx_p;
    u32 **pc = (u32 **)pc_p;
    Av1S7PrScriptObj *obj = ctx->objs[slot];
    f32 *p;
    s32 v;
    S7PR_ADV_PC(obj, pc);
    p = (f32 *)&obj->arr30[obj->sp0];
    v = ~*(s32 *)p;
    *p = S7PR_TO_F32(v);
    return 0;
}

s32 av1_s7pr_002bcf78(u8 *ctx_p, s32 slot, u8 **pc_p) {
    Av1S7PrScriptCtx *ctx = (Av1S7PrScriptCtx *)ctx_p;
    u32 **pc = (u32 **)pc_p;
    Av1S7PrScriptObj *obj = ctx->objs[slot];
    S7PR_ADV_PC(obj, pc);
    *pc = (u32 *)obj->arr38[obj->sp1--];
    return 0;
}

s32 av1_s7pr_002bda10(u8 *ctx_p, s32 slot, u8 **pc_p) {
    Av1S7PrScriptCtx *ctx = (Av1S7PrScriptCtx *)ctx_p;
    u32 **pc = (u32 **)pc_p;
    Av1S7PrScriptObj *obj = ctx->objs[slot];
    S7PR_ADV_PC(obj, pc);
    obj->sp1--;
    return 0;
}

u32 av1_s7pr_002be150(u8 *ctx_p, s32 slot, u8 *out_is_t4) {
    Av1S7PrScriptCtx *ctx = (Av1S7PrScriptCtx *)ctx_p;
    Av1S7PrScriptObj *obj = ctx->objs[slot];
    *out_is_t4 = (obj->arr34[obj->sp0] == 4);
    return obj->arr30[obj->sp0--];
}

void av1_s7pr_002be330(u8 *ctx_p, s32 slot, s32 idx) {
    Av1S7PrScriptCtx *ctx = (Av1S7PrScriptCtx *)ctx_p;
    Av1S7PrScriptObj *obj = ctx->objs[slot];
    S7PR_F_AT(&obj->arr30[++obj->sp0]) = S7PR_F_AT(&obj->arr28[idx]);
    obj->arr34[obj->sp0] = obj->arr2c[idx];
}

u32 *av1_s7pr_002be678(u8 *ctx_p, s32 slot, u32 arg) {
    Av1S7PrScriptCtx *ctx = (Av1S7PrScriptCtx *)ctx_p;
    Av1S7PrScriptObj *obj = ctx->objs[slot];
    s32 idx = av1_s7pr_002bdf10(obj, arg);
    return &obj->arr28[idx];
}

void av1_s7pr_002b8838(u8 *ctx_p, s32 slot, s32 idx) {
    Av1S7PrScriptCtx *ctx = (Av1S7PrScriptCtx *)ctx_p;
    Av1S7PrScriptObj *o1 = ctx->objs[slot];
    u32 base = o1 ? o1->sub->f20 : 0;
    Av1S7PrScriptObj *o2 = ctx->objs[slot];
    u32 *tbl = (u32 *)(o2 ? o2->sub->f20 : 0);
    ctx->objs[slot]->f0c = base + tbl[idx];
    ctx->objs[slot]->f10 = 0;
}

s32 av1_s7pr_002b9cc0(u8 *ctx_p, s32 slot, u8 **pc_p) {
    Av1S7PrScriptCtx *ctx = (Av1S7PrScriptCtx *)ctx_p;
    u32 **pc = (u32 **)pc_p;
    Av1S7PrScriptObj *obj = ctx->objs[slot];
    u32 off;
    Av1S7PrScriptObj *o2;
    S7PR_ADV_PC(obj, pc);
    off = S7PR_POP_SP0(obj);
    o2 = ctx->objs[slot];
    *pc = (u32 *)((o2 != NULL ? o2->sub->f20 : 0U) + off);
    return 0;
}

s32 av1_s7pr_002b9fb0(u8 *ctx_p, s32 slot, u8 **pc_p) {
    Av1S7PrScriptCtx *ctx = (Av1S7PrScriptCtx *)ctx_p;
    u32 **pc = (u32 **)pc_p;
    Av1S7PrScriptObj *obj = ctx->objs[slot];
    u32 v;
    S7PR_ADV_PC(obj, pc);
    v = S7PR_POP_SP0(obj);
    ctx->objs[slot]->f0a = v;
    return 0;
}

s32 av1_s7pr_002ba020(u8 *ctx_p, s32 slot, u8 **pc_p) {
    Av1S7PrScriptCtx *ctx = (Av1S7PrScriptCtx *)ctx_p;
    u32 **pc = (u32 **)pc_p;
    Av1S7PrScriptObj *obj = ctx->objs[slot];
    s32 skipped = 0;
    if (obj != NULL && obj->sub->f38 != 0) { skipped = 1; (*pc)++; }
    if (ctx->flags & 0x01000000) {
        ctx->objs[slot]->f14 = 1;
        return 0;
    }
    {
        u32 *p = *pc;
        *pc = p - 1;
        if (skipped != 0) { *pc = p - 2; }
    }
    ctx->objs[slot]->f14 = 0;
    return 1;
}

s32 av1_s7pr_002ba398(u8 *ctx_p, s32 slot, u8 **pc_p) {
    Av1S7PrScriptCtx *ctx = (Av1S7PrScriptCtx *)ctx_p;
    u32 **pc = (u32 **)pc_p;
    Av1S7PrScriptObj *obj = ctx->objs[slot];
    u32 v;
    S7PR_ADV_PC(obj, pc);
    v = S7PR_POP_SP0(obj);
    ctx->flags &= ~v;
    return 0;
}

s32 av1_s7pr_002bad98(u8 *ctx_p, s32 slot, u8 **pc_p) {
    Av1S7PrScriptCtx *ctx = (Av1S7PrScriptCtx *)ctx_p;
    u32 **pc = (u32 **)pc_p;
    Av1S7PrScriptObj *obj = ctx->objs[slot];
    u32 v;
    S7PR_ADV_PC(obj, pc);
    v = S7PR_POP_SP0(obj);
    ctx->objs[slot]->f14 -= v;
    return 0;
}

s32 av1_s7pr_002bae10(u8 *ctx_p, s32 slot, u8 **pc_p) {
    Av1S7PrScriptCtx *ctx = (Av1S7PrScriptCtx *)ctx_p;
    u32 **pc = (u32 **)pc_p;
    Av1S7PrScriptObj *obj = ctx->objs[slot];
    u32 v;
    S7PR_ADV_PC(obj, pc);
    v = S7PR_POP_SP0(obj);
    ctx->objs[slot]->f14 = ctx->flags & v;
    return 0;
}

s32 av1_s7pr_002bae88(u8 *ctx_p, s32 slot, u8 **pc_p) {
    Av1S7PrScriptCtx *ctx = (Av1S7PrScriptCtx *)ctx_p;
    u32 **pc = (u32 **)pc_p;
    Av1S7PrScriptObj *obj = ctx->objs[slot];
    s16 v;
    Av1S7PrScriptObj *o2;
    S7PR_ADV_PC(obj, pc);
    v = *(s16 *)&obj->arr30[obj->sp0--];
    o2 = ctx->objs[slot];
    o2->f14 = ((o2->f0a & 0xff00) == v);
    return 0;
}

s32 av1_s7pr_002bb350(u8 *ctx_p, s32 slot, u8 **pc_p) {
    Av1S7PrScriptCtx *ctx = (Av1S7PrScriptCtx *)ctx_p;
    u32 **pc = (u32 **)pc_p;
    Av1S7PrScriptObj *obj = ctx->objs[slot];
    s32 v;
    S7PR_ADV_PC(obj, pc);
    v = ctx->objs[slot]->f14;
    obj->arr34[++obj->sp0] = 1;
    S7PR_F_AT(&obj->arr30[obj->sp0]) = S7PR_TO_F32(v);
    return 0;
}

s32 av1_s7pr_002bb3d8(u8 *ctx_p, s32 slot, u8 **pc_p) {
    Av1S7PrScriptCtx *ctx = (Av1S7PrScriptCtx *)ctx_p;
    u32 **pc = (u32 **)pc_p;
    Av1S7PrScriptObj *obj = ctx->objs[slot];
    u32 v;
    S7PR_ADV_PC(obj, pc);
    v = S7PR_POP_SP0(obj);
    ctx->objs[slot]->f14 = v;
    return 0;
}

s32 av1_s7pr_002bb750(u8 *ctx_p, s32 slot, u8 **pc_p) {
    Av1S7PrScriptCtx *ctx = (Av1S7PrScriptCtx *)ctx_p;
    u32 **pc = (u32 **)pc_p;
    Av1S7PrScriptObj *obj = ctx->objs[slot];
    S7PR_ADV_PC(obj, pc);
    if (obj->arr34[obj->sp0] == 4) {
        void *p = (void *)obj->arr30[obj->sp0];
        if (p != NULL) {
            av1_s7pr_c_0021d348_vp(p);
        }
    }
    obj->arr30[obj->sp0--] = 0;
    return 0;
}

s32 av1_s7pr_002bb800(u8 *ctx_p, s32 slot, u8 **pc_p) {
    Av1S7PrScriptCtx *ctx = (Av1S7PrScriptCtx *)ctx_p;
    u32 **pc = (u32 **)pc_p;
    Av1S7PrScriptObj *obj = ctx->objs[slot];
    s32 n;
    f32 *p1, *p2;
    f32 tmp;
    u8 *t1, *t2;
    u8 ttmp;
    S7PR_ADV_PC(obj, pc);
    n = obj->arr30[obj->sp0--];
    p1 = (f32 *)&obj->arr30[obj->sp0];
    p2 = (f32 *)&obj->arr30[obj->sp0 - n];
    tmp = *p1;
    *p1 = *p2;
    *p2 = tmp;
    t1 = &obj->arr34[obj->sp0];
    t2 = &obj->arr34[obj->sp0 - n];
    ttmp = *t1;
    *t1 = *t2;
    *t2 = ttmp;
    return 0;
}

s32 av1_s7pr_002bb8a8(u8 *ctx_p, s32 slot, u8 **pc_p) {
    Av1S7PrScriptCtx *ctx = (Av1S7PrScriptCtx *)ctx_p;
    u32 **pc = (u32 **)pc_p;
    Av1S7PrScriptObj *obj = ctx->objs[slot];
    s32 n;
    S7PR_ADV_PC(obj, pc);
    n = obj->arr30[obj->sp0--];
    S7PR_F_AT(&obj->arr30[obj->sp0 + 1]) = S7PR_F_AT(&obj->arr30[obj->sp0 - n]);
    obj->arr34[obj->sp0 + 1] = obj->arr34[obj->sp0 - n];
    obj->sp0++;
    return 0;
}

s32 av1_s7pr_002bb950(u8 *ctx_p, s32 slot, u8 **pc_p) {
    Av1S7PrScriptCtx *ctx = (Av1S7PrScriptCtx *)ctx_p;
    u32 **pc = (u32 **)pc_p;
    Av1S7PrScriptObj *obj = ctx->objs[slot];
    u32 a1;
    f32 *p;
    S7PR_ADV_PC(obj, pc);
    a1 = *(*pc)++;
    p = (f32 *)av1_s7pr_002bdf00(obj, a1);
    S7PR_F_AT(&obj->arr30[++obj->sp0]) = *p;
    obj->arr34[obj->sp0] = obj->arr2c[a1];
    return 0;
}

s32 av1_s7pr_002bba00(u8 *ctx_p, s32 slot, u8 **pc_p) {
    Av1S7PrScriptCtx *ctx = (Av1S7PrScriptCtx *)ctx_p;
    u32 **pc = (u32 **)pc_p;
    Av1S7PrScriptObj *obj = ctx->objs[slot];
    u32 a1;
    f32 *p;
    S7PR_ADV_PC(obj, pc);
    a1 = *(*pc)++;
    p = (f32 *)av1_s7pr_002bdf00(obj, a1);
    av1_s7pr_002be7c0(obj, a1);
    *p = S7PR_F_AT(&obj->arr30[obj->sp0--]);
    return 0;
}

#define AV1_S7PR_DEF_BIN_OP(addr, op) \
s32 av1_s7pr_##addr(u8 *ctx_p, s32 idx, u8 **pc_p) { \
    Av1S7PrScriptCtx *ctx = (Av1S7PrScriptCtx *)ctx_p; \
    u32 **pc = (u32 **)pc_p; \
    Av1S7PrScriptObj *obj = ctx->objs[idx]; \
    u8 rt, lt; \
    f32 *rhs, *lhs; \
    S7PR_ADV_PC(obj, pc); \
    { \
        u8 *tp = &obj->arr34[obj->sp0]; \
        rt = tp[0]; \
        lt = tp[-1]; \
    } \
    rhs = (f32 *)&obj->arr30[obj->sp0]; \
    lhs = (f32 *)&obj->arr30[--obj->sp0]; \
    if (rt == lt && rt == 1) { \
        *(s32 *)lhs = *(s32 *)lhs op *(s32 *)rhs; \
        obj->arr34[obj->sp0] = rt; \
    } else { \
        if (rt != lt) { \
            if (rt == 1) *rhs = (f32)*(s32 *)rhs; \
            else *lhs = (f32)*(s32 *)lhs; \
        } \
        *lhs = *lhs op *rhs; \
        obj->arr34[obj->sp0] = 2; \
    } \
    return 0; \
}

AV1_S7PR_DEF_BIN_OP(002bbab0, +)
AV1_S7PR_DEF_BIN_OP(002bbba0, -)
AV1_S7PR_DEF_BIN_OP(002bbc90, *)

s32 av1_s7pr_002bc420(u8 *ctx_p, s32 slot, u8 **pc_p) {
    Av1S7PrScriptCtx *ctx = (Av1S7PrScriptCtx *)ctx_p;
    u32 **pc = (u32 **)pc_p;
    Av1S7PrScriptObj *obj = ctx->objs[slot];
    s8 sp0;
    S7PR_ADV_PC(obj, pc);
    sp0 = obj->sp0;
    if (obj->arr34[sp0] != 2) {
        s32 *p = (s32 *)&obj->arr30[sp0];
        *(f32 *)p = (f32)*p;
        obj->arr34[obj->sp0] = 2;
    }
    return 0;
}

s32 av1_s7pr_002bcee8(u8 *ctx_p, s32 slot, u8 **pc_p) {
    Av1S7PrScriptCtx *ctx = (Av1S7PrScriptCtx *)ctx_p;
    u32 **pc = (u32 **)pc_p;
    Av1S7PrScriptObj *obj = ctx->objs[slot];
    u32 off;
    S7PR_ADV_PC(obj, pc);
    off = S7PR_POP_SP0(obj);
    obj->arr38[++obj->sp1] = (u32)*pc;
    *pc = (u32 *)(obj->sub->f20 + off);
    return 0;
}

s32 av1_s7pr_002bcfd8(u8 *ctx_p, s32 slot, u8 **pc_p) {
    Av1S7PrScriptCtx *ctx = (Av1S7PrScriptCtx *)ctx_p;
    u32 **pc = (u32 **)pc_p;
    Av1S7PrScriptObj *obj = ctx->objs[slot];
    f32 v;
    S7PR_ADV_PC(obj, pc);
    v = S7PR_F_AT(&obj->arr30[obj->sp0--]);
    ctx->objs[slot]->f10 = (s32)(v * 300.0f + 0.5f);
    return 1;
}

s32 av1_s7pr_002bd0a8(u8 *ctx_p, s32 slot, u8 **pc_p) {
    Av1S7PrScriptCtx *ctx = (Av1S7PrScriptCtx *)ctx_p;
    u32 **pc = (u32 **)pc_p;
    Av1S7PrScriptObj *obj = ctx->objs[slot];
    S7PR_ADV_PC(obj, pc);
    av1_s7pr_00288bb0(ctx_p, S7PR_POP_SP0(obj));
    return 0;
}

s32 av1_s7pr_002bd5c0(u8 *ctx_p, s32 slot, u8 **pc_p) {
    Av1S7PrScriptCtx *ctx = (Av1S7PrScriptCtx *)ctx_p;
    u32 **pc = (u32 **)pc_p;
    Av1S7PrScriptObj *obj = ctx->objs[slot];
    s32 sidx;
    S7PR_ADV_PC(obj, pc);
    sidx = S7PR_POP_SP0(obj);
    ctx->slots[sidx].flags |= 1;
    return 0;
}

s32 av1_s7pr_002bd638(u8 *ctx_p, s32 slot, u8 **pc_p) {
    Av1S7PrScriptCtx *ctx = (Av1S7PrScriptCtx *)ctx_p;
    u32 **pc = (u32 **)pc_p;
    Av1S7PrScriptObj *obj = ctx->objs[slot];
    s32 sidx;
    S7PR_ADV_PC(obj, pc);
    sidx = S7PR_POP_SP0(obj);
    ctx->slots[sidx].flags &= ~1U;
    return 0;
}

s32 av1_s7pr_002bdac0(u8 *ctx_p, s32 slot, u8 **pc_p) {
    Av1S7PrScriptCtx *ctx = (Av1S7PrScriptCtx *)ctx_p;
    u32 **pc = (u32 **)pc_p;
    Av1S7PrScriptObj *obj = ctx->objs[slot];
    u32 *p;
    u32 v;
    u32 *ptr;
    S7PR_ADV_PC(obj, pc);
    p = *pc;
    v = *p++;
    *pc = p;
    ptr = (u32 *)av1_s7pr_002bdf00(obj, v);
    obj->arr38[++obj->sp1] = *ptr;
    return 0;
}

s32 av1_s7pr_002bdb48(u8 *ctx_p, s32 slot, u8 **pc_p) {
    Av1S7PrScriptCtx *ctx = (Av1S7PrScriptCtx *)ctx_p;
    u32 **pc = (u32 **)pc_p;
    Av1S7PrScriptObj *obj = ctx->objs[slot];
    u32 *p;
    u32 v;
    f32 *ptr;
    S7PR_ADV_PC(obj, pc);
    p = *pc;
    v = *p++;
    *pc = p;
    ptr = (f32 *)av1_s7pr_002bdf00(obj, v);
    *ptr = S7PR_F_AT(&obj->arr38[obj->sp1--]);
    return 0;
}

s32 av1_s7pr_002bdce0(u8 *ctx_p, s32 slot, u8 **pc_p) {
    Av1S7PrScriptCtx *ctx = (Av1S7PrScriptCtx *)ctx_p;
    u32 **pc = (u32 **)pc_p;
    Av1S7PrScriptObj *obj = ctx->objs[slot];
    u8 v;
    Av1S7PrScriptObj *o2;
    S7PR_ADV_PC(obj, pc);
    v = *(u8 *)&obj->arr30[obj->sp0--];
    o2 = ctx->objs[slot];
    o2->f0a = ((u16)o2->f0a & 0xff00) + v;
    return 0;
}

s32 av1_s7pr_002bdd58(u8 *ctx_p, s32 slot, u8 **pc_p) {
    Av1S7PrScriptCtx *ctx = (Av1S7PrScriptCtx *)ctx_p;
    u32 **pc = (u32 **)pc_p;
    Av1S7PrScriptObj *obj = ctx->objs[slot];
    u32 v;
    S7PR_ADV_PC(obj, pc);
    v = ((u8 *)&ctx->objs[slot]->f0a)[0];
    S7PR_F_AT(&obj->arr30[++obj->sp0]) = S7PR_TO_F32(v);
    obj->arr34[obj->sp0] = 1;
    return 0;
}

s32 av1_s7pr_002bde58(u8 *ctx_p, s32 slot, u8 **pc_p) {
    Av1S7PrScriptCtx *ctx = (Av1S7PrScriptCtx *)ctx_p;
    u32 **pc = (u32 **)pc_p;
    Av1S7PrScriptObj *obj = ctx->objs[slot];
    s32 v;
    S7PR_ADV_PC(obj, pc);
    v = ctx->objs[slot]->f0a & 0xff00;
    S7PR_F_AT(&obj->arr30[++obj->sp0]) = S7PR_TO_F32(v);
    obj->arr34[obj->sp0] = 1;
    return 0;
}

void av1_s7pr_002be1a8(u8 *ctx_p, s32 slot, u32 arg) {
    Av1S7PrScriptCtx *ctx = (Av1S7PrScriptCtx *)ctx_p;
    Av1S7PrScriptObj *obj = ctx->objs[slot];
    s32 idx = av1_s7pr_002bdf10(obj, arg);
    if (idx != -1) {
        av1_s7pr_002be7c0(obj, idx);
        S7PR_F_AT(&obj->arr28[idx]) = S7PR_F_AT(&obj->arr30[obj->sp0--]);
    }
}

void av1_s7pr_002be230(u8 *ctx_p, s32 slot, s32 idx) {
    Av1S7PrScriptCtx *ctx = (Av1S7PrScriptCtx *)ctx_p;
    Av1S7PrScriptObj *obj = ctx->objs[slot];
    av1_s7pr_002be7c0(obj, idx);
    S7PR_F_AT(&obj->arr28[idx]) = S7PR_F_AT(&obj->arr30[obj->sp0--]);
}

void av1_s7pr_002be2a0(u8 *ctx_p, s32 slot, u32 arg) {
    Av1S7PrScriptCtx *ctx = (Av1S7PrScriptCtx *)ctx_p;
    Av1S7PrScriptObj *obj = ctx->objs[slot];
    s32 idx = av1_s7pr_002bdf10(obj, arg);
    if (idx != -1) {
        S7PR_F_AT(&obj->arr30[++obj->sp0]) = S7PR_F_AT(&obj->arr28[idx]);
        obj->arr34[obj->sp0] = obj->arr2c[idx];
    }
}

void av1_s7pr_002be430(u8 *ctx_p, s32 slot, void *name, const char *str) {
    u32 len = av1_s7pr_strlen_00381438(str);
    char *buf = (char *)av1_s7pr_0021ca78(len + 1, 16, 0);
    av1_s7pr_strcpy_0038131c(buf, str);
    av1_s7pr_002be028(ctx_p, slot, buf, 0, 1);
    av1_s7pr_002be1a8(ctx_p, slot, (u32)name);
}
#endif

/* ============================================================================
 * Wave 3 Renderer / Scene / InstancePool additions (45 functions)
 * ============================================================================ */

#if !defined(__mips__)
static inline void av1_s7pr_wr_s32(void *base, s32 off, s32 v) {
    memcpy((u8 *)base + off, &v, sizeof(v));
}
static inline void av1_s7pr_wr_u8(void *base, s32 off, u8 v) {
    *((u8 *)base + off) = v;
}
#define AV1_S7PR_WR_S32(b, o, v) av1_s7pr_wr_s32((b), (o), (v))
#define AV1_S7PR_WR_U8(b, o, v)  av1_s7pr_wr_u8((b), (o), (v))
#define AV1_S7PR_RD_U16(b, o)    av1_s7pr_rd_u16((b), (o))
#define AV1_S7PR_WR_U16(b, o, v) av1_s7pr_wr_u16((b), (o), (v))
#define AV1_S7PR_RD_S16(b, o)    av1_s7pr_rd_s16((b), (o))
#endif

extern u32 av1_s7pr_vt_004103d8[];
extern u32 av1_s7pr_vt_00410420[];
extern const u8 av1_s7pr_ro_004294b0[];
extern const u8 av1_s7pr_ro_004294c0[];
extern const u8 av1_s7pr_ro_004294c8[];
extern const u8 av1_s7pr_ro_004294d8[];
extern const u8 av1_s7pr_ro_004294e8[];
extern const u8 av1_s7pr_ro_0040ff28[];
extern const u8 av1_s7pr_ro_004294f8[];
extern const u8 av1_s7pr_ro_00429508[];
extern const u8 av1_s7pr_ro_00429518[];
extern const u8 av1_s7pr_ro_00429528[];
extern const u8 av1_s7pr_ro_0040ff40[];
extern const u8 av1_s7pr_ro_00429538[];
extern const u8 av1_s7pr_ro_00429548[];
extern const u8 av1_s7pr_ro_00429558[];
extern const u8 av1_s7pr_ro_00429568[];
extern const u8 av1_s7pr_ro_00429570[];
extern const u8 av1_s7pr_ro_00429580[];
extern const u8 av1_s7pr_ro_0040ff58[];
extern const u8 av1_s7pr_ro_00429590[];
extern const u8 av1_s7pr_ro_0040ff78[];
extern const u8 av1_s7pr_ro_00429a40[];

extern void av1_s7pr_c_0021d2b8_vp(void *p);
extern s32 av1_s7pr_0021d098(void *p);
extern void av1_s7pr_002ae948(void *p, s32 a1);
extern const void *av1_s7pr_002826f0(const void *ro, s32 i);
extern void av1_s7pr_002c5c88(void *o, void *fld, const void *nm, s32 a3, s32 t0, s32 t1, s32 t2);
extern void av1_s7pr_002c5c40(void *o, void *fld, const void *nm, f32 a, f32 b, f32 c, s32 d);
extern void av1_s7pr_003485d0(void *g, u8 a1, f32 *arr);
extern void av1_s7pr_00287fe0(f32 a, f32 b);
extern void av1_s7pr_002880d8(f32 a, f32 b);
extern void av1_s7pr_00288258(f32 a, f32 b);
extern void *av1_s7pr_00380e38(void *p, s32 c, s32 n);
extern void av1_s7pr_0029b520(void);
extern void av1_s7pr_002b4120(void);
extern void av1_s7pr_002a1a80(void);
extern void av1_s7pr_0028bfc0(s32 a);
extern void av1_s7pr_002b0208(void);
extern void av1_s7pr_00253288(s32 a);
extern void av1_s7pr_002abd00(void);
extern void av1_s7pr_002ada50(void);
extern void av1_s7pr_002b16c0(void);
extern void av1_s7pr_002a0158(void);
extern void av1_s7pr_0029d5e0(void);
extern void av1_s7pr_00219fe0(void);
extern void av1_s7pr_002a0e20(void);
extern void av1_s7pr_002a1010(void);
extern void av1_s7pr_002a1318(void);
extern void av1_s7pr_0028b508(void);
extern void av1_s7pr_00222388(void);
extern void av1_s7pr_0021a1d0(void);
extern void av1_s7pr_002531c8(void);
extern void av1_s7pr_0029b570(void);
extern void av1_s7pr_002a1bf8(void);
extern void av1_s7pr_002b41a0(void);
extern void av1_s7pr_0028c018(void);
extern void av1_s7pr_00253310(void);
extern void av1_s7pr_002ac730(void);
extern void av1_s7pr_002abd68(void);
extern void av1_s7pr_002adbc8(void);
extern void av1_s7pr_002b02f8(void);
extern void av1_s7pr_002a01a0(void);
extern void av1_s7pr_0029d640(void);
extern void av1_s7pr_002a0e70(void);
extern void av1_s7pr_002a1060(void);
extern void av1_s7pr_002a1368(void);
extern void av1_s7pr_0028b530(void);
extern void av1_s7pr_00250128(s32 a);
extern void av1_s7pr_0021a018(void);
extern void av1_s7pr_0021f030(void *p, s32 a1);
extern void av1_s7pr_0021f078(void *p, void *buf, s32 cnt, s32 stride);
extern void av1_s7pr_0028b988(void);
extern void av1_s7pr_0028b998(void);
extern void av1_s7pr_0028ba08(void *p);
extern void *av1_s7pr_00376de8(void *a0, u16 a1, s32 a2);
extern void av1_s7pr_0028f318(void *a0, void *a1, s32 a2);
extern void av1_s7pr_00257e78(void *p);
extern void av1_s7pr_0021f1c8(void *list, void *item);
extern void av1_s7pr_0021f390(void *list, void *item);
extern void av1_s7pr_002a08b0(void);
extern void av1_s7pr_002a0cf8(void);
extern void av1_s7pr_002a2808(void *a0, void *a1, void *a2, u32 a3, u32 t0);
extern void av1_s7pr_0028e020(void *p);
extern void av1_s7pr_002ac5f0(void);
extern void av1_s7pr_002509e0(void);
extern void av1_s7pr_003941a0(s32 a);
extern void av1_s7pr_00394cb8(s32 a);
extern void av1_s7pr_00394bf8(void);
extern void av1_s7pr_002572b0(f32 a, f32 b, f32 c);
extern void av1_s7pr_002570b8(f32 a, f32 b, f32 c);
extern void av1_s7pr_00397d18(void *a0, s32 i, void *a1, void *a2);
extern void av1_s7pr_002aec80(void);
extern void av1_s7pr_002b33d0(void);
extern void *av1_s7pr_0028d5c0(s32 a0, const void *a1, void *a2, s32 a3);
extern void av1_s7pr_002b25f0(void *p);
extern void av1_s7pr_00217798(void *list, void *item);
extern void av1_s7pr_00217960(void *list, void *item);
extern void *av1_s7pr_00253ce8(void *p);
extern void av1_s7pr_00333a40(void *s1, void *s0);
extern u32 av1_s7pr_002c1070(void *p);
extern f32 av1_s7pr_002c5f30(void);
extern void av1_s7pr_002c6aa8(void *p);

void *av1_s7pr_002c2328(s32 s3, void *s4);
void av1_s7pr_002ac6d8(void);
void av1_s7pr_002b1738(void);

#if !defined(__mips__)
extern u8 av1_s7pr_g_0043f9f0[];
extern u8 av1_s7pr_g_003e5aec[];
extern u8 av1_s7pr_g_00441178[];
extern u8 av1_s7pr_g_00441200[];
extern u8 av1_s7pr_g_00441308[];
extern u8 av1_s7pr_g_00440d10[];
extern u8 av1_s7pr_g_004413d8[];
extern u8 av1_s7pr_g_0044112c[];
extern u8 av1_s7pr_g_00440000[];
extern u8 av1_s7pr_g_00440f30[];
extern u8 av1_s7pr_g_00441020[];
extern u8 av1_s7pr_g_00441408[];
extern u8 av1_s7pr_g_00441430[];

void av1_s7pr_00283c38(void *s1_p, u32 s0) {
    u8 *s1 = (u8 *)s1_p;
    void *f40 = AV1_S7PR_RD_PTR32(s1, 0x40);
    void *f44 = AV1_S7PR_RD_PTR32(s1, 0x44);
    AV1_S7PR_WR_PTR64(s1, 0x00, av1_s7pr_vt_004103d8);
    av1_s7pr_002ae948(f40, 0);
    av1_s7pr_0021d098(f40);
    av1_s7pr_0021d098(f44);
    AV1_S7PR_WR_PTR64(s1, 0x00, av1_s7pr_vt_00410420);
    if ((s0 & 1U) != 0U) { av1_s7pr_c_0021d2b8_vp(s1); }
}

void av1_s7pr_00288920(void *s0_p, void *s1, s32 s2) {
    u8 *s0 = (u8 *)s0_p;
    av1_s7pr_00380e38(s0, 0, 464);
    AV1_S7PR_WR_PTR64(s0, 0x100, s0);
    AV1_S7PR_WR_PTR64(s0, 0x94, s0 + 0xb0);
    if (s1 != NULL) {
        AV1_S7PR_WR_PTR64(s0, 0x174, av1_s7pr_002c2328(s2, s1));
    }
}

void av1_s7pr_0028ae58(void) {
    AV1_S7PR_WR_U32(av1_s7pr_g_003e5aec, 0, 0x12345678U);
    av1_s7pr_0029b570(); av1_s7pr_002a1bf8(); av1_s7pr_002b41a0(); av1_s7pr_0028c018();
    av1_s7pr_00253310(); av1_s7pr_002ac730(); av1_s7pr_002abd68(); av1_s7pr_002adbc8();
    av1_s7pr_002b02f8(); av1_s7pr_002b1738(); av1_s7pr_002a01a0(); av1_s7pr_0029d640();
    av1_s7pr_002a0e70(); av1_s7pr_002a1060(); av1_s7pr_002a1368(); av1_s7pr_0028b530();
    av1_s7pr_00250128(1); av1_s7pr_0021a018();
}

void av1_s7pr_0028b408(s32 s2, s32 s4) {
    void *p0, *p1;
    av1_s7pr_00380e38(av1_s7pr_g_00441178, 0, 136);
    AV1_S7PR_WR_S32(av1_s7pr_g_00441178, 0x1c, s2);
    p0 = av1_s7pr_0021ca78((u32)(s2 * 24), 16, 0);
    AV1_S7PR_WR_PTR32(av1_s7pr_g_00441178, 0x00, p0);
    av1_s7pr_0021f030(av1_s7pr_g_00441178 + 0x04, 0);
    av1_s7pr_0021f078(av1_s7pr_g_00441178 + 0x04, p0, s2, 24);
    av1_s7pr_0021f030(av1_s7pr_g_00441178 + 0x10, 0);
    AV1_S7PR_WR_S32(av1_s7pr_g_00441178, 0x30, s4);
    p1 = av1_s7pr_0021ca78((u32)(s4 * 52), 16, 0);
    AV1_S7PR_WR_PTR32(av1_s7pr_g_00441178, 0x20, p1);
    av1_s7pr_0021f030(av1_s7pr_g_00441178 + 0x24, 0);
    av1_s7pr_0021f078(av1_s7pr_g_00441178 + 0x24, p1, s4, 52);
    AV1_S7PR_WR_U8(av1_s7pr_g_00441178, 0x5c, 0U);
    av1_s7pr_0028b988();
    av1_s7pr_0028b998();
}

void av1_s7pr_0028ba78(u16 a0) {
    AV1_S7PR_WR_U16(av1_s7pr_g_00441178, 0x38, a0);
    av1_s7pr_0028ba08(AV1_S7PR_RD_PTR32(av1_s7pr_g_00441178, 0x10));
}

void av1_s7pr_0028bf10(s32 s2) {
    void *p;
    av1_s7pr_00380e38(av1_s7pr_g_00441200, 0, 164);
    AV1_S7PR_WR_U32(av1_s7pr_g_00441200, 0x00, 2U);
    AV1_S7PR_WR_U8(av1_s7pr_g_00441200, 0xa0, 1U);
    AV1_S7PR_WR_S32(av1_s7pr_g_00441200, 0x90, s2);
    AV1_S7PR_WR_U32(av1_s7pr_g_00441200, 0x94, 0U);
    AV1_S7PR_WR_U32(av1_s7pr_g_00441200, 0x14, 0U);
    AV1_S7PR_WR_U32(av1_s7pr_g_00441200, 0x20, 0U);
    AV1_S7PR_WR_U32(av1_s7pr_g_00441200, 0x28, 0U);
    AV1_S7PR_WR_U32(av1_s7pr_g_00441200, 0x98, 0U);
    AV1_S7PR_WR_U32(av1_s7pr_g_00441200, 0x9c, 0U);
    p = av1_s7pr_0021ca78((u32)(s2 * 12), 16, 0);
    AV1_S7PR_WR_PTR32(av1_s7pr_g_00441200, 0x8c, p);
    av1_s7pr_00380e38(p, 0, s2 * 12);
}

void av1_s7pr_0028c0a8(void) {
    s32 idx = AV1_S7PR_RD_S32(av1_s7pr_g_00441200, 0x10) - 1;
    AV1_S7PR_WR_S32(av1_s7pr_g_00441200, 0x10, idx);
    if (idx >= 0 && idx < 3) {
        AV1_S7PR_WR_PTR32(av1_s7pr_g_00441200, 0x00, AV1_S7PR_RD_PTR32(av1_s7pr_g_00441200, 0x04 + idx * 4));
    }
}

void av1_s7pr_0028e878(void *s1_p, void *s0_p) {
    u8 *s1 = (u8 *)s1_p;
    u8 *s0 = (u8 *)s0_p;
    void *v0 = av1_s7pr_00376de8(AV1_S7PR_RD_PTR32(s0, 0x68), AV1_S7PR_RD_U16(s0, 0x6c), 0);
    u8 *f94;
    AV1_S7PR_WR_PTR64(s1, 0x7c, v0);
    f94 = AV1_S7PR_RD_PTR64(s1, 0x94);
    if (f94 != NULL) {
        u8 *v1 = AV1_S7PR_RD_PTR64(f94, 0x18);
        if (v1 != NULL) {
            u8 *fa4 = AV1_S7PR_RD_PTR64(v1, 0xa4);
            if (fa4 != NULL) {
                s32 f174 = AV1_S7PR_RD_S32(v1, 0x174);
                AV1_S7PR_WR_PTR32(fa4, (f174 + 0x70) * 4, v0);
            }
        }
    }
    av1_s7pr_0028f318(s1, s0, 0);
    AV1_S7PR_WR_U8(s1, 0xa9, 0U);
}

s32 av1_s7pr_0029a4c0(void *a0, void *a1, void **a2, u32 *a3) {
    u16 fl = AV1_S7PR_RD_U16(a1, 0x02);
    AV1_S7PR_WR_U16(a1, 0x02, (u16)(fl & ~1U));
    *a2 = a0;
    *a3 = AV1_S7PR_RD_U32(a1, 0x04);
    return 1;
}

s32 av1_s7pr_0029af98(void *a0, void *a1, void **a2, u32 *a3) {
    u16 fl = AV1_S7PR_RD_U16(a1, 0x02);
    AV1_S7PR_WR_U16(a1, 0x02, (u16)(fl & ~1U));
    *a2 = a0;
    *a3 = AV1_S7PR_RD_U32(a1, 0x04);
    return 1;
}

s32 av1_s7pr_002a05c0(u32 a0) {
    u8 *base = AV1_S7PR_RD_PTR32(av1_s7pr_g_00441308, 0x04);
    u8 *s0;
    if (base == NULL) { return 0; }
    s0 = base + (a0 & 0xffffU) * 128U;
    if (AV1_S7PR_RD_U32(s0, 0x50) != a0) { return 0; }
    AV1_S7PR_WR_U32(s0, 0x50, 0U);
    av1_s7pr_00257e78(s0 + 16);
    av1_s7pr_0021f1c8(av1_s7pr_g_00441308 + 0x14, s0);
    av1_s7pr_0021f390(av1_s7pr_g_00441308 + 0x08, s0);
    av1_s7pr_002a08b0();
    av1_s7pr_002a0cf8();
    return 1;
}

void *av1_s7pr_002a1658(void *s3_p, const char *s1, void *s2) {
    u8 *s3 = (u8 *)s3_p;
    u8 *s0 = (u8 *)av1_s7pr_0021ca78(av1_s7pr_strlen_00381438(s1) + 13U, 16, 0);
    if (s0 != NULL) {
        AV1_S7PR_WR_PTR32(s0, 0x04, s2);
        av1_s7pr_strcpy_0038131c((char *)(s0 + 0x08), s1);
        AV1_S7PR_WR_PTR32(s0, 0x00, AV1_S7PR_RD_PTR32(s3, 0x00));
        AV1_S7PR_WR_PTR32(s3, 0x00, s0);
    }
    return s0;
}

void av1_s7pr_002a2740(void *a0, void *a1, void *a2) { av1_s7pr_002a2808(a0, a1, a2, AV1_S7PR_RD_U32(av1_s7pr_g_00440d10, 0x13c), AV1_S7PR_RD_U32(av1_s7pr_g_00440d10, 0x150)); }
void av1_s7pr_002a2768(void *a0, void *a1, void *a2) { av1_s7pr_002a2808(a0, a1, a2, AV1_S7PR_RD_U32(av1_s7pr_g_00440d10, 0x140), AV1_S7PR_RD_U32(av1_s7pr_g_00440d10, 0x154)); }
void av1_s7pr_002a2790(void *a0, void *a1, void *a2) { av1_s7pr_002a2808(a0, a1, a2, AV1_S7PR_RD_U32(av1_s7pr_g_00440d10, 0x138), AV1_S7PR_RD_U32(av1_s7pr_g_00440d10, 0x14c)); }
void av1_s7pr_002a27b8(void *a0, void *a1, void *a2) { av1_s7pr_002a2808(a0, a1, a2, AV1_S7PR_RD_U32(av1_s7pr_g_00440d10, 0x144), AV1_S7PR_RD_U32(av1_s7pr_g_00440d10, 0x158)); }
void av1_s7pr_002a27e0(void *a0, void *a1, void *a2) { av1_s7pr_002a2808(a0, a1, a2, AV1_S7PR_RD_U32(av1_s7pr_g_00440d10, 0x148), AV1_S7PR_RD_U32(av1_s7pr_g_00440d10, 0x15c)); }

void av1_s7pr_002a43c8(s32 a0) { av1_s7pr_0028e020(AV1_S7PR_RD_PTR32(av1_s7pr_g_00440d10, 0xa4 + a0 * 4)); }
void av1_s7pr_002a43f8(s32 a0) { av1_s7pr_0028e020(AV1_S7PR_RD_PTR32(av1_s7pr_g_00440d10, 0xb0 + a0 * 4)); }

void av1_s7pr_002ac058(u32 a0) {
    u8 *base = AV1_S7PR_RD_PTR32(av1_s7pr_g_004413d8, 0x00);
    u8 *s0;
    if (base == NULL) { return; }
    s0 = base + (a0 & 0xffffU) * 208U;
    if (AV1_S7PR_RD_U32(s0, 0xc8) == a0) {
        AV1_S7PR_WR_U32(s0, 0xc8, 0U);
        av1_s7pr_0021f1c8(av1_s7pr_g_004413d8 + 0x10, s0);
        av1_s7pr_0021f390(av1_s7pr_g_004413d8 + 0x04, s0);
    }
}

void av1_s7pr_002ac6d8(void) {
    u8 tmp[4];
    memcpy(tmp, av1_s7pr_g_0044112c, 4);
    av1_s7pr_002ac5f0();
    memcpy(av1_s7pr_g_0044112c, tmp, 4);
    av1_s7pr_002509e0();
}

void av1_s7pr_002ac930(s32 s0) {
    AV1_S7PR_WR_U8(av1_s7pr_g_00440000, 0x1117, 1U);
    av1_s7pr_003941a0(0);
    av1_s7pr_00394cb8(2);
    av1_s7pr_00394bf8();
    if (s0 != 0) {
        av1_s7pr_002572b0(0.5f, 0.5f, 0.0f);
        av1_s7pr_002570b8(0.5f, 0.5f, 1.0f);
    }
}

void *av1_s7pr_002ae118(u32 a0) {
    u8 *base = AV1_S7PR_RD_PTR64(av1_s7pr_g_00440f30, 0x00);
    u8 *v0;
    if (base == NULL) { return NULL; }
    v0 = base + (a0 & 0xffffU) * 2416U;
    if (AV1_S7PR_RD_U32(v0, 0x04) != a0) { return NULL; }
    return v0;
}

void av1_s7pr_002aec58(void) {
    AV1_S7PR_WR_U32(av1_s7pr_g_00440f30, 0x30, AV1_S7PR_RD_U32(av1_s7pr_g_00440f30, 0x10));
    av1_s7pr_002aec80();
}

void av1_s7pr_002af178(void *a0_p) {
    u8 *a0 = (u8 *)a0_p;
    s32 cnt = AV1_S7PR_RD_S32(av1_s7pr_g_00441020, 0x88);
    if (cnt >= 0 && cnt < 33) {
        AV1_S7PR_WR_PTR32(av1_s7pr_g_00441020, 0x04 + cnt * 4, a0);
    }
    AV1_S7PR_WR_S32(av1_s7pr_g_00441020, 0x88, cnt + 1);
    av1_s7pr_00380e38(a0 + 0x914, 0, 92);
}

void av1_s7pr_002b1738(void) {
    void *f04 = AV1_S7PR_RD_PTR32(av1_s7pr_g_00441408, 0x04);
    if (f04 != NULL) {
        av1_s7pr_0021d098(f04);
        av1_s7pr_0021d098(AV1_S7PR_RD_PTR32(av1_s7pr_g_00441408, 0x34));
        av1_s7pr_0021d098(AV1_S7PR_RD_PTR32(av1_s7pr_g_00441408, 0x38));
        av1_s7pr_0021d098(AV1_S7PR_RD_PTR32(av1_s7pr_g_00441408, 0x3c));
        av1_s7pr_0021d098(AV1_S7PR_RD_PTR32(av1_s7pr_g_00441408, 0x40));
        av1_s7pr_002b33d0();
        av1_s7pr_00380e38(av1_s7pr_g_00441408, 0, 324);
    }
}

s32 av1_s7pr_002b2da0(u32 a0) {
    u8 *base = AV1_S7PR_RD_PTR32(av1_s7pr_g_00441408, 0x04);
    u8 *s0;
    if (base == NULL) { return 0; }
    s0 = base + (a0 & 0xffffU) * 176U;
    if (AV1_S7PR_RD_U32(s0, 0x18) != a0) { return 0; }
    AV1_S7PR_WR_U32(s0, 0x18, 0U);
    av1_s7pr_00217798(av1_s7pr_g_00441408 + 0x18, s0);
    av1_s7pr_00217960(av1_s7pr_g_00441408 + 0x08, s0);
    return 1;
}

u16 av1_s7pr_002b36b0(s32 a0) {
    const u8 *p = (const u8 *)av1_s7pr_00253ce8(AV1_S7PR_RD_PTR64(av1_s7pr_g_00441430, 0));
    return (p != NULL) ? AV1_S7PR_RD_U16(p, a0 * 16 + 0x08) : 0U;
}
s16 av1_s7pr_002b3728(s32 a0) {
    const u8 *p = (const u8 *)av1_s7pr_00253ce8(AV1_S7PR_RD_PTR64(av1_s7pr_g_00441430, 0));
    return (p != NULL) ? AV1_S7PR_RD_S16(p, a0 * 16 + 0x04) : 0;
}
s16 av1_s7pr_002b3760(s32 a0) {
    const u8 *p = (const u8 *)av1_s7pr_00253ce8(AV1_S7PR_RD_PTR64(av1_s7pr_g_00441430, 0));
    return (p != NULL) ? AV1_S7PR_RD_S16(p, a0 * 16 + 0x06) : 0;
}
s16 av1_s7pr_002b3798(s32 a0) {
    const u8 *p = (const u8 *)av1_s7pr_00253ce8(AV1_S7PR_RD_PTR64(av1_s7pr_g_00441430, 0));
    return (p != NULL) ? AV1_S7PR_RD_S16(p, a0 * 16 + 0x0a) : 0;
}
s16 av1_s7pr_002b37d0(s32 a0) {
    const u8 *p = (const u8 *)av1_s7pr_00253ce8(AV1_S7PR_RD_PTR64(av1_s7pr_g_00441430, 0));
    return (p != NULL) ? AV1_S7PR_RD_S16(p, a0 * 16 + 0x0c) : 0;
}

void *av1_s7pr_002c2328(s32 s3, void *s4) {
    u8 *s1 = (u8 *)av1_s7pr_0021ca78(16U, 16, 0);
    s32 sz = s3 * 28;
    void *s2 = av1_s7pr_0021ca78((u32)sz, 16, 0);
    av1_s7pr_00380e38(s2, 0, sz);
    if (s1 != NULL) {
        AV1_S7PR_WR_PTR64(s1, 0x0c, s2);
        AV1_S7PR_WR_S32(s1, 0x00, s3);
        AV1_S7PR_WR_U32(s1, 0x08, (s4 != NULL) ? (u32)AV1_S7PR_RD_U16(s4, 0x02) : 0U);
        AV1_S7PR_WR_U32(s1, 0x04, av1_s7pr_002c1070(s4));
    }
    return s1;
}

void av1_s7pr_002c7798(void *a0_p, u32 a1) {
    u8 *a0 = (u8 *)a0_p;
    u8 *buf = AV1_S7PR_RD_PTR32(a0, 0x08);
    s32 idx = AV1_S7PR_RD_S32(a0, 0x14);
    if (buf != NULL) {
        buf[idx] = (u8)(a1 >> 8);
        buf[idx + 1] = (u8)a1;
    }
    AV1_S7PR_WR_S32(a0, 0x14, idx + 2);
}

#else /* __mips__ */

typedef struct Av1S7PrVal4 {
    u8 b[4];
} Av1S7PrVal4;

/* ---- 0x00283c38 (112B) ---- */
typedef struct Av1S7PrObj83C3 {
    void *vt;
    u8 pad4[0x3c];
    void *f40;
    void *f44;
} Av1S7PrObj83C3;

void av1_s7pr_00283c38(Av1S7PrObj83C3 *s1, u32 s0) {
    s1->vt = av1_s7pr_vt_004103d8;
    av1_s7pr_002ae948(s1->f40, 0);
    av1_s7pr_0021d098(s1->f40);
    av1_s7pr_0021d098(s1->f44);
    s1->vt = av1_s7pr_vt_00410420;
    if (s0 & 1U) {
        av1_s7pr_c_0021d2b8_vp(s1);
    }
}

/* ---- 0x00288920 (100B) ---- */
typedef struct Av1S7PrObj8892 {
    u8 pad0[0x94];
    void *f94;
    u8 pad98[0x18];
    u8 fb0[0x50];
    void *f100;
    u8 pad104[0x70];
    void *f174;
    u8 pad178[0x58];
} Av1S7PrObj8892;

void av1_s7pr_00288920(Av1S7PrObj8892 *s0, void *s1, s32 s2) {
    av1_s7pr_00380e38(s0, 0, 464);
    s0->f94 = s0->fb0;
    s0->f100 = s0;
    if (s1 != NULL) {
        s0->f174 = av1_s7pr_002c2328(s2, s1);
    }
}

/* ---- 0x0028ae58 (176B) ---- */
extern u32 av1_s7pr_g_003e5aec_w;
void av1_s7pr_0028ae58(void) {
    av1_s7pr_g_003e5aec_w = 0x12345678U;
    av1_s7pr_0029b570();
    av1_s7pr_002a1bf8();
    av1_s7pr_002b41a0();
    av1_s7pr_0028c018();
    av1_s7pr_00253310();
    av1_s7pr_002ac730();
    av1_s7pr_002abd68();
    av1_s7pr_002adbc8();
    av1_s7pr_002b02f8();
    av1_s7pr_002b1738();
    av1_s7pr_002a01a0();
    av1_s7pr_0029d640();
    av1_s7pr_002a0e70();
    av1_s7pr_002a1060();
    av1_s7pr_002a1368();
    av1_s7pr_0028b530();
    av1_s7pr_00250128(1);
    av1_s7pr_0021a018();
}

/* ---- 0x0028b408 (256B), 0x0028ba78 (40B) ---- */
typedef struct Av1S7PrObj28B4 {
    void *f00;
    u32 f04[3];
    u32 f10[3];
    s32 f1c;
    void *f20;
    u32 f24[3];
    s32 f30;
    u8 pad34[4];
    u16 f38;
    u8 pad3a[0x22];
    u8 f5c;
    u8 pad5d[0x2b];
} Av1S7PrObj28B4;
extern Av1S7PrObj28B4 av1_s7pr_g_00441178_b4;

void av1_s7pr_0028b408(s32 s2, s32 s4) {
    av1_s7pr_00380e38(&av1_s7pr_g_00441178_b4, 0, 136);
    av1_s7pr_g_00441178_b4.f1c = s2;
    av1_s7pr_g_00441178_b4.f00 = av1_s7pr_0021ca78((u32)(s2 * 24), 16, 0);
    av1_s7pr_0021f030(&av1_s7pr_g_00441178_b4.f04[0], 0);
    av1_s7pr_0021f078(&av1_s7pr_g_00441178_b4.f04[0], av1_s7pr_g_00441178_b4.f00, av1_s7pr_g_00441178_b4.f1c, 24);
    av1_s7pr_0021f030(&av1_s7pr_g_00441178_b4.f10[0], 0);
    av1_s7pr_g_00441178_b4.f30 = s4;
    av1_s7pr_g_00441178_b4.f20 = av1_s7pr_0021ca78((u32)(s4 * 52), 16, 0);
    av1_s7pr_0021f030(&av1_s7pr_g_00441178_b4.f24[0], 0);
    av1_s7pr_0021f078(&av1_s7pr_g_00441178_b4.f24[0], av1_s7pr_g_00441178_b4.f20, av1_s7pr_g_00441178_b4.f30, 52);
    av1_s7pr_g_00441178_b4.f5c = 0;
    av1_s7pr_0028b988();
    av1_s7pr_0028b998();
}

typedef struct Av1S7PrG8BA7 {
    u8 pad0[0x10];
    void *f10;
    u8 pad14[0x24];
    u16 f38;
} Av1S7PrG8BA7;
extern Av1S7PrG8BA7 av1_s7pr_g_00441178_ba;

void av1_s7pr_0028ba78(u16 a0) {
    av1_s7pr_g_00441178_ba.f38 = a0;
    av1_s7pr_0028ba08(av1_s7pr_g_00441178_ba.f10);
}

/* ---- 0x0028bf10 (172B), 0x0028c0a8 (40B) ---- */
typedef struct Av1S7PrObj8BF1 {
    u32 f00[5];
    u32 f14;
    u32 f18, f1c, f20, f24, f28;
    u8 pad2c[0x60];
    void *f8c;
    s32 f90;
    u32 f94, f98, f9c;
    u8 fa0;
    u8 pada1[3];
} Av1S7PrObj8BF1;
extern Av1S7PrObj8BF1 av1_s7pr_g_00441200_bf;

void av1_s7pr_0028bf10(s32 s2) {
    av1_s7pr_00380e38(&av1_s7pr_g_00441200_bf, 0, 164);
    av1_s7pr_g_00441200_bf.f00[0] = 2;
    av1_s7pr_g_00441200_bf.fa0 = 1;
    av1_s7pr_g_00441200_bf.f90 = s2;
    av1_s7pr_g_00441200_bf.f94 = 0;
    av1_s7pr_g_00441200_bf.f14 = 0;
    av1_s7pr_g_00441200_bf.f20 = 0;
    av1_s7pr_g_00441200_bf.f28 = 0;
    av1_s7pr_g_00441200_bf.f98 = 0;
    av1_s7pr_g_00441200_bf.f9c = 0;
    av1_s7pr_g_00441200_bf.f8c = av1_s7pr_0021ca78((u32)(s2 * 12), 16, 0);
    av1_s7pr_00380e38(av1_s7pr_g_00441200_bf.f8c, 0, av1_s7pr_g_00441200_bf.f90 * 12);
}

typedef struct Av1S7PrG8C0A {
    void *f00;
    u32 arr[3];
    s32 idx;
} Av1S7PrG8C0A;
extern Av1S7PrG8C0A av1_s7pr_g_00441200_c0;

void av1_s7pr_0028c0a8(void) {
    av1_s7pr_g_00441200_c0.f00 = (void *)av1_s7pr_g_00441200_c0.arr[--av1_s7pr_g_00441200_c0.idx];
}

/* ---- 0x0028e878 (120B) ---- */
typedef struct Av1S7PrInnerE878 {
    u8 pad0[0xa4];
    u32 *fa4;
    u8 pada8[0xcc];
    s32 f174;
} Av1S7PrInnerE878;
typedef struct Av1S7PrSubE878 {
    u8 pad0[0x18];
    Av1S7PrInnerE878 *f18;
} Av1S7PrSubE878;
typedef struct Av1S7PrObjE878_A {
    u8 pad0[0x7c];
    void *f7c;
    u8 pad80[0x14];
    Av1S7PrSubE878 *f94;
    u8 pad98[0x11];
    u8 fa9;
} Av1S7PrObjE878_A;
typedef struct Av1S7PrObjE878_B {
    u8 pad0[0x68];
    void *f68;
    u16 f6c;
} Av1S7PrObjE878_B;

void av1_s7pr_0028e878(Av1S7PrObjE878_A *s1, Av1S7PrObjE878_B *s0) {
    void *v0 = av1_s7pr_00376de8(s0->f68, s0->f6c, 0);
    s1->f7c = v0;
    if (s1->f94->f18 != NULL) {
        Av1S7PrInnerE878 *v1 = s1->f94->f18;
        u32 *p = v1->fa4 + 0x70;
        p[v1->f174] = (u32)v0;
    }
    av1_s7pr_0028f318(s1, s0, 0);
    s1->fa9 = 0;
}

/* ---- 0x0029a4c0, 0x0029af98 (2 x 60B) ---- */
typedef struct __attribute__((packed)) Av1S7PrPacked8DF0 {
    u16 f00;
    u16 flags;
    u32 f04;
} Av1S7PrPacked8DF0;

s32 av1_s7pr_0029a4c0(void *a0, Av1S7PrPacked8DF0 *a1, void **a2, u32 *a3) {
    a1->flags &= (u16)~1;
    *a2 = a0;
    *a3 = a1->f04;
    return 1;
}

s32 av1_s7pr_0029af98(void *a0, Av1S7PrPacked8DF0 *a1, void **a2, u32 *a3) {
    a1->flags &= (u16)~1;
    *a2 = a0;
    *a3 = a1->f04;
    return 1;
}

/* ---- 0x002a05c0 (128B) ---- */
typedef struct Av1S7PrGA05C {
    u32 f00;
    u8 *base;
    u32 f08[3];
    u32 f14[3];
} Av1S7PrGA05C;
extern Av1S7PrGA05C av1_s7pr_g_00441308_s;

s32 av1_s7pr_002a05c0(u32 a0) {
    u8 *s0 = av1_s7pr_g_00441308_s.base + (a0 & 0xffffU) * 128;
    if (*(u32 *)(s0 + 0x50) != a0) {
        return 0;
    }
    *(u32 *)(s0 + 0x50) = 0;
    av1_s7pr_00257e78(s0 + 16);
    av1_s7pr_0021f1c8(&av1_s7pr_g_00441308_s.f14[0], s0);
    av1_s7pr_0021f390(&av1_s7pr_g_00441308_s.f08[0], s0);
    av1_s7pr_002a08b0();
    av1_s7pr_002a0cf8();
    return 1;
}

/* ---- 0x002a1658 (128B) ---- */
typedef struct Av1S7PrNodeA165 {
    struct Av1S7PrNodeA165 *next;
    void *data;
    char name[4];
} Av1S7PrNodeA165;

Av1S7PrNodeA165 *av1_s7pr_002a1658(Av1S7PrNodeA165 **s3, const char *s1, void *s2) {
    Av1S7PrNodeA165 *s0 = (Av1S7PrNodeA165 *)av1_s7pr_0021ca78(av1_s7pr_strlen_00381438(s1) + 13, 16, 0);
    if (s0 != NULL) {
        s0->data = s2;
        av1_s7pr_strcpy_0038131c(s0->name, s1);
        s0->next = *s3;
        *s3 = s0;
    }
    return s0;
}

/* ---- 0x002a2740..27e0 (5 x 40B) & 0x002a43c8, 0x002a43f8 (2 x 44B) ---- */
typedef struct Av1S7PrGA274 {
    u8 pad0[0xa4];
    void *arr_a4[3];
    void *arr_b0[3];
    u8 padbc[0x7c];
    u32 f138, f13c, f140, f144, f148;
    u32 f14c, f150, f154, f158, f15c;
} Av1S7PrGA274;
extern Av1S7PrGA274 av1_s7pr_g_00440d10_s;

void av1_s7pr_002a2740(void *a0, void *a1, void *a2) { av1_s7pr_002a2808(a0, a1, a2, av1_s7pr_g_00440d10_s.f13c, av1_s7pr_g_00440d10_s.f150); }
void av1_s7pr_002a2768(void *a0, void *a1, void *a2) { av1_s7pr_002a2808(a0, a1, a2, av1_s7pr_g_00440d10_s.f140, av1_s7pr_g_00440d10_s.f154); }
void av1_s7pr_002a2790(void *a0, void *a1, void *a2) { av1_s7pr_002a2808(a0, a1, a2, av1_s7pr_g_00440d10_s.f138, av1_s7pr_g_00440d10_s.f14c); }
void av1_s7pr_002a27b8(void *a0, void *a1, void *a2) { av1_s7pr_002a2808(a0, a1, a2, av1_s7pr_g_00440d10_s.f144, av1_s7pr_g_00440d10_s.f158); }
void av1_s7pr_002a27e0(void *a0, void *a1, void *a2) { av1_s7pr_002a2808(a0, a1, a2, av1_s7pr_g_00440d10_s.f148, av1_s7pr_g_00440d10_s.f15c); }
void av1_s7pr_002a43c8(s32 a0) { av1_s7pr_0028e020(av1_s7pr_g_00440d10_s.arr_a4[a0]); }
void av1_s7pr_002a43f8(s32 a0) { av1_s7pr_0028e020(av1_s7pr_g_00440d10_s.arr_b0[a0]); }

/* ---- 0x002ac058 (104B) ---- */
typedef struct Av1S7PrGAC05 {
    u8 *base;
    u32 f04[3];
    u32 f10[3];
} Av1S7PrGAC05;
extern Av1S7PrGAC05 av1_s7pr_g_004413d8_s;

void av1_s7pr_002ac058(u32 a0) {
    u8 *s0 = av1_s7pr_g_004413d8_s.base + (a0 & 0xffffU) * 208;
    if (*(u32 *)(s0 + 0xc8) == a0) {
        *(u32 *)(s0 + 0xc8) = 0;
        av1_s7pr_0021f1c8(&av1_s7pr_g_004413d8_s.f10[0], s0);
        av1_s7pr_0021f390(&av1_s7pr_g_004413d8_s.f04[0], s0);
    }
}

/* ---- 0x002ac6d8 (88B) ---- */
extern Av1S7PrVal4 av1_s7pr_g_0044112c_v;
void av1_s7pr_002ac6d8(void) {
    Av1S7PrVal4 tmp = av1_s7pr_g_0044112c_v;
    av1_s7pr_002ac5f0();
    av1_s7pr_g_0044112c_v = tmp;
    av1_s7pr_002509e0();
}

/* ---- 0x002ac930 (128B) ---- */
typedef struct Av1S7PrGAC93 {
    u8 pad0[0x1117];
    u8 f1117;
} Av1S7PrGAC93;
extern Av1S7PrGAC93 av1_s7pr_g_00440000_b;

void av1_s7pr_002ac930(s32 s0) {
    av1_s7pr_g_00440000_b.f1117 = 1;
    av1_s7pr_003941a0(0);
    av1_s7pr_00394cb8(2);
    av1_s7pr_00394bf8();
    if (s0 != 0) {
        av1_s7pr_002572b0(0.5f, 0.5f, 0.0f);
        av1_s7pr_002570b8(0.5f, 0.5f, 1.0f);
    }
}

/* ---- 0x002ae118 (40B), 0x002aec58 (40B) ---- */
typedef struct Av1S7PrEntAE11 {
    u32 f00;
    u32 id;
    u8 pad08[2408];
} Av1S7PrEntAE11;
extern Av1S7PrEntAE11 *av1_s7pr_g_00440f30_p;

Av1S7PrEntAE11 *av1_s7pr_002ae118(u32 a0) {
    Av1S7PrEntAE11 *v0 = &av1_s7pr_g_00440f30_p[a0 & 0xffff];
    if (v0->id != a0) {
        v0 = NULL;
    }
    return v0;
}

typedef struct Av1S7PrGAEC5 {
    u8 pad0[0x10];
    u32 f10;
    u8 pad14[0x1c];
    u32 f30;
} Av1S7PrGAEC5;
extern Av1S7PrGAEC5 av1_s7pr_g_00440f30_b;

void av1_s7pr_002aec58(void) {
    av1_s7pr_g_00440f30_b.f30 = av1_s7pr_g_00440f30_b.f10;
    av1_s7pr_002aec80();
}

/* ---- 0x002af178 (72B) ---- */
typedef struct Av1S7PrObjAF17_A {
    u8 pad0[0x914];
    u8 f914[92];
} Av1S7PrObjAF17_A;

typedef struct Av1S7PrObjAF17_G {
    u32 pad0;
    Av1S7PrObjAF17_A *arr[33];
    s32 count;
} Av1S7PrObjAF17_G;
extern Av1S7PrObjAF17_G av1_s7pr_g_00441020_s;

void av1_s7pr_002af178(Av1S7PrObjAF17_A *a0) {
    av1_s7pr_g_00441020_s.arr[av1_s7pr_g_00441020_s.count++] = a0;
    av1_s7pr_00380e38(a0->f914, 0, 92);
}

/* ---- 0x002b1738 (112B), 0x002b2da0 (108B) ---- */
typedef struct Av1S7PrGB173 {
    u32 f00;
    void *f04;
    u8 pad08[0x2c];
    void *f34, *f38, *f3c, *f40;
    u8 pad44[0x100];
} Av1S7PrGB173;
extern Av1S7PrGB173 av1_s7pr_g_00441408_s;

void av1_s7pr_002b1738(void) {
    if (av1_s7pr_g_00441408_s.f04 != NULL) {
        av1_s7pr_0021d098(av1_s7pr_g_00441408_s.f04);
        av1_s7pr_0021d098(av1_s7pr_g_00441408_s.f34);
        av1_s7pr_0021d098(av1_s7pr_g_00441408_s.f38);
        av1_s7pr_0021d098(av1_s7pr_g_00441408_s.f3c);
        av1_s7pr_0021d098(av1_s7pr_g_00441408_s.f40);
        av1_s7pr_002b33d0();
        av1_s7pr_00380e38(&av1_s7pr_g_00441408_s, 0, 324);
    }
}

typedef struct Av1S7PrGB2DA {
    u32 f00;
    u8 *base;
    u32 f08[4];
    u32 f18[4];
} Av1S7PrGB2DA;
extern Av1S7PrGB2DA av1_s7pr_g_00441408_b;

s32 av1_s7pr_002b2da0(u32 a0) {
    u8 *s0 = av1_s7pr_g_00441408_b.base + (a0 & 0xffffU) * 176;
    if (*(u32 *)(s0 + 0x18) != a0) {
        return 0;
    }
    *(u32 *)(s0 + 0x18) = 0;
    av1_s7pr_00217798(&av1_s7pr_g_00441408_b.f18[0], s0);
    av1_s7pr_00217960(&av1_s7pr_g_00441408_b.f08[0], s0);
    return 1;
}

/* ---- 0x002b36b0, 3728, 3760, 3798, 37d0 (5 x 56B) ---- */
typedef struct Av1S7PrEntB3 {
    u32 f00;
    s16 f04;
    s16 f06;
    u16 f08;
    s16 f0a;
    s16 f0c;
    u16 f0e;
} Av1S7PrEntB3;
extern void *av1_s7pr_g_00441430_p;

u16 av1_s7pr_002b36b0(s32 a0) { return ((Av1S7PrEntB3 *)av1_s7pr_00253ce8(av1_s7pr_g_00441430_p))[a0].f08; }
s16 av1_s7pr_002b3728(s32 a0) { return ((Av1S7PrEntB3 *)av1_s7pr_00253ce8(av1_s7pr_g_00441430_p))[a0].f04; }
s16 av1_s7pr_002b3760(s32 a0) { return ((Av1S7PrEntB3 *)av1_s7pr_00253ce8(av1_s7pr_g_00441430_p))[a0].f06; }
s16 av1_s7pr_002b3798(s32 a0) { return ((Av1S7PrEntB3 *)av1_s7pr_00253ce8(av1_s7pr_g_00441430_p))[a0].f0a; }
s16 av1_s7pr_002b37d0(s32 a0) { return ((Av1S7PrEntB3 *)av1_s7pr_00253ce8(av1_s7pr_g_00441430_p))[a0].f0c; }

/* ---- 0x002c2328 (164B) ---- */
typedef struct Av1S7PrObjC232 {
    s32 f00;
    u32 f04;
    u32 f08;
    void *f0c;
} Av1S7PrObjC232;
typedef struct Av1S7PrSrcC232 {
    u16 f00;
    u16 f02;
} Av1S7PrSrcC232;

void *av1_s7pr_002c2328(s32 s3, void *s4_p) {
    Av1S7PrSrcC232 *s4 = (Av1S7PrSrcC232 *)s4_p;
    Av1S7PrObjC232 *s1 = (Av1S7PrObjC232 *)av1_s7pr_0021ca78(16, 16, 0);
    s32 sz = s3 * 28;
    void *s2 = av1_s7pr_0021ca78((u32)sz, 16, 0);
    av1_s7pr_00380e38(s2, 0, sz);
    s1->f0c = s2;
    s1->f00 = s3;
    s1->f08 = s4->f02;
    s1->f04 = av1_s7pr_002c1070(s4);
    return s1;
}

/* ---- 0x002c7798 (52B) ---- */
typedef struct Av1S7PrBufC779 {
    u32 f00, f04;
    u8 *f08;
    u32 f0c, f10;
    s32 f14;
} Av1S7PrBufC779;

void av1_s7pr_002c7798(Av1S7PrBufC779 *a0, u32 a1) {
    a0->f08[a0->f14++] = (u8)(a1 >> 8);
    a0->f08[a0->f14++] = (u8)a1;
}
#endif

/* ---- Portable across host & PS2 ---- */
/* 0x00284b78 (1280B) */
typedef struct Av1S7PrRend80 {
    u32 f[20];
} Av1S7PrRend80;

typedef struct Av1S7PrRendObj {
    u8 pad0[0x24];
    Av1S7PrRend80 items[3];
} Av1S7PrRendObj;

void av1_s7pr_00284b78(Av1S7PrRendObj *obj) {
    s32 i = 0;
    do {
        Av1S7PrRend80 *b = &obj->items[i];
        av1_s7pr_002c5c88(obj, &b->f[0], av1_s7pr_002826f0(av1_s7pr_ro_004294b0, i), 0, 1, 10, -1);
        av1_s7pr_002c5c88(obj, &b->f[1], av1_s7pr_002826f0(av1_s7pr_ro_004294c0, i), 0, 1, 10, -1);
        av1_s7pr_002c5c40(obj, &b->f[2], av1_s7pr_002826f0(av1_s7pr_ro_004294c8, i), 0.0f, 0.0f, 3.0f, -1);
        av1_s7pr_002c5c40(obj, &b->f[3], av1_s7pr_002826f0(av1_s7pr_ro_004294d8, i), 1.0f, 0.0f, 2.0f, -1);
        av1_s7pr_002c5c40(obj, &b->f[4], av1_s7pr_002826f0(av1_s7pr_ro_004294e8, i), 0.0f, 0.0f, 1.0f, -1);
        av1_s7pr_002c5c40(obj, &b->f[5], av1_s7pr_002826f0(av1_s7pr_ro_0040ff28, i), 1.0f, 0.0f, 1.0f, -1);
        av1_s7pr_002c5c40(obj, &b->f[6], av1_s7pr_002826f0(av1_s7pr_ro_004294f8, i), 0.0f, 0.0f, 0.0f, -1);
        av1_s7pr_002c5c40(obj, &b->f[7], av1_s7pr_002826f0(av1_s7pr_ro_00429508, i), 0.0f, 0.0f, 1.0f, -1);
        av1_s7pr_002c5c40(obj, &b->f[8], av1_s7pr_002826f0(av1_s7pr_ro_00429518, i), 0.0f, 0.0f, 0.0f, -1);
        av1_s7pr_002c5c40(obj, &b->f[9], av1_s7pr_002826f0(av1_s7pr_ro_00429528, i), 0.0f, 0.0f, 1.0f, -1);
        av1_s7pr_002c5c40(obj, &b->f[10], av1_s7pr_002826f0(av1_s7pr_ro_0040ff40, i), 1.0f, 0.0f, 1.0f, -1);
        av1_s7pr_002c5c40(obj, &b->f[11], av1_s7pr_002826f0(av1_s7pr_ro_00429538, i), 1.0f, 0.0f, 1.0f, -1);
        av1_s7pr_002c5c40(obj, &b->f[12], av1_s7pr_002826f0(av1_s7pr_ro_00429548, i), 1.0f, 0.0f, 1.0f, -1);
        av1_s7pr_002c5c40(obj, &b->f[13], av1_s7pr_002826f0(av1_s7pr_ro_00429558, i), 1.0f, 0.0f, 1.0f, -1);
        av1_s7pr_002c5c40(obj, &b->f[14], av1_s7pr_002826f0(av1_s7pr_ro_00429568, i), 0.0f, -1.0f, 1.0f, -1);
        av1_s7pr_002c5c88(obj, &b->f[15], av1_s7pr_002826f0(av1_s7pr_ro_00429570, i), 1, 10, 1, -1);
        av1_s7pr_002c5c40(obj, &b->f[16], av1_s7pr_002826f0(av1_s7pr_ro_00429580, i), 0.0f, -180.0f, 180.0f, -1);
        av1_s7pr_002c5c40(obj, &b->f[17], av1_s7pr_002826f0(av1_s7pr_ro_0040ff58, i), 180.0f, 0.0f, 180.0f, -1);
        av1_s7pr_002c5c40(obj, &b->f[18], av1_s7pr_002826f0(av1_s7pr_ro_00429590, i), 0.0f, -720.0f, 720.0f, -1);
        av1_s7pr_002c5c40(obj, &b->f[19], av1_s7pr_002826f0(av1_s7pr_ro_0040ff78, i), 0.0f, 0.0f, 720.0f, -1);
        i++;
    } while (i < 3);
}

/* 0x00287da0 (48B) */
#if defined(__mips__)
extern u8 av1_s7pr_g_0043f9f0[];
#endif
void av1_s7pr_00287da0(u32 a0, f32 f12, f32 f13) {
    f32 arr[2];
    arr[0] = f12;
    arr[1] = f13;
    av1_s7pr_003485d0(av1_s7pr_g_0043f9f0, (u8)a0, arr);
}

/* 0x00287fb8, 0x002880b0, 0x00288230 (3 x 40B) */
void av1_s7pr_00287fb8(void) { av1_s7pr_00287fe0(1.0f, 0.0f); }
void av1_s7pr_002880b0(void) { av1_s7pr_002880d8(1.0f, 0.0f); }
void av1_s7pr_00288230(void) { av1_s7pr_00288258(1.0f, 0.0f); }

/* 0x0028ada0 (180B) */
void av1_s7pr_0028ada0(void) {
    av1_s7pr_0029b520();
    av1_s7pr_002b4120();
    av1_s7pr_002a1a80();
    av1_s7pr_0028bfc0(0);
    av1_s7pr_002b0208();
    av1_s7pr_00253288(0);
    av1_s7pr_002ac6d8();
    av1_s7pr_002abd00();
    av1_s7pr_002ada50();
    av1_s7pr_002b16c0();
    av1_s7pr_002a0158();
    av1_s7pr_0029d5e0();
    av1_s7pr_00219fe0();
    av1_s7pr_002a0e20();
    av1_s7pr_002a1010();
    av1_s7pr_002a1318();
    av1_s7pr_0028b508();
    av1_s7pr_00222388();
    av1_s7pr_0021a1d0();
    av1_s7pr_002531c8();
}

/* 0x002ae0a8 (108B) */
void av1_s7pr_002ae0a8(void *s3, void *s2, void *s1) {
    s32 s0 = 0;
    do {
        av1_s7pr_00397d18(s3, s0, s2, s1);
        s0++;
    } while (s0 < 4);
}

/* 0x002b2580 (100B) */
void av1_s7pr_002b2580(void *s0) {
    void *v0 = av1_s7pr_0028d5c0(130, av1_s7pr_ro_00429a40, s0, 0);
    if (v0 == NULL) {
        v0 = av1_s7pr_0028d5c0(134, av1_s7pr_ro_00429a40, s0, 0);
    }
    av1_s7pr_002b25f0(v0);
}

/* 0x002c22d8 (76B) */
typedef struct Av1S7PrVec3_2 {
    f32 x, y, z;
} Av1S7PrVec3_2;
typedef struct Av1S7PrObjC22D_A {
    u8 pad0[0x30];
    Av1S7PrVec3_2 v;
} Av1S7PrObjC22D_A;
typedef struct Av1S7PrObjC22D_B {
    u8 pad0[0x10];
    Av1S7PrVec3_2 v;
} Av1S7PrObjC22D_B;

void av1_s7pr_002c22d8(Av1S7PrObjC22D_A *s1, Av1S7PrObjC22D_B *s0) {
    Av1S7PrVec3_2 *dst;
    av1_s7pr_00333a40(s1, s0);
    dst = &s0->v;
    dst->x = s1->v.x;
    dst->y = s1->v.y;
    dst->z = s1->v.z;
}

/* 0x002c5f68 (40B) */
f32 av1_s7pr_002c5f68(f32 f20) {
    return av1_s7pr_002c5f30() * f20;
}

/* 0x002c6620 (44B) */
typedef struct Av1S7PrObjC662 {
    u32 f00, f04;
} Av1S7PrObjC662;
void av1_s7pr_002c6620(Av1S7PrObjC662 *s0) {
    av1_s7pr_002c6aa8(s0);
    s0->f04 = 0;
    s0->f00 = 0;
}
