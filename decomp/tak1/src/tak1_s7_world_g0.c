#include "ps2_types.h"

#if defined(__mips__)
typedef unsigned int av1_s7wh_u128 __attribute__((mode(TI)));
#define AV1_RD_PTR(b, o)      (*(u8 *const *)((const u8 *)(b) + (o)))
#define AV1_RD_PTR32(b, o)    (*(u8 *const *)((const u8 *)(b) + (o)))
#define AV1_RD_CPTR(b, o)     (*(const u8 *const *)((const u8 *)(b) + (o)))
#define AV1_RD_S16(b, o)      (*(const s16 *)((const u8 *)(b) + (o)))
#define AV1_RD_U16(b, o)      (*(const u16 *)((const u8 *)(b) + (o)))
#define AV1_RD_S32(b, o)      (*(const s32 *)((const u8 *)(b) + (o)))
#define AV1_RD_U32(b, o)      (*(const u32 *)((const u8 *)(b) + (o)))
#define AV1_RD_U8(b, o)       (*(const u8 *)((const u8 *)(b) + (o)))
#define AV1_WR_S16(b, o, v)   (*(s16 *)((u8 *)(b) + (o)) = (v))
#define AV1_WR_U16(b, o, v)   (*(u16 *)((u8 *)(b) + (o)) = (v))
#define AV1_WR_S32(b, o, v)   (*(s32 *)((u8 *)(b) + (o)) = (v))
#define AV1_WR_U32(b, o, v)   (*(u32 *)((u8 *)(b) + (o)) = (v))
#define AV1_WR_F32(b, o, v)   (*(f32 *)((u8 *)(b) + (o)) = (v))
#define AV1_WR_U8(b, o, v)    (*(u8 *)((u8 *)(b) + (o)) = (v))
#define AV1_WR_PTR(b, o, v)   (*(const void **)((u8 *)(b) + (o)) = (v))
#define AV1_WR_PTR32(b, o, v) (*(const void **)((u8 *)(b) + (o)) = (v))
#define AV1_WR_VEC2(b, o, v)  (*(OpenTakVec2 *)((u8 *)(b) + (o)) = (v))
#define AV1_VCALL(vt, o, T)   (*(const T *)((const u8 *)(vt) + (o)))
#define AV1_INLINE            static __inline__
#else
#include <stdint.h>
#include <string.h>
typedef struct { u64 lo, hi; } av1_s7wh_u128;
extern void av1_s7wh_ptr32_write(void *base, s32 off, const void *val);
extern u8 *av1_s7wh_ptr32_read(const void *base, s32 off);
extern const u8 *av1_s7wh_cptr_read(const void *base, s32 off);
static inline u8 *av1_s7wh_rd_ptr(const void *b, s32 o) { u8 *v; memcpy(&v, (const u8 *)b + o, sizeof(v)); return v; }
static inline s16 av1_s7wh_rd_s16(const void *b, s32 o) { s16 v; memcpy(&v, (const u8 *)b + o, sizeof(v)); return v; }
static inline s32 av1_s7wh_rd_s32(const void *b, s32 o) { s32 v; memcpy(&v, (const u8 *)b + o, sizeof(v)); return v; }
static inline u32 av1_s7wh_rd_u32(const void *b, s32 o) { u32 v; memcpy(&v, (const u8 *)b + o, sizeof(v)); return v; }
static inline void av1_s7wh_wr_s32(void *b, s32 o, s32 v) { memcpy((u8 *)b + o, &v, sizeof(v)); }
static inline void av1_s7wh_wr_u32(void *b, s32 o, u32 v) { memcpy((u8 *)b + o, &v, sizeof(v)); }
static inline void av1_s7wh_wr_u8(void *b, s32 o, u8 v) { *((u8 *)b + o) = v; }
#define AV1_RD_PTR(b, o)      av1_s7wh_rd_ptr((b), (o))
#define AV1_RD_PTR32(b, o)    av1_s7wh_ptr32_read((b), (o))
#define AV1_RD_CPTR(b, o)     av1_s7wh_cptr_read((b), (o))
#define AV1_RD_S16(b, o)      av1_s7wh_rd_s16((b), (o))
#define AV1_RD_U16(b, o)      av1_s7wh_rd_u16((b), (o))
#define AV1_RD_S32(b, o)      av1_s7wh_rd_s32((b), (o))
#define AV1_RD_U32(b, o)      av1_s7wh_rd_u32((b), (o))
#define AV1_RD_U8(b, o)       av1_s7wh_rd_u8((b), (o))
#define AV1_WR_S16(b, o, v)   av1_s7wh_wr_s16((b), (o), (v))
#define AV1_WR_U16(b, o, v)   av1_s7wh_wr_u16((b), (o), (v))
#define AV1_WR_S32(b, o, v)   av1_s7wh_wr_s32((b), (o), (v))
#define AV1_WR_U32(b, o, v)   av1_s7wh_wr_u32((b), (o), (v))
#define AV1_WR_F32(b, o, v)   av1_s7wh_wr_f32((b), (o), (v))
#define AV1_WR_U8(b, o, v)    av1_s7wh_wr_u8((b), (o), (v))
#define AV1_WR_PTR(b, o, v)   av1_s7wh_wr_ptr((b), (o), (v))
#define AV1_WR_PTR32(b, o, v) av1_s7wh_ptr32_write((b), (o), (v))
#define AV1_WR_VEC2(b, o, v)  av1_s7wh_wr_vec2((b), (o), (v))
#define AV1_INLINE            static inline
#endif

typedef void (*Av1S7whVtV0)(void *self);
typedef void (*Av1S7whVtV1)(void *self, s32 a1);
typedef void (*Av1S7whVtV1P)(void *self, const void *p1);
typedef void (*Av1S7whVtV2)(void *self, s32 a1, s32 a2);
typedef void (*Av1S7whVtV2_64)(void *self, s32 a1, OpenTakVec2 a2);
typedef void (*Av1S7whVtV3)(void *self, s32 a1, s32 a2, s32 a3);
typedef void (*Av1S7whVtV3P)(void *self, s32 a1, s32 a2, void *p3);
typedef void (*Av1S7whVtV3_64)(void *self, s32 a1, s32 a2, OpenTakVec2 a3);
typedef void (*Av1S7whVtV3_P64)(void *self, s32 a1, OpenTakVec2 a2, s32 a3);
typedef s32  (*Av1S7whVtR0)(void *self);
typedef s32  (*Av1S7whVtR1)(void *self, s32 a1);
typedef s32  (*Av1S7whVtR2)(void *self, s32 a1, s32 a2);
typedef u8 * (*Av1S7whVtP0)(void *self);
typedef u8 * (*Av1S7whVtP1)(void *self, s32 a1);

#if !defined(__mips__)
static inline Av1S7whVtV1 av1_s7wh_rdfn_v1(const void *vt, s32 o) { Av1S7whVtV1 fn; memcpy(&fn, (const u8 *)vt + o, sizeof(fn)); return fn; }
#define AV1_VCALL_V0(vt, o)    (av1_s7wh_rdfn_v0((vt), (o)))
#define AV1_VCALL_V1(vt, o)    (av1_s7wh_rdfn_v1((vt), (o)))
#define AV1_VCALL_V1P(vt, o)   (av1_s7wh_rdfn_v1p((vt), (o)))
#define AV1_VCALL_V2(vt, o)    (av1_s7wh_rdfn_v2((vt), (o)))
#define AV1_VCALL_V2_64(vt, o) (av1_s7wh_rdfn_v2_64((vt), (o)))
#define AV1_VCALL_V3(vt, o)     (av1_s7wh_rdfn_v3((vt), (o)))
#define AV1_VCALL_V3P(vt, o)    (av1_s7wh_rdfn_v3p((vt), (o)))
#define AV1_VCALL_V3_64(vt, o)  (av1_s7wh_rdfn_v3_64((vt), (o)))
#define AV1_VCALL_V3_P64(vt, o) (av1_s7wh_rdfn_v3_p64((vt), (o)))
#define AV1_VCALL_R0(vt, o)    (av1_s7wh_rdfn_r0((vt), (o)))
#define AV1_VCALL_R1(vt, o)    (av1_s7wh_rdfn_r1((vt), (o)))
#define AV1_VCALL_R2(vt, o)    (av1_s7wh_rdfn_r2((vt), (o)))
#define AV1_VCALL_P0(vt, o)    (av1_s7wh_rdfn_p0((vt), (o)))
#define AV1_VCALL_P1(vt, o)    (av1_s7wh_rdfn_p1((vt), (o)))
#else
#define AV1_VCALL_V0(vt, o)    AV1_VCALL((vt), (o), Av1S7whVtV0)
#define AV1_VCALL_V1(vt, o)    AV1_VCALL((vt), (o), Av1S7whVtV1)
#define AV1_VCALL_V1P(vt, o)   AV1_VCALL((vt), (o), Av1S7whVtV1P)
#define AV1_VCALL_V2(vt, o)    AV1_VCALL((vt), (o), Av1S7whVtV2)
#define AV1_VCALL_V2_64(vt, o) AV1_VCALL((vt), (o), Av1S7whVtV2_64)
#define AV1_VCALL_V3(vt, o)     AV1_VCALL((vt), (o), Av1S7whVtV3)
#define AV1_VCALL_V3P(vt, o)    AV1_VCALL((vt), (o), Av1S7whVtV3P)
#define AV1_VCALL_V3_64(vt, o)  AV1_VCALL((vt), (o), Av1S7whVtV3_64)
#define AV1_VCALL_V3_P64(vt, o) AV1_VCALL((vt), (o), Av1S7whVtV3_P64)
#define AV1_VCALL_R0(vt, o)    AV1_VCALL((vt), (o), Av1S7whVtR0)
#define AV1_VCALL_R1(vt, o)    AV1_VCALL((vt), (o), Av1S7whVtR1)
#define AV1_VCALL_R2(vt, o)    AV1_VCALL((vt), (o), Av1S7whVtR2)
#define AV1_VCALL_P0(vt, o)    AV1_VCALL((vt), (o), Av1S7whVtP0)
#define AV1_VCALL_P1(vt, o)    AV1_VCALL((vt), (o), Av1S7whVtP1)
#endif

extern void *av1_s7wh_c_0021d208(s32 sz);
extern void av1_s7wh_c_0021d2b8(void *p);
extern void av1_s7wh_c_0021d348(void *p);
extern void av1_s7wh_c_0022a578(void *p, s32 a1);
extern void *av1_s7wh_c_002d7fd8(void *self);
extern void av1_s7wh_c_002dae58(void *p, s32 a1);
extern void av1_s7wh_c_002e77c8(void *p, s32 flags);
extern void av1_s7wh_c_002fe728(void *self, const char *s, char ***arr_ptr, s32 *cnt_ptr);
extern void av1_s7wh_c_0030b688(void *p, s32 flags);
extern void av1_s7wh_c_0030bd08(void *p, s32 flags);
extern void av1_s7wh_c_003217d8(void *p, s32 a1);
extern void av1_s7wh_c_00324cb8(void *p, s32 a1);
extern void av1_s7wh_c_00348dc8(void *p, s32 a1);
extern s32 av1_s7wh_c_0036d248(s32 a0, s32 a1);
extern void av1_s7wh_c_0038131c(char *dst, const char *src);
extern s32 av1_s7wh_c_00381438(const char *s);
extern const u8 av1_s7wh_ctype_0041e8a9[];
extern u8 av1_s7wh_g_0042a9b8;
extern const u8 av1_s7wh_vt_004127d8[];
extern const u8 av1_s7wh_vt_00412828[];
extern const u8 av1_s7wh_vt_00412870[];
extern const u8 av1_s7wh_vt_00413158[];
extern const u8 av1_s7wh_vt_00413188[];
extern const u8 av1_s7wh_vt_004133d0[];
extern const u8 av1_s7wh_vt_00413478[];
extern const u8 av1_s7wh_vt_004134a8[];
extern const u8 av1_s7wh_vt_004151c0[];
extern const u8 av1_s7wh_vt_004151e0[];
extern const u8 av1_s7wh_vt_00415288[];
extern const u8 av1_s7wh_vt_00415498[];
extern const u8 av1_s7wh_vt_00415560[];
extern const u8 av1_s7wh_vt_00415580[];
extern const u8 av1_s7wh_vt_00415628[];
extern const u8 av1_s7wh_vt_00415838[];
extern const u8 av1_s7wh_vt_00415900[];
extern const u8 av1_s7wh_vt_00415920[];
extern const u8 av1_s7wh_vt_004159c8[];
extern const u8 av1_s7wh_vt_00415ba8[];

void av1_s7wh_002d2760(u8 *self, s32 flags);
void av1_s7wh_002d4108(u8 *self, s32 flags);

u8 *av1_s7wh_002d26f0(u8 *self, const char *s) {
    char *copy;
    AV1_WR_PTR32(self, 0x14, av1_s7wh_vt_00412870);
    copy = (char *)av1_s7wh_c_0021d208(av1_s7wh_c_00381438(s) + 1);
    AV1_WR_PTR32(self, 4, copy);
    av1_s7wh_c_0038131c(copy, s);
    AV1_WR_U32(self, 0x0c, 1);
    AV1_WR_U32(self, 8, 0);
    AV1_WR_U8(self, 0, 0);
    AV1_WR_U8(self, 0x10, 0);
    return self;
}

void av1_s7wh_002d2760(u8 *self, s32 flags) {
    void *p;
    AV1_WR_PTR32(self, 0x14, av1_s7wh_vt_00412870);
    p = AV1_RD_PTR32(self, 4);
    if (p != NULL && (AV1_RD_U32(self, 0x0c) & 1) != 0) {
        av1_s7wh_c_0021d348(p);
    }
    if ((flags & 1) != 0) {
        av1_s7wh_c_0021d2b8(self);
    }
}

b32 av1_s7wh_002d29e0(const char *a, const char *b) {
#if !defined(__mips__)
    u32 av1_s7wh_guard = 0;
#endif
    while (*a != '\0' && *b != '\0') {
        s32 ca = *a;
        s32 cb = *b;
#if defined(__mips__)
        s32 la = (av1_s7wh_ctype_0041e8a9[ca] & 1) ? ca + 0x20 : ca;
        s32 lb = (av1_s7wh_ctype_0041e8a9[cb] & 1) ? cb + 0x20 : cb;
#else
        s32 la = (av1_s7wh_ctype_0041e8a9[(u8)ca] & 1) ? ca + 0x20 : ca;
        s32 lb = (av1_s7wh_ctype_0041e8a9[(u8)cb] & 1) ? cb + 0x20 : cb;
        if (av1_s7wh_guard++ >= 4096U) { break; }
#endif
        if (la != lb) {
            return cb - ca;
        }
        a++;
        b++;
    }
    return 0;
}

void av1_s7wh_002d4108(u8 *self, s32 flags) {
    AV1_WR_PTR32(self, 0x14, av1_s7wh_vt_00412828);
    if ((AV1_RD_U32(self, 0x0c) & 4) != 0) {
        void *p = AV1_RD_PTR32(self, 0x1c);
        if (p != NULL) {
            av1_s7wh_c_0021d348(p);
        }
    }
    if ((AV1_RD_U32(self, 0x0c) & 8) != 0) {
        void *p = AV1_RD_PTR32(self, 0x24);
        if (p != NULL) {
            av1_s7wh_c_0021d348(p);
        }
    }
    av1_s7wh_002d2760(self, flags);
}

void av1_s7wh_002d5990(u8 *self, s32 flags) {
    AV1_WR_PTR32(self, 0x14, av1_s7wh_vt_004127d8);
    if ((AV1_RD_U32(self, 0x0c) & 0x10) != 0) {
        void *p = AV1_RD_PTR32(self, 0x64);
        if (p != NULL) {
            av1_s7wh_c_0021d348(p);
        }
    }
    av1_s7wh_002d4108(self, flags);
}

#if defined(__mips__)
typedef struct {
    u8 prev;
    u8 cur;
} Av1S7whBtnState;

typedef struct {
    Av1S7whBtnState btns[19];
    u8 pad26[2];
    u32 vals[17];
    u8 active;
    u8 unk6d;
    u8 unk6e;
    u8 pad6f;
    const void *vtable;
} Av1S7whPad;

Av1S7whPad *av1_s7wh_002d6598(Av1S7whPad *self) {
    u32 i;
    self->vtable = av1_s7wh_vt_004134a8;
    for (i = 0; i < 17; i++) {
        self->vals[i] = 0;
    }
    self->unk6d = 0;
    self->active = 1;
    for (i = 0; i < 19; i++) {
        self->btns[i].prev = 0;
        self->btns[i].cur = 0;
    }
    self->unk6e = 1;
    return self;
}
#else
u8 *av1_s7wh_002d6598(u8 *self) {
    u32 i;
    AV1_WR_PTR32(self, 0x70, av1_s7wh_vt_004134a8);
    for (i = 0; i < 17; i++) {
        AV1_WR_U32(self, 0x28 + (s32)i * 4, 0);
    }
    AV1_WR_U8(self, 0x6d, 0);
    AV1_WR_U8(self, 0x6c, 1);
    for (i = 0; i < 19; i++) {
        AV1_WR_U8(self, (s32)i * 2, 0);
        AV1_WR_U8(self, (s32)i * 2 + 1, 0);
    }
    AV1_WR_U8(self, 0x6e, 1);
    return self;
}
#endif

void av1_s7wh_002d7600(u8 *self, s32 flags) {
    void *p;
    AV1_WR_PTR32(self, 4, av1_s7wh_vt_00413158);
    p = AV1_RD_PTR32(self, 8);
    if (p != NULL) {
        av1_s7wh_c_0021d348(p);
    }
    p = AV1_RD_PTR32(self, 0x2d4);
    if (p != NULL) {
        av1_s7wh_c_0022a578(p, 3);
    }
    av1_s7wh_c_00348dc8(self + 0x100, 2);
    av1_s7wh_c_002dae58(self + 0xf0, 2);
    AV1_WR_PTR32(self, 4, av1_s7wh_vt_00413478);
    if ((flags & 1) != 0) {
        av1_s7wh_c_0021d2b8(self);
    }
}

void *av1_s7wh_002d8758(void *self) {
    av1_s7wh_c_002d7fd8(self);
    AV1_WR_PTR32(self, 0x08, av1_s7wh_vt_00413188);
    AV1_WR_U8(self, 0x24, av1_s7wh_g_0042a9b8);
    AV1_WR_U8(self, 0x3b, av1_s7wh_g_0042a9b8);
    AV1_WR_U8(self, 0x5b, av1_s7wh_g_0042a9b8);
    AV1_WR_U8(self, 0x7b, av1_s7wh_g_0042a9b8);
    AV1_WR_U32(self, 0x10, 0);
    return self;
}

void av1_s7wh_002da268(u8 *self, s32 flags) {
    AV1_WR_PTR32(self, 0x70, av1_s7wh_vt_004133d0);
    if (av1_s7wh_c_0036d248(AV1_RD_S32(self, 0x4474), AV1_RD_S32(self, 0x4478)) != 0) {
    }
    AV1_WR_PTR32(self, 0x70, av1_s7wh_vt_004134a8);
    if ((flags & 1) != 0) {
        av1_s7wh_c_0021d2b8(self);
    }
}

typedef struct {
    u32 w[3];
} Av1S7whCell12;

b32 av1_s7wh_002fe810(u8 *self, const char *name, b32 is_col) {
#if !defined(__mips__)
    u32 av1_s7wh_guard = 0;
#endif
    s32 old_rows, old_cols;
    Av1S7whCell12 *new_buf;
    s32 r, c;
#if defined(__mips__)
    if (is_col != 0) {
        av1_s7wh_c_002fe728(self, name, (char ***)(self + 0x10), (s32 *)(self + 0x08));
    } else {
        av1_s7wh_c_002fe728(self, name, (char ***)(self + 0x14), (s32 *)(self + 0x0c));
    }
#else
    if (is_col != 0) {
        char **arr = (char **)AV1_RD_PTR32(self, 0x10);
        s32 cnt = AV1_RD_S32(self, 0x08);
        av1_s7wh_c_002fe728(self, name, &arr, &cnt);
        AV1_WR_PTR32(self, 0x10, arr);
        AV1_WR_S32(self, 0x08, cnt);
    } else {
        char **arr = (char **)AV1_RD_PTR32(self, 0x14);
        s32 cnt = AV1_RD_S32(self, 0x0c);
        av1_s7wh_c_002fe728(self, name, &arr, &cnt);
        AV1_WR_PTR32(self, 0x14, arr);
        AV1_WR_S32(self, 0x0c, cnt);
    }
#endif
    new_buf = (Av1S7whCell12 *)av1_s7wh_c_0021d208(AV1_RD_S32(self, 0x08) * AV1_RD_S32(self, 0x0c) * 0x0c);
    old_cols = AV1_RD_S32(self, 0x08);
    old_rows = AV1_RD_S32(self, 0x0c);
    if (is_col != 0) {
        old_cols--;
    } else {
        old_rows--;
    }
    for (c = 0; c < old_cols; c++) {
#if !defined(__mips__)
        if (av1_s7wh_guard++ >= 4096U) { break; }
#endif
        for (r = 0; r < old_rows; r++) {
#if !defined(__mips__)
        if (av1_s7wh_guard++ >= 4096U) { break; }
#endif
            Av1S7whCell12 *old_buf = (Av1S7whCell12 *)AV1_RD_PTR32(self, 0x04);
            new_buf[c * AV1_RD_S32(self, 0x0c) + r] = old_buf[c * old_rows + r];
        }
    }
    if (AV1_RD_PTR32(self, 0x04) != NULL) {
        av1_s7wh_c_0021d348(AV1_RD_PTR32(self, 0x04));
    }
    AV1_WR_PTR32(self, 0x04, new_buf);
    return 1;
}

void av1_s7wh_0030bd08(u8 *self, s32 a1) {
    void *p;
    AV1_WR_PTR32(self, 0x1f0, av1_s7wh_vt_00415920);
    AV1_WR_PTR32(self, 0x218, av1_s7wh_vt_00415900);
    AV1_WR_PTR32(self, 0x51c, av1_s7wh_vt_00415838);
    p = AV1_RD_PTR(self, 0x550);
    AV1_WR_PTR32(self, 0x30, av1_s7wh_vt_004159c8);
    if (p != NULL) {
        av1_s7wh_c_0021d2b8(p);
        AV1_WR_U32(self, 0x550, 0);
    }
    av1_s7wh_c_003217d8(self + 0x4a0, 0);
    av1_s7wh_c_00324cb8(self, a1);
}

void av1_s7wh_0030d8d0(u8 *self, s32 flags) {
    void *p;
    AV1_WR_PTR32(self, 0x1f0, av1_s7wh_vt_00415580);
    AV1_WR_PTR32(self, 0x218, av1_s7wh_vt_00415560);
    AV1_WR_PTR32(self, 0x51c, av1_s7wh_vt_00415498);
    p = AV1_RD_PTR(self, 0x5e0);
    AV1_WR_PTR32(self, 0x30, av1_s7wh_vt_00415628);
    if (p != NULL) {
        av1_s7wh_c_0030b688(p, 3);
    }
    if (AV1_RD_PTR(self, 0x5f0) != NULL) {
        av1_s7wh_c_0021d2b8(AV1_RD_PTR(self, 0x5f0));
    }
    if (AV1_RD_PTR(self, 0x620) != NULL) {
        av1_s7wh_c_0021d2b8(AV1_RD_PTR(self, 0x620));
    }
    av1_s7wh_c_0030bd08(self, flags);
}

void av1_s7wh_003217d8(u8 *self, s32 flags) {
    u8 *p;
    AV1_WR_PTR32(self, 0x7c, av1_s7wh_vt_00415ba8);
    p = AV1_RD_PTR32(self, 8);
    if (p != NULL) {
        const u8 *vt = AV1_RD_CPTR(p, 0x14);
        AV1_VCALL_V1(vt, 0x0c)(p + AV1_RD_S16(vt, 8), 3);
    }
    p = AV1_RD_PTR32(self, 0x0c);
    if (p != NULL) {
        const u8 *vt = AV1_RD_CPTR(p, 0x14);
        AV1_VCALL_V1(vt, 0x0c)(p + AV1_RD_S16(vt, 8), 3);
    }
    if ((flags & 1) != 0) {
        av1_s7wh_c_0021d2b8(self);
    }
}

void av1_s7wh_00322cc0(u8 *self, s32 flags) {
    u8 *p;
    AV1_WR_PTR32(self, 0x1f0, av1_s7wh_vt_004151e0);
    AV1_WR_PTR32(self, 0x218, av1_s7wh_vt_004151c0);
    p = AV1_RD_PTR32(self, 0x69c);
    AV1_WR_PTR32(self, 0x30, av1_s7wh_vt_00415288);
    if (p != NULL) {
        av1_s7wh_c_0021d348(p);
    }
    p = AV1_RD_PTR(self, 0x6c0);
    if (p != NULL) {
        const u8 *vt = AV1_RD_CPTR(p, 0x14);
        AV1_VCALL_V1(vt, 0x0c)(p + AV1_RD_S16(vt, 8), 3);
    }
    av1_s7wh_c_002e77c8(self + 0x4a0, 2);
    av1_s7wh_c_00324cb8(self, flags);
}
