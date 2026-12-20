#include "ps2_types.h"

/* Tak 1 (SLUS-20519) Sprint 7.2 Actor / Camera (-G0 -fno-common, ee-gcc-2.95.3-136). */

#if defined(__mips__)
typedef void (*Av1S72V0)(void *self);
typedef void (*Av1S72V1P)(void *self, void *a1);
typedef void (*Av1S72V1I)(void *self, s32 a1);
typedef void (*Av1S72V1F)(void *self, f32 f0);
typedef void (*Av1S72V2PI)(void *self, void *a1, s32 a2);
typedef void (*Av1S72V2PP)(void *self, void *a1, void *a2);
typedef s32 (*Av1S72I0)(void *self);
typedef s32 (*Av1S72I1I)(void *self, s32 a1);
typedef s32 (*Av1S72I1P)(void *self, void *a1);
typedef void *(*Av1S72P0)(void *self);
typedef f32 (*Av1S72F0)(void *self);
typedef unsigned int Av1S72U128 __attribute__((mode(TI)));
#define AV1_S72_WR_PTR32(base, off, val) (*(const void **)((u8 *)(base) + (off)) = (const void *)(val))
#define AV1_S72_WR_U8(base, off, val)    (*(u8 *)((u8 *)(base) + (off)) = (val))
#define AV1_S72_WR_S16(base, off, val)   (*(s16 *)((u8 *)(base) + (off)) = (val))
#define AV1_S72_WR_U16(base, off, val)   (*(u16 *)((u8 *)(base) + (off)) = (val))
#define AV1_S72_WR_S32(base, off, val)   (*(s32 *)((u8 *)(base) + (off)) = (val))
#define AV1_S72_WR_U32(base, off, val)   (*(u32 *)((u8 *)(base) + (off)) = (val))
#define AV1_S72_WR_U64(base, off, val)   (*(u64 *)((u8 *)(base) + (off)) = (val))
#define AV1_S72_WR_F32(base, off, val)   (*(f32 *)((u8 *)(base) + (off)) = (val))
#define AV1_S72_WR_U128(base, off, val)  (*(Av1S72U128 *)((u8 *)(base) + (off)) = (val))
#define AV1_S72_RD_PTR(base, off)        (*(void **)((const u8 *)(base) + (off)))
#define AV1_S72_RD_U8P(base, off)        (*(u8 **)((const u8 *)(base) + (off)))
#define AV1_S72_RD_CPTR(base, off)       (*(const u8 **)((const u8 *)(base) + (off)))
#define AV1_S72_RD_U8(base, off)         (*(const u8 *)((const u8 *)(base) + (off)))
#define AV1_S72_RD_S16(base, off)        (*(const s16 *)((const u8 *)(base) + (off)))
#define AV1_S72_RD_U16(base, off)        (*(const u16 *)((const u8 *)(base) + (off)))
#define AV1_S72_RD_S32(base, off)        (*(const s32 *)((const u8 *)(base) + (off)))
#define AV1_S72_RD_U32(base, off)        (*(const u32 *)((const u8 *)(base) + (off)))
#define AV1_S72_RD_U64(base, off)        (*(const u64 *)((const u8 *)(base) + (off)))
#define AV1_S72_RD_F32(base, off)        (*(const f32 *)((const u8 *)(base) + (off)))
#define AV1_S72_RD_U128(base, off)       (*(const Av1S72U128 *)((const u8 *)(base) + (off)))
#define AV1_S72_VCALL_V0(vt, off, obj)        ((*(Av1S72V0 *)((vt) + (off)))((obj)))
#define AV1_S72_VCALL_V1P(vt, off, obj, a1)   ((*(Av1S72V1P *)((vt) + (off)))((obj), (a1)))
#define AV1_S72_VCALL_V2PP(vt, off, obj, a1, a2) ((*(Av1S72V2PP *)((vt) + (off)))((obj), (a1), (a2)))
#define AV1_S72_VCALL_I0(vt, off, obj)        ((*(Av1S72I0 *)((vt) + (off)))((obj)))
#define AV1_S72_VCALL_P0(vt, off, obj)        ((*(Av1S72P0 *)((vt) + (off)))((obj)))
#define AV1_S72_PTR2S32(x)                    ((s32)(x))
#define AV1_S72_INT2PTR(x)                    ((void *)(x))
#define AV1_S72_OFF(base, off)                ((u8 *)(base) + (off))
#else
#include <stdint.h>
#include <string.h>
typedef struct OPENTAK_ALIGNED(16) {
    u64 lo;
    u64 hi;
} Av1S72U128;

typedef void (*Av1S72V0)(void *self);
typedef void (*Av1S72V1P)(void *self, void *a1);
typedef void (*Av1S72V1I)(void *self, s32 a1);
typedef void (*Av1S72V1F)(void *self, f32 f0);
typedef void (*Av1S72V2PI)(void *self, void *a1, s32 a2);
typedef void (*Av1S72V2PP)(void *self, void *a1, void *a2);
typedef s32 (*Av1S72I0)(void *self);
typedef s32 (*Av1S72I1I)(void *self, s32 a1);
typedef s32 (*Av1S72I1P)(void *self, void *a1);
typedef void *(*Av1S72P0)(void *self);
typedef f32 (*Av1S72F0)(void *self);

extern void av1_s72ac_ptr32_write(void *base, s32 off, const void *val);
extern void *av1_s72ac_ptr32_read(const void *base, s32 off);
extern void *av1_s72ac_ptr_read(const void *base, s32 off);

static inline void av1_s72_wr_ptr32(void *base, s32 off, const void *val) {
    av1_s72ac_ptr32_write(base, off, val);
}
static inline void av1_s72_wr_u8(void *base, s32 off, u8 val) {
    if (base == NULL) return;
    *((u8 *)base + off) = val;
}
static inline void av1_s72_wr_s16(void *base, s32 off, s16 val) {
    if (base == NULL) return;
    memcpy((u8 *)base + off, &val, sizeof(val));
}
static inline void av1_s72_wr_u16(void *base, s32 off, u16 val) {
    if (base == NULL) return;
    memcpy((u8 *)base + off, &val, sizeof(val));
}
static inline void av1_s72_wr_s32(void *base, s32 off, s32 val) {
    if (base == NULL) return;
    memcpy((u8 *)base + off, &val, sizeof(val));
}
static inline void av1_s72_wr_u32(void *base, s32 off, u32 val) {
    if (base == NULL) return;
    memcpy((u8 *)base + off, &val, sizeof(val));
}
static inline void av1_s72_wr_f32(void *base, s32 off, f32 val) {
    if (base == NULL) return;
    memcpy((u8 *)base + off, &val, sizeof(val));
}
static inline void *av1_s72_rd_ptr(const void *base, s32 off) {
    return av1_s72ac_ptr_read(base, off);
}
static inline u8 *av1_s72_rd_u8p(const void *base, s32 off) {
    return (u8 *)av1_s72ac_ptr_read(base, off);
}
static inline const u8 *av1_s72_rd_cptr(const void *base, s32 off) {
    return (const u8 *)av1_s72ac_ptr_read(base, off);
}
static inline u8 av1_s72_rd_u8(const void *base, s32 off) {
    if (base == NULL) return 0U;
    return *((const u8 *)base + off);
}
static inline s16 av1_s72_rd_s16(const void *base, s32 off) {
    s16 v;
    if (base == NULL) return 0;
    memcpy(&v, (const u8 *)base + off, sizeof(v));
    return v;
}
static inline u16 av1_s72_rd_u16(const void *base, s32 off) {
    u16 v;
    if (base == NULL) return 0U;
    memcpy(&v, (const u8 *)base + off, sizeof(v));
    return v;
}
static inline s32 av1_s72_rd_s32(const void *base, s32 off) {
    s32 v;
    if (base == NULL) return 0;
    memcpy(&v, (const u8 *)base + off, sizeof(v));
    return v;
}
static inline u32 av1_s72_rd_u32(const void *base, s32 off) {
    u32 v;
    if (base == NULL) return 0U;
    memcpy(&v, (const u8 *)base + off, sizeof(v));
    return v;
}
static inline f32 av1_s72_rd_f32(const void *base, s32 off) {
    f32 v;
    if (base == NULL) return 0.0f;
    memcpy(&v, (const u8 *)base + off, sizeof(v));
    return v;
}
static inline void av1_s72_vcall_v0(const u8 *vt, s32 off, void *obj) {
    Av1S72V0 fn;
    if (vt == NULL || obj == NULL) return;
    memcpy(&fn, vt + off, sizeof(fn));
    if (fn != NULL) fn(obj);
}
static inline u8 *av1_s72_off(u8 *base, s32 off) {
    return (base != NULL) ? (base + off) : NULL;
}
#define AV1_S72_WR_PTR32(base, off, val) av1_s72_wr_ptr32((base), (off), (val))
#define AV1_S72_WR_U8(base, off, val)    av1_s72_wr_u8((base), (off), (val))
#define AV1_S72_WR_S16(base, off, val)   av1_s72_wr_s16((base), (off), (val))
#define AV1_S72_WR_U16(base, off, val)   av1_s72_wr_u16((base), (off), (val))
#define AV1_S72_WR_S32(base, off, val)   av1_s72_wr_s32((base), (off), (val))
#define AV1_S72_WR_U32(base, off, val)   av1_s72_wr_u32((base), (off), (val))
#define AV1_S72_WR_U64(base, off, val)   av1_s72_wr_u64((base), (off), (val))
#define AV1_S72_WR_F32(base, off, val)   av1_s72_wr_f32((base), (off), (val))
#define AV1_S72_WR_U128(base, off, val)  av1_s72_wr_u128((base), (off), (val))
#define AV1_S72_RD_PTR(base, off)        av1_s72_rd_ptr((base), (off))
#define AV1_S72_RD_U8P(base, off)        av1_s72_rd_u8p((base), (off))
#define AV1_S72_RD_CPTR(base, off)       av1_s72_rd_cptr((base), (off))
#define AV1_S72_RD_U8(base, off)         av1_s72_rd_u8((base), (off))
#define AV1_S72_RD_S16(base, off)        av1_s72_rd_s16((base), (off))
#define AV1_S72_RD_U16(base, off)        av1_s72_rd_u16((base), (off))
#define AV1_S72_RD_S32(base, off)        av1_s72_rd_s32((base), (off))
#define AV1_S72_RD_U32(base, off)        av1_s72_rd_u32((base), (off))
#define AV1_S72_RD_U64(base, off)        av1_s72_rd_u64((base), (off))
#define AV1_S72_RD_F32(base, off)        av1_s72_rd_f32((base), (off))
#define AV1_S72_RD_U128(base, off)       av1_s72_rd_u128((base), (off))
#define AV1_S72_VCALL_V0(vt, off, obj)        av1_s72_vcall_v0((vt), (off), (obj))
#define AV1_S72_VCALL_V1P(vt, off, obj, a1)   av1_s72_vcall_v1p((vt), (off), (obj), (a1))
#define AV1_S72_VCALL_V2PP(vt, off, obj, a1, a2) av1_s72_vcall_v2pp((vt), (off), (obj), (a1), (a2))
#define AV1_S72_VCALL_I0(vt, off, obj)        av1_s72_vcall_i0((vt), (off), (obj))
#define AV1_S72_VCALL_P0(vt, off, obj)        av1_s72_vcall_p0((vt), (off), (obj))
#define AV1_S72_PTR2S32(x)                    ((s32)(uintptr_t)(x))
#define AV1_S72_INT2PTR(x)                    ((void *)(uintptr_t)(x))
#define AV1_S72_OFF(base, off)                av1_s72_off((u8 *)(base), (off))
#endif

typedef struct {
    void *fn;
    struct {
        void *ptr;
        u8 pad[0x14];
        s32 id;
    } sub;
    u8 pad2[0x30];
} Av1S72Slot80;

typedef struct OPENTAK_ALIGNED(16) {
    Av1S72U128 pos;
    f32 dist;
    void *hit;
} Av1S72HitQuery;

typedef struct {
    void *a;
    u8 b;
} Av1S72Tbl8;

typedef struct {
    u32 x;
    u32 y;
    u32 z;
} Av1S72Vec3W;

typedef struct {
    s32 tag;
    s32 denom;
    f32 scale;
} Av1S72ScaleEntry;

extern void *av1_s72ac_00136bf0(void *a0);
extern void *av1_s72ac_00151690(void *a0, s32 a1);
extern s32 av1_s72ac_00188f80(u8 *self);
extern void av1_s72ac_00189a38(void *a0);
extern s32 av1_s72ac_0018ed78(void);
extern s32 av1_s72ac_0018edb0(void *a0);
extern void av1_s72ac_0018ff80(void *a0, void *a1);
extern void av1_s72ac_00194b58(void *a0);
extern void av1_s72ac_001a3d18(void *a0);
extern void av1_s72ac_001a42e8(void);
extern void av1_s72ac_001a4a20(void *a0);
extern void av1_s72ac_001a50f8(void *a0);
extern void av1_s72ac_001a5290(void *a0);
extern void av1_s72ac_001a5a48(void *a0);
extern void av1_s72ac_001b9458(void *a0, void *a1);
extern s32 av1_s72ac_001c19a0(void *a0, s32 a1, s32 a2, s32 a3, s32 a4, s32 a5);
extern void av1_s72ac_001c64e8(void *a0, u32 a1);
extern void av1_s72ac_001d4cb8(void *a0, s32 a1);
extern void av1_s72ac_001d6770(void *a0);
extern void av1_s72ac_001d6920(void *a0);
extern void av1_s72ac_001d8408(void *a0, void *a1, void *a2);
extern void av1_s72ac_001e17e8(void *a0, void *a1, void *a2);
extern void av1_s72ac_001f98e8(void *a0);
extern s32 av1_s72ac_001fc760(u8 *self);
extern void av1_s72ac_00202380(void *a0);
extern void av1_s72ac_0021d098(void *a0);
extern void av1_s72ac_0021d348(void *a0);
extern void av1_s72ac_00252e90(void *a0, s32 a1);
extern s32 av1_s72ac_00288208(void *a0, void *a1, s32 a2, f32 f0, f32 f1);
extern void av1_s72ac_00288480(void *a0);
extern void *av1_s72ac_002a0288(void);
extern void av1_s72ac_002aa0b8(void *a0);
extern void av1_s72ac_002b4e00(void *a0);
extern void av1_s72ac_002b88a8(void *a0, s32 a1, s32 a2);
extern void av1_s72ac_002bdf98(void *a0, void *a1, s32 a2);
extern void *av1_s72ac_002be098(void *a0, void *a1);
extern f32 av1_s72ac_002be0f8(void *a0, void *a1);
extern void *av1_s72ac_002be150(void *a0, void *a1, void *a2);
extern s32 av1_s72ac_002be530(void *a0, void *a1, void *a2);
extern void av1_s72ac_002c3768(void *a0, void *a1, s32 a2);
extern void av1_s72ac_002c3920(void *a0, s32 a1, void *a2, s32 a3, s32 a4);
extern void av1_s72ac_002c3b48(void *a0, void *a1, void *a2, void *a3);
extern void av1_s72ac_002c6620(void *a0);
extern void av1_s72ac_002dc8b8(void *a0, f32 f0);
extern void av1_s72ac_002dd3f0(void *a0, s32 a1);
extern void av1_s72ac_002df600(void *a0, void *a1);
extern void av1_s72ac_002ee030(void *a0, s32 a1);
extern void *av1_s72ac_002ee298(void *a0);
extern void av1_s72ac_002f9d50(void *a0);
extern void av1_s72ac_002fbaa8(void *a0, s32 a1);
extern void av1_s72ac_0030bd08(void *a0, s32 a1);
extern void av1_s72ac_00324cb8(void *a0, void *a1);
extern void av1_s72ac_0032ee80(void *a0);
extern void av1_s72ac_00380e38(void *a0, s32 a1, u32 a2);
extern s32 av1_s72ac_003811d0(const char *a0, const char *a1);
extern Av1S72Slot80 av1_s72ac_arr_003f9db0[];
extern u8 av1_s72ac_g_00433b90[];
extern f32 av1_s72ac_g_0043f9bc;
extern u8 av1_s72ac_g_004442a8[];
extern u8 av1_s72ac_str_003fcc98[];
extern u8 av1_s72ac_str_003fccb0[];
extern u8 av1_s72ac_str_00423ce8[];
extern u8 av1_s72ac_str_00424168[];
extern u8 av1_s72ac_str_00426428[];
extern u8 av1_s72ac_str_00426430[];
extern u8 av1_s72ac_vt_003fed68[];
extern u8 av1_s72ac_vt_003ffbd0[];
extern u8 av1_s72ac_vt_003ffc90[];
extern u8 av1_s72ac_vt_00400450[];
extern u8 av1_s72ac_vt_00400470[];
extern u8 av1_s72ac_vt_00400518[];
extern u8 av1_s72ac_vt_004006e0[];
extern u8 av1_s72ac_vt_004007a8[];
extern u8 av1_s72ac_vt_004007c8[];
extern u8 av1_s72ac_vt_00400870[];
extern u8 av1_s72ac_vt_00401cf0[];
extern u8 av1_s72ac_vt_00414798[];
extern u8 av1_s72ac_vt_00414858[];

/* 0x001618c0 (48 B) */
void av1_s72ac_001618c0(u8 *self) {
    u8 *p = AV1_S72_RD_U8P(self, 0xc8);
    av1_s72ac_002c3768(av1_s72ac_g_004442a8, (p != NULL) ? (p + 0x200) : NULL, 0x20000);
}

/* 0x00184140 (52 B) */
s32 av1_s72ac_00184140(const char *s) {
    if (s != NULL && av1_s72ac_003811d0(s, (const char *)av1_s72ac_str_00424168) == 0) {
        return 1;
    }
    return 0;
}

/* 0x0018cc30 (64 B) */
void av1_s72ac_0018cc30(u8 *self) {
    av1_s72ac_002b88a8(self + 0x20, 3, (u16)(s32)(av1_s72ac_g_0043f9bc * 300.0f));
}

/* 0x001a3fa0 (48 B) */
void av1_s72ac_001a3fa0(u8 *self) {
    u8 *p = self + 0x4b0;
    if ((AV1_S72_RD_U8(p, 0xe0) & 1U) != 0U) {
        av1_s72ac_001a50f8(p);
    }
}

/* 0x001a3fd0 (48 B) */
void av1_s72ac_001a3fd0(u8 *self) {
    u8 *p = self + 0x4b0;
    if ((AV1_S72_RD_U8(p, 0xe0) & 1U) != 0U) {
        av1_s72ac_001a5290(p);
    }
}

/* 0x001a4000 (48 B) */
void av1_s72ac_001a4000(u8 *self) {
    u8 *p = self + 0x4b0;
    if ((AV1_S72_RD_U8(p, 0xe0) & 1U) != 0U) {
        av1_s72ac_001a5a48(p);
    }
}

/* 0x001c60d8 (64 B) */
s32 av1_s72ac_001c60d8(u8 *self, s32 x, s32 y) {
    if (x < 0 || x >= AV1_S72_RD_S32(self, 0x1c) || y < 0 || y >= AV1_S72_RD_S32(self, 0x20)) {
        return -1;
    }
    return x * AV1_S72_RD_S32(self, 0x20) + y;
}

/* 0x001d3030 (60 B) */
s32 av1_s72ac_001d3030(u8 *self) {
    u8 *p = (u8 *)av1_s72ac_00136bf0(self);
    s32 t = AV1_S72_RD_S32(AV1_S72_RD_U8P(p, 0x21c), 4);
    if (t == 13 || t == 17) {
        return 1;
    }
    return 0;
}

/* 0x001d31e8 (60 B) */
s32 av1_s72ac_001d31e8(u8 *self) {
    u8 *p = (u8 *)av1_s72ac_00136bf0(self);
    s32 t = AV1_S72_RD_S32(AV1_S72_RD_U8P(p, 0x21c), 4);
    if (t == 13 || t == 17) {
        return 1;
    }
    return 0;
}

/* 0x001dd7e0 (64 B) */
void av1_s72ac_001dd7e0(u8 *self) {
    const u8 *vt;
    av1_s72ac_001b9458(AV1_S72_RD_PTR(self, 0), self + 100);
    vt = AV1_S72_RD_CPTR(self, 4);
    AV1_S72_VCALL_V0(vt, 0xfc, AV1_S72_OFF(self, AV1_S72_RD_S16(vt, 0xf8)));
}

/* 0x001e1c30 (44 B) */
void av1_s72ac_001e1c30(u8 *self) {
    AV1_S72_WR_PTR32(self, 0x18, self + 0xb8);
    AV1_S72_WR_PTR32(self, 0x20, self + 0x138);
    AV1_S72_WR_PTR32(self, 0x98, self + 0xa0);
    AV1_S72_WR_PTR32(self, 0x48, self + 0x178);
    AV1_S72_WR_PTR32(self, 0x38, self + 0x188);
}

/* 0x001f9110 (64 B) */
void *av1_s72ac_001f9110(u8 *self) {
    u8 *p;
    av1_s72ac_001f98e8(self + 0x10);
    p = AV1_S72_RD_U8P(self, 0);
    if (AV1_S72_RD_PTR(p, 0x4494) != NULL) {
        AV1_S72_WR_PTR32(p, 0x28, AV1_S72_RD_PTR(p, 0x4494));
    } else {
        AV1_S72_WR_PTR32(p, 0x28, AV1_S72_RD_PTR(p, 0x4498));
    }
    return self + 0x10;
}

/* 0x001fc730 (44 B) */
void av1_s72ac_001fc730(u8 *self) {
    av1_s72ac_001fc760(self);
    AV1_S72_WR_PTR32(self, 0x98, self + 0xc8);
}

/* 0x00161860 (96 B) */
void av1_s72ac_00161860(u8 *self, void *a1) {
    void *v0 = av1_s72ac_002be098(self, a1);
    void *v1 = av1_s72ac_002be098(self, a1);
    av1_s72ac_002c3b48(av1_s72ac_g_004442a8, v1, v0, AV1_S72_RD_PTR(self, 0xc8));
}

/* 0x001663e8 (96 B) */
void av1_s72ac_001663e8(u8 *self, void *a1) {
    u8 flag;
    u8 *p = AV1_S72_RD_U8P(self, 0xc8);
    void *v = av1_s72ac_002be150(self, a1, &flag);
    av1_s72ac_0018ff80(p, v);
    if (flag != 0U && v != NULL) {
        av1_s72ac_0021d348(v);
    }
}

/* 0x00168010 (84 B) */
void av1_s72ac_00168010(void *self, void *a1) {
    u8 *v = (u8 *)av1_s72ac_002be098(self, a1);
    s32 r = av1_s72ac_002be530(AV1_S72_RD_PTR(v, 0xa4), a1, av1_s72ac_str_00423ce8);
    av1_s72ac_002bdf98(self, a1, r);
}

/* 0x0016bd60 (140 B) */
void av1_s72ac_0016bd60(u8 *self, void *a1) {
    u8 flag;
    u8 *p = AV1_S72_RD_U8P(self, 0xc8);
    void *v = av1_s72ac_002be150(self, a1, &flag);
    f32 f = av1_s72ac_002be0f8(self, a1);
    av1_s72ac_00288208(v, p, 0, f, 0.0f);
    if (flag != 0U && v != NULL) {
        av1_s72ac_0021d348(v);
    }
}

/* 0x00173288 (76 B) */
void av1_s72ac_00173288(void *self, void *a1) {
    void *v = av1_s72ac_002be098(self, a1);
    void *local_ptr = v;
    av1_s72ac_00288480(&local_ptr);
    av1_s72ac_002bdf98(self, a1, AV1_S72_PTR2S32(local_ptr));
}

/* 0x001748b8 (72 B) */
void av1_s72ac_001748b8(u8 *self) {
    u8 *p = AV1_S72_RD_U8P(self, 0xc8);
    void *q = AV1_S72_RD_PTR(AV1_S72_RD_PTR(p, 0xa4), 0x90);
    if (q != NULL) {
        av1_s72ac_00252e90(q, 0);
        AV1_S72_WR_S16(AV1_S72_RD_PTR(AV1_S72_RD_PTR(p, 0xa4), 0x90), 0xa, -1);
    }
}

/* 0x0017ca50 (72 B) */
void av1_s72ac_0017ca50(void) {
    u8 *g = av1_s72ac_g_00433b90;
    if (AV1_S72_RD_U8(g, 0x10) != 0U) {
        void *p = AV1_S72_RD_PTR(g, 0);
        if (p != NULL) {
            av1_s72ac_00380e38(p, 0, AV1_S72_RD_U32(g, 8) << 2);
        }
    }
    AV1_S72_WR_U32(g, 4, 0U);
}

/* 0x0017f158 (100 B) */
void av1_s72ac_0017f158(void *self, void *a1) {
    u8 *p = (u8 *)av1_s72ac_002be098(self, a1);
    s32 idx = AV1_S72_PTR2S32(av1_s72ac_002be098(self, a1));
    u8 *arr = AV1_S72_RD_U8P(p, 0);
    av1_s72ac_002bdf98(self, a1, AV1_S72_RD_S32(arr, idx << 2));
}

/* 0x00187c50 (116 B) */
void av1_s72ac_00187c50(u8 *self) {
    if (AV1_S72_RD_S32(self, 0x7c8) == 3 && av1_s72ac_00188f80(self) == 0) {
        av1_s72ac_00189a38(self);
    }
    av1_s72ac_002c3920(av1_s72ac_g_004442a8, 0x80024, NULL, AV1_S72_PTR2S32(self), 0);
    av1_s72ac_002dc8b8(self, 0.0f);
}

/* 0x0018f3e0 (68 B) */
void *av1_s72ac_0018f3e0(void) {
    s32 idx = av1_s72ac_0018ed78();
    if (idx >= 0) {
        return av1_s72ac_arr_003f9db0[idx].fn;
    }
    return NULL;
}

/* 0x0018fb18 (56 B) */
void *av1_s72ac_0018fb18(s32 a0) {
    s32 i;
    for (i = 0; i < 0x2d; i++) {
        if (a0 == av1_s72ac_arr_003f9db0[i].sub.id) {
            return av1_s72ac_arr_003f9db0[i].sub.ptr;
        }
    }
    return NULL;
}

/* 0x001a3cc8 (76 B) */
void av1_s72ac_001a3cc8(u8 *self) {
    u8 *p = self + 0x4b0;
    if (AV1_S72_RD_F32(p, 0x78) == 0.0f) {
        av1_s72ac_001a4a20(p);
        av1_s72ac_001a3d18(self);
    }
}

/* 0x001c1950 (76 B) */
void *av1_s72ac_001c1950(Av1S72U128 pos) {
    Av1S72HitQuery q;
    q.pos = pos;
    q.dist = 100000.0f;
    q.hit = NULL;
    av1_s72ac_002c3920(av1_s72ac_g_004442a8, 0x10000, &q, 0, 0);
    return q.hit;
}

/* 0x001c1fc8 (68 B) */
void av1_s72ac_001c1fc8(u8 *self, s32 a1) {
    AV1_S72_WR_U8(self, 0x258, (u8)a1);
    AV1_S72_WR_U32(self, 0x25c, 0U);
    if (a1 == 0 && AV1_S72_RD_PTR(self, 0x260) != NULL) {
        av1_s72ac_00288480(self + 0x260);
        AV1_S72_WR_U32(self, 0x260, 0U);
    }
}

/* 0x001c6060 (52 B) */
void av1_s72ac_001c6060(u8 *self) {
    av1_s72ac_002c6620(self);
    AV1_S72_WR_U32(self, 0x14, 0U);
    AV1_S72_WR_U32(self, 0x18, 0U);
    AV1_S72_WR_U32(self, 0x1c, 0U);
    AV1_S72_WR_U32(self, 0x20, 0U);
}

/* 0x001c64a0 (68 B) */
void av1_s72ac_001c64a0(u8 *self, void *a1) {
    if (a1 != NULL) {
        u8 *p;
        AV1_S72_WR_PTR32(self, 0x40, a1);
        p = (u8 *)av1_s72ac_00136bf0(self);
        av1_s72ac_001c64e8(self, AV1_S72_RD_U16(AV1_S72_RD_U8P(p, 0x21c), 4));
    }
    AV1_S72_WR_U8(self, 0x256, 0U);
    AV1_S72_WR_U8(self, 0x270, 0U);
}

/* 0x001d3e88 (48 B) */
void av1_s72ac_001d3e88(u8 *self) {
    AV1_S72_WR_S32(self, 0x16c, AV1_S72_RD_S32(self, 0x16c) & ~0x10);
    av1_s72ac_001d4cb8(self, 0);
}

/* 0x001d8628 (60 B) */
void av1_s72ac_001d8628(u8 *self) {
    AV1_S72_WR_PTR32(self, 0x18, self + 0xa0);
    AV1_S72_WR_PTR32(self, 0x20, self + 0xb0);
    AV1_S72_WR_PTR32(self, 0x8, self + 0xc0);
    AV1_S72_WR_PTR32(self, 0x10, self + 0xd0);
    AV1_S72_WR_PTR32(self, 0x28, self + 0xe0);
    AV1_S72_WR_PTR32(self, 0x2c, self + 0xf0);
    AV1_S72_WR_PTR32(self, 0x98, self + 0x100);
}

/* 0x001dc1c0 (60 B) */
void av1_s72ac_001dc1c0(u8 *self, f32 f0) {
    u32 s = AV1_S72_RD_U32(self, 0x150);
    if (s - 2U < 2U) {
        AV1_S72_WR_F32(self, 0x158, AV1_S72_RD_F32(self, 0x15c) - f0);
    }
    av1_s72ac_00202380(AV1_S72_RD_PTR(self, 0x9c));
}

/* 0x001e0660 (68 B) */
void *av1_s72ac_001e0660(u8 *self, void *a1, void *a2) {
    av1_s72ac_001e17e8(self, a1, a2);
    AV1_S72_WR_PTR32(self, 0xa0, a2);
    AV1_S72_WR_PTR32(self, 4, av1_s72ac_vt_00401cf0);
    return self;
}

/* 0x001e1520 (72 B) */
void *av1_s72ac_001e1520(u8 *self) {
    u8 *p = AV1_S72_RD_U8P(self, 8);
    const u8 *vt = AV1_S72_RD_CPTR(p, 4);
    AV1_S72_VCALL_V0(vt, 0x34, AV1_S72_OFF(p, AV1_S72_RD_S16(vt, 0x30)));
    AV1_S72_WR_PTR32(AV1_S72_RD_PTR(self, 0), 0x28, AV1_S72_RD_PTR(self, 0x380));
    return AV1_S72_RD_PTR(self, 8);
}

/* 0x001e1768 (56 B) */
s32 av1_s72ac_001e1768(u8 *self) {
    u8 *p = AV1_S72_RD_U8P(self, 8);
    if (p == self + 0x10) {
        return 0;
    } else if (p == self + 0x13c) {
        return 1;
    } else if (p == self + 0x290) {
        return 2;
    }
    return 0;
}

/* 0x001f4060 (76 B) */
void av1_s72ac_001f4060(u8 *self, void *a1) {
    void *v = (a1 != NULL) ? a1 : (self + 8);
    if (v != AV1_S72_RD_PTR(self, 0)) {
        AV1_S72_WR_PTR32(self, 0, v);
        av1_s72ac_002c3920(av1_s72ac_g_004442a8, 0x10010, NULL, 0, 0);
    }
}

/* 0x001f40b0 (76 B) */
void av1_s72ac_001f40b0(u8 *self, void *a1) {
    void *v = (a1 != NULL) ? a1 : (self + 0x1b8);
    if (v != AV1_S72_RD_PTR(self, 4)) {
        AV1_S72_WR_PTR32(self, 4, v);
        av1_s72ac_002c3920(av1_s72ac_g_004442a8, 0x10010, NULL, 0, 0);
    }
}

/* 0x00203a00 (76 B) */
void av1_s72ac_00203a00(u8 *self, void *a1) {
    void *v = (a1 != NULL) ? a1 : (self + 0x2c);
    if (v != AV1_S72_RD_PTR(self, 4)) {
        AV1_S72_WR_PTR32(self, 4, v);
        av1_s72ac_002c3920(av1_s72ac_g_004442a8, 0x10010, NULL, 0, 0);
    }
}

/* 0x0020df78 (60 B) */
void av1_s72ac_0020df78(u8 *self, s32 a1) {
    if (a1 != 0) {
        u8 *p = AV1_S72_RD_U8P(self, 0xa4);
        AV1_S72_WR_U16(p, 2, (u16)(AV1_S72_RD_U16(p, 2) | 1U));
    } else {
        u8 *p = AV1_S72_RD_U8P(self, 0xa4);
        AV1_S72_WR_U16(p, 2, (u16)(AV1_S72_RD_U16(p, 2) & ~1U));
    }
    av1_s72ac_0032ee80(self);
}

/* 0x0020f368 (64 B) */
s32 av1_s72ac_0020f368(const u8 *src, u8 *dst) {
    AV1_S72_WR_U32(dst, 0, 2U);
    *(Av1S72Vec3W *)(dst + 0x40) = *(const Av1S72Vec3W *)(src + 0x60);
    *(Av1S72Vec3W *)(dst + 0x4c) = *(const Av1S72Vec3W *)(src + 0x6c);
    return 1;
}

/* 0x0018ee28 (96 B) */
void av1_s72ac_0018ee28(u8 *self, void *a1) {
    if (AV1_S72_RD_S32(self, 0x658) == -1) {
        AV1_S72_WR_S32(self, 0x658, av1_s72ac_0018edb0(a1));
    }
    if (AV1_S72_RD_S32(self, 0x658) >= 0) {
        AV1_S72_WR_PTR32(self, 0x654, av1_s72ac_arr_003f9db0[AV1_S72_RD_S32(self, 0x658)].sub.ptr);
    }
}

/* 0x00194a38 (132 B) */
void av1_s72ac_00194a38(u8 *self, s32 a1) {
    void *p = AV1_S72_RD_PTR(self, 0x434);
    AV1_S72_WR_PTR32(self, 0x1f0, av1_s72ac_vt_003ffbd0);
    AV1_S72_WR_PTR32(self, 0x30, av1_s72ac_vt_003ffc90);
    if (p != NULL) {
        av1_s72ac_002aa0b8(p);
    }
    AV1_S72_WR_PTR32(self, 0x1f0, av1_s72ac_vt_00414798);
    AV1_S72_WR_PTR32(self, 0x30, av1_s72ac_vt_00414858);
    av1_s72ac_002fbaa8(self + 0x1f0, 0);
    av1_s72ac_002ee030(self, a1);
}

/* 0x00194ac0 (148 B) */
void *av1_s72ac_00194ac0(u8 *self) {
    void *r = av1_s72ac_002ee298(self);
    AV1_S72_WR_F32(self, 0xa0, 1.0f);
    AV1_S72_WR_PTR32(self, 0x130, av1_s72ac_002a0288());
    av1_s72ac_002dd3f0(self, 1);
    av1_s72ac_00194b58(self);
    av1_s72ac_002f9d50(self);
    {
        const u8 *vt = AV1_S72_RD_CPTR(self, 0x30);
        AV1_S72_VCALL_V0(vt, 0x94, AV1_S72_OFF(self, AV1_S72_RD_S16(vt, 0x90)));
    }
    {
        const u8 *vt = AV1_S72_RD_CPTR(self, 0x30);
        AV1_S72_VCALL_V0(vt, 0xac, AV1_S72_OFF(self, AV1_S72_RD_S16(vt, 0xa8)));
    }
    AV1_S72_WR_U8(self, 0xac, 1U);
    return r;
}

/* 0x0019b978 (80 B) */
void av1_s72ac_0019b978(u8 *self) {
    u8 *p = self + 0x57c;
    s32 i = 2;
    AV1_S72_WR_U8(self, 0x4f4, 1U);
    AV1_S72_WR_F32(self, 0x4f8, AV1_S72_RD_F32(AV1_S72_RD_PTR(self, 0x4a0), 0));
    do {
        if (AV1_S72_RD_S32(p, -4) != 0) {
            f32 t = AV1_S72_RD_F32(p, 0);
            AV1_S72_WR_U8(self, 0x4f4, 0U);
            AV1_S72_WR_F32(self, 0x4f8, AV1_S72_RD_F32(self, 0x4f8) + t);
        }
        p += 8;
        i--;
    } while (i >= 0);
}

/* 0x0019cd28 (120 B) */
void av1_s72ac_0019cd28(u8 *self, s32 a1) {
    void *p;
    AV1_S72_WR_PTR32(self, 0x1f0, av1_s72ac_vt_004007c8);
    AV1_S72_WR_PTR32(self, 0x218, av1_s72ac_vt_004007a8);
    AV1_S72_WR_PTR32(self, 0x51c, av1_s72ac_vt_004006e0);
    p = AV1_S72_RD_PTR(self, 0x5b4);
    AV1_S72_WR_PTR32(self, 0x30, av1_s72ac_vt_00400870);
    if (p != NULL) {
        av1_s72ac_0021d098(p);
    }
    av1_s72ac_0030bd08(self, a1);
}

/* 0x0019f208 (160 B) */
void av1_s72ac_0019f208(u8 *self, void *a1) {
    void *p;
    AV1_S72_WR_PTR32(self, 0x1f0, av1_s72ac_vt_00400470);
    AV1_S72_WR_PTR32(self, 0x218, av1_s72ac_vt_00400450);
    AV1_S72_WR_PTR32(self, 0x30, av1_s72ac_vt_00400518);
    av1_s72ac_00288480(self + 0x4e4);
    p = AV1_S72_RD_PTR(self, 0x4b4);
    if (p != NULL) av1_s72ac_002aa0b8(p);
    p = AV1_S72_RD_PTR(self, 0x4b0);
    if (p != NULL) av1_s72ac_002aa0b8(p);
    p = AV1_S72_RD_PTR(self, 0x4b8);
    if (p != NULL) av1_s72ac_002b4e00(p);
    av1_s72ac_00324cb8(self, a1);
}

/* 0x001a4280 (92 B) */
void av1_s72ac_001a4280(u8 *self, void *a1) {
    void *p;
    AV1_S72_WR_PTR32(self, 0x40, av1_s72ac_vt_003fed68);
    p = AV1_S72_RD_PTR(self, 0x94);
    if (p != NULL) {
        av1_s72ac_0021d348(p);
    }
    av1_s72ac_001a42e8();
    av1_s72ac_002df600(self, a1);
}

/* 0x001c6728 (80 B) */
f32 av1_s72ac_001c6728(u8 *self) {
    u8 *p = (u8 *)av1_s72ac_00151690(self + 0x40, 1);
    if (p == NULL) return 0.0f;
    if ((AV1_S72_RD_U32(AV1_S72_RD_PTR(p, 0), 0x58) & 8U) != 0U) return 0.0f;
    return 1.0f;
}

/* 0x001c6778 (80 B) */
f32 av1_s72ac_001c6778(u8 *self) {
    u8 *p = (u8 *)av1_s72ac_00151690(self + 0x40, 1);
    if (p == NULL) return 0.0f;
    if ((AV1_S72_RD_U32(AV1_S72_RD_PTR(p, 0), 0x58) & 0x10U) != 0U) return 0.0f;
    return 1.0f;
}

/* 0x001c67c8 (84 B) */
f32 av1_s72ac_001c67c8(u8 *self) {
    u8 *p = (u8 *)av1_s72ac_00151690(self + 0x40, 1);
    if (p == NULL) return 0.0f;
    if ((AV1_S72_RD_U32(AV1_S72_RD_PTR(p, 0), 0x58) & 0x20U) == 0U) return 0.0f;
    return 1.0f;
}

/* 0x001d62c0 (116 B) */
void av1_s72ac_001d62c0(u8 *self) {
    u8 *p = self + 8;
    AV1_S72_WR_U8(self, 0x140, 1U);
    av1_s72ac_001b9458(AV1_S72_RD_PTR(self, 0), p);
    av1_s72ac_001c19a0(AV1_S72_RD_PTR(self, 0), 0x100, 1, 1, 0, 1);
    av1_s72ac_001c19a0(AV1_S72_RD_PTR(self, 0), 0x100, 1, 1, 1, 1);
    av1_s72ac_001d6770(self);
}

/* 0x001d6928 (96 B) */
void av1_s72ac_001d6928(u8 *self, u8 *a1, s32 a2) {
    if (a2 != 0) {
        AV1_S72_WR_U8(a1, 0xc, AV1_S72_RD_U8(self, 0x140));
    } else {
        const u8 *vt = AV1_S72_RD_CPTR(self, 4);
        AV1_S72_VCALL_V0(vt, 0x34, AV1_S72_OFF(self, AV1_S72_RD_S16(vt, 0x30)));
        AV1_S72_WR_U8(self, 0x140, AV1_S72_RD_U8(a1, 0xc));
    }
    av1_s72ac_001d6920(self);
}

/* 0x001d7c00 (112 B) */
void av1_s72ac_001d7c00(u8 *self) {
    if (AV1_S72_RD_S32(self, 0xe0) != 3) {
        AV1_S72_WR_S32(self, 0xe0, 2);
        AV1_S72_WR_F32(self, 0xe4, AV1_S72_RD_F32(self, 0x100));
        av1_s72ac_001c19a0(AV1_S72_RD_PTR(self, 0), 0x800, 0, 1, 0, 1);
        av1_s72ac_001d8408(self, av1_s72ac_str_003fcc98, av1_s72ac_str_00426428);
    }
}

/* 0x001d7c70 (108 B) */
void av1_s72ac_001d7c70(u8 *self) {
    if (AV1_S72_RD_S32(self, 0xe0) != 3) {
        AV1_S72_WR_S32(self, 0xe0, 1);
        AV1_S72_WR_U32(self, 0xf4, 0U);
        av1_s72ac_001c19a0(AV1_S72_RD_PTR(self, 0), 0, 0, 1, 0, 1);
        av1_s72ac_001d8408(self, av1_s72ac_str_003fcc98, av1_s72ac_str_00426430);
    }
}

/* 0x001d7ce0 (120 B) */
void av1_s72ac_001d7ce0(u8 *self) {
    if (AV1_S72_RD_S32(self, 0xe0) != 3) {
        AV1_S72_WR_S32(self, 0xe0, 3);
        AV1_S72_WR_F32(self, 0xf8, 1.0f);
        AV1_S72_WR_F32(self, 0xe4, AV1_S72_RD_F32(self, 0x114));
        av1_s72ac_001c19a0(AV1_S72_RD_PTR(self, 0), 0x700, 0, 1, 0, 1);
        av1_s72ac_001d8408(self, av1_s72ac_str_003fccb0, av1_s72ac_str_00426428);
    }
}
