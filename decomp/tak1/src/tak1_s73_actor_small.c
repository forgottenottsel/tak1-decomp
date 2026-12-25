#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

/* Tak 1 (SLUS-20519) Sprint 7.3 Actor / Camera / AI small functions (-G0 profiles). */

#if defined(__mips__)
typedef unsigned int Av1S73U128 __attribute__((mode(TI)));
typedef void (*Av1S73V0)(void *self);
typedef void (*Av1S73V1P)(void *self, void *a1);
typedef void (*Av1S73V1I)(void *self, s32 a1);
typedef void (*Av1S73V2PP)(void *self, void *a1, void *a2);
#define AV1_S73_WR_PTR32(base, off, val) (*(const void **)((u8 *)(base) + (off)) = (const void *)(val))
#define AV1_S73_WR_U8(base, off, val)    (*(u8 *)((u8 *)(base) + (off)) = (val))
#define AV1_S73_WR_S32(base, off, val)   (*(s32 *)((u8 *)(base) + (off)) = (val))
#define AV1_S73_WR_U32(base, off, val)   (*(u32 *)((u8 *)(base) + (off)) = (val))
#define AV1_S73_WR_U64(base, off, val)   (*(u64 *)((u8 *)(base) + (off)) = (val))
#define AV1_S73_WR_F32(base, off, val)   (*(f32 *)((u8 *)(base) + (off)) = (val))
#define AV1_S73_RD_PTR(base, off)        (*(void **)((const u8 *)(base) + (off)))
#define AV1_S73_RD_U8P(base, off)        (*(u8 **)((const u8 *)(base) + (off)))
#define AV1_S73_RD_U8(base, off)         (*(const u8 *)((const u8 *)(base) + (off)))
#define AV1_S73_RD_S16(base, off)        (*(const s16 *)((const u8 *)(base) + (off)))
#define AV1_S73_RD_S32(base, off)        (*(const s32 *)((const u8 *)(base) + (off)))
#define AV1_S73_RD_U32(base, off)        (*(const u32 *)((const u8 *)(base) + (off)))
#define AV1_S73_RD_U64(base, off)        (*(const u64 *)((const u8 *)(base) + (off)))
#define AV1_S73_RD_F32(base, off)        (*(const f32 *)((const u8 *)(base) + (off)))
#define AV1_S73_RD_U128(base, off)       (*(const Av1S73U128 *)((const u8 *)(base) + (off)))
#define AV1_S73_VCALL_ADJ_V0(vt, off, obj) \
    ((*(Av1S73V0 *)((vt) + (off) + 4))((u8 *)(obj) + *(const s16 *)((vt) + (off))))
#define AV1_S73_VCALL_ADJ_V1P(vt, off, obj, a1) \
    ((*(Av1S73V1P *)((vt) + (off) + 4))((u8 *)(obj) + *(const s16 *)((vt) + (off)), (a1)))
#define AV1_S73_VCALL_ADJ_V2PP(vt, off, obj, a1, a2) \
    ((*(Av1S73V2PP *)((vt) + (off) + 4))((u8 *)(obj) + *(const s16 *)((vt) + (off)), (a1), (a2)))
#define AV1_S73_PTR2S32(x)                    ((s32)(x))
#define AV1_S73_OFF(base, off)                ((u8 *)(base) + (off))
#else
#include <stdint.h>
#include <string.h>

typedef struct OPENTAK_ALIGNED(16) {
    u64 lo;
    u64 hi;
} Av1S73U128;

typedef void (*Av1S73V0)(void *self);
typedef void (*Av1S73V1P)(void *self, void *a1);
typedef void (*Av1S73V2PP)(void *self, void *a1, void *a2);

extern void av1_s73ac_ptr32_write(void *base, s32 off, const void *val);
extern void *av1_s73ac_ptr_read(const void *base, s32 off);

static inline void av1_s73_wr_ptr32(void *base, s32 off, const void *val) { av1_s73ac_ptr32_write(base, off, val); }
static inline void av1_s73_wr_u8(void *base, s32 off, u8 val) { if (base != NULL) *((u8 *)base + off) = val; }
static inline void av1_s73_wr_s32(void *base, s32 off, s32 val) { if (base != NULL) memcpy((u8 *)base + off, &val, sizeof(val)); }
static inline void av1_s73_wr_u32(void *base, s32 off, u32 val) { if (base != NULL) memcpy((u8 *)base + off, &val, sizeof(val)); }
static inline void av1_s73_wr_u64(void *base, s32 off, u64 val) { if (base != NULL) memcpy((u8 *)base + off, &val, sizeof(val)); }
static inline void av1_s73_wr_f32(void *base, s32 off, f32 val) { if (base != NULL) memcpy((u8 *)base + off, &val, sizeof(val)); }
static inline void *av1_s73_rd_ptr(const void *base, s32 off) { return av1_s73ac_ptr_read(base, off); }
static inline u8 *av1_s73_rd_u8p(const void *base, s32 off) { return (u8 *)av1_s73ac_ptr_read(base, off); }
static inline u8 av1_s73_rd_u8(const void *base, s32 off) { return (base != NULL) ? *((const u8 *)base + off) : 0U; }
static __attribute__((unused)) inline s16 av1_s73_rd_s16(const void *base, s32 off) { s16 v = 0; if (base != NULL) memcpy(&v, (const u8 *)base + off, sizeof(v)); return v; }
static inline s32 av1_s73_rd_s32(const void *base, s32 off) { s32 v = 0; if (base != NULL) memcpy(&v, (const u8 *)base + off, sizeof(v)); return v; }
static inline u32 av1_s73_rd_u32(const void *base, s32 off) { u32 v = 0U; if (base != NULL) memcpy(&v, (const u8 *)base + off, sizeof(v)); return v; }
static inline u64 av1_s73_rd_u64(const void *base, s32 off) { u64 v = 0U; if (base != NULL) memcpy(&v, (const u8 *)base + off, sizeof(v)); return v; }
static inline f32 av1_s73_rd_f32(const void *base, s32 off) { f32 v = 0.0f; if (base != NULL) memcpy(&v, (const u8 *)base + off, sizeof(v)); return v; }
static inline Av1S73U128 av1_s73_rd_u128(const void *base, s32 off) {
    Av1S73U128 v;
    v.lo = 0U; v.hi = 0U;
    if (base != NULL) memcpy(&v, (const u8 *)base + off, sizeof(v));
    return v;
}
static inline void av1_s73_vcall_adj_v0(const u8 *vt, s32 off, void *obj) {
    s16 adj;
    Av1S73V0 fn;
    if (vt == NULL || obj == NULL) return;
    memcpy(&adj, vt + off, sizeof(adj));
    memcpy(&fn, vt + off + 4, sizeof(fn));
    if (fn != NULL) fn((u8 *)obj + adj);
}
static inline void av1_s73_vcall_adj_v1p(const u8 *vt, s32 off, void *obj, void *a1) {
    s16 adj;
    Av1S73V1P fn;
    if (vt == NULL || obj == NULL) return;
    memcpy(&adj, vt + off, sizeof(adj));
    memcpy(&fn, vt + off + 4, sizeof(fn));
    if (fn != NULL) fn((u8 *)obj + adj, a1);
}
static inline void av1_s73_vcall_adj_v2pp(const u8 *vt, s32 off, void *obj, void *a1, void *a2) {
    s16 adj;
    Av1S73V2PP fn;
    if (vt == NULL || obj == NULL) return;
    memcpy(&adj, vt + off, sizeof(adj));
    memcpy(&fn, vt + off + 4, sizeof(fn));
    if (fn != NULL) fn((u8 *)obj + adj, a1, a2);
}
static inline u8 *av1_s73_off(u8 *base, s32 off) { return (base != NULL) ? (base + off) : NULL; }

#define AV1_S73_WR_PTR32(base, off, val) av1_s73_wr_ptr32((base), (off), (val))
#define AV1_S73_WR_U8(base, off, val)    av1_s73_wr_u8((base), (off), (val))
#define AV1_S73_WR_S32(base, off, val)   av1_s73_wr_s32((base), (off), (val))
#define AV1_S73_WR_U32(base, off, val)   av1_s73_wr_u32((base), (off), (val))
#define AV1_S73_WR_U64(base, off, val)   av1_s73_wr_u64((base), (off), (val))
#define AV1_S73_WR_F32(base, off, val)   av1_s73_wr_f32((base), (off), (val))
#define AV1_S73_RD_PTR(base, off)        av1_s73_rd_ptr((base), (off))
#define AV1_S73_RD_U8P(base, off)        av1_s73_rd_u8p((base), (off))
#define AV1_S73_RD_U8(base, off)         av1_s73_rd_u8((base), (off))
#define AV1_S73_RD_S16(base, off)        av1_s73_rd_s16((base), (off))
#define AV1_S73_RD_S32(base, off)        av1_s73_rd_s32((base), (off))
#define AV1_S73_RD_U32(base, off)        av1_s73_rd_u32((base), (off))
#define AV1_S73_RD_U64(base, off)        av1_s73_rd_u64((base), (off))
#define AV1_S73_RD_F32(base, off)        av1_s73_rd_f32((base), (off))
#define AV1_S73_RD_U128(base, off)       av1_s73_rd_u128((base), (off))
#define AV1_S73_VCALL_ADJ_V0(vt, off, obj)            av1_s73_vcall_adj_v0((vt), (off), (obj))
#define AV1_S73_VCALL_ADJ_V1P(vt, off, obj, a1)       av1_s73_vcall_adj_v1p((vt), (off), (obj), (a1))
#define AV1_S73_VCALL_ADJ_V2PP(vt, off, obj, a1, a2)  av1_s73_vcall_adj_v2pp((vt), (off), (obj), (a1), (a2))
#define AV1_S73_PTR2S32(x)               ((s32)(uintptr_t)(x))
#define AV1_S73_OFF(base, off)           av1_s73_off((u8 *)(base), (off))
#endif

typedef struct {
    s32 a;
    u8 b;
} Av1S73Tbl8;

typedef struct {
    u8 pad[0x10];
    s32 f10;
    u8 pad2[0xc];
} Av1S73Entry32;

typedef struct {
    s32 a;
    s32 b;
    f32 c;
} Av1S73Scale12;

extern void av1_s73ac_00122c08(void *a0, void *a1, u8 a2);
extern void av1_s73ac_00122d18(void *a0, void *a1, u8 a2);
extern void av1_s73ac_00122e28(void *a0, void *a1, u8 a2);
extern void av1_s73ac_001a0b38(void *a0);
extern void *av1_s73ac_001a4240(u8 *self);
extern void av1_s73ac_001a4f18(void *a0);
extern void av1_s73ac_001a9fa8(void *a0, void *a1);
extern void av1_s73ac_001b9458(void *a0, void *a1);
extern void *av1_s73ac_001c1950(Av1S73U128 a0);
extern void av1_s73ac_001c2540(void *a0, void *a1, s32 a2, void *a3, s32 a4, s32 a5, s32 a6, s32 a7);
extern void av1_s73ac_001c48a8(void *a0, s32 a1);
extern void av1_s73ac_001c8f28(void *a0, void *a1, void *a2);
extern void av1_s73ac_001dc768(void *a0, void *a1, void *a2);
extern void av1_s73ac_001e0548(void *a0);
extern void av1_s73ac_001f1d90(void *a0);
extern void av1_s73ac_001f22e8(void *a0);
extern void av1_s73ac_001f9218(void *a0, void *a1, void *a2);
extern s32 av1_s73ac_001f9898(u8 *self, s32 a1);
extern void av1_s73ac_00208d90(void *a0, void *a1, void *a2);
extern void av1_s73ac_00209d08(void *a0);
extern void av1_s73ac_0021d348(void *a0);
extern s32 av1_s73ac_0021ff30(void);
extern void av1_s73ac_00224310(void *a0);
extern void *av1_s73ac_00226b80(void *a0, s32 a1);
extern void av1_s73ac_00268f78(void *a0, s32 a1);
extern f32 av1_s73ac_002be0f8_p(void *a0, void *a1);
extern void *av1_s73ac_002be150(void *a0, void *a1, void *a2);
extern void av1_s73ac_0031e248(void *a0, void *a1, void *a2, void *a3, void *a4, f32 f0);
extern void av1_s73ac_00324b80(void *a0, void *a1);
extern void av1_s73ac_0034b9a8(void *a0, const void *a1, s32 a2, f32 f0, f32 f1);
extern void av1_s73ac_0034e128(void *a0);

extern Av1S73Scale12 av1_s73ac_arr_003e29b0[4];
extern Av1S73Entry32 av1_s73ac_arr_003e2d58[64];
extern Av1S73Tbl8 av1_s73ac_tbl_003fc0b0[64];
extern u8 av1_s73ac_vt_003fead8[64];
extern u8 av1_s73ac_vt_003feb80[64];
extern u8 av1_s73ac_vt_003feba0[64];
extern u8 av1_s73ac_vt_004001c0[64];
extern u8 av1_s73ac_vt_004001e0[64];
extern u8 av1_s73ac_vt_00400288[64];
extern u8 av1_s73ac_vt_00401620[64];
extern u8 av1_s73ac_vt_004017d8[64];
extern u8 av1_s73ac_vt_004019c0[64];
extern u8 av1_s73ac_vt_00401a40[64];
extern u8 av1_s73ac_vt_00401bb0[64];
extern u8 av1_s73ac_vt_00402af8[64];
extern u8 av1_s73ac_vt_00402b28[64];
extern u8 av1_s73ac_vt_00403e70[64];
extern u8 av1_s73ac_vt_00411728[64];
extern u8 av1_s73ac_g_00425b20[16];
extern u8 av1_s73ac_g_00425df0[16];
extern u8 *av1_s73ac_g_0042820c;
extern u8 *av1_s73ac_g_0042b988;
extern u32 av1_s73ac_g_0042ad48_lui[4];
extern u32 av1_s73ac_arr_0042c8b0_lui[4];
extern u32 av1_s73ac_arr_0042c900_lui[4];
extern s32 av1_s73ac_arr_0042cab8[64];

/* 0x001877c8 (12 B) */
s32 av1_s73ac_001877c8(s32 a0, s32 a1, s32 a2) {
    (void)a0;
    (void)a1;
    a2 = 1;
    return a2;
}

/* 0x00207828 (12 B) */
f32 av1_s73ac_00207828(f32 a, f32 b) {
    return a / b;
}

/* 0x00182118 (32 B) */
s32 av1_s73ac_00182118(s32 idx) {
    s32 *p = &av1_s73ac_arr_0042cab8[idx];
    s32 v = *p - 1;
    *p = v;
    return v;
}

/* 0x001b1e90 (36 B) */
void *av1_s73ac_001b1e90(u8 *self, f32 a1, f32 a2) {
    (void)a1;
    AV1_S73_WR_F32(self, 0x1d4, a2);
    av1_s73ac_00224310(self);
    return self;
}

/* 0x0019fd00 (44 B) */
void av1_s73ac_0019fd00(u8 *self) {
    if (AV1_S73_RD_S32(self, 0x4a8) == 2) {
        av1_s73ac_001a0b38(self);
    }
}

/* 0x001dc5f8 (44 B) */
void av1_s73ac_001dc5f8(u8 *self) {
    if (AV1_S73_RD_U8(AV1_S73_RD_U8P(self, 0x9c), 0xfec) != 0U) {
        av1_s73ac_001f22e8(self);
    }
}

/* 0x001bdd30 (48 B) */
void av1_s73ac_001bdd30(u8 *self, void *a1, u8 *a2) {
    u8 *vt = AV1_S73_RD_U8P(self, 0x30);
    void *p = AV1_S73_RD_PTR(AV1_S73_RD_PTR(a2, 0), 0);
    AV1_S73_VCALL_ADJ_V2PP(vt, 0x168, self, a1, p);
}

/* 0x001d3158 (48 B) */
void av1_s73ac_001d3158(u8 *self) {
    u8 *m = AV1_S73_OFF(self, 16);
    u8 *vt;
    AV1_S73_WR_PTR32(self, 5000, m);
    vt = AV1_S73_RD_U8P(m, 4);
    AV1_S73_VCALL_ADJ_V0(vt, 24, m);
}

/* 0x001dde10 (48 B) */
void av1_s73ac_001dde10(u8 *self) {
    u8 *m = AV1_S73_OFF(self, 16);
    u8 *vt;
    AV1_S73_WR_PTR32(self, 344, m);
    vt = AV1_S73_RD_U8P(m, 4);
    AV1_S73_VCALL_ADJ_V0(vt, 24, m);
}

/* 0x001f4590 (48 B) */
void av1_s73ac_001f4590(u8 *self) {
    void *c8 = AV1_S73_OFF(self, 0xc8);
    void *b8 = AV1_S73_OFF(self, 0xb8);
    void *a0 = AV1_S73_OFF(self, 0xa0);
    AV1_S73_WR_PTR32(self, 0x10, b8);
    AV1_S73_WR_PTR32(self, 0x98, a0);
    AV1_S73_WR_PTR32(self, 0x28, c8);
    AV1_S73_WR_S32(self, 0xdc, 0);
    AV1_S73_WR_PTR32(self, 0x08, c8);
    AV1_S73_WR_PTR32(self, 0x20, c8);
    AV1_S73_WR_PTR32(self, 0x18, c8);
    AV1_S73_WR_PTR32(self, 0x58, c8);
}

/* 0x0019d800 (56 B) */
s32 av1_s73ac_0019d800(u8 *self) {
    s32 idx = AV1_S73_RD_S32(self, 0x560);
    if (idx == -1) {
        return 0;
    }
    return (av1_s73ac_arr_003e2d58[idx].f10 != -1) ? AV1_S73_PTR2S32(&av1_s73ac_arr_003e2d58[idx].f10) : 0;
}

/* 0x001dd8a8 (60 B) */
void av1_s73ac_001dd8a8(u8 *self) {
    s32 flag = 1;
    u8 *obj = AV1_S73_RD_U8P(AV1_S73_RD_U8P(self, 0), 0x3f0);
    u8 *vt = AV1_S73_RD_U8P(obj, 4);
    AV1_S73_VCALL_ADJ_V1P(vt, 8, obj, &flag);
}

/* 0x0016c050 (64 B) */
void av1_s73ac_0016c050(void) {
    u8 *g = av1_s73ac_g_0042b988;
    u8 *p = AV1_S73_OFF(g, 200);
    if (AV1_S73_RD_S32(g, 0x174) + (AV1_S73_RD_U32(p, 0x80) != 0U ? 1 : 0) > 0) {
        av1_s73ac_0034e128(p);
    }
}

/* 0x00188f80 (64 B) */
s32 av1_s73ac_00188f80(u8 *self) {
    s32 i = 0;
    while (AV1_S73_RD_U8(self, 0x80b + i) != 0U) {
        i++;
        if (i >= 6) {
            return 1;
        }
    }
    return 0;
}

/* 0x001c7ca0 (64 B) */
s32 av1_s73ac_001c7ca0(void *self) {
    s32 r = av1_s73ac_0021ff30() - AV1_S73_PTR2S32(self);
    return (r < 0) ? -r : r;
}

/* 0x001e0568 (64 B) */
void av1_s73ac_001e0568(u8 *self, s32 a1, s32 a2) {
    (void)a1;
    if (a2 == 0) {
        u8 *vt = AV1_S73_RD_U8P(self, 4);
        AV1_S73_VCALL_ADJ_V0(vt, 64, self);
    }
    av1_s73ac_001e0548(self);
}

/* 0x00204ac8 (64 B) */
void av1_s73ac_00204ac8(u8 *self) {
    av1_s73ac_001b9458(AV1_S73_RD_PTR(self, 0), AV1_S73_OFF(self, 8));
    AV1_S73_WR_U8(self, 0x1c7, 0U);
    AV1_S73_WR_U8(self, 0x1c5, 0U);
    AV1_S73_WR_U8(self, 0x1c6, 0U);
    AV1_S73_WR_S32(self, 0x144, 0);
    AV1_S73_WR_U8(self, 0x1c4, 0U);
}

/* 0x001a4c58 (68 B) */
void av1_s73ac_001a4c58(u8 *self) {
    u64 f = AV1_S73_RD_U64(self, 0xe0);
    f = (f & ~(u64)1U) | (u64)1U;
    f = (f & ~(u64)2U) & ~(u64)4U;
    AV1_S73_WR_F32(self, 0x74, 0.5f);
    AV1_S73_WR_S32(self, 0x88, 0);
    AV1_S73_WR_S32(self, 0x84, 0);
    AV1_S73_WR_U64(self, 0xe0, f);
    AV1_S73_WR_S32(self, 0x78, 0);
}

/* 0x001c2978 (68 B) */
void av1_s73ac_001c2978(u8 *self, s32 idx) {
    if (AV1_S73_RD_U8(self, 8) != 0U) {
        av1_s73ac_00122e28(AV1_S73_RD_PTR(self, 4), PS2_PTR(av1_s73ac_tbl_003fc0b0[idx].a), av1_s73ac_tbl_003fc0b0[idx].b);
    }
}

/* 0x001c29c0 (68 B) */
void av1_s73ac_001c29c0(u8 *self, s32 idx) {
    if (AV1_S73_RD_U8(self, 8) != 0U) {
        av1_s73ac_00122c08(AV1_S73_RD_PTR(self, 4), PS2_PTR(av1_s73ac_tbl_003fc0b0[idx].a), av1_s73ac_tbl_003fc0b0[idx].b);
    }
}

/* 0x001c2a08 (68 B) */
void av1_s73ac_001c2a08(u8 *self, s32 idx) {
    if (AV1_S73_RD_U8(self, 8) != 0U) {
        av1_s73ac_00122d18(AV1_S73_RD_PTR(self, 4), PS2_PTR(av1_s73ac_tbl_003fc0b0[idx].a), av1_s73ac_tbl_003fc0b0[idx].b);
    }
}

/* 0x001c2bb0 (68 B) */
void *av1_s73ac_001c2bb0(u8 *self, s32 a1) {
    s32 i;
    u8 *p0 = AV1_S73_OFF(self, 16);
    u8 *p1 = AV1_S73_OFF(self, 132);
    AV1_S73_WR_S32(self, 0, a1);
    AV1_S73_WR_S32(self, 4, 0);
    for (i = 9; i >= 0; i--) {
        AV1_S73_WR_U8(p0, -8, 0U);
        AV1_S73_WR_S32(p0, -4, 0);
        AV1_S73_WR_S32(p0, 0, 0);
        AV1_S73_WR_S32(p1, 0, 10);
        p0 = AV1_S73_OFF(p0, 12);
        p1 = AV1_S73_OFF(p1, 4);
    }
    AV1_S73_WR_S32(self, 128, 0);
    return self;
}

/* 0x001c8ee0 (68 B) */
void *av1_s73ac_001c8ee0(u8 *self, void *a1) {
    AV1_S73_WR_PTR32(self, 0, a1);
    AV1_S73_WR_PTR32(self, 4, av1_s73ac_vt_004017d8);
    av1_s73ac_001c8f28(AV1_S73_OFF(self, 16), a1, self);
    return self;
}

/* 0x001d3540 (68 B) */
void av1_s73ac_001d3540(u8 *self) {
    u8 *p0 = AV1_S73_OFF(AV1_S73_RD_U8P(self, 0), 680);
    u8 *p1 = AV1_S73_OFF(AV1_S73_RD_U8P(self, 156), 232);
    AV1_S73_WR_F32(self, 348, AV1_S73_RD_F32(p0, 120) / AV1_S73_RD_F32(p1, 536));
    AV1_S73_WR_F32(self, 352, AV1_S73_RD_F32(p0, 120) / AV1_S73_RD_F32(p1, 540));
}

/* 0x001dc720 (68 B) */
void *av1_s73ac_001dc720(u8 *self, void *a1) {
    AV1_S73_WR_PTR32(self, 0, a1);
    AV1_S73_WR_PTR32(self, 4, av1_s73ac_vt_00401620);
    av1_s73ac_001dc768(AV1_S73_OFF(self, 16), a1, self);
    return self;
}

/* 0x001f9070 (68 B) */
void *av1_s73ac_001f9070(u8 *self, void *a1) {
    AV1_S73_WR_PTR32(self, 0, a1);
    AV1_S73_WR_PTR32(self, 4, av1_s73ac_vt_00401bb0);
    av1_s73ac_001f9218(AV1_S73_OFF(self, 16), a1, self);
    return self;
}

typedef struct {
    u8 b[12];
} Av1S73Copy12;

typedef struct {
    u8 b[8];
} Av1S73Copy8;

/* 0x001c24c0 (84 B) */
void av1_s73ac_001c24c0(u8 *self) {
    u8 OPENTAK_ALIGNED(8) buf[12];
#if !defined(__mips__)
    memcpy(buf, av1_s73ac_g_00425df0, sizeof(buf));
#else
    *(Av1S73Copy12 *)buf = *(Av1S73Copy12 *)av1_s73ac_g_00425df0;
#endif
    av1_s73ac_001c2540(self, buf, 3, AV1_S73_OFF(self, 0x43e0), 20, 3, 1540, 1);
}

/* 0x001c2260 (88 B) */
void av1_s73ac_001c2260(u8 *self) {
    if (AV1_S73_RD_U8(self, 0x42b2) == 0U) {
        u8 OPENTAK_ALIGNED(8) buf[8];
#if !defined(__mips__)
        memcpy(buf, av1_s73ac_g_00425b20, sizeof(buf));
#else
        *(Av1S73Copy8 *)buf = *(Av1S73Copy8 *)av1_s73ac_g_00425b20;
#endif
        av1_s73ac_001c2540(self, buf, 2, AV1_S73_OFF(self, 0x4378), 60, 2, 4, 0);
    }
}

/* 0x001f9150 (88 B) */
void av1_s73ac_001f9150(u8 *self) {
    s32 zero = 0;
    u8 *obj;
    u8 *vt;
    av1_s73ac_001f9898(AV1_S73_OFF(self, 16), 20);
    obj = AV1_S73_RD_U8P(AV1_S73_RD_U8P(self, 0), 0x41c);
    vt = AV1_S73_RD_U8P(obj, 4);
    AV1_S73_VCALL_ADJ_V1P(vt, 8, obj, &zero);
    AV1_S73_WR_S32(AV1_S73_RD_PTR(self, 0), 40, 0);
}

/* 0x00186e50 (92 B) */
Av1S73U128 av1_s73ac_00186e50(u8 *self, f32 f0) {
    Av1S73U128 q = AV1_S73_RD_U128(self, 64);
    u8 *p = (u8 *)av1_s73ac_001c1950(q);
    Av1S73U128 res;
    u8 OPENTAK_ALIGNED(16) buf[16];
    res = AV1_S73_RD_U128(p, 64);
    av1_s73ac_0031e248(self, &res, AV1_S73_OFF(p, 128), &res, buf, f0);
    return res;
}

/* 0x001a30b0 (92 B) */
void *av1_s73ac_001a30b0(u8 *self) {
    av1_s73ac_00324b80(self, av1_s73ac_arr_0042c900_lui);
    AV1_S73_WR_PTR32(self, 0x1f0, av1_s73ac_vt_003fead8);
    AV1_S73_WR_PTR32(self, 0x30, av1_s73ac_vt_003feba0);
    AV1_S73_WR_PTR32(self, 0x218, av1_s73ac_vt_003feb80);
    av1_s73ac_001a4240(AV1_S73_OFF(self, 0x4b0));
    return self;
}

/* 0x001e1568 (92 B) */
void av1_s73ac_001e1568(u8 *self) {
    u8 flag = 0U;
    u8 *obj = AV1_S73_RD_U8P(AV1_S73_RD_U8P(self, 0), 0x3f0);
    u8 *vt = AV1_S73_RD_U8P(obj, 4);
    u8 *m;
    AV1_S73_VCALL_ADJ_V1P(vt, 8, obj, &flag);
    m = AV1_S73_RD_U8P(self, 8);
    vt = AV1_S73_RD_U8P(m, 4);
    AV1_S73_VCALL_ADJ_V0(vt, 56, m);
}

/* 0x001fe0b0 (92 B) */
void *av1_s73ac_001fe0b0(u8 *self) {
    AV1_S73_WR_S32(self, 0, 0);
    AV1_S73_WR_S32(self, 4, 0);
    AV1_S73_WR_PTR32(self, 8, av1_s73ac_vt_00411728);
    av1_s73ac_00209d08(AV1_S73_OFF(self, 12));
    AV1_S73_WR_PTR32(self, 12, av1_s73ac_vt_004019c0);
    AV1_S73_WR_PTR32(self, 8, av1_s73ac_vt_00401a40);
    AV1_S73_WR_S32(self, 44, 0);
    return self;
}

/* 0x00206fa8 (92 B) */
void av1_s73ac_00206fa8(u8 *self) {
    s32 zero = 0;
    u8 *m = AV1_S73_RD_U8P(self, 8);
    u8 *vt = AV1_S73_RD_U8P(m, 4);
    u8 *obj;
    AV1_S73_VCALL_ADJ_V0(vt, 56, m);
    obj = AV1_S73_RD_U8P(AV1_S73_RD_U8P(self, 0), 0x41c);
    vt = AV1_S73_RD_U8P(obj, 4);
    AV1_S73_VCALL_ADJ_V1P(vt, 8, obj, &zero);
}

/* 0x0020c658 (92 B) */
void av1_s73ac_0020c658(u8 *self, s32 a1, f32 f0, f32 f1) {
    if (f0 == 0.0f || f1 == 0.0f) {
        a1 = 0;
    }
    AV1_S73_WR_F32(self, 8, f1);
    AV1_S73_WR_S32(self, 0, a1);
    AV1_S73_WR_F32(self, 4, f0);
    if (a1 == 4 || a1 == 5) {
        av1_s73ac_00268f78(AV1_S73_OFF(self, 12), 128);
    }
}

/* 0x001c4490 (96 B) */
void av1_s73ac_001c4490(u8 *self) {
    s32 idx = AV1_S73_RD_S32(self, 0x318);
    s32 off = idx * 12;
    s32 v = AV1_S73_RD_S32(self, 24 + off) + 1;
    AV1_S73_WR_S32(self, 24 + off, v);
    off = AV1_S73_RD_S32(self, 0x318) * 12;
    AV1_S73_WR_U32(self, 28 + off, AV1_S73_RD_U32(self, 28 + off) | AV1_S73_RD_U32(self, 0x31c));
    av1_s73ac_001c48a8(self, 0);
}

/* 0x001c43d8 (96 B) */
s32 av1_s73ac_001c43d8(u8 *self, s32 a1) {
    s32 idx = AV1_S73_RD_S32(self, 0x318);
    (void)a1;
    if (idx != 0) {
        u8 *arr = AV1_S73_RD_U8P(self, 0x30c);
        if ((((u64)(s64)AV1_S73_RD_S32(arr, idx * 208) >> 1) & 1U) == 0U) {
            av1_s73ac_001c48a8(self, 0);
            return 0;
        }
        av1_s73ac_001c4490(self);
    }
    return 1;
}

/* 0x00207a98 (96 B) */
void *av1_s73ac_00207a98(u8 *self, void *a1) {
    AV1_S73_WR_PTR32(self, 0, a1);
    AV1_S73_WR_PTR32(self, 4, av1_s73ac_vt_00403e70);
    av1_s73ac_00208d90(AV1_S73_OFF(self, 116), a1, self);
    AV1_S73_WR_S32(self, 12, 0);
    AV1_S73_WR_S32(self, 16, 0);
    AV1_S73_WR_S32(self, 20, 0);
    AV1_S73_WR_S32(self, 24, 0);
    AV1_S73_WR_S32(self, 80, 0);
    AV1_S73_WR_S32(self, 84, 0);
    AV1_S73_WR_S32(self, 112, 0);
    return self;
}

/* 0x00176208 (100 B) */
void av1_s73ac_00176208(u8 *self, void *a1) {
    u8 flag = 0U;
    void *p;
#if defined(__mips__)
    u8 uninit_flag;
    p = av1_s73ac_002be150(self, a1, &uninit_flag);
    flag = uninit_flag;
#else
    p = av1_s73ac_002be150(self, a1, &flag);
#endif
    av1_s73ac_0034b9a8(av1_s73ac_g_0042b988, p, 1, 2.0f, 0.0f);
    if (flag != 0U && p != NULL) {
        av1_s73ac_0021d348(p);
    }
}

/* 0x0018a1c8 (100 B) */
f32 av1_s73ac_0018a1c8(s32 a0, s32 a1) {
    f32 res = 0.0f;
    Av1S73Scale12 *p = av1_s73ac_arr_003e29b0;
    Av1S73Scale12 *end = av1_s73ac_arr_003e29b0 + 4;
    while (p < end) {
        if (p->a == a0) {
            res = ((f32)a1 * 360.0f) / (f32)p->b * p->c;
        }
        p++;
    }
    return res;
}

/* 0x001908a0 (100 B) */
void *av1_s73ac_001908a0(u8 *self) {
    av1_s73ac_00324b80(self, av1_s73ac_arr_0042c8b0_lui);
    AV1_S73_WR_PTR32(self, 0x218, av1_s73ac_vt_004001c0);
    AV1_S73_WR_PTR32(self, 0x1f0, av1_s73ac_vt_004001e0);
    AV1_S73_WR_PTR32(self, 0x30, av1_s73ac_vt_00400288);
    AV1_S73_WR_U32(self, 0x180, av1_s73ac_g_0042ad48_lui[0]);
    AV1_S73_WR_S32(self, 0x4a0, 0);
    return self;
}

/* 0x001be6e8 (100 B) */
void av1_s73ac_001be6e8(u8 *self, s32 idx) {
    u8 *p = AV1_S73_RD_U8P(self, 0x3e48);
    s32 st = AV1_S73_RD_S32(p, 0x318);
    s32 val = AV1_S73_RD_S32(p, 0x30);
    u8 ok;
    if (st == 2) {
        ok = (val != 0 && val != -1) ? 1U : 0U;
    } else {
        ok = ((u32)val >= 2U) ? 1U : 0U;
    }
    if (ok != 0U) {
        u8 *sub = AV1_S73_RD_U8P(AV1_S73_RD_U8P(self, 0xa4) + idx * 4, 0xf0);
        AV1_S73_WR_S32(sub, 0x14, 1);
    } else {
        u8 *sub = AV1_S73_RD_U8P(AV1_S73_RD_U8P(self, 0xa4) + idx * 4, 0xf0);
        AV1_S73_WR_S32(sub, 0x14, 0);
    }
}

/* 0x001f1c40 (100 B) */
void *av1_s73ac_001f1c40(u8 *self) {
    u8 *sub = AV1_S73_OFF(self, 16);
    AV1_S73_WR_PTR32(self, 0, av1_s73ac_vt_00402af8);
    AV1_S73_WR_PTR32(self, 8, av1_s73ac_vt_00402b28);
    AV1_S73_WR_S32(self, 16, 2);
    AV1_S73_WR_PTR32(sub, 32, AV1_S73_OFF(self, 56));
    AV1_S73_WR_PTR32(sub, 36, AV1_S73_OFF(self, 92));
    AV1_S73_WR_U8(self, 4, 0U);
    av1_s73ac_001f1d90(AV1_S73_OFF(self, 8));
    return self;
}

/* 0x00209010 (100 B) */
void av1_s73ac_00209010(u8 *self, f32 f0, f32 f1) {
    u8 *p = AV1_S73_RD_U8P(self, 8);
    u8 *sub;
    if ((u8)((AV1_S73_RD_U64(p, 8) >> 1) & 1U) != 0U) {
        f0 = -f0;
    }
    sub = AV1_S73_RD_U8P(p, 12);
    if (sub != NULL) {
        av1_s73ac_001a4f18(AV1_S73_OFF(sub, 1200));
    }
    AV1_S73_WR_F32(AV1_S73_RD_PTR(self, 8), 48, f1);
    (void)f0;
}

/* 0x0017bb60 (104 B) */
void av1_s73ac_0017bb60(void *a0, void *a1) {
#if defined(__mips__)
    u8 OPENTAK_ALIGNED(8) buf[16];
#else
    u8 OPENTAK_ALIGNED(8) buf[16] = {0};
#endif
    void *p;
    av1_s73ac_002be0f8_p(a0, a1);
    av1_s73ac_002be0f8_p(a0, a1);
    av1_s73ac_002be0f8_p(a0, a1);
    p = av1_s73ac_00226b80(AV1_S73_OFF(av1_s73ac_g_0042820c, 0x74), 10);
    av1_s73ac_001a9fa8(p, buf);
}
