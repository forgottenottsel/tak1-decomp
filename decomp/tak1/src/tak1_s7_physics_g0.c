#include "ps2_types.h"

/* Tak 1 (SLUS-20519) Sprint 7.1 Physics / Engine Core (-O2 -G0 -fno-common). */

#if !defined(__mips__)
#include <string.h>
extern u8 *av1_s7pr_ptr32_read(const void *slot);
extern void av1_s7pr_ptr32_write(void *slot, const void *ptr);
__extension__ typedef unsigned __int128 Av1S7PrU128;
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
static inline u16 av1_s7pr_rd_u16(const void *base, s32 off) {
    u16 v; memcpy(&v, (const u8 *)base + off, sizeof(v)); return v;
}
static inline f32 av1_s7pr_rd_f32(const void *base, s32 off) {
    f32 v; memcpy(&v, (const u8 *)base + off, sizeof(v)); return v;
}
static inline void av1_s7pr_wr_f32(void *base, s32 off, f32 v) {
    memcpy((u8 *)base + off, &v, sizeof(v));
}
static inline Av1S7PrU128 av1_s7pr_rd_u128(const void *base, s32 off) {
    Av1S7PrU128 v; memcpy(&v, (const u8 *)base + off, sizeof(v)); return v;
}
static inline void av1_s7pr_wr_u128(void *base, s32 off, Av1S7PrU128 v) {
    memcpy((u8 *)base + off, &v, sizeof(v));
}
#define AV1_S7PR_RD_PTR32(b, o)    av1_s7pr_ptr32_read((const u8 *)(b) + (o))
#define AV1_S7PR_WR_PTR32(b, o, v) av1_s7pr_ptr32_write((u8 *)(b) + (o), (v))
#define AV1_S7PR_RD_PTR64(b, o)    av1_s7pr_rd_ptr64((b), (o))
#define AV1_S7PR_WR_PTR64(b, o, v) av1_s7pr_wr_ptr64((b), (o), (v))
#define AV1_S7PR_RD_S32(b, o)      av1_s7pr_rd_s32((b), (o))
#define AV1_S7PR_RD_U32(b, o)      av1_s7pr_rd_u32((b), (o))
#define AV1_S7PR_RD_U16(b, o)      av1_s7pr_rd_u16((b), (o))
#define AV1_S7PR_RD_F32(b, o)      av1_s7pr_rd_f32((b), (o))
#define AV1_S7PR_WR_F32(b, o, v)   av1_s7pr_wr_f32((b), (o), (v))
#define AV1_S7PR_RD_U128(b, o)     av1_s7pr_rd_u128((b), (o))
#define AV1_S7PR_WR_U128(b, o, v)  av1_s7pr_wr_u128((b), (o), (v))
#else
typedef unsigned int Av1S7PrU128 __attribute__((mode(TI)));
#define AV1_S7PR_RD_PTR32(b, o)    (*(u8 *const *)((const u8 *)(b) + (o)))
#define AV1_S7PR_WR_PTR32(b, o, v) (*(const void **)((u8 *)(b) + (o)) = (v))
#define AV1_S7PR_RD_PTR64(b, o)    (*(u8 *const *)((const u8 *)(b) + (o)))
#define AV1_S7PR_WR_PTR64(b, o, v) (*(const void **)((u8 *)(b) + (o)) = (v))
#define AV1_S7PR_RD_S32(b, o)      (*(const s32 *)((const u8 *)(b) + (o)))
#define AV1_S7PR_RD_U32(b, o)      (*(const u32 *)((const u8 *)(b) + (o)))
#define AV1_S7PR_RD_U16(b, o)      (*(const u16 *)((const u8 *)(b) + (o)))
#define AV1_S7PR_RD_F32(b, o)      (*(const f32 *)((const u8 *)(b) + (o)))
#define AV1_S7PR_WR_F32(b, o, v)   (*(f32 *)((u8 *)(b) + (o)) = (v))
#endif

extern const u8 av1_s7pr_ro_00408e68[];
extern const u8 av1_s7pr_ro_0040edf0[];
extern const u8 av1_s7pr_ro_0040ee08[];
extern const u8 av1_s7pr_ro_0040ee20[];
extern const u8 av1_s7pr_ro_0040ee88[];
extern const u8 av1_s7pr_ro_0040f058[];
extern const u8 av1_s7pr_ro_0040f0d0[];
extern const u8 av1_s7pr_ro_0040f0e8[];
extern const u8 av1_s7pr_ro_0040f100[];

extern u8 av1_s7pr_g_004374b0[];
extern void av1_s7pr_c_0021d2b8_vp(void *);
extern void av1_s7pr_c_0021d348_vp(void *);

typedef void (*Av1S7PrMfpFn1)(void *);
typedef void (*Av1S7PrMfpFn2)(void *, s32);

typedef struct Av1S7PrMfpBox {
    u32 unk0;
    u8 *obj;
    s16 delta;
    s16 index;
    union { Av1S7PrMfpFn1 fn; s16 voff; } u;
} Av1S7PrMfpBox;

typedef struct Av1S7PrCachedBase {
    u8 valid;
    u8 pad[7];
    u8 *obj;
    s16 delta;
    s16 index;
    union { Av1S7PrMfpFn1 fn; s16 voff; } u;
    union { u32 u32v; f32 f32v; u8 u8v; } val;
} Av1S7PrCachedBase;

typedef struct Av1S7PrCachedU128Pair {
    u8 valid;
    u8 pad[7];
    u8 *obj;
    s16 delta;
    s16 index;
    union { Av1S7PrMfpFn1 fn; s16 voff; } u;
    u8 pad2[12];
    Av1S7PrU128 v0;
    Av1S7PrU128 v1;
} Av1S7PrCachedU128Pair;

typedef struct Av1S7PrItem60 {
    u32 f0;
    u32 f4;
    u32 pad8[2];
    Av1S7PrU128 f10;
    Av1S7PrU128 f20;
    u16 f30;
    u8 f32;
    f32 f34;
    u32 f38;
} Av1S7PrItem60;

typedef struct Av1S7PrCachedItem60 {
    u8 valid;
    u8 pad[7];
    u8 *obj;
    s16 delta;
    s16 index;
    union { Av1S7PrMfpFn1 fn; s16 voff; } u;
    u8 pad2[12];
    Av1S7PrItem60 val;
} Av1S7PrCachedItem60;

typedef struct Av1S7Pr_004374b0 {
    u8 pad0[0x98];
    u8 *ptrs[3];
    s32 counts[3];
} Av1S7Pr_004374b0;

typedef struct Av1S7PrCell240 {
    u8 pad0[0x60];
    f32 x;
    f32 y;
    u8 pad68[0x88];
} Av1S7PrCell240;

typedef struct Av1S7PrGridCtx {
    u8 pad0[0x94];
    Av1S7PrCell240 *grid;
    s32 nx;
    s32 ny;
} Av1S7PrGridCtx;

#if defined(__mips__)
static __inline__ void av1_s7pr_copy_item60(Av1S7PrItem60 *dst, const Av1S7PrItem60 *src) {
    dst->f4 = src->f4;
    dst->f10 = src->f10;
    dst->f20 = src->f20;
    dst->f30 = src->f30;
    dst->f32 = src->f32;
    dst->f34 = src->f34;
    dst->f38 = src->f38;
}
#endif

#if !defined(__mips__)
#define AV1_S7PR_DEF_MFP124(addr) \
    void av1_s7pr_##addr(u8 *box_p) { \
        (void)box_p; \
    }
#define AV1_S7PR_DEF_MFP136(addr) \
    void av1_s7pr_##addr(u8 *box_p, s32 arg1) { \
        (void)box_p; (void)arg1; \
    }
#define AV1_S7PR_DEF_CACHED_U32(addr) \
    void av1_s7pr_##addr(u8 *self_p, u32 *out) { \
        *out = AV1_S7PR_RD_U32(self_p, 20); \
    }
#define AV1_S7PR_DEF_CACHED_F32(addr) \
    void av1_s7pr_##addr(u8 *self_p, f32 *out) { \
        *out = AV1_S7PR_RD_F32(self_p, 20); \
    }
#define AV1_S7PR_DEF_CACHED_U8(addr) \
    void av1_s7pr_##addr(u8 *self_p, u8 *out) { \
        *out = self_p[20]; \
    }
#define AV1_S7PR_DEF_CACHED_U128P(addr) \
    void av1_s7pr_##addr(u8 *self_p, u8 *out_p) { \
        AV1_S7PR_WR_U128(out_p, 0, AV1_S7PR_RD_U128(self_p, 32)); \
        AV1_S7PR_WR_U128(out_p, 16, AV1_S7PR_RD_U128(self_p, 48)); \
    }
#else
#define AV1_S7PR_DEF_MFP124(addr) \
    void av1_s7pr_##addr(u8 *box_p) { \
        Av1S7PrMfpBox *box = (Av1S7PrMfpBox *)box_p; \
        s16 idx = box->index; \
        u64 slot = slot; \
        Av1S7PrMfpFn1 fn; \
        s32 d; \
        u8 *obj; \
        s32 off; \
        if (idx >= 0) { \
            u8 *vptr = *(u8 **)(box->obj + box->u.voff); \
            slot = ((u64 *)vptr)[idx - 1]; \
            fn = (Av1S7PrMfpFn1)(u32)(slot >> 32); \
        } else { \
            fn = box->u.fn; \
        } \
        obj = box->obj; \
        d = box->delta; \
        off = (idx >= 0) ? ((s16)slot + d) : d; \
        fn(obj + off); \
    }
#define AV1_S7PR_DEF_MFP136(addr) \
    void av1_s7pr_##addr(u8 *box_p, s32 arg1) { \
        Av1S7PrMfpBox *box = (Av1S7PrMfpBox *)box_p; \
        if (box->obj != NULL) { \
            s16 idx = box->index; \
            if (idx != 0) { \
                u64 slot = slot; \
                Av1S7PrMfpFn2 fn; \
                s32 d; \
                s32 off; \
                if (idx >= 0) { \
                    u8 *vptr = *(u8 **)(box->obj + box->u.voff); \
                    slot = ((u64 *)vptr)[idx - 1]; \
                    fn = (Av1S7PrMfpFn2)(u32)(slot >> 32); \
                } else { \
                    fn = (Av1S7PrMfpFn2)box->u.fn; \
                } \
                d = box->delta; \
                off = (idx >= 0) ? ((s16)slot + d) : d; \
                fn(box->obj + off, arg1); \
            } \
        } \
    }
#define AV1_S7PR_DEF_CACHED_U32(addr) \
    void av1_s7pr_##addr(u8 *self_p, u32 *out) { \
        Av1S7PrCachedBase *self = (Av1S7PrCachedBase *)self_p; \
        if (self->valid == 0U) { \
            s16 idx = self->index; \
            u64 slot = slot; \
            Av1S7PrMfpFn1 fn; \
            s32 d; \
            u8 *obj; \
            s32 off; \
            if (idx >= 0) { \
                u8 *vptr = *(u8 **)(self->obj + self->u.voff); \
                slot = ((u64 *)vptr)[idx - 1]; \
                fn = (Av1S7PrMfpFn1)(u32)(slot >> 32); \
            } else { \
                fn = self->u.fn; \
            } \
            obj = self->obj; \
            d = self->delta; \
            off = (idx >= 0) ? ((s16)slot + d) : d; \
            fn(obj + off); \
        } \
        *out = self->val.u32v; \
    }
#define AV1_S7PR_DEF_CACHED_F32(addr) \
    void av1_s7pr_##addr(u8 *self_p, f32 *out) { \
        Av1S7PrCachedBase *self = (Av1S7PrCachedBase *)self_p; \
        if (self->valid == 0U) { \
            s16 idx = self->index; \
            u64 slot = slot; \
            Av1S7PrMfpFn1 fn; \
            s32 d; \
            u8 *obj; \
            s32 off; \
            if (idx >= 0) { \
                u8 *vptr = *(u8 **)(self->obj + self->u.voff); \
                slot = ((u64 *)vptr)[idx - 1]; \
                fn = (Av1S7PrMfpFn1)(u32)(slot >> 32); \
            } else { \
                fn = self->u.fn; \
            } \
            obj = self->obj; \
            d = self->delta; \
            off = (idx >= 0) ? ((s16)slot + d) : d; \
            fn(obj + off); \
        } \
        *out = self->val.f32v; \
    }
#define AV1_S7PR_DEF_CACHED_U8(addr) \
    void av1_s7pr_##addr(u8 *self_p, u8 *out) { \
        Av1S7PrCachedBase *self = (Av1S7PrCachedBase *)self_p; \
        if (self->valid == 0U) { \
            s16 idx = self->index; \
            u64 slot = slot; \
            Av1S7PrMfpFn1 fn; \
            s32 d; \
            u8 *obj; \
            s32 off; \
            if (idx >= 0) { \
                u8 *vptr = *(u8 **)(self->obj + self->u.voff); \
                slot = ((u64 *)vptr)[idx - 1]; \
                fn = (Av1S7PrMfpFn1)(u32)(slot >> 32); \
            } else { \
                fn = self->u.fn; \
            } \
            obj = self->obj; \
            d = self->delta; \
            off = (idx >= 0) ? ((s16)slot + d) : d; \
            fn(obj + off); \
        } \
        *out = self->val.u8v; \
    }
#define AV1_S7PR_DEF_CACHED_U128P(addr) \
    void av1_s7pr_##addr(u8 *self_p, u8 *out_p) { \
        Av1S7PrCachedU128Pair *self = (Av1S7PrCachedU128Pair *)self_p; \
        Av1S7PrU128 *out = (Av1S7PrU128 *)out_p; \
        if (self->valid == 0U) { \
            s16 idx = self->index; \
            u64 slot = slot; \
            Av1S7PrMfpFn1 fn; \
            s32 d; \
            u8 *obj; \
            s32 off; \
            if (idx >= 0) { \
                u8 *vptr = *(u8 **)(self->obj + self->u.voff); \
                slot = ((u64 *)vptr)[idx - 1]; \
                fn = (Av1S7PrMfpFn1)(u32)(slot >> 32); \
            } else { \
                fn = self->u.fn; \
            } \
            obj = self->obj; \
            d = self->delta; \
            off = (idx >= 0) ? ((s16)slot + d) : d; \
            fn(obj + off); \
        } \
        out[0] = self->v0; \
        out[1] = self->v1; \
    }
#endif

AV1_S7PR_DEF_MFP124(002104f0)
AV1_S7PR_DEF_MFP124(00210570)
AV1_S7PR_DEF_MFP124(00210678)
AV1_S7PR_DEF_MFP124(002106f8)
AV1_S7PR_DEF_MFP124(00210928)
AV1_S7PR_DEF_MFP124(002109a8)
AV1_S7PR_DEF_MFP124(00210a28)
AV1_S7PR_DEF_MFP124(00210aa8)
AV1_S7PR_DEF_MFP124(00210d50)
AV1_S7PR_DEF_MFP124(00210dd0)
AV1_S7PR_DEF_MFP124(00210ed8)
AV1_S7PR_DEF_MFP124(00210f58)
AV1_S7PR_DEF_MFP124(00211060)
AV1_S7PR_DEF_MFP124(002110e0)
AV1_S7PR_DEF_MFP124(00211228)
AV1_S7PR_DEF_MFP124(002112a8)
AV1_S7PR_DEF_MFP124(00211328)
AV1_S7PR_DEF_MFP124(002113a8)
AV1_S7PR_DEF_MFP124(00211740)
AV1_S7PR_DEF_MFP124(002117c0)
AV1_S7PR_DEF_MFP124(00211840)
AV1_S7PR_DEF_MFP124(002118c0)
AV1_S7PR_DEF_MFP124(00211940)
AV1_S7PR_DEF_MFP124(00211a78)
AV1_S7PR_DEF_MFP124(00211af8)
AV1_S7PR_DEF_MFP124(00211cc8)
AV1_S7PR_DEF_MFP124(00211dd0)
AV1_S7PR_DEF_MFP124(00211e50)
AV1_S7PR_DEF_MFP124(00211ed0)
AV1_S7PR_DEF_MFP124(00211f50)
AV1_S7PR_DEF_MFP124(00211fd0)
AV1_S7PR_DEF_MFP124(00212050)
AV1_S7PR_DEF_MFP124(002120d0)
AV1_S7PR_DEF_MFP124(00212150)
AV1_S7PR_DEF_MFP124(002121d0)
AV1_S7PR_DEF_MFP124(00212250)
AV1_S7PR_DEF_MFP124(002122d0)
AV1_S7PR_DEF_MFP124(00212350)
AV1_S7PR_DEF_MFP124(002123d0)
AV1_S7PR_DEF_MFP136(002105f0)
AV1_S7PR_DEF_MFP136(00210e50)
AV1_S7PR_DEF_MFP136(00210fd8)
AV1_S7PR_DEF_MFP136(002116b8)
AV1_S7PR_DEF_MFP136(00211b78)
AV1_S7PR_DEF_MFP136(00211d48)
AV1_S7PR_DEF_CACHED_U32(00210410)
AV1_S7PR_DEF_CACHED_U32(002107d0)
AV1_S7PR_DEF_CACHED_U32(00210888)
AV1_S7PR_DEF_CACHED_U32(00210b40)
AV1_S7PR_DEF_CACHED_F32(00210bf8)
AV1_S7PR_DEF_CACHED_F32(00211440)
AV1_S7PR_DEF_CACHED_F32(002119d8)
AV1_S7PR_DEF_CACHED_U8(00210cb0)
AV1_S7PR_DEF_CACHED_U8(002114f8)
AV1_S7PR_DEF_CACHED_U128P(00211180)
AV1_S7PR_DEF_CACHED_U128P(00211c20)

void av1_s7pr_00211598(u8 *dst_p, const u8 *src_p) {
#if !defined(__mips__)
    dst_p[0] = 1U;
    memcpy(dst_p + 36, src_p + 4, 4);
    memcpy(dst_p + 48, src_p + 16, 32);
    memcpy(dst_p + 80, src_p + 48, 12);
#else
    Av1S7PrCachedItem60 *dst = (Av1S7PrCachedItem60 *)dst_p;
    const Av1S7PrItem60 *src = (const Av1S7PrItem60 *)src_p;
    dst->valid = 1U;
    av1_s7pr_copy_item60(&dst->val, src);
#endif
}

void av1_s7pr_002115e0(u8 *self_p, u8 *out_p) {
#if !defined(__mips__)
    (void)self_p;
    memcpy(out_p + 4, self_p + 36, 4);
    memcpy(out_p + 16, self_p + 48, 32);
    memcpy(out_p + 48, self_p + 80, 12);
#else
    Av1S7PrCachedItem60 *self = (Av1S7PrCachedItem60 *)self_p;
    Av1S7PrItem60 *out = (Av1S7PrItem60 *)out_p;
    if (self->valid == 0U) {
        s16 idx = self->index;
        u64 slot = slot;
        Av1S7PrMfpFn1 fn;
        s32 d;
        u8 *obj;
        s32 off;
        if (idx >= 0) {
            u8 *vptr = *(u8 **)(self->obj + self->u.voff);
            slot = ((u64 *)vptr)[idx - 1];
            fn = (Av1S7PrMfpFn1)(u32)(slot >> 32);
        } else {
            fn = self->u.fn;
        }
        obj = self->obj;
        d = self->delta;
        off = (idx >= 0) ? ((s16)slot + d) : d;
        fn(obj + off);
    }
    av1_s7pr_copy_item60(out, &self->val);
#endif
}

#define AV1_S7PR_DEF_DTOR_112(addr, rosym) \
    void av1_s7pr_##addr(u8 *self, u32 flags) { \
        AV1_S7PR_WR_PTR64(self, 16, (rosym)); \
        if (AV1_S7PR_RD_S32(self, 0) == 0) { \
            u8 *child = AV1_S7PR_RD_PTR64(self, 44); \
            if (child != NULL) { \
                av1_s7pr_c_0021d348_vp(child); \
            } \
        } \
        AV1_S7PR_WR_PTR64(self, 16, av1_s7pr_ro_00408e68); \
        if ((flags & 1U) != 0U) { \
            av1_s7pr_c_0021d2b8_vp(self); \
        } \
    }

AV1_S7PR_DEF_DTOR_112(0024a080, av1_s7pr_ro_0040edf0)
AV1_S7PR_DEF_DTOR_112(0024a0f0, av1_s7pr_ro_0040ee08)
AV1_S7PR_DEF_DTOR_112(0024a160, av1_s7pr_ro_0040ee20)
AV1_S7PR_DEF_DTOR_112(0024a1d0, av1_s7pr_ro_0040ee88)
AV1_S7PR_DEF_DTOR_112(0024a240, av1_s7pr_ro_0040f058)
AV1_S7PR_DEF_DTOR_112(0024a2b0, av1_s7pr_ro_0040f0d0)
AV1_S7PR_DEF_DTOR_112(0024a320, av1_s7pr_ro_0040f0e8)
AV1_S7PR_DEF_DTOR_112(0024a390, av1_s7pr_ro_0040f100)

void av1_s7pr_00254d88(s32 idx, u32 key, u16 *p0, u16 *p1, u16 *p2, u16 *p3) {
#if !defined(__mips__)
    u8 *base = AV1_S7PR_RD_PTR32(av1_s7pr_g_004374b0, 0x98 + idx * 4);
    u8 *entry;
    if (base == NULL) { return; }
    entry = base + (key & 0x7fffU) * 24U;
#else
    u8 *entry = ((Av1S7Pr_004374b0 *)av1_s7pr_g_004374b0)->ptrs[idx] + (key & 0x7fffU) * 24U;
#endif
    if (p0 != NULL) { *p0 = AV1_S7PR_RD_U16(entry, 4); }
    if (p1 != NULL) { *p1 = AV1_S7PR_RD_U16(entry, 6); }
    if (p2 != NULL) { *p2 = AV1_S7PR_RD_U16(entry, 8); }
    if (p3 != NULL) { *p3 = AV1_S7PR_RD_U16(entry, 10); }
}

void av1_s7pr_00254df0(s32 idx, u32 key, u16 *p0, u16 *p1, u16 *p2, u16 *p3) {
#if !defined(__mips__)
    u8 *base = AV1_S7PR_RD_PTR32(av1_s7pr_g_004374b0, 0x98 + idx * 4);
    u8 *entry;
    if (base == NULL) { return; }
    entry = base + (key & 0x7fffU) * 24U;
#else
    u8 *entry = ((Av1S7Pr_004374b0 *)av1_s7pr_g_004374b0)->ptrs[idx] + (key & 0x7fffU) * 24U;
#endif
    if (p0 != NULL) { *p0 = AV1_S7PR_RD_U16(entry, 12); }
    if (p1 != NULL) { *p1 = AV1_S7PR_RD_U16(entry, 14); }
    if (p2 != NULL) { *p2 = AV1_S7PR_RD_U16(entry, 16); }
    if (p3 != NULL) { *p3 = AV1_S7PR_RD_U16(entry, 18); }
}

#define AV1_S7PR_DEF_GRID_OP(addr, off_hex, op) \
    void av1_s7pr_##addr(u8 *ctx_p, s32 k) { \
        s32 j; \
        s32 i; \
        s32 ny; \
        s32 nx; \
        u8 *grid; \
        if (ctx_p == NULL) { return; } \
        ny = AV1_S7PR_RD_S32(ctx_p, 0x9c); \
        nx = AV1_S7PR_RD_S32(ctx_p, 0x98); \
        grid = AV1_S7PR_RD_PTR32(ctx_p, 0x94); \
        if (grid == NULL) { return; } \
        (void)k; \
        for (j = 0; j < ny && j < 1024; j++) { \
            for (i = 0; i < nx && i < 1024; i++) { \
                u8 *p = grid + (j * nx + i) * 240 + (off_hex); \
                AV1_S7PR_WR_F32(p, k * 8, AV1_S7PR_RD_F32(p, k * 8) op 1.0f); \
            } \
        } \
    }

#if defined(__mips__)
#undef AV1_S7PR_DEF_GRID_OP
#define AV1_S7PR_DEF_GRID_OP(addr, off_hex, op) \
    void av1_s7pr_##addr(u8 *ctx_p, s32 k) { \
        Av1S7PrGridCtx *ctx = (Av1S7PrGridCtx *)ctx_p; \
        s32 j; \
        for (j = 0; j < ctx->ny; j++) { \
            s32 i; \
            for (i = 0; i < ctx->nx; i++) { \
                u8 *p = (u8 *)&ctx->grid[j * ctx->nx + i] + (off_hex); \
                *(f32 *)(p + (k << 3)) op##= 1.0f; \
            } \
        } \
    }
AV1_S7PR_DEF_GRID_OP(00265f78, 0x60, -)
AV1_S7PR_DEF_GRID_OP(00266000, 0x64, -)
AV1_S7PR_DEF_GRID_OP(00266088, 0x60, +)
AV1_S7PR_DEF_GRID_OP(00266110, 0x64, +)
#else
AV1_S7PR_DEF_GRID_OP(00265f78, 0x60, -)
AV1_S7PR_DEF_GRID_OP(00266000, 0x64, -)
AV1_S7PR_DEF_GRID_OP(00266088, 0x60, +)
AV1_S7PR_DEF_GRID_OP(00266110, 0x64, +)
#endif

/* ============================================================================
 * Wave 3 Physics / Engine Core additions (35 functions)
 * ============================================================================ */

#if !defined(__mips__)
static inline void av1_s7pr_wr_s32(void *base, s32 off, s32 v) {
    memcpy((u8 *)base + off, &v, sizeof(v));
}
static inline void av1_s7pr_wr_u32(void *base, s32 off, u32 v) {
    memcpy((u8 *)base + off, &v, sizeof(v));
}
static inline void av1_s7pr_wr_u16(void *base, s32 off, u16 v) {
    memcpy((u8 *)base + off, &v, sizeof(v));
}
static inline void av1_s7pr_wr_u8(void *base, s32 off, u8 v) {
    *((u8 *)base + off) = v;
}

#define AV1_S7PR_WR_S32(b, o, v) av1_s7pr_wr_s32((b), (o), (v))
#define AV1_S7PR_WR_U32(b, o, v) av1_s7pr_wr_u32((b), (o), (v))
#define AV1_S7PR_WR_U16(b, o, v) av1_s7pr_wr_u16((b), (o), (v))
#define AV1_S7PR_WR_U8(b, o, v)  av1_s7pr_wr_u8((b), (o), (v))

#endif

typedef struct Av1S7PrVal4 {
    u8 b[4];
} Av1S7PrVal4;

extern void av1_s7pr_002c5c40(void *o, void *fld, const void *nm, f32 a, f32 b, f32 c, s32 d);
extern void av1_s7pr_002c5cc8(void *o, void *fld, const void *nm, s32 d, s32 e);
extern void av1_s7pr_002c5d98(void *o, void *fld, const void *nm, f32 a, f32 b, f32 c, s32 d, f32 m1, f32 m2, f32 m3, f32 m4, f32 m5, f32 m6);
extern const u8 av1_s7pr_ro_0040f0b8[];
extern const u8 av1_s7pr_ro_0040eff8[];
extern const u8 av1_s7pr_ro_0040efc8[];
extern const u8 av1_s7pr_ro_00424fd8[];
extern const u8 av1_s7pr_ro_003faff8[];
extern const u8 av1_s7pr_ro_00424fe8[];
extern const u8 av1_s7pr_ro_00424ff8[];
extern const u8 av1_s7pr_ro_003fb010[];
extern const u8 av1_s7pr_ro_003fb028[];
extern const u8 av1_s7pr_ro_00425008[];
extern const u8 av1_s7pr_ro_00425018[];
extern const u8 av1_s7pr_ro_00425028[];
extern const u8 av1_s7pr_ro_00425038[];
extern const u8 av1_s7pr_ro_00425040[];
extern const u8 av1_s7pr_ro_00425050[];
extern const u8 av1_s7pr_ro_00429010[];
extern u32 av1_s7pr_vt_0040dfa8[];
extern u32 av1_s7pr_vt_00408eb0[];
extern u32 av1_s7pr_vt_0040e980[];
extern u32 av1_s7pr_vt_0040e818[];
extern u32 av1_s7pr_vt_0040e6f8[];
extern u32 av1_s7pr_vt_00411728[];
extern u32 av1_s7pr_vt_00410150[];
extern u32 av1_s7pr_vt_004101d0[];

extern void av1_s7pr_00212500(void *p);
extern void av1_s7pr_00212ba8(void);
extern void av1_s7pr_00227888(void *p, s32 n);
extern void *av1_s7pr_0022d220(void *p, void *a1, void *a2, void *a3, void *t0);
extern void av1_s7pr_0024d540(void *slot);
extern void av1_s7pr_0024e9c8(s32 a, s32 b);
extern void av1_s7pr_0036a870(s32 a0, s32 a1);
extern void av1_s7pr_00223560(s32 a0);
extern void av1_s7pr_00377798(void);
extern void av1_s7pr_00223228(void);
extern void *av1_s7pr_00380e38(void *p, s32 c, s32 n);
extern void *av1_s7pr_0021ca78(u32 sz, s32 align, s32 zero);
extern void av1_s7pr_0021f030(void *p, s32 a1);
extern void av1_s7pr_0021f078(void *p, void *buf, s32 cnt, s32 stride);
extern void av1_s7pr_0025a808(void);
extern void av1_s7pr_002531c8(void);
extern u32 av1_s7pr_00253cc0(void);
extern void *av1_s7pr_00252bb0(void *mem, void *o, void *a2, u16 a3, s16 a4);
extern void av1_s7pr_0021f390(void *list, void *p);
extern void *av1_s7pr_c_0021d158_pi(s32 sz);
extern void av1_s7pr_0025ce98(u16 h, void *a2);
extern void av1_s7pr_00256820(void *a0, void *a1, void *a2, u32 a3, void *t0, void *t1, void *t2, u32 t3, s32 s0, s32 s1, s32 s2);
extern void av1_s7pr_00257b70(s32 a0, s32 a1, u32 a2, u32 a3);
extern void av1_s7pr_0025abc8(u16 a0, s32 a1);
extern void *av1_s7pr_00282738(void *p);
extern void av1_s7pr_003821d0_u(char *buf, const void *fmt, u32 val);
extern u32 av1_s7pr_strlen_00381438(const char *s);
extern s32 av1_s7pr_002c6b30(void *a0, char *buf, s32 len);
extern void av1_s7pr_00271318(void *p);

#if !defined(__mips__)
extern u8 av1_s7pr_g_003e4110[];
extern u8 av1_s7pr_g_004352c8[];
extern u8 av1_s7pr_g_00437330[];
extern u8 av1_s7pr_g_003e57ac[];
extern u8 av1_s7pr_g_003e5725[];
extern u8 av1_s7pr_g_003e5734[];
extern u8 av1_s7pr_g_00437580[];
extern u8 av1_s7pr_g_003e5700[];
extern f32 av1_s7pr_g_0042908c;

static inline void av1_s7pr_unlink_node_host(u8 *s0) {
    u8 *hdr;
    if (s0 == NULL) { return; }
    hdr = AV1_S7PR_RD_PTR32(s0, 0x00);
    if (hdr != NULL) {
        s32 f0c_n = AV1_S7PR_RD_S32(s0, 0x0c);
        s32 f0c_h = AV1_S7PR_RD_S32(hdr, 0x0c);
        u8 *base = AV1_S7PR_RD_PTR64(hdr, 0x00);
        u32 prev = AV1_S7PR_RD_U32(s0, 0x04);
        u32 next = AV1_S7PR_RD_U32(s0, 0x08);
        if (f0c_n == f0c_h) {
            AV1_S7PR_WR_U32(hdr, 0x10, prev);
            if (prev == 0xffffffffU) {
                AV1_S7PR_WR_S32(hdr, 0x0c, 0);
            } else if (base != NULL) {
                s32 v1 = AV1_S7PR_RD_S32(base + prev, 0x0c);
                AV1_S7PR_WR_S32(hdr, 0x0c, v1);
                AV1_S7PR_WR_S32(base + prev, 0x08, v1);
            }
        } else if (base != NULL) {
            AV1_S7PR_WR_U32(base + next, 0x04, prev);
            if (prev != 0xffffffffU) {
                AV1_S7PR_WR_U32(base + prev, 0x08, next);
            }
        }
    }
}

void av1_s7pr_002305f8(void *s2_p, s32 flags) {
    u8 *s2 = (u8 *)s2_p;
    AV1_S7PR_WR_PTR64(s2, 0x10, av1_s7pr_ro_0040f0b8);
    av1_s7pr_unlink_node_host(AV1_S7PR_RD_PTR32(s2, 0x4c));
    av1_s7pr_unlink_node_host(AV1_S7PR_RD_PTR32(s2, 0x50));
    av1_s7pr_unlink_node_host(AV1_S7PR_RD_PTR32(s2, 0x54));
    AV1_S7PR_WR_PTR64(s2, 0x10, av1_s7pr_ro_00408e68);
    if ((flags & 1) != 0) { av1_s7pr_c_0021d2b8_vp(s2); }
}

void av1_s7pr_00240fe0(void *s2_p, s32 flags) {
    u8 *s2 = (u8 *)s2_p;
    AV1_S7PR_WR_PTR64(s2, 0x10, av1_s7pr_ro_0040eff8);
    av1_s7pr_unlink_node_host(AV1_S7PR_RD_PTR32(s2, 0x4c));
    av1_s7pr_unlink_node_host(AV1_S7PR_RD_PTR32(s2, 0x50));
    av1_s7pr_unlink_node_host(AV1_S7PR_RD_PTR32(s2, 0x54));
    AV1_S7PR_WR_PTR64(s2, 0x10, av1_s7pr_ro_00408e68);
    if ((flags & 1) != 0) { av1_s7pr_c_0021d2b8_vp(s2); }
}

void av1_s7pr_00246dc8(void *s2_p, s32 flags) {
    u8 *s2 = (u8 *)s2_p;
    AV1_S7PR_WR_PTR64(s2, 0x10, av1_s7pr_ro_0040efc8);
    av1_s7pr_unlink_node_host(AV1_S7PR_RD_PTR32(s2, 0x4c));
    av1_s7pr_unlink_node_host(AV1_S7PR_RD_PTR32(s2, 0x50));
    av1_s7pr_unlink_node_host(AV1_S7PR_RD_PTR32(s2, 0x54));
    AV1_S7PR_WR_PTR64(s2, 0x10, av1_s7pr_ro_00408e68);
    if ((flags & 1) != 0) { av1_s7pr_c_0021d2b8_vp(s2); }
}

void av1_s7pr_002100d0(void *s0_p) {
    u8 *s0 = (u8 *)s0_p;
    av1_s7pr_002c5c40(s0, s0 + 0x24, av1_s7pr_ro_00424fd8, 0.0f, 0.0f, 100.0f, -1);
    av1_s7pr_002c5c40(s0, s0 + 0x28, av1_s7pr_ro_003faff8, 70.0f, 0.0f, 500.0f, -1);
    av1_s7pr_002c5c40(s0, s0 + 0x2c, av1_s7pr_ro_00424fe8, -0.25f, -1.0f, 0.0f, -1);
    av1_s7pr_002c5c40(s0, s0 + 0x30, av1_s7pr_ro_00424ff8, 1.43f, 0.0f, 4.0f, 0);
    av1_s7pr_002c5c40(s0, s0 + 0x38, av1_s7pr_ro_003fb010, 0.7f, 0.0f, 5.0f, 0);
    av1_s7pr_002c5c40(s0, s0 + 0x40, av1_s7pr_ro_003fb028, 0.7f, 0.0f, 5.0f, 0);
    av1_s7pr_002c5c40(s0, s0 + 0x48, av1_s7pr_ro_00425008, 15.0f, 0.0f, 20.0f, -1);
    av1_s7pr_002c5c40(s0, s0 + 0x4c, av1_s7pr_ro_00425018, 10.58f, 0.0f, 20.0f, -1);
    (void)AV1_S7PR_RD_PTR64(s0, 0x18);
}

void av1_s7pr_00210298(void *s0_p) {
    u8 *s0 = (u8 *)s0_p;
    av1_s7pr_002c5cc8(s0, s0 + 0x30, av1_s7pr_ro_00425028, 0, -1);
    av1_s7pr_002c5d98(s0, s0 + 0x40, av1_s7pr_ro_00425038, 0.0f, 0.0f, 0.0f, -1, -1.0f, -1.0f, -1.0f, 1.0f, 1.0f, 1.0f);
    av1_s7pr_002c5c40(s0, s0 + 0x50, av1_s7pr_ro_00425040, 2.0f, 0.0f, 20.0f, -1);
    av1_s7pr_002c5c40(s0, s0 + 0x54, av1_s7pr_ro_00425018, 10.0f, 0.0f, 50.0f, -1);
    av1_s7pr_002c5c40(s0, s0 + 0x58, av1_s7pr_ro_00425050, 0.5f, 0.0f, 10.0f, -1);
}



void av1_s7pr_00227a40(void *s1_p, u32 s0) {
    u8 *s1 = (u8 *)s1_p;
    AV1_S7PR_WR_PTR64(s1, 0x0c, av1_s7pr_vt_0040dfa8);
    av1_s7pr_c_0021d2b8_vp(AV1_S7PR_RD_PTR64(s1, 0xb0));
    av1_s7pr_00227888(s1 + 0x98, 2);
    av1_s7pr_00227888(s1 + 0x80, 2);
    AV1_S7PR_WR_PTR64(s1, 0x0c, av1_s7pr_vt_00408eb0);
    if ((s0 & 1U) != 0U) { av1_s7pr_c_0021d2b8_vp(s1); }
}

void *av1_s7pr_0022d660(void *s0_p, void *a1, void *a2, s32 s1, s32 s2, void *t1, void *t2) {
    u8 *s0 = (u8 *)s0_p;
    av1_s7pr_0022d220(s0, a1, a2, t1, t2);
    AV1_S7PR_WR_PTR32(s0, 0x04, av1_s7pr_vt_0040e980);
    AV1_S7PR_WR_U8(s0, 0x40, (u8)(s8)s1);
    AV1_S7PR_WR_U8(s0, 0x41, (u8)(s8)s2);
    return s0;
}

void *av1_s7pr_0022dcf0(void *s0_p, void *a1, void *a2, s32 s1, s32 s2, void *t1, void *t2) {
    u8 *s0 = (u8 *)s0_p;
    av1_s7pr_0022d220(s0, a1, a2, t1, t2);
    AV1_S7PR_WR_PTR32(s0, 0x04, av1_s7pr_vt_0040e818);
    AV1_S7PR_WR_S32(s0, 0x40, s1);
    AV1_S7PR_WR_S32(s0, 0x44, s2);
    return s0;
}

void *av1_s7pr_0022e288(void *s0_p, void *a1, void *a2, s32 s1, s32 s2, void *t1, void *t2) {
    u8 *s0 = (u8 *)s0_p;
    av1_s7pr_0022d220(s0, a1, a2, t1, t2);
    AV1_S7PR_WR_PTR32(s0, 0x04, av1_s7pr_vt_0040e6f8);
    AV1_S7PR_WR_S32(s0, 0x40, s1);
    AV1_S7PR_WR_U8(s0, 0x44, (u8)(s8)s2);
    return s0;
}

void *av1_s7pr_00248ad8(void *a0_p) {
    u8 *v0 = (u8 *)a0_p + 0x4c;
    s32 v1 = AV1_S7PR_RD_S32(v0, 0x0c) + 1;
    u8 *f08 = AV1_S7PR_RD_PTR32(v0, 0x08);
    AV1_S7PR_WR_S32(v0, 0x0c, v1);
    if (f08 != NULL && v1 >= AV1_S7PR_RD_S32(f08, 0x24)) { return NULL; }
    return v0;
}

u32 av1_s7pr_0024d900(s32 a0, s32 a1) {
    return AV1_S7PR_RD_U32(av1_s7pr_g_00437330, a1 * 12 + a0 * 84);
}
void av1_s7pr_0024d968(s32 a0, s32 a1) {
    AV1_S7PR_WR_U8(av1_s7pr_g_00437330, a1 * 12 + a0 * 84 + 8, 1U);
}
void av1_s7pr_0024d998(s32 a0, s32 a1) {
    AV1_S7PR_WR_U8(av1_s7pr_g_00437330, a1 * 12 + a0 * 84 + 8, 0U);
}

void av1_s7pr_00250128(s32 s0) {
    av1_s7pr_0036a870(0, 0);
    av1_s7pr_00223560(0);
    if (s0 != 0) { av1_s7pr_00377798(); }
    av1_s7pr_00223228();
    AV1_S7PR_WR_U32(av1_s7pr_g_003e57ac, 0, 0x12345678U);
}

void av1_s7pr_00250380(Av1S7PrVal4 a0) { memcpy(av1_s7pr_g_003e5725, a0.b, 4); }
void av1_s7pr_002503c8(Av1S7PrVal4 a0) { memcpy(av1_s7pr_g_003e5734, a0.b, 4); }

s32 av1_s7pr_00253100(s32 s2) {
    void *buf;
    av1_s7pr_00380e38(av1_s7pr_g_004374b0, 0, 232);
    AV1_S7PR_WR_U16(av1_s7pr_g_004374b0, 0x04, 0U);
    AV1_S7PR_WR_U8(av1_s7pr_g_004374b0, 0xb0, 0U);
    AV1_S7PR_WR_S32(av1_s7pr_g_004374b0, 0x00, s2);
    buf = av1_s7pr_0021ca78((u32)(s2 * 80), 16, 0);
    AV1_S7PR_WR_PTR32(av1_s7pr_g_004374b0, 0xb4, buf);
    av1_s7pr_0021f030(av1_s7pr_g_004374b0 + 0xb8, 0);
    av1_s7pr_0021f078(av1_s7pr_g_004374b0 + 0xb8, buf, s2, 80);
    av1_s7pr_0021f030(av1_s7pr_g_004374b0 + 0xc4, 0);
    av1_s7pr_0021f030(av1_s7pr_g_004374b0 + 0xd0, 0);
    av1_s7pr_0025a808();
    av1_s7pr_002531c8();
    return 1;
}

void av1_s7pr_00254248(void) {
    u32 v0 = av1_s7pr_00253cc0();
    AV1_S7PR_WR_U32(av1_s7pr_g_004374b0, 0x3c, AV1_S7PR_RD_U32(av1_s7pr_g_004374b0, 0x38));
    AV1_S7PR_WR_U32(av1_s7pr_g_004374b0, 0x40, v0);
}

void *av1_s7pr_00254680(void *o_p, void *a1, u16 a2, s16 a3) {
    u8 *o = (u8 *)o_p;
    u8 *p = (u8 *)av1_s7pr_00252bb0(av1_s7pr_c_0021d158_pi(48), o, a1, a2, a3);
    av1_s7pr_0021f390(av1_s7pr_g_00437580, p);
    if (o != NULL && p != NULL) {
        u8 *f48 = AV1_S7PR_RD_PTR64(o, 0x48);
        u8 *f10 = AV1_S7PR_RD_PTR64(p, 0x10);
        if (f48 != NULL && f10 != NULL) {
            u16 f0c = AV1_S7PR_RD_U16(p, 0x0c);
            s32 f30 = AV1_S7PR_RD_S32(f10 + (u32)f0c * 0x48U, 0x30);
            av1_s7pr_0021f390(f48 + f30 * 36 + 24, p);
        }
    }
    return p;
}

void av1_s7pr_00254d40(s32 ch, s32 idx, void *a2) {
    u8 *arr = AV1_S7PR_RD_PTR32(av1_s7pr_g_004374b0, 0x98 + ch * 4);
    u16 h = 0U;
    if (arr != NULL) {
        h = AV1_S7PR_RD_U16(arr + (idx & 0x7fff) * 24, 0x04);
    }
    av1_s7pr_0025ce98(h, a2);
}

void av1_s7pr_00257b40(void) {
    av1_s7pr_00257b70(0, 0, AV1_S7PR_RD_U32(av1_s7pr_g_003e5700, 0x00), AV1_S7PR_RD_U32(av1_s7pr_g_003e5700, 0x04));
}

void av1_s7pr_0025bf80(void *s0_p) {
    u8 *s0 = (u8 *)s0_p;
    u32 v = AV1_S7PR_RD_U32(av1_s7pr_g_003e5700, 0x60);
    av1_s7pr_0025abc8(AV1_S7PR_RD_U16(s0, 0x04), 0);
    AV1_S7PR_WR_U16(s0, 0x04, 0U);
    AV1_S7PR_WR_U32(av1_s7pr_g_003e5700, 0x64, v);
    AV1_S7PR_WR_U32(av1_s7pr_g_003e5700, 0x68, v);
}

void av1_s7pr_00265308(void *g_p, const Av1S7PrVal4 *vp) {
    const u8 *g = (const u8 *)g_p;
    s32 f98, f9c, i, j;
    u8 *b;
    if (g == NULL || vp == NULL) { return; }
    f98 = AV1_S7PR_RD_S32(g, 0x98);
    f9c = AV1_S7PR_RD_S32(g, 0x9c);
    b = AV1_S7PR_RD_PTR64(g, 0xb0);
    if (b == NULL) { return; }
    for (i = 0; i < f9c && i < 1024; i++) {
        for (j = 0; j < f98 && j < 1024; j++) {
            u8 *base = AV1_S7PR_RD_PTR32(b, 0x28);
            s32 f2c = AV1_S7PR_RD_S32(b, 0x2c);
            s32 f54 = AV1_S7PR_RD_S32(b, 0x54);
            if (base != NULL) {
                memcpy(base + (f2c * (i * f98 + j) + f54), vp->b, 4);
            }
        }
    }
}

void *av1_s7pr_002672f8(void *s0_p) {
    u8 *s0 = (u8 *)s0_p;
    AV1_S7PR_WR_U32(s0, 0x00, 0U);
    AV1_S7PR_WR_U32(s0, 0x04, 0U);
    AV1_S7PR_WR_PTR32(s0, 0x08, av1_s7pr_vt_00411728);
    av1_s7pr_00282738(s0 + 0x0c);
    AV1_S7PR_WR_PTR32(s0, 0x0c, av1_s7pr_vt_00410150);
    AV1_S7PR_WR_PTR32(s0, 0x08, av1_s7pr_vt_004101d0);
    AV1_S7PR_WR_U32(s0, 0x2c, 0U);
    return s0;
}

s32 av1_s7pr_002674c0(void *s0_p, s32 idx) {
    const u8 *s0 = (const u8 *)s0_p;
    char buf[80];
    u8 *arr = AV1_S7PR_RD_PTR64(s0, 0x2c);
    u16 val = (arr != NULL) ? AV1_S7PR_RD_U16(arr, idx * 2) : 0U;
    buf[0] = '\0';
    av1_s7pr_003821d0_u(buf, av1_s7pr_ro_00429010, val);
    return av1_s7pr_002c6b30(AV1_S7PR_RD_PTR64(s0, 0x00), buf, (s32)av1_s7pr_strlen_00381438(buf));
}

s32 av1_s7pr_00272b98(void *lst_p, void *node_p) {
    u8 *lst = (u8 *)lst_p;
    u8 *node = (u8 *)node_p;
    u8 *prev_n;
    u8 *next_n;
    if (node == NULL || lst == NULL) { return 0; }
    prev_n = AV1_S7PR_RD_PTR32(node, 0x00);
    next_n = AV1_S7PR_RD_PTR32(node, 0x04);
    if (AV1_S7PR_RD_PTR32(lst, 0x00) == node) {
        AV1_S7PR_WR_PTR32(lst, 0x00, next_n);
    } else if (prev_n != NULL) {
        AV1_S7PR_WR_PTR32(prev_n, 0x04, next_n);
    }
    if (AV1_S7PR_RD_PTR32(lst, 0x04) == node) {
        AV1_S7PR_WR_PTR32(lst, 0x04, prev_n);
    } else if (next_n != NULL) {
        AV1_S7PR_WR_PTR32(next_n, 0x00, prev_n);
    }
    AV1_S7PR_WR_PTR32(node, 0x00, NULL);
    AV1_S7PR_WR_PTR32(node, 0x04, NULL);
    AV1_S7PR_WR_S32(lst, 0x0c, AV1_S7PR_RD_S32(lst, 0x0c) - 1);
    return 1;
}

#else /* __mips__ */

/* ---- 0x002305f8, 0x00240fe0, 0x00246dc8 (3 x 688B dtors) ---- */
typedef struct Av1S7PrDtorSlot {
    s16 delta;
    u16 pad2;
    void (*fn)(void *self, s32 flags);
} Av1S7PrDtorSlot;

typedef struct Av1S7PrDtorVtbl {
    u8 pad0[8];
    Av1S7PrDtorSlot s1;
} Av1S7PrDtorVtbl;

typedef struct Av1S7PrDtorHdr {
    u8 *base;
    u8 pad4[8];
    s32 f0c;
    s32 f10;
} Av1S7PrDtorHdr;

typedef struct Av1S7PrDtorNode {
    Av1S7PrDtorHdr *hdr;
    u32 prev;
    u32 next;
    s32 f0c;
    Av1S7PrDtorVtbl *vtbl;
} Av1S7PrDtorNode;

typedef struct Av1S7PrDtorSub40 {
    u8 pad0[0xc];
    Av1S7PrDtorNode *n0;
    Av1S7PrDtorNode *n1;
    Av1S7PrDtorNode *n2;
} Av1S7PrDtorSub40;

typedef struct Av1S7PrDtorObj {
    u8 pad0[0x10];
    const void *vtbl10;
    u8 pad14[0x2c];
    Av1S7PrDtorSub40 sub;
} Av1S7PrDtorObj;

static __inline__ void av1_s7pr_unlink_node(Av1S7PrDtorNode *s0) {
    if (s0 != NULL) {
        if (s0->hdr != NULL) {
            Av1S7PrDtorVtbl *vt = s0->vtbl;
            vt->s1.fn((u8 *)s0 + vt->s1.delta, 2);
            {
                Av1S7PrDtorHdr *a2 = s0->hdr;
                if (s0->f0c == a2->f0c) {
                    u32 a0 = s0->prev;
                    a2->f10 = a0;
                    if (a0 == 0xffffffffU) {
                        a2->f0c = 0;
                    } else {
                        Av1S7PrDtorNode *n = (Av1S7PrDtorNode *)(a2->base + a0);
                        s32 v1 = n->f0c;
                        a2->f0c = v1;
                        n->next = v1;
                    }
                } else {
                    ((Av1S7PrDtorNode *)(a2->base + s0->next))->prev = s0->prev;
                    if (s0->prev != 0xffffffffU) {
                        ((Av1S7PrDtorNode *)(a2->base + s0->prev))->next = s0->next;
                    }
                }
            }
        } else {
            Av1S7PrDtorVtbl *vt = s0->vtbl;
            vt->s1.fn((u8 *)s0 + vt->s1.delta, 3);
        }
    }
}

#define AV1_S7PR_DEF_688_DTOR(addr, vt) \
void av1_s7pr_##addr(Av1S7PrDtorObj *s2, s32 flags) { \
    Av1S7PrDtorSub40 *s1 = &s2->sub; \
    s2->vtbl10 = (vt); \
    av1_s7pr_unlink_node(s1->n0); \
    av1_s7pr_unlink_node(s1->n1); \
    av1_s7pr_unlink_node(s1->n2); \
    s2->vtbl10 = av1_s7pr_ro_00408e68; \
    if (flags & 1) { \
        av1_s7pr_c_0021d2b8_vp(s2); \
    } \
}

AV1_S7PR_DEF_688_DTOR(002305f8, av1_s7pr_ro_0040f0b8)
AV1_S7PR_DEF_688_DTOR(00240fe0, av1_s7pr_ro_0040eff8)
AV1_S7PR_DEF_688_DTOR(00246dc8, av1_s7pr_ro_0040efc8)

/* ---- 0x002100d0 (456B) & 0x00210298 (280B) ---- */
typedef struct Av1S7PrPropVtbl {
    u8 pad0[0x10];
    s16 delta;
    u16 pad12;
    void (*fn)(void *self, s32 a1, s32 a2, s32 a3);
} Av1S7PrPropVtbl;

typedef struct Av1S7PrPropObj {
    u8 pad0[0x18];
    Av1S7PrPropVtbl *vtbl;
    u8 pad1c[8];
    u32 f24, f28, f2c, f30;
    u32 f34, f38, f3c, f40, f44, f48, f4c, f50, f54, f58;
} Av1S7PrPropObj;

void av1_s7pr_002100d0(Av1S7PrPropObj *s0) {
    Av1S7PrPropVtbl *vt;
    av1_s7pr_002c5c40(s0, &s0->f24, av1_s7pr_ro_00424fd8, 0.0f, 0.0f, 100.0f, -1);
    av1_s7pr_002c5c40(s0, &s0->f28, av1_s7pr_ro_003faff8, 70.0f, 0.0f, 500.0f, -1);
    av1_s7pr_002c5c40(s0, &s0->f2c, av1_s7pr_ro_00424fe8, -0.25f, -1.0f, 0.0f, -1);
    av1_s7pr_002c5c40(s0, &s0->f30, av1_s7pr_ro_00424ff8, 1.43f, 0.0f, 4.0f, 0);
    av1_s7pr_002c5c40(s0, &s0->f38, av1_s7pr_ro_003fb010, 0.7f, 0.0f, 5.0f, 0);
    av1_s7pr_002c5c40(s0, &s0->f40, av1_s7pr_ro_003fb028, 0.7f, 0.0f, 5.0f, 0);
    av1_s7pr_002c5c40(s0, &s0->f48, av1_s7pr_ro_00425008, 15.0f, 0.0f, 20.0f, -1);
    av1_s7pr_002c5c40(s0, &s0->f4c, av1_s7pr_ro_00425018, 10.58f, 0.0f, 20.0f, -1);
    vt = s0->vtbl;
    vt->fn((u8 *)s0 + vt->delta, 0, 0, 0);
}

void av1_s7pr_00210298(Av1S7PrPropObj *s0) {
    av1_s7pr_002c5cc8(s0, &s0->f30, av1_s7pr_ro_00425028, 0, -1);
    av1_s7pr_002c5d98(s0, &s0->f40, av1_s7pr_ro_00425038, 0.0f, 0.0f, 0.0f, -1, -1.0f, -1.0f, -1.0f, 1.0f, 1.0f, 1.0f);
    av1_s7pr_002c5c40(s0, &s0->f50, av1_s7pr_ro_00425040, 2.0f, 0.0f, 20.0f, -1);
    av1_s7pr_002c5c40(s0, &s0->f54, av1_s7pr_ro_00425018, 10.0f, 0.0f, 50.0f, -1);
    av1_s7pr_002c5c40(s0, &s0->f58, av1_s7pr_ro_00425050, 0.5f, 0.0f, 10.0f, -1);
}

/* ---- 0x00212b80 (40B) ---- */
extern void (*av1_s7pr_g_003e4110_w)(void);
void av1_s7pr_00212b80(void) {
    void (*fn)(void) = av1_s7pr_00212ba8;
    av1_s7pr_g_003e4110_w = fn;
    fn();
}

/* ---- 0x00215988 (40B) ---- */
typedef struct Av1S7PrObj1598 {
    u32 f00, f04, f08, f0c, f10;
    struct Av1S7PrObj1598 *f14;
} Av1S7PrObj1598;
extern Av1S7PrObj1598 *av1_s7pr_g_004352c8_p;
void av1_s7pr_00215988(u32 a0, Av1S7PrObj1598 *a1) {
    a1->f0c = a0;
    a1->f14 = av1_s7pr_g_004352c8_p;
    av1_s7pr_g_004352c8_p = a1;
    a1->f08 = a0;
    a1->f00 = 0;
    a1->f10 = 0;
    a1->f04 = 0;
}

/* ---- 0x00227a40 (116B) ---- */
typedef struct Av1S7PrObj27A4 {
    u8 pad0[0xc];
    void *vt;
    u8 pad10[0x70];
    u8 f80[0x18];
    u8 f98[0x18];
    void *fb0;
} Av1S7PrObj27A4;
void av1_s7pr_00227a40(Av1S7PrObj27A4 *s1, u32 s0) {
    s1->vt = av1_s7pr_vt_0040dfa8;
    av1_s7pr_c_0021d2b8_vp(s1->fb0);
    av1_s7pr_00227888(s1->f98, 2);
    av1_s7pr_00227888(s1->f80, 2);
    s1->vt = av1_s7pr_vt_00408eb0;
    if (s0 & 1U) {
        av1_s7pr_c_0021d2b8_vp(s1);
    }
}

/* ---- 0x0022d660, 0x0022dcf0, 0x0022e288 (3 x 92B) ---- */
typedef struct Av1S7PrObj22D6 {
    u32 f00;
    void *vt;
    u8 pad08[0x38];
    union {
        struct { s8 a, b; } bytes;
        struct { s32 a, b; } words;
        struct { s32 a; s8 b; } wb;
    } u;
} Av1S7PrObj22D6;

Av1S7PrObj22D6 *av1_s7pr_0022d660(Av1S7PrObj22D6 *s0, void *a1, void *a2, s32 s1, s32 s2, void *t1, void *t2) {
    av1_s7pr_0022d220(s0, a1, a2, t1, t2);
    s0->vt = av1_s7pr_vt_0040e980;
    s0->u.bytes.a = (s8)s1;
    s0->u.bytes.b = (s8)s2;
    return s0;
}

Av1S7PrObj22D6 *av1_s7pr_0022dcf0(Av1S7PrObj22D6 *s0, void *a1, void *a2, s32 s1, s32 s2, void *t1, void *t2) {
    av1_s7pr_0022d220(s0, a1, a2, t1, t2);
    s0->vt = av1_s7pr_vt_0040e818;
    s0->u.words.a = s1;
    s0->u.words.b = s2;
    return s0;
}

Av1S7PrObj22D6 *av1_s7pr_0022e288(Av1S7PrObj22D6 *s0, void *a1, void *a2, s32 s1, s32 s2, void *t1, void *t2) {
    av1_s7pr_0022d220(s0, a1, a2, t1, t2);
    s0->vt = av1_s7pr_vt_0040e6f8;
    s0->u.wb.a = s1;
    s0->u.wb.b = (s8)s2;
    return s0;
}

/* ---- 0x00248ad8 (36B) ---- */
typedef struct Av1S7PrInner48AD {
    u8 pad0[0x24];
    s32 f24;
} Av1S7PrInner48AD;
typedef struct Av1S7PrSub48AD {
    u32 f00, f04;
    Av1S7PrInner48AD *f08;
    s32 f0c;
} Av1S7PrSub48AD;
typedef struct Av1S7PrObj48AD {
    u8 pad0[0x4c];
    Av1S7PrSub48AD sub;
} Av1S7PrObj48AD;

Av1S7PrSub48AD *av1_s7pr_00248ad8(Av1S7PrObj48AD *a0) {
    Av1S7PrSub48AD *v0 = &a0->sub;
    s32 v1 = ++v0->f0c;
    if (v1 >= v0->f08->f24) {
        v0 = NULL;
    }
    return v0;
}

/* ---- 0x0024d900 (40B), 0x0024d968 (44B), 0x0024d998 (40B) ---- */
extern u8 av1_s7pr_g_00437330[10][7][12];
u32 av1_s7pr_0024d900(s32 a0, s32 a1) {
    u8 *base = &av1_s7pr_g_00437330[0][0][0] + a1 * 12;
    return *(u32 *)(base + a0 * 84);
}
void av1_s7pr_0024d968(s32 a0, s32 a1) {
    u8 *p = &av1_s7pr_g_00437330[0][0][0] + (a1 * 12 + a0 * 84);
    p[8] = 1;
}
void av1_s7pr_0024d998(s32 a0, s32 a1) {
    u8 *p = &av1_s7pr_g_00437330[0][0][0] + (a1 * 12 + a0 * 84);
    p[8] = 0;
}

/* ---- 0x00250128 (92B), 0x00250380 (40B), 0x002503c8 (40B) ---- */
extern u32 av1_s7pr_g_003e57ac_w;
extern Av1S7PrVal4 av1_s7pr_g_003e5725_v;
extern Av1S7PrVal4 av1_s7pr_g_003e5734_v;

void av1_s7pr_00250128(s32 s0) {
    av1_s7pr_0036a870(0, 0);
    av1_s7pr_00223560(0);
    if (s0 != 0) {
        av1_s7pr_00377798();
    }
    av1_s7pr_00223228();
    av1_s7pr_g_003e57ac_w = 0x12345678U;
}
void av1_s7pr_00250380(Av1S7PrVal4 a0) {
    av1_s7pr_g_003e5725_v = a0;
}
void av1_s7pr_002503c8(Av1S7PrVal4 a0) {
    av1_s7pr_g_003e5734_v = a0;
}

/* ---- 0x00253100 (196B) ---- */
typedef struct Av1S7PrObj53100 {
    s32 f00;
    u16 f04;
    u8 pad06[0xaa];
    u8 fb0;
    u8 padb1[3];
    void *fb4;
    u32 fb8[3];
    u32 fc4[3];
    u32 fd0[6];
} Av1S7PrObj53100;

s32 av1_s7pr_00253100(s32 s2) {
    Av1S7PrObj53100 *g = (Av1S7PrObj53100 *)av1_s7pr_g_004374b0;
    av1_s7pr_00380e38(g, 0, 232);
    g->f04 = 0;
    g->fb0 = 0;
    g->f00 = s2;
    g->fb4 = av1_s7pr_0021ca78((u32)(s2 * 80), 16, 0);
    av1_s7pr_0021f030(&g->fb8[0], 0);
    av1_s7pr_0021f078(&g->fb8[0], g->fb4, g->f00, 80);
    av1_s7pr_0021f030(&g->fc4[0], 0);
    av1_s7pr_0021f030(&g->fd0[0], 0);
    av1_s7pr_0025a808();
    av1_s7pr_002531c8();
    return 1;
}

/* ---- 0x00254248 (48B) ---- */
typedef struct Av1S7PrG5424 {
    u8 pad0[0x38];
    u32 f38, f3c, f40;
} Av1S7PrG5424;
extern Av1S7PrG5424 av1_s7pr_g_004374b0_b;

void av1_s7pr_00254248(void) {
    u32 v0 = av1_s7pr_00253cc0();
    av1_s7pr_g_004374b0_b.f3c = av1_s7pr_g_004374b0_b.f38;
    av1_s7pr_g_004374b0_b.f40 = v0;
}

/* ---- 0x00254680 (180B) ---- */
typedef struct Av1S7PrPartEnt {
    u8 pad0[0x30];
    s32 f30;
    u8 pad34[0x14];
} Av1S7PrPartEnt;

typedef struct Av1S7PrPart {
    u8 pad0[0xc];
    u16 f0c;
    u8 pad0e[2];
    Av1S7PrPartEnt *f10;
} Av1S7PrPart;

typedef struct Av1S7PrPartOwner {
    u8 pad0[0x48];
    u8 *f48;
} Av1S7PrPartOwner;

extern u8 av1_s7pr_g_00437580[];

Av1S7PrPart *av1_s7pr_00254680(Av1S7PrPartOwner *o, void *a1, u16 a2, s16 a3) {
    Av1S7PrPart *p = (Av1S7PrPart *)av1_s7pr_00252bb0(av1_s7pr_c_0021d158_pi(48), o, a1, a2, a3);
    av1_s7pr_0021f390(av1_s7pr_g_00437580, p);
    av1_s7pr_0021f390(o->f48 + p->f10[p->f0c].f30 * 36 + 24, p);
    return p;
}

/* ---- 0x00254d40 (68B) ---- */
typedef struct Av1S7PrItem54D4 {
    u32 f00;
    u16 f04;
    u8 pad06[0x12];
} Av1S7PrItem54D4;

typedef struct Av1S7PrGrp54D4 {
    u8 pad0[0x98];
    Av1S7PrItem54D4 *ptrs[3];
} Av1S7PrGrp54D4;

void av1_s7pr_00254d40(s32 ch, s32 idx, void *a2) {
    Av1S7PrGrp54D4 *g = (Av1S7PrGrp54D4 *)av1_s7pr_g_004374b0;
    av1_s7pr_0025ce98(g->ptrs[ch][idx & 0x7fff].f04, a2);
}

/* ---- 0x00257b40 (48B) & 0x0025bf80 (68B) ---- */
typedef struct Av1S7PrG3E5700 {
    u32 f00, f04;
    u8 pad08[0x58];
    u32 f60, f64, f68;
} Av1S7PrG3E5700;
extern Av1S7PrG3E5700 av1_s7pr_g_003e5700_s;

void av1_s7pr_00257b40(void) {
    av1_s7pr_00257b70(0, 0, av1_s7pr_g_003e5700_s.f00, av1_s7pr_g_003e5700_s.f04);
}

typedef struct Av1S7PrObj5BF8 {
    u32 f00;
    u16 f04;
} Av1S7PrObj5BF8;

void av1_s7pr_0025bf80(Av1S7PrObj5BF8 *s0) {
    av1_s7pr_0025abc8(s0->f04, 0);
    s0->f04 = 0;
    av1_s7pr_g_003e5700_s.f64 = av1_s7pr_g_003e5700_s.f60;
    av1_s7pr_g_003e5700_s.f68 = av1_s7pr_g_003e5700_s.f60;
}

/* ---- 0x00265308 (144B) ---- */
typedef struct Av1S7PrGridB0 {
    u8 pad0[0x28];
    u8 *f28;
    s32 f2c;
    u8 pad30[0x24];
    s32 f54;
} Av1S7PrGridB0;

typedef struct Av1S7PrGrid {
    u8 pad0[0x98];
    s32 f98;
    s32 f9c;
    u8 padA0[0x10];
    Av1S7PrGridB0 *b0;
} Av1S7PrGrid;

void av1_s7pr_00265308(Av1S7PrGrid *g, const Av1S7PrVal4 *vp) {
    Av1S7PrVal4 v = *vp;
    s32 i;
    for (i = 0; i < g->f9c; i++) {
        s32 j;
        for (j = 0; j < g->f98; j++) {
            Av1S7PrGridB0 *b = g->b0;
            u8 *base = b->f28;
            s32 off = b->f54;
            *(u32 *)(base + (b->f2c * (i * g->f98 + j) + off)) = *(u32 *)&v;
        }
    }
}

/* ---- 0x002672f8 (92B) & 0x002674c0 (88B) ---- */
typedef struct Av1S7PrObj672F {
    u32 f00, f04;
    void *vt08;
    void *vt0c;
    u8 pad10[0x1c];
    u32 f2c;
} Av1S7PrObj672F;

Av1S7PrObj672F *av1_s7pr_002672f8(Av1S7PrObj672F *s0) {
    s0->f00 = 0;
    s0->f04 = 0;
    s0->vt08 = av1_s7pr_vt_00411728;
    av1_s7pr_00282738(&s0->vt0c);
    s0->vt0c = av1_s7pr_vt_00410150;
    s0->vt08 = av1_s7pr_vt_004101d0;
    s0->f2c = 0;
    return s0;
}

typedef struct Av1S7PrObj674C {
    void *f00;
    u8 pad04[0x28];
    u16 *f2c;
} Av1S7PrObj674C;

s32 av1_s7pr_002674c0(Av1S7PrObj674C *s0, s32 idx) {
    char buf[80];
    av1_s7pr_003821d0_u(buf, av1_s7pr_ro_00429010, s0->f2c[idx]);
    return av1_s7pr_002c6b30(s0->f00, buf, (s32)av1_s7pr_strlen_00381438(buf));
}

/* ---- 0x00272b98 (104B) ---- */
typedef struct Av1S7PrListNode {
    struct Av1S7PrListNode *prev;
    struct Av1S7PrListNode *next;
} Av1S7PrListNode;

typedef struct Av1S7PrList {
    Av1S7PrListNode *head;
    Av1S7PrListNode *tail;
    u32 pad8;
    s32 count;
} Av1S7PrList;

s32 av1_s7pr_00272b98(Av1S7PrList *lst, Av1S7PrListNode *node) {
    if (node == NULL) {
        return 0;
    }
    if (lst->head == node) {
        lst->head = node->next;
    } else {
        node->prev->next = node->next;
    }
    if (lst->tail == node) {
        lst->tail = node->prev;
    } else {
        node->next->prev = node->prev;
    }
    node->prev = NULL;
    node->next = NULL;
    lst->count--;
    return 1;
}
#endif

/* ---- Portable across host & PS2 ---- */
/* 0x00212768 (44B) */

/* 0x002496b8 (36B) */
typedef struct Av1S7PrSrc496B {
    f32 f00;
    u32 f04;
    f32 f08, f0c;
    u32 f10;
    f32 f14;
} Av1S7PrSrc496B;
typedef struct Av1S7PrDst496B {
    f32 f00, f04, f08, f0c;
} Av1S7PrDst496B;

void av1_s7pr_002496b8(Av1S7PrDst496B *a0, Av1S7PrSrc496B *a1) {
    f32 t0 = a1->f00;
    f32 t1 = a1->f08;
    f32 t2 = a1->f0c;
    f32 t3 = a1->f14;
    a0->f00 = t0;
    a0->f04 = t1;
    a0->f08 = t2;
    a0->f0c = t3;
}

/* 0x00255f80 (56B) */
void av1_s7pr_00255f80(void *a0, void *a1, void *a2, u8 a3) {
    av1_s7pr_00256820(a0, a1, a2, (u32)a3, a0, a1, a2, (u32)a3, 0, 0, 0);
}

/* 0x0025be68 (80B) */
typedef struct Av1S7PrObj5BE6 {
    u8 pad0[6];
    u16 f06, f08, f0a;
} Av1S7PrObj5BE6;

void av1_s7pr_0025be68(Av1S7PrObj5BE6 *s0) {
    av1_s7pr_0025abc8(s0->f06, 0);
    av1_s7pr_0025abc8(s0->f08, 0);
    av1_s7pr_0025abc8(s0->f0a, 0);
    s0->f06 = 0;
    s0->f08 = 0;
    s0->f0a = 0;
}

/* 0x0025c3f8 (40B) */
u64 av1_s7pr_0025c3f8(u64 a0, u64 a1, u64 a2, u64 a3, u64 t0) {
    return (a0 << 37) | (a1 << 51) | (a2 << 55) | (a3 << 56) | (t0 << 61);
}

/* 0x002710e0 (92B) & 0x002712c0 (84B) */
typedef struct Av1S7PrEnt710E {
    s32 f00;
    f32 f04;
    u32 f08, f0c, f10;
} Av1S7PrEnt710E;
typedef struct Av1S7PrList710E {
    Av1S7PrEnt710E ents[4];
    s32 count;
} Av1S7PrList710E;
extern f32 av1_s7pr_g_0042908c;

void av1_s7pr_002710e0(Av1S7PrList710E *a3, s32 a1, u32 a2) {
    if (a3->count + 1 < 4) {
        Av1S7PrEnt710E *e = &a3->ents[a3->count];
        e->f00 = a1;
        e->f10 = a2;
        e->f04 = av1_s7pr_g_0042908c;
        a3->count++;
        av1_s7pr_00271318(a3);
    }
}

void av1_s7pr_002712c0(Av1S7PrList710E *a0) {
    s32 i;
    for (i = 0; i < 4; i++) {
        a0->ents[i].f04 = 0.0f;
        a0->ents[i].f08 = 0;
        a0->ents[i].f0c = 0;
        a0->ents[i].f10 = 0;
        a0->ents[i].f00 = 3;
    }
    a0->count = 0;
    av1_s7pr_0024e9c8(0, 0);
}
