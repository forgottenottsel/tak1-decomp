#include "ps2_types.h"

/* Tak 1 (SLUS-20519) Sprint 7.1 Actor / Protagonist / AI / Combat (-G0 -fno-common). */

#if defined(__mips__)
typedef void (*Av1S7ActV0)(void *self);
typedef s32 (*Av1S7ActI0)(void *self);
typedef f32 (*Av1S7ActF0)(void *self);
typedef void (*Av1S7ActV1I)(void *self, s32 a1);
typedef void (*Av1S7ActV1P)(void *self, void *a1);
typedef void (*Av1S7ActV2FF)(void *self, f32 f0, f32 f1);
typedef unsigned int Av1S7U128 __attribute__((mode(TI)));
#define AV1_S7_WR_PTR32(base, off, val) (*(const void **)((u8 *)(base) + (off)) = (const void *)(val))
#define AV1_S7_WR_U8(base, off, val)    (*(u8 *)((u8 *)(base) + (off)) = (val))
#define AV1_S7_WR_S16(base, off, val)   (*(s16 *)((u8 *)(base) + (off)) = (val))
#define AV1_S7_WR_S32(base, off, val)   (*(s32 *)((u8 *)(base) + (off)) = (val))
#define AV1_S7_WR_U32(base, off, val)   (*(u32 *)((u8 *)(base) + (off)) = (val))
#define AV1_S7_WR_F32(base, off, val)   (*(f32 *)((u8 *)(base) + (off)) = (val))
#define AV1_S7_WR_U128(base, off, val)  (*(Av1S7U128 *)((u8 *)(base) + (off)) = (val))
#define AV1_S7_RD_PTR(base, off)        (*(void **)((const u8 *)(base) + (off)))
#define AV1_S7_RD_PTR32(base, off)      (*(void **)((const u8 *)(base) + (off)))
#define AV1_S7_RD_U8P(base, off)        (*(u8 **)((const u8 *)(base) + (off)))
#define AV1_S7_RD_U8P32(base, off)      (*(u8 **)((const u8 *)(base) + (off)))
#define AV1_S7_RD_CPTR(base, off)       (*(const u8 **)((const u8 *)(base) + (off)))
#define AV1_S7_RD_S16(base, off)        (*(const s16 *)((const u8 *)(base) + (off)))
#define AV1_S7_RD_U16(base, off)        (*(u16 *)((const u8 *)(base) + (off)))
#define AV1_S7_RD_S32(base, off)        (*(s32 *)((const u8 *)(base) + (off)))
#define AV1_S7_RD_U32(base, off)        (*(u32 *)((const u8 *)(base) + (off)))
#define AV1_S7_RD_F32(base, off)        (*(f32 *)((const u8 *)(base) + (off)))
#define AV1_S7_RD_U128(base, off)       (*(Av1S7U128 *)((const u8 *)(base) + (off)))
#define AV1_S7_VCALL_V0(vt, off, obj)   ((*(Av1S7ActV0 *)((vt) + (off)))((obj)))
#define AV1_S7_VCALL_I0(vt, off, obj)   ((*(Av1S7ActI0 *)((vt) + (off)))((obj)))
#define AV1_S7_VCALL_F0(vt, off, obj)   ((*(Av1S7ActF0 *)((vt) + (off)))((obj)))
#define AV1_S7_VCALL_V1I(vt, off, obj, a1) ((*(Av1S7ActV1I *)((vt) + (off)))((obj), (a1)))
#define AV1_S7_VCALL_V1P(vt, off, obj, a1) ((*(Av1S7ActV1P *)((vt) + (off)))((obj), (a1)))
#define AV1_S7_VCALL_V2FF(vt, off, obj, f0, f1) ((*(Av1S7ActV2FF *)((vt) + (off)))((obj), (f0), (f1)))
#define AV1_S7_HOST_ZERO(x)
#define AV1_S7_INT2PTR(x)               ((void *)(x))
#define AV1_S7_PTR2U32(x)               ((u32)(x))
#define AV1_S7_PTR2S32(x)               ((s32)(x))
#else
#include <string.h>
typedef struct OPENTAK_ALIGNED(16) {
    u64 lo;
    u64 hi;
} Av1S7U128;

extern void av1_s7ac_ptr32_write(void *base, s32 off, const void *val);
extern void *av1_s7ac_ptr32_read(const void *base, s32 off);
extern void *av1_s7ac_ptr_read(const void *base, s32 off);

static inline void av1_s7ag_wr_ptr32(void *base, s32 off, const void *val) {
    av1_s7ac_ptr32_write(base, off, val);
}
static inline void av1_s7ag_wr_s16(void *base, s32 off, s16 val) {
    memcpy((u8 *)base + off, &val, sizeof(val));
}
static inline void av1_s7ag_wr_s32(void *base, s32 off, s32 val) {
    memcpy((u8 *)base + off, &val, sizeof(val));
}
static inline void av1_s7ag_wr_u32(void *base, s32 off, u32 val) {
    memcpy((u8 *)base + off, &val, sizeof(val));
}
static inline void av1_s7ag_wr_f32(void *base, s32 off, f32 val) {
    memcpy((u8 *)base + off, &val, sizeof(val));
}
static inline void av1_s7ag_wr_u128(void *base, s32 off, Av1S7U128 val) {
    memcpy((u8 *)base + off, &val, sizeof(val));
}
static inline void *av1_s7ag_rd_ptr(const void *base, s32 off) {
    return av1_s7ac_ptr_read(base, off);
}
static inline void *av1_s7ag_rd_ptr32(const void *base, s32 off) {
    return av1_s7ac_ptr32_read(base, off);
}
static inline u8 *av1_s7ag_rd_u8p(const void *base, s32 off) {
    return (u8 *)av1_s7ac_ptr_read(base, off);
}
static inline u8 *av1_s7ag_rd_u8p32(const void *base, s32 off) {
    return (u8 *)av1_s7ac_ptr32_read(base, off);
}
static inline const u8 *av1_s7ag_rd_cptr(const void *base, s32 off) {
    return (const u8 *)av1_s7ac_ptr_read(base, off);
}
static inline s16 av1_s7ag_rd_s16(const void *base, s32 off) {
    s16 v;
    memcpy(&v, (const u8 *)base + off, sizeof(v));
    return v;
}
static inline u16 av1_s7ag_rd_u16(const void *base, s32 off) {
    u16 v;
    memcpy(&v, (const u8 *)base + off, sizeof(v));
    return v;
}
static inline s32 av1_s7ag_rd_s32(const void *base, s32 off) {
    s32 v;
    memcpy(&v, (const u8 *)base + off, sizeof(v));
    return v;
}
static inline u32 av1_s7ag_rd_u32(const void *base, s32 off) {
    u32 v;
    memcpy(&v, (const u8 *)base + off, sizeof(v));
    return v;
}
static inline f32 av1_s7ag_rd_f32(const void *base, s32 off) {
    f32 v;
    memcpy(&v, (const u8 *)base + off, sizeof(v));
    return v;
}
static inline Av1S7U128 av1_s7ag_rd_u128(const void *base, s32 off) {
    Av1S7U128 v;
    memcpy(&v, (const u8 *)base + off, sizeof(v));
    return v;
}
typedef void (*Av1S7ActV0)(void *self);
typedef s32 (*Av1S7ActI0)(void *self);
typedef f32 (*Av1S7ActF0)(void *self);
typedef void (*Av1S7ActV1I)(void *self, s32 a1);
typedef void (*Av1S7ActV1P)(void *self, void *a1);
typedef void (*Av1S7ActV2FF)(void *self, f32 f0, f32 f1);
static inline void av1_s7ag_vcall_v0(const u8 *vt, s32 off, void *obj) {
    Av1S7ActV0 fn;
    memcpy(&fn, vt + off, sizeof(fn));
    fn(obj);
}
static inline s32 av1_s7ag_vcall_i0(const u8 *vt, s32 off, void *obj) {
    Av1S7ActI0 fn;
    memcpy(&fn, vt + off, sizeof(fn));
    return fn(obj);
}
static inline f32 av1_s7ag_vcall_f0(const u8 *vt, s32 off, void *obj) {
    Av1S7ActF0 fn;
    memcpy(&fn, vt + off, sizeof(fn));
    return fn(obj);
}
static inline void av1_s7ag_vcall_v1i(const u8 *vt, s32 off, void *obj, s32 a1) {
    Av1S7ActV1I fn;
    memcpy(&fn, vt + off, sizeof(fn));
    fn(obj, a1);
}
static inline void av1_s7ag_vcall_v1p(const u8 *vt, s32 off, void *obj, void *a1) {
    Av1S7ActV1P fn;
    memcpy(&fn, vt + off, sizeof(fn));
    fn(obj, a1);
}
static inline void av1_s7ag_vcall_v2ff(const u8 *vt, s32 off, void *obj, f32 f0, f32 f1) {
    Av1S7ActV2FF fn;
    memcpy(&fn, vt + off, sizeof(fn));
    fn(obj, f0, f1);
}
#define AV1_S7_WR_PTR32(base, off, val) av1_s7ag_wr_ptr32((base), (off), (val))
#define AV1_S7_WR_U8(base, off, val)    (*(u8 *)((u8 *)(base) + (off)) = (val))
#define AV1_S7_WR_S16(base, off, val)   av1_s7ag_wr_s16((base), (off), (val))
#define AV1_S7_WR_S32(base, off, val)   av1_s7ag_wr_s32((base), (off), (val))
#define AV1_S7_WR_U32(base, off, val)   av1_s7ag_wr_u32((base), (off), (val))
#define AV1_S7_WR_F32(base, off, val)   av1_s7ag_wr_f32((base), (off), (val))
#define AV1_S7_WR_U128(base, off, val)  av1_s7ag_wr_u128((base), (off), (val))
#define AV1_S7_RD_PTR(base, off)        av1_s7ag_rd_ptr((base), (off))
#define AV1_S7_RD_PTR32(base, off)      av1_s7ag_rd_ptr32((base), (off))
#define AV1_S7_RD_U8P(base, off)        av1_s7ag_rd_u8p((base), (off))
#define AV1_S7_RD_U8P32(base, off)      av1_s7ag_rd_u8p32((base), (off))
#define AV1_S7_RD_CPTR(base, off)       av1_s7ag_rd_cptr((base), (off))
#define AV1_S7_RD_S16(base, off)        av1_s7ag_rd_s16((base), (off))
#define AV1_S7_RD_U16(base, off)        av1_s7ag_rd_u16((base), (off))
#define AV1_S7_RD_S32(base, off)        av1_s7ag_rd_s32((base), (off))
#define AV1_S7_RD_U32(base, off)        av1_s7ag_rd_u32((base), (off))
#define AV1_S7_RD_F32(base, off)        av1_s7ag_rd_f32((base), (off))
#define AV1_S7_RD_U128(base, off)       av1_s7ag_rd_u128((base), (off))
#define AV1_S7_VCALL_V0(vt, off, obj)   av1_s7ag_vcall_v0((vt), (off), (obj))
#define AV1_S7_VCALL_I0(vt, off, obj)   av1_s7ag_vcall_i0((vt), (off), (obj))
#define AV1_S7_VCALL_F0(vt, off, obj)   av1_s7ag_vcall_f0((vt), (off), (obj))
#define AV1_S7_VCALL_V1I(vt, off, obj, a1) av1_s7ag_vcall_v1i((vt), (off), (obj), (a1))
#define AV1_S7_VCALL_V1P(vt, off, obj, a1) av1_s7ag_vcall_v1p((vt), (off), (obj), (a1))
#define AV1_S7_VCALL_V2FF(vt, off, obj, f0, f1) av1_s7ag_vcall_v2ff((vt), (off), (obj), (f0), (f1))
#define AV1_S7_HOST_ZERO(x)             memset(&(x), 0, sizeof(x))
#define AV1_S7_INT2PTR(x)               ((void *)(uintptr_t)(x))
#define AV1_S7_PTR2U32(x)               ((u32)(uintptr_t)(x))
#define AV1_S7_PTR2S32(x)               ((s32)(uintptr_t)(x))
#endif

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Av1S7ActVec3;

typedef struct {
    u8 pad[0x30];
} Av1S7ActS48;

extern u8 av1_s7ac_vt_004001c0[];
extern u8 av1_s7ac_vt_004001e0[];
extern u8 av1_s7ac_vt_00400288[];
extern u8 av1_s7ac_vt_00400df8[];
extern u8 av1_s7ac_vt_00403450[];
extern u8 av1_s7ac_vt_00403570[];
extern u8 av1_s7ac_vt_00403b38[];
extern u8 av1_s7ac_vt_00403cd8[];
extern u8 av1_s7ac_vt_00404360[];
extern u8 av1_s7ac_vt_004043a0[];
extern u8 av1_s7ac_vt_00408eb0[];
extern u8 av1_s7ac_vt_0040ab30[];
extern u8 av1_s7ac_vt_0040d028[];
extern u8 av1_s7ac_vt_0040d0b8[];
extern u8 av1_s7ac_g_00423ff8[];
extern u8 av1_s7ac_g_00425360[];
extern u8 av1_s7ac_g_00425460[];
extern u8 av1_s7ac_g_0042cf10[];
extern u8 av1_s7ac_g_004442a8[];
extern u8 av1_s7ac_g_00444350[];
extern Av1S7ActS48 av1_s7ac_gt_003f9db0[];
extern u8 av1_s7ac_str_00426178[];
extern void av1_s7ac_fn_0018d2e8(void);

extern void av1_s7ac_00100240(void *a0);
extern void av1_s7ac_00122c08_v(void);
extern s32 av1_s7ac_00122c08(void *a0, s32 a1, s32 a2);
extern void av1_s7ac_0012e2b8(void *a0, void *a1);
extern void *av1_s7ac_0014fc30(void *a0);
extern void *av1_s7ac_001513d8(void *a0, void *a1, u32 a2, s32 a3);
extern void *av1_s7ac_00151690(void *a0, s32 a1);
extern void av1_s7ac_001521e8(void *a0, void *a1);
extern s32 av1_s7ac_001604e8(void *a0, void *a1, void *a2, s32 a3);
extern void *av1_s7ac_0018e160(void *a0, void *a1, void *a2);
extern void *av1_s7ac_0018e1c0(void *a0, void *a1, void *a2, void *a3);
extern void av1_s7ac_001a4ca0_v(void);
extern s32 av1_s7ac_001a4ca0(void *a0);
extern void av1_s7ac_0018cc78(void *a0, u32 a1, s32 a2, s32 a3);
extern void av1_s7ac_0018cdd8(void *a0, void *a1, void *a2);
extern void av1_s7ac_00193c00(void *a0);
extern s32 av1_s7ac_0019ca90(void *a0, void *a1, f32 *a2, f32 *a3, f32 *a4);
extern void av1_s7ac_0019ef80_v(void);
extern u32 av1_s7ac_0019ef80(void *a0);
extern void av1_s7ac_0019ef88(void *a0);
extern void av1_s7ac_001ac838(void *a0, Av1S7U128 a1, void *a2);
extern s32 av1_s7ac_001b4a68(void *a0, void *a1, f32 f0, f32 f1, f32 f2);
extern void av1_s7ac_001b5000(void *a0, void *a1, f32 f1);
extern void av1_s7ac_001b9458(void *a0, void *a1);
extern void av1_s7ac_001be1d8(void *a0, void *a1, s32 a2, s32 a3);
extern s32 av1_s7ac_001be230(void *a0, void *a1, s32 a2);
extern void av1_s7ac_001c19a0(void *a0, s32 a1, s32 a2, s32 a3, s32 a4, s32 a5);
extern void av1_s7ac_001c2620(void *a0, void *a1, f32 a2);
extern void av1_s7ac_001c34d0(void *a0);
extern s32 av1_s7ac_001c3dc0(void *a0, s32 a1);
extern void av1_s7ac_001caac0(void *a0);
extern s32 av1_s7ac_001d2de8(void *a0);
extern void av1_s7ac_001d4e70(void *a0);
extern void av1_s7ac_001d6770(void *a0);
extern void av1_s7ac_001dc628(void *a0);
extern void av1_s7ac_001eb0c0(void *a0, f32 f);
extern s32 av1_s7ac_001f19c0(void *a0);
extern void av1_s7ac_001f4060(void *a0, void *a1);
extern void av1_s7ac_001f40b0(void *a0, void *a1);
extern void av1_s7ac_001f5710(void *a0);
extern void av1_s7ac_001f5a50(void *a0);
extern void av1_s7ac_001f6818(void *a0);
extern void av1_s7ac_001f8650(void *a0, s32 a1);
extern void av1_s7ac_002083b8(void *a0);
extern void av1_s7ac_0021d098(void *a0);
extern void *av1_s7ac_0021d158(s32 a0);
extern void *av1_s7ac_0021d208(s32 a0);
extern void av1_s7ac_0021d2b8(void *a0);
extern void av1_s7ac_0021d348(void *a0);
extern void *av1_s7ac_0021f688(void (*a0)(void), s32 a1, s32 a2, s32 a3, s32 a4, s32 a5, s32 a6);
extern void av1_s7ac_00287fe0(void *a0, void *a1, f32 f0, f32 f1);
extern void av1_s7ac_00287fe0_out(void *a0, void **a1, f32 f0, f32 f1);
extern void av1_s7ac_00288208(void *a0, void *a1, void **a2, f32 f0, f32 f1);
extern void av1_s7ac_002883d0(void *a0, f32 f0);
extern void *av1_s7ac_00288480(void *a0);
extern void av1_s7ac_002889b0(void *a0);
extern void av1_s7ac_0028b240(void *a0);
extern void av1_s7ac_0028e3b0(void *a0);
extern void av1_s7ac_0028eed8(void *a0, s32 a1);
extern void *av1_s7ac_00298c70(void *a0, void *a1);
extern void *av1_s7ac_002a8610(void *a0, void *a1, void *a2, s32 a3, s32 a4, s32 a5, s32 a6, s32 a7, s32 a8);
extern void av1_s7ac_002a8b38(void *a0);
extern void av1_s7ac_002a8ba0(void *a0);
extern void av1_s7ac_002aa0b8(void *a0);
extern void av1_s7ac_002ae948(void *a0, s32 a1);
extern void av1_s7ac_002b8610(void *a0, s32 a1);
extern void *av1_s7ac_002b8c28(void *a0);
extern void av1_s7ac_002bdf98(void *a0, void *a1, void *a2);
extern void av1_s7ac_002bdfe0(void *a0, void *a1, f32 f);
extern void *av1_s7ac_002be098(void *a0, void *a1);
extern f32 av1_s7ac_002be0f8(void *a0, void *a1);
extern void *av1_s7ac_002be150(void *a0, void *a1, u8 *a2);
extern s32 av1_s7ac_a_002be150_i(void *a0, void *a1, u8 *a2);
extern void av1_s7ac_002c31d8(void *a0, s32 a1, u32 a2, f32 a3);
extern void av1_s7ac_002c3688(void *a0, s32 a1);
extern void av1_s7ac_002c3920(void *a0, s32 a1, void *a2, void *a3, s32 a4);
extern void av1_s7ac_002c4d70(void *a0, void *a1);
extern void *av1_s7ac_002d2be0(void);
extern void *av1_s7ac_002d2d98(void *a0, void *a1);
extern void *av1_s7ac_002d2fc8(void *a0, void *a1, void *a2);
extern void av1_s7ac_002eea88(void *a0, s32 a1);
extern void av1_s7ac_002eff58(void *a0);
extern s32 av1_s7ac_002fed30(void *a0);
extern void av1_s7ac_0030b660(void);
extern void *av1_s7ac_0030b660_p(void *a0, void *a1, s32 a2);
extern void av1_s7ac_0030ba40(void *a0);
extern void av1_s7ac_0030ba48(void *a0, void *a1);
extern void *av1_s7ac_0030ba50(void *a0, void *a1, void *a2);
extern void av1_s7ac_0030d438(void *a0, void *a1, s32 a2);
extern void av1_s7ac_00323bf0(void *a0);
extern void av1_s7ac_00324cb8(void *a0, void *a1);
extern void av1_s7ac_0032ba48(void *a0, void *a1, void *a2, s32 a3, s32 a4, s32 a5, s32 a6, s32 a7);
extern void av1_s7ac_0032f068(void *a0, s32 a1);
extern void av1_s7ac_0033f4a0(void *a0, s32 a1);
extern void av1_s7ac_00340e98(void *a0);
extern void av1_s7ac_00340f10(void *a0);
extern void av1_s7ac_00343ab0(void *a0, s32 a1);
extern void av1_s7ac_00380e38(void *a0, s32 a1, s32 a2);
extern s32 av1_s7ac_00385298(const char *a0, const char *a1);

/* 0x001c5344..0x001c53a4 (13 x 8 B) */
s32 av1_s7ac_001c5344(void) { return 11; }
s32 av1_s7ac_001c534c(void) { return 4; }
s32 av1_s7ac_001c5354(void) { return 7; }
s32 av1_s7ac_001c535c(void) { return 8; }
s32 av1_s7ac_001c5364(void) { return 15; }
s32 av1_s7ac_001c536c(void) { return 17; }
s32 av1_s7ac_001c5374(void) { return 12; }
s32 av1_s7ac_001c537c(void) { return 22; }
s32 av1_s7ac_001c5384(void) { return 23; }
s32 av1_s7ac_001c538c(void) { return 25; }
s32 av1_s7ac_001c5394(void) { return 27; }
s32 av1_s7ac_001c539c(void) { return 29; }
s32 av1_s7ac_001c53a4(void) { return 30; }

/* 0x0020dc60 (16 B) */
void *av1_s7ac_0020dc60(u8 *self, s32 idx) {
    return (void *)(self + 0x2670 + (idx << 6));
}

/* 0x001f91a8 (28 B) */
void *av1_s7ac_001f91a8(u8 *self) {
    u8 *p = AV1_S7_RD_U8P(self, 0);
    if (AV1_S7_RD_U32(p, 0x4494) != 0U) {
        AV1_S7_WR_U32(p, 0x28, AV1_S7_RD_U32(p, 0x4494));
    } else {
        AV1_S7_WR_U32(p, 0x28, AV1_S7_RD_U32(p, 0x4498));
    }
    return self + 0x10;
}

/* 0x001e5f90 (32 B) */
void av1_s7ac_001e5f90(u8 *self) {
    u8 *p = AV1_S7_RD_U8P(self, 0);
    av1_s7ac_001521e8(AV1_S7_RD_PTR(p, 0x4498), p);
}

/* 0x00207970 (36 B) */
s32 av1_s7ac_00207970(u8 *self) {
    u8 *p = AV1_S7_RD_U8P(self, 8);
    if (p == self + 0x10) {
        return 0;
    }
    return p == self + 0x128;
}

/* 0x001c2518 (40 B) */
void av1_s7ac_001c2518(u8 *self, s32 a1, u32 a2) {
    av1_s7ac_002c31d8(self + 0x4338, a1, a2 & 1U, 1.0f);
}

/* 0x001ca2c0 (40 B) */
void av1_s7ac_001ca2c0(void *self, u16 a1) {
    if (a1 == 0x83U) {
        av1_s7ac_001caac0(self);
    }
}

/* 0x001603a0 (44 B) */
void av1_s7ac_001603a0(u8 *self, void *a1) {
    u8 *p = (u8 *)av1_s7ac_002be098(self, a1) + 0x3e50;
    *(u8 *)(p + 0x256) = 1U;
    *(u8 *)(p + 0x257) = 0U;
}

/* 0x001d3248 (44 B) */
s32 av1_s7ac_001d3248(u8 *self) {
    u32 x = (u32)av1_s7ac_001d2de8(self + 0x10);
    return (s32)(x + (((x ^ 0xfU) + 1U) & 0xfU));
}

/* 0x00207998 (44 B) */
void av1_s7ac_00207998(u8 *self, s32 a1) {
    switch (a1) {
        case 0:
            AV1_S7_WR_PTR32(self, 0xc, self + 0x10);
            break;
        case 1:
            AV1_S7_WR_PTR32(self, 0xc, self + 0x128);
            break;
    }
    AV1_S7_WR_PTR32(self, 8, AV1_S7_RD_PTR32(self, 0xc));
}

/* 0x0016e030 (100 B) */
void av1_s7ac_0016e030(void *self, void *a1) {
    u32 x = AV1_S7_PTR2U32(av1_s7ac_002be098(self, a1));
    void *y = av1_s7ac_002be098(self, a1);
    av1_s7ac_001c19a0(y, (s32)(x & 0xffffU), 0, 0, 0, 1);
}

/* 0x0017f230 (100 B) */
void av1_s7ac_0017f230(void *self, void *a1) {
    Av1S7ActVec3 *dst = (Av1S7ActVec3 *)av1_s7ac_002be098(self, a1);
    Av1S7ActVec3 *src = (Av1S7ActVec3 *)av1_s7ac_002be098(self, a1);
    if (src != NULL) {
        dst->x = src->x;
        dst->y = src->y;
        dst->z = src->z;
    }
}

/* 0x001e6240 (100 B) */
void av1_s7ac_001e6240(u8 *self, void *a1, f32 f0, f32 f1, f32 f2) {
    u8 *sub = self + 0xa40;
    if (av1_s7ac_001b4a68(sub, a1, f0, f1, f2) != 0) {
        av1_s7ac_001b5000(sub, a1, f1);
        AV1_S7_WR_PTR32(self, 0x318, sub);
    }
}

/* 0x001fc6c8 (100 B) */
void av1_s7ac_001fc6c8(u8 *self, u32 a1) {
    void *p;
    AV1_S7_WR_PTR32(self, 4, av1_s7ac_vt_00403570);
    p = AV1_S7_RD_PTR(self, 0x130);
    if (p != NULL) {
        av1_s7ac_002c4d70(av1_s7ac_g_00444350, p);
    }
    if ((a1 & 1U) != 0U) {
        av1_s7ac_0021d2b8(self);
    }
}

/* 0x001a0ed0 (104 B) */
void av1_s7ac_001a0ed0(u8 *self) {
    if (*(u8 *)(self + 0x28a) != 0U) {
        av1_s7ac_0030ba40(av1_s7ac_g_0042cf10);
        av1_s7ac_0030ba48(av1_s7ac_g_0042cf10, av1_s7ac_g_00425360);
        AV1_S7_WR_PTR32(self, 0x518, av1_s7ac_0030ba50(av1_s7ac_g_0042cf10, av1_s7ac_g_00425460, av1_s7ac_g_00425460));
    }
}

/* 0x001c3438 (104 B) */
void *av1_s7ac_001c3438(u8 *self) {
    AV1_S7_WR_S32(self, 0x380, 0);
    *self = 0U;
    AV1_S7_WR_S32(self, 0x34c, 0);
    AV1_S7_WR_S32(self, 0x360, 0);
    AV1_S7_WR_PTR32(self, 0x384, av1_s7ac_vt_00403b38);
    AV1_S7_WR_PTR32(self, 0x30c, av1_s7ac_vt_0040ab30);
    AV1_S7_WR_PTR32(self, 0x310, av1_s7ac_vt_0040d028);
    AV1_S7_WR_PTR32(self, 0x314, av1_s7ac_vt_0040d0b8);
    av1_s7ac_001c34d0(self);
    return self;
}

/* 0x001f5b88 (104 B) */
void av1_s7ac_001f5b88(u8 *self, u32 a1) {
    AV1_S7_WR_PTR32(self, 4, av1_s7ac_vt_00403cd8);
    if (AV1_S7_RD_PTR(self, 0xf0) != NULL) {
        av1_s7ac_00288480(self + 0xf0);
    }
    av1_s7ac_001f8650(self + 0x120, 2);
    if ((a1 & 1U) != 0U) {
        av1_s7ac_0021d2b8(self);
    }
}

/* 0x0020d980 (104 B) */
void av1_s7ac_0020d980(u8 *self, void *a1) {
    av1_s7ac_00343ab0(self + 0x1b50, 2);
    av1_s7ac_00343ab0(self + 0x1950, 2);
    av1_s7ac_0033f4a0(self + 0x17a0, 2);
    av1_s7ac_0033f4a0(self + 0x15f0, 2);
    av1_s7ac_0012e2b8(self, a1);
}

/* 0x00160fd0 (108 B) */
void av1_s7ac_00160fd0(void *self, void *a1) {
    void ***tmp;
    void *p;
    AV1_S7_HOST_ZERO(tmp);
    p = av1_s7ac_002be098(self, a1);
    av1_s7ac_0032ba48(p, &tmp, NULL, 0, 0, 0, 0, 0);
#if !defined(__mips__)
    if (tmp == NULL || *tmp == NULL) {
        return;
    }
#endif
    av1_s7ac_002bdf98(self, a1, **tmp);
}

/* 0x0016f898 (108 B) */
void av1_s7ac_0016f898(void *self, void *a1) {
    u8 **p;
    av1_s7ac_002be098(self, a1);
    p = (u8 **)av1_s7ac_0021f688(av1_s7ac_fn_0018d2e8, 0, 0x39000000, 1, 0x2000, 0xc00, 0);
#if !defined(__mips__)
    if (p == NULL || *p == NULL) {
        return;
    }
#endif
    **p = 0U;
    av1_s7ac_002bdf98(self, a1, p);
}

/* 0x0018cbc0 (108 B) */
void av1_s7ac_0018cbc0(u8 *self, void *a1) {
    AV1_S7_WR_PTR32(self, 0x18, av1_s7ac_vt_00400df8);
    if (AV1_S7_RD_PTR(self, 0x11c) != NULL) {
        av1_s7ac_0018cc78(self, 0xffff0064U, 0, 0);
        av1_s7ac_002b8610(self + 0x20, 3);
    }
    av1_s7ac_002c3688(self, (s32)AV1_S7_PTR2U32(a1));
}

/* 0x00190908 (108 B) */
void av1_s7ac_00190908(u8 *self, void *a1) {
    AV1_S7_WR_PTR32(self, 0x1f0, av1_s7ac_vt_004001e0);
    AV1_S7_WR_PTR32(self, 0x218, av1_s7ac_vt_004001c0);
    AV1_S7_WR_PTR32(self, 0x30, av1_s7ac_vt_00400288);
    if (AV1_S7_RD_S32(self, 0x4a0) != 0) {
        av1_s7ac_00193c00(self);
    }
    av1_s7ac_00324cb8(self, a1);
}

/* 0x0020dae8 (108 B) */
void av1_s7ac_0020dae8(u8 *self, u32 a1) {
    AV1_S7_WR_PTR32(self, 0x1a8, av1_s7ac_vt_004043a0);
    AV1_S7_WR_PTR32(self, 0xc, av1_s7ac_vt_00404360);
    av1_s7ac_002c3688(self + 0x190, 0);
    AV1_S7_WR_PTR32(self, 0xc, av1_s7ac_vt_00408eb0);
    if ((a1 & 1U) != 0U) {
        av1_s7ac_0021d2b8(self);
    }
}

/* 0x001704a8 (112 B) */
void av1_s7ac_001704a8(void *self, void *a1) {
    void *x = av1_s7ac_002be098(self, a1);
    void *y = av1_s7ac_002be098(self, a1);
    void *z = av1_s7ac_002be098(self, a1);
    av1_s7ac_0018cdd8(z, y, x);
}

/* 0x00170720 (112 B) */
void av1_s7ac_00170720(u8 *self, void *a1) {
    f32 pair[2];
    f32 f0 = av1_s7ac_002be0f8(self, a1);
    f32 f1 = av1_s7ac_002be0f8(self, a1);
    pair[1] = f0;
    pair[0] = f1;
    av1_s7ac_002c3920(av1_s7ac_g_004442a8, 0x90069, pair, AV1_S7_RD_PTR(self, 0xc8), 0);
}

/* 0x0017c138 (112 B) */
void av1_s7ac_0017c138(void *self, void *a1) {
    void *b = av1_s7ac_002be098(self, a1);
    u8 *p = (u8 *)av1_s7ac_002be098(self, a1);
    if (p != NULL) {
        if (b != NULL) {
            av1_s7ac_0028eed8(AV1_S7_RD_PTR(p, 0xa4), 1);
        } else {
            av1_s7ac_0028eed8(AV1_S7_RD_PTR(p, 0xa4), 0);
        }
    }
}

/* 0x0017e080 (112 B) */
void av1_s7ac_0017e080(void *self, void *a1) {
    u8 flag = 0U;
    void *p = av1_s7ac_002be150(self, a1, &flag);
    av1_s7ac_002bdf98(self, a1, AV1_S7_INT2PTR(1U));
    if (flag != 0U && p != NULL) {
        av1_s7ac_0021d348(p);
    }
}

/* 0x00181fa0 (112 B) */
void av1_s7ac_00181fa0(void *self, void *a1) {
    void *x = av1_s7ac_002be098(self, a1);
    void *y = av1_s7ac_002be098(self, a1);
    f32 f = av1_s7ac_002be0f8(self, a1);
    av1_s7ac_001c2620(x, y, f);
}

/* 0x0018ff80 (112 B) */
void av1_s7ac_0018ff80(u8 *self, void *a1) {
    if (AV1_S7_RD_PTR(self, 0x66c) != NULL) {
        av1_s7ac_002aa0b8(AV1_S7_RD_PTR(self, 0x66c));
        AV1_S7_WR_PTR32(self, 0x66c, NULL);
    }
    AV1_S7_WR_PTR32(self, 0x66c, av1_s7ac_002a8610(a1, self + 0x40, self + 0x80, 0, 0, 0, 0, 0, -1));
}

/* 0x001f67a8 (112 B) */
void av1_s7ac_001f67a8(u8 *self) {
#if defined(__mips__)
    AV1_S7_WR_S16(self, 0x94, -1);
    av1_s7ac_001f6818(self);
    AV1_S7_WR_F32(AV1_S7_RD_U8P(self, 0xac), 0x4f8, AV1_S7_RD_F32(self, 0xb8));
    AV1_S7_WR_F32(self, 0xa4, 1.0f);
    AV1_S7_WR_PTR32(self, 0xb0, AV1_S7_RD_PTR(self, 0xac));
    av1_s7ac_002eea88(AV1_S7_RD_PTR(self, 0), 0);
    av1_s7ac_00323bf0(AV1_S7_RD_PTR(self, 0xac));
    AV1_S7_WR_PTR32(self, 0xac, NULL);
    AV1_S7_WR_PTR32(self, 0xa8, NULL);
    AV1_S7_WR_PTR32(AV1_S7_RD_U8P(self, 0), 0x28, NULL);
#else
    u8 *ac;
    u8 *p0;
    AV1_S7_WR_S16(self, 0x94, -1);
    av1_s7ac_001f6818(self);
    ac = AV1_S7_RD_U8P(self, 0xac);
    if (ac != NULL) {
        AV1_S7_WR_F32(ac, 0x4f8, AV1_S7_RD_F32(self, 0xb8));
    }
    AV1_S7_WR_F32(self, 0xa4, 1.0f);
    AV1_S7_WR_PTR32(self, 0xb0, ac);
    p0 = AV1_S7_RD_U8P(self, 0);
    av1_s7ac_002eea88(p0, 0);
    av1_s7ac_00323bf0(ac);
    AV1_S7_WR_PTR32(self, 0xac, NULL);
    AV1_S7_WR_PTR32(self, 0xa8, NULL);
    if (p0 != NULL) {
        AV1_S7_WR_PTR32(p0, 0x28, NULL);
    }
#endif
}

/* 0x0016bb40 (116 B) */
void av1_s7ac_0016bb40(void *self, void *a1) {
    u32 m = AV1_S7_PTR2U32(av1_s7ac_002be098(self, a1));
    u32 v = AV1_S7_PTR2U32(av1_s7ac_002be098(self, a1));
    if ((v & m) == m) {
        av1_s7ac_002bdf98(self, a1, AV1_S7_INT2PTR(1U));
    } else {
        av1_s7ac_002bdf98(self, a1, NULL);
    }
}

/* 0x0016bbb8 (116 B) */
void av1_s7ac_0016bbb8(void *self, void *a1) {
    u32 m = AV1_S7_PTR2U32(av1_s7ac_002be098(self, a1));
    u32 v = AV1_S7_PTR2U32(av1_s7ac_002be098(self, a1));
    if ((v & m) != 0U) {
        av1_s7ac_002bdf98(self, a1, AV1_S7_INT2PTR(1U));
    } else {
        av1_s7ac_002bdf98(self, a1, NULL);
    }
}

/* 0x0016efc0 (116 B) */
void av1_s7ac_0016efc0(void *self, void *a1) {
    b32 b = (av1_s7ac_002be098(self, a1) != NULL);
    u8 *p = (u8 *)av1_s7ac_002be098(self, a1);
    if (b) {
        AV1_S7_WR_U32(p, 0x70, AV1_S7_RD_U32(p, 0x70) | 1U);
    } else {
        AV1_S7_WR_U32(p, 0x70, AV1_S7_RD_U32(p, 0x70) & ~1U);
    }
}

/* 0x00173210 (116 B) */
void av1_s7ac_00173210(void *self, void *a1) {
    void *p = av1_s7ac_002be098(self, a1);
    av1_s7ac_00287fe0(av1_s7ac_g_00423ff8, &p, 1.0f, -4.0f);
    av1_s7ac_002883d0(p, 0.25f);
    av1_s7ac_002bdf98(self, a1, p);
}

/* 0x0018edb0 (116 B) */
s32 av1_s7ac_0018edb0(const char *name) {
#if !defined(__mips__)
    (void)name;
    return -1;
#else
    s32 i;
    if (name != NULL && *name != '\0') {
        for (i = 0; i < 42; i++) {
            if (av1_s7ac_00385298(((const char **)((u8 *)av1_s7ac_gt_003f9db0 + i * 0x50))[0], name) == 0) {
                return i;
            }
        }
    }
    return -1;
#endif
}

/* 0x001ac6d8 (116 B) */
void av1_s7ac_001ac6d8(void *self, u8 *a1, void *a2) {
    u8 *node = AV1_S7_RD_U8P(a1, 0x28);
    while (node != NULL) {
        u8 *item = AV1_S7_RD_U8P(node, 0x28);
        if (AV1_S7_RD_S32(item, 0x20) == 10) {
#if defined(__mips__)
            av1_s7ac_001ac838(self, *(Av1S7U128 *)(item + 0x40), a2);
#else
            Av1S7U128 q;
            memcpy(&q, item + 0x40, sizeof(q));
            av1_s7ac_001ac838(self, q, a2);
#endif
        }
        node = AV1_S7_RD_U8P(node, 0x34);
#if !defined(__mips__)
        break;
#endif
    }
}

/* 0x001f2950 (116 B) */
void av1_s7ac_001f2950(u8 *self) {
    if (av1_s7ac_001be230(AV1_S7_RD_PTR(self, 0), av1_s7ac_str_00426178, 0) != 0) {
        av1_s7ac_001c19a0(AV1_S7_RD_PTR(self, 0), 0xf100, 1, 1, 0, 1);
        av1_s7ac_001be1d8(AV1_S7_RD_PTR(self, 0), av1_s7ac_str_00426178, 0, 0);
    }
}

/* 0x00204a18 (116 B) */
void av1_s7ac_00204a18(u8 *self, u32 a1) {
    AV1_S7_WR_PTR32(self, 4, av1_s7ac_vt_00403450);
    if (AV1_S7_RD_PTR(self, 0x190) != NULL) {
        av1_s7ac_002ae948(AV1_S7_RD_PTR(self, 0x190), 0);
        av1_s7ac_0028b240(AV1_S7_RD_PTR(self, 0x190));
        av1_s7ac_0028e3b0(AV1_S7_RD_PTR(self, 0x190));
        av1_s7ac_002889b0(AV1_S7_RD_PTR(self, 0x190));
    }
    if ((a1 & 1U) != 0U) {
        av1_s7ac_0021d2b8(self);
    }
}

/* 0x00206a60 (124 B) */
void av1_s7ac_00206a60(u8 *self, f32 f) {
    if (*(u8 *)(AV1_S7_RD_U8P(self, 0x9c) + 0xfec) == 0U && AV1_S7_RD_PTR(self, 0xd8) != NULL) {
        Av1S7U128 q;
        f32 f0, f1, f2;
        AV1_S7_HOST_ZERO(q);
        AV1_S7_HOST_ZERO(f0);
        AV1_S7_HOST_ZERO(f1);
        AV1_S7_HOST_ZERO(f2);
        if (av1_s7ac_0019ca90(AV1_S7_RD_PTR(self, 0xd8), &q, &f0, &f1, &f2) != 0) {
            av1_s7ac_001e6240(AV1_S7_RD_U8P(self, 0x9c), &q, f0, f1, f2);
        }
    }
    av1_s7ac_001eb0c0(AV1_S7_RD_PTR(self, 0x9c), f);
}


/* 0x0016db08 (116 B) */
void av1_s7ac_0016db08(void *self, void *a1) {
    u8 flag;
    s32 x, r;
    void *p;
    AV1_S7_HOST_ZERO(flag);
    av1_s7ac_002be098(self, a1);
    x = av1_s7ac_a_002be150_i(self, a1, &flag);
    p = av1_s7ac_002be098(self, a1);
    r = av1_s7ac_001c3dc0(AV1_S7_RD_PTR(p, 0x3e48), x);
    av1_s7ac_002bdf98(self, a1, AV1_S7_INT2PTR(r));
}

/* 0x0020d488 (116 B) */
void av1_s7ac_0020d488(u8 *self, void *a1) {
    av1_s7ac_0033f4a0(self + 0x8c0, 2);
    av1_s7ac_0033f4a0(self + 0x710, 2);
    av1_s7ac_0033f4a0(self + 0x560, 2);
    av1_s7ac_0033f4a0(self + 0x3b0, 2);
    av1_s7ac_00343ab0(self + 0x1b0, 2);
    av1_s7ac_0033f4a0(self, AV1_S7_PTR2S32(a1));
}

/* 0x0016dcc8 (120 B) */
void av1_s7ac_0016dcc8(void *self, void *a1) {
    s32 x = AV1_S7_PTR2S32(av1_s7ac_002be098(self, a1));
    void *p = av1_s7ac_002be098(self, a1);
    if (AV1_S7_RD_S32(AV1_S7_RD_U8P(p, 0x3e48), 0x318) == x) {
        av1_s7ac_002bdf98(self, a1, AV1_S7_INT2PTR(1));
    } else {
        av1_s7ac_002bdf98(self, a1, NULL);
    }
}

#if defined(__GNUC__) && !defined(__clang__)
static __inline__ void av1_s7ag_inl_clear(u8 *p) {
    if (*(u8 *)(p + 0x10) != 0U && AV1_S7_RD_PTR(p, 0) != NULL) {
        av1_s7ac_00380e38(AV1_S7_RD_PTR(p, 0), 0, AV1_S7_RD_S32(p, 8) * 4);
    }
    AV1_S7_WR_S32(p, 4, 0);
}
#else
static inline void av1_s7ag_inl_clear(u8 *p) {
    if (*(u8 *)(p + 0x10) != 0U && AV1_S7_RD_PTR(p, 0) != NULL) {
        av1_s7ac_00380e38(AV1_S7_RD_PTR(p, 0), 0, AV1_S7_RD_S32(p, 8) * 4);
    }
    AV1_S7_WR_S32(p, 4, 0);
}
#endif

/* 0x0017f0e0 (120 B) */
void av1_s7ac_0017f0e0(void *self, void *a1) {
    u8 *p = (u8 *)av1_s7ac_002be098(self, a1);
    if (p != NULL) {
        av1_s7ag_inl_clear(p);
        if (p != NULL) {
            if (AV1_S7_RD_PTR(p, 0) != NULL) {
                av1_s7ac_0021d2b8(AV1_S7_RD_PTR(p, 0));
            }
            av1_s7ac_0021d2b8(p);
        }
    }
}

/* 0x001800f8 (120 B) */
void av1_s7ac_001800f8(void *self, void *a1) {
    u8 *p = (u8 *)av1_s7ac_002be098(self, a1);
    if (AV1_S7_RD_S32(p, 0x32c) == 9 && av1_s7ac_001f19c0(AV1_S7_RD_PTR(p, 0x450)) == 3) {
        av1_s7ac_002bdf98(self, a1, AV1_S7_INT2PTR(1));
    } else {
        av1_s7ac_002bdf98(self, a1, NULL);
    }
}

extern s32 av1_s7ac_00187cc8(void *a0);
extern void av1_s7ac_002dccf0(void *a0, s32 a1, s32 a2, s32 a3, s32 a4);

/* 0x00186498 (120 B) */
s32 av1_s7ac_00186498(u8 *self) {
    if (av1_s7ac_00187cc8(self) != 0) {
        return 1;
    }
    if (*(u8 *)(self + 0x7e4) != 0U) {
        return 1;
    }
    if (AV1_S7_RD_S32(self, 0x7c8) != 2) {
        return 1;
    }
    AV1_S7_WR_U8(self, 0x7e4, 1U);
    if (AV1_S7_RD_S32(self, 0x838) == 1) {
        av1_s7ac_002dccf0(self, 0x200, 0, 0, 0);
    }
    return 1;
}

/* 0x0020d900 (120 B) */
void av1_s7ac_0020d900(u8 *self, void *a1) {
    if (a1 != NULL && *(u8 *)(self + 0x81d0) != 0U) {
        av1_s7ac_00340e98(self + 0x4cc0);
    } else {
        av1_s7ac_00340f10(self + 0x4cc0);
    }
    AV1_S7_WR_U8(self, 0x6ac7, (u8)(a1 != NULL && *(u8 *)(self + 0x81d0) != 0U));
}

/* 0x00161040 (124 B) */
void av1_s7ac_00161040(void *self, void *a1) {
    void *p = av1_s7ac_002be098(self, a1);
    u8 *obj;
    const u8 *vt;
    f32 f;
    AV1_S7_HOST_ZERO(obj);
    av1_s7ac_0032ba48(p, &obj, NULL, 0, 0, 0, 0, 0);
#if !defined(__mips__)
    if (obj == NULL) {
        return;
    }
#endif
    vt = AV1_S7_RD_CPTR(obj, 0x54);
    f = AV1_S7_VCALL_F0(vt, 0x2c, obj + AV1_S7_RD_S16(vt, 0x28));
    av1_s7ac_002bdfe0(self, a1, f);
}

/* 0x00190088 (124 B) */
void av1_s7ac_00190088(u8 *self) {
    const u8 *vt;
    if (AV1_S7_RD_PTR(self, 0x66c) != NULL) {
        av1_s7ac_002a8b38(AV1_S7_RD_PTR(self, 0x66c));
    }
    av1_s7ac_002eff58(self);
    av1_s7ac_0028eed8(AV1_S7_RD_PTR(self, 0xa4), 0);
    vt = AV1_S7_RD_CPTR(self, 0x30);
    AV1_S7_VCALL_V1I(vt, 0x64, self + AV1_S7_RD_S16(vt, 0x60), 0);
    av1_s7ac_0032f068(self, 0);
    AV1_S7_WR_F32(AV1_S7_RD_U8P(self, 0xa4), 0x8c, 1.0f);
}

/* 0x001f29c8 (124 B) */
void av1_s7ac_001f29c8(u8 *self) {
    const u8 *vt;
    u8 *obj;
    u8 *p = AV1_S7_RD_U8P(self, 0x9c);
    av1_s7ac_001f4060(p + 0xe8, p + 0xf0);
    p = AV1_S7_RD_U8P(self, 0x9c);
    av1_s7ac_001f40b0(p + 0xe8, p + 0x2a0);
    av1_s7ac_001b9458(AV1_S7_RD_PTR(self, 0), self + 8);
    AV1_S7_WR_S32(self, 0xd8, -1);
    {
        u8 flag = 1U;
        obj = AV1_S7_RD_U8P(AV1_S7_RD_U8P(self, 0), 0x414);
        vt = AV1_S7_RD_CPTR(obj, 4);
        AV1_S7_VCALL_V1P(vt, 0xc, obj + AV1_S7_RD_S16(vt, 8), &flag);
    }
}

/* 0x001f6240 (124 B) */
void av1_s7ac_001f6240(u8 *self, f32 f) {
    if (AV1_S7_RD_F32(self, 0xa4) != 0.0f) {
        f32 v = AV1_S7_RD_F32(self, 0xa4) - f;
        AV1_S7_WR_F32(self, 0xa4, v);
        if (v < 0.0f) {
            AV1_S7_WR_F32(self, 0xa4, 0.0f);
        }
    }
    if (AV1_S7_RD_S32(self, 0xd8) > 0) {
        s32 next = AV1_S7_RD_S32(self, 0xd8) - 1;
        AV1_S7_WR_S32(self, 0xd8, next);
        if (next == 0 && AV1_S7_RD_PTR(self, 0xd4) != NULL) {
            av1_s7ac_00323bf0(AV1_S7_RD_PTR(self, 0xd4));
            AV1_S7_WR_PTR32(self, 0xd4, NULL);
        }
    }
}

extern void av1_s7ac_001584a8(void *a0, void *a1, s32 a2, f32 f0);

/* 0x00166b50 (128 B) */
void av1_s7ac_00166b50(u8 *self, void *a1) {
    Av1S7ActVec3 v;
    f32 f = av1_s7ac_002be0f8(self, a1);
    v.x = av1_s7ac_002be0f8(self, a1);
    v.y = av1_s7ac_002be0f8(self, a1);
    v.z = av1_s7ac_002be0f8(self, a1);
    av1_s7ac_001584a8(AV1_S7_RD_PTR(self, 0xc8), &v, 0, f);
}

/* 0x00166e30 (128 B) */
void av1_s7ac_00166e30(u8 *self, void *a1) {
    Av1S7ActVec3 v;
    f32 f = av1_s7ac_002be0f8(self, a1);
    v.x = av1_s7ac_002be0f8(self, a1);
    v.y = av1_s7ac_002be0f8(self, a1);
    v.z = av1_s7ac_002be0f8(self, a1);
    av1_s7ac_001584a8(AV1_S7_RD_PTR(self, 0xc8), &v, 1, f);
}

/* 0x0016e458 (128 B) */
void av1_s7ac_0016e458(void *self, void *a1) {
    void *p = av1_s7ac_002be098(self, a1);
    void *v = av1_s7ac_002be098(self, a1);
    void **out = NULL;
    av1_s7ac_0032ba48(p, NULL, &out, 0, 0, 0, 0, 0);
    if (out != NULL) {
#if defined(__mips__)
        *out = v;
#else
        AV1_S7_WR_PTR32(out, 0, v);
#endif
    }
}

/* 0x00182038 (128 B) */
void av1_s7ac_00182038(void *self, void *a1) {
    u8 flag;
    void *p;
    b32 r;
    AV1_S7_HOST_ZERO(flag);
    p = av1_s7ac_002be150(self, a1, &flag);
    r = (av1_s7ac_002fed30(p) != 0);
    if (flag != 0U && p != NULL) {
        av1_s7ac_0021d348(p);
    }
    av1_s7ac_002bdf98(self, a1, AV1_S7_INT2PTR(r));
}

/* 0x001ac650 (132 B) */
void av1_s7ac_001ac650(u8 *self, u8 *a1, void *a2) {
    u8 *node = AV1_S7_RD_U8P(a1, 0x28);
    while (node != NULL) {
        u8 *item = AV1_S7_RD_U8P(node, 0x28);
        if (AV1_S7_RD_S32(item, 0x20) == 10 && *(u8 *)(AV1_S7_RD_U8P(item, 0x34) + 0x5a) != AV1_S7_RD_U32(self, 0xfc)) {
            av1_s7ac_001ac838(self, AV1_S7_RD_U128(item, 0x40), a2);
        }
        node = AV1_S7_RD_U8P(node, 0x34);
#if !defined(__mips__)
        break;
#endif
    }
}

extern void *av1_s7ac_00151690(void *a0, s32 a1);

/* 0x001c70a0 (132 B) */
void av1_s7ac_001c70a0(u8 *self, s32 a1) {
    u8 *p = (u8 *)av1_s7ac_00151690(self + 0x40, 1);
    if (p != NULL) {
        const u8 *vt = AV1_S7_RD_CPTR(AV1_S7_RD_U8P(p, 0), 0x60);
        if (AV1_S7_VCALL_I0(vt, 0x14, AV1_S7_RD_U8P(p, 0) + AV1_S7_RD_S16(vt, 0x10)) != 0 || a1 != 0) {
            if ((AV1_S7_RD_U16(AV1_S7_RD_U8P(p, 0x2c), 2) & 1U) != 0U) {
                av1_s7ac_0014fc30(p);
            }
        }
    }
}

/* 0x001f5a58 (132 B) */
void av1_s7ac_001f5a58(u8 *self, u8 *a1, s32 a2) {
    if (a2 != 0) {
        AV1_S7_WR_S32(a1, 4, AV1_S7_RD_S32(self, 0xdc));
        AV1_S7_WR_F32(a1, 8, AV1_S7_RD_F32(self, 0xe0));
    } else {
        AV1_S7_WR_S32(self, 0xdc, AV1_S7_RD_S32(a1, 4));
        AV1_S7_WR_F32(self, 0xe0, AV1_S7_RD_F32(a1, 8));
        av1_s7ac_001b9458(AV1_S7_RD_PTR(self, 0), self + 8);
        if ((AV1_S7_RD_U32(self, 0xdc) & 8U) != 0U) {
            AV1_S7_WR_U32(self, 0xdc, AV1_S7_RD_U32(self, 0xdc) & ~8U);
            av1_s7ac_001f5710(self);
        }
    }
    av1_s7ac_001f5a50(self);
}

/* 0x0016e940 (136 B) */
void av1_s7ac_0016e940(void *self, void *a1) {
    u8 *arr = (u8 *)av1_s7ac_002be098(self, a1);
    s32 val = AV1_S7_PTR2S32(av1_s7ac_002be098(self, a1));
    if (arr != NULL) {
        s32 i;
        for (i = 0; i < AV1_S7_RD_S32(arr, 0); i++) {
            if (AV1_S7_RD_S32(AV1_S7_RD_U8P(arr, 4), i * 4) == val) {
                AV1_S7_WR_S32(AV1_S7_RD_U8P(arr, 4), i * 4, 0);
            }
#if !defined(__mips__)
            break;
#endif
        }
    }
}

/* 0x0016bcd0 (144 B) */
void av1_s7ac_0016bcd0(void *self, void *a1) {
    u8 flag;
    AV1_S7_HOST_ZERO(flag);
    {
        void *p = av1_s7ac_002be150(self, a1, &flag);
        f32 f = av1_s7ac_002be0f8(self, a1);
        void *out = NULL;
        av1_s7ac_00287fe0_out(p, &out, f, 0.0f);
        av1_s7ac_002bdf98(self, a1, out);
        if (flag != 0U && p != NULL) {
            av1_s7ac_0021d348(p);
        }
    }
}

/* 0x00194848 (148 B) */
void av1_s7ac_00194848(u8 *self, void *a1) {
    u8 *node = AV1_S7_RD_U8P32(self, 8);
#if !defined(__mips__)
    u32 steps = 0U;
#endif
    while (node != NULL) {
        if (AV1_S7_RD_PTR32(node, 0) == a1) {
            if (node == AV1_S7_RD_U8P32(self, 8)) {
                AV1_S7_WR_PTR32(self, 8, AV1_S7_RD_PTR32(node, 8));
            }
            if (AV1_S7_RD_PTR32(node, 4) != NULL) {
                AV1_S7_WR_PTR32(AV1_S7_RD_U8P32(node, 4), 8, AV1_S7_RD_PTR32(node, 8));
            }
            if (AV1_S7_RD_PTR32(node, 8) != NULL) {
                AV1_S7_WR_PTR32(AV1_S7_RD_U8P32(node, 8), 4, AV1_S7_RD_PTR32(node, 4));
            }
            av1_s7ac_0021d2b8(node);
            AV1_S7_WR_S32(self, 0x18, AV1_S7_RD_S32(self, 0x18) - 1);
            return;
        }
        node = AV1_S7_RD_U8P32(node, 8);
#if !defined(__mips__)
        if (++steps >= 64U) {
            break;
        }
#endif
    }
}

/* 0x001ddaf8 (148 B) */
void av1_s7ac_001ddaf8(u8 *self) {
    u8 *obj = AV1_S7_RD_U8P(self, 0);
    if (AV1_S7_RD_S16(AV1_S7_RD_U8P(AV1_S7_RD_U8P(obj, 0xa4), 0xf0), 10) == 0x901) {
        AV1_S7_WR_U32(self, 12, AV1_S7_RD_U32(self, 12) & ~1U);
        AV1_S7_WR_U8(self, 9, 0U);
        if (AV1_S7_RD_PTR(self, 0x18) != NULL) {
            u8 *sub = AV1_S7_RD_U8P(self, 0x18);
            const u8 *vt = AV1_S7_RD_CPTR(sub, 0x30);
            AV1_S7_VCALL_V1P(vt, 0x18c, sub + AV1_S7_RD_S16(vt, 0x188), obj);
            AV1_S7_WR_PTR32(self, 0x18, NULL);
        }
        av1_s7ac_001c19a0(AV1_S7_RD_PTR(self, 0), 0xb01, 0, 0, 0, 1);
    }
}

/* 0x00160750 (156 B) */
void av1_s7ac_00160750(u8 *self, void *a1) {
    u8 flag;
    void *x;
    void *p;
    s32 r;
    AV1_S7_HOST_ZERO(flag);
    x = av1_s7ac_002be098(self, a1);
    p = av1_s7ac_002be150(self, a1, &flag);
    r = av1_s7ac_001604e8(p, AV1_S7_RD_PTR(self, 0xc8), x, 1);
    if (flag != 0U && p != NULL) {
        av1_s7ac_0021d348(p);
    }
    av1_s7ac_002bdf98(self, a1, AV1_S7_INT2PTR(r));
}

/* 0x001607f0 (156 B) */
void av1_s7ac_001607f0(u8 *self, void *a1) {
    u8 flag;
    void *x;
    void *p;
    s32 r;
    AV1_S7_HOST_ZERO(flag);
    x = av1_s7ac_002be098(self, a1);
    p = av1_s7ac_002be150(self, a1, &flag);
    r = av1_s7ac_001604e8(p, AV1_S7_RD_PTR(self, 0xc8), x, 0);
    if (flag != 0U && p != NULL) {
        av1_s7ac_0021d348(p);
    }
    av1_s7ac_002bdf98(self, a1, AV1_S7_INT2PTR(r));
}

/* 0x0016f720 (156 B) */
void av1_s7ac_0016f720(void *self, void *a1) {
    void *p0 = av1_s7ac_002be098(self, a1);
    void *p1 = av1_s7ac_002be098(self, a1);
    if (p1 != NULL) {
        av1_s7ac_0021d098(p1);
        p1 = NULL;
    }
    if (p0 != NULL) {
        av1_s7ac_0021d098(p0);
        p0 = NULL;
    }
    av1_s7ac_002bdf98(self, a1, p0);
    av1_s7ac_002bdf98(self, a1, p1);
}

/* 0x00193288 (156 B) */
void av1_s7ac_00193288(u8 *self) {
    u8 *m = AV1_S7_RD_U8P(self, 0xa4) + 0x10;
    AV1_S7_WR_F32(m, 0x00, AV1_S7_RD_F32(m, 0x00) * AV1_S7_RD_F32(self, 0x4d0));
    AV1_S7_WR_F32(m, 0x04, AV1_S7_RD_F32(m, 0x04) * AV1_S7_RD_F32(self, 0x4d0));
    AV1_S7_WR_F32(m, 0x08, AV1_S7_RD_F32(m, 0x08) * AV1_S7_RD_F32(self, 0x4d0));
    AV1_S7_WR_F32(m, 0x10, AV1_S7_RD_F32(m, 0x10) * AV1_S7_RD_F32(self, 0x4d0));
    AV1_S7_WR_F32(m, 0x14, AV1_S7_RD_F32(m, 0x14) * AV1_S7_RD_F32(self, 0x4d0));
    AV1_S7_WR_F32(m, 0x18, AV1_S7_RD_F32(m, 0x18) * AV1_S7_RD_F32(self, 0x4d0));
    AV1_S7_WR_F32(m, 0x20, AV1_S7_RD_F32(m, 0x20) * AV1_S7_RD_F32(self, 0x4d0));
    AV1_S7_WR_F32(m, 0x24, AV1_S7_RD_F32(m, 0x24) * AV1_S7_RD_F32(self, 0x4d0));
    AV1_S7_WR_F32(m, 0x28, AV1_S7_RD_F32(m, 0x28) * AV1_S7_RD_F32(self, 0x4d0));
}

/* 0x0016bed8 (160 B) */
void av1_s7ac_0016bed8(u8 *self, void *a1) {
    u8 flag;
    AV1_S7_HOST_ZERO(flag);
    {
        void *obj = AV1_S7_RD_PTR(self, 0xc8);
        void *p = av1_s7ac_002be150(self, a1, &flag);
        f32 f = av1_s7ac_002be0f8(self, a1);
        void *out = NULL;
        av1_s7ac_00288208(p, obj, &out, f, 0.0f);
        av1_s7ac_002bdf98(self, a1, out);
        if (flag != 0U && p != NULL) {
            av1_s7ac_0021d348(p);
        }
    }
}

/* 0x0017e460 (160 B) */
void av1_s7ac_0017e460(void *self, void *a1) {
    void *s3 = av1_s7ac_002be098(self, a1);
    void *s2 = av1_s7ac_002be098(self, a1);
    void *sp0 = av1_s7ac_002be098(self, a1);
    av1_s7ac_002be098(self, a1);
    av1_s7ac_002bdf98(self, a1, av1_s7ac_0018e160(&sp0, s2, s3));
    av1_s7ac_002bdf98(self, a1, sp0);
}

/* 0x001760a0 (164 B) */
void av1_s7ac_001760a0(u8 *self, void *a1) {
    u8 flag;
    u8 *obj;
    void *p, *m, *r;
    AV1_S7_HOST_ZERO(flag);
    av1_s7ac_002be098(self, a1);
    p = av1_s7ac_002be150(self, a1, &flag);
    obj = AV1_S7_RD_U8P(self, 0xc8);
    m = av1_s7ac_0021d158(80);
    r = av1_s7ac_0030b660_p(m, p, AV1_S7_RD_S32(AV1_S7_RD_U8P(obj, 0xa4), 12));
    if (flag != 0U && p != NULL) {
        av1_s7ac_0021d348(p);
    }
    av1_s7ac_002bdf98(self, a1, r);
}

/* 0x00180ad8 (164 B) */
void av1_s7ac_00180ad8(void *self, void *a1) {
    u32 x = AV1_S7_PTR2U32(av1_s7ac_002be098(self, a1));
    void *y = av1_s7ac_002be098(self, a1);
    u8 *z;
    void *h;
    av1_s7ac_002be098(self, a1);
    z = (u8 *)av1_s7ac_002be098(self, a1);
    h = av1_s7ac_00151690(z + 0x3e90, 1);
    av1_s7ac_001513d8(h, av1_s7ac_00298c70(AV1_S7_RD_PTR(AV1_S7_RD_U8P(z, 0xa4), 0x168), y), x & 0xffffU, 0);
}

#if defined(__GNUC__) && !defined(__clang__)
static __inline__ s16 av1_s7ag_inl_id(u8 *obj) {
    return AV1_S7_RD_S16(AV1_S7_RD_U8P(AV1_S7_RD_U8P(obj, 0xa4), 0xf0), 10);
}
#else
static inline s16 av1_s7ag_inl_id(u8 *obj) {
    return AV1_S7_RD_S16(AV1_S7_RD_U8P(AV1_S7_RD_U8P(obj, 0xa4), 0xf0), 10);
}
#endif

/* 0x00208ef8 (164 B) */
void av1_s7ac_00208ef8(u8 *self) {
    s16 id = av1_s7ag_inl_id(AV1_S7_RD_U8P(self, 0));
    u8 *sub = AV1_S7_RD_U8P(AV1_S7_RD_U8P(self, 8), 12);
    if (sub != NULL && av1_s7ac_001a4ca0(sub + 0x4b0) != 0) {
        AV1_S7_WR_U8(self, 0xc0, 1U);
    }
    if (*(u8 *)(self + 0xc0) != 0U) {
        av1_s7ac_002083b8(AV1_S7_RD_PTR(self, 8));
        id = 0x2702;
        AV1_S7_WR_U8(self, 0xc0, 0U);
    }
    if (id != av1_s7ag_inl_id(AV1_S7_RD_U8P(self, 0))) {
        av1_s7ac_001c19a0(AV1_S7_RD_PTR(self, 0), (u16)id, 0, 0, 0, 1);
    }
}

/* 0x00175e68 (168 B) */
extern void av1_s7ac_001203b0(void *a0, void *a1, void *a2, b32 a3, b32 a4);
void av1_s7ac_00175e68(void *self, void *a1) {
    b32 b4 = (av1_s7ac_002be098(self, a1) != NULL);
    b32 b3 = (av1_s7ac_002be098(self, a1) != NULL);
    void *a2 = av1_s7ac_002be098(self, a1);
    void *a1p = av1_s7ac_002be098(self, a1);
    void *a0 = av1_s7ac_002be098(self, a1);
    av1_s7ac_001203b0(a0, a1p, a2, b3, b4);
}

/* 0x0017e500 (180 B) */
void av1_s7ac_0017e500(void *self, void *a1) {
    void *a3 = av1_s7ac_002be098(self, a1);
    void *a2 = av1_s7ac_002be098(self, a1);
    void *a1p = av1_s7ac_002be098(self, a1);
    void *a0 = av1_s7ac_002be098(self, a1);
    av1_s7ac_002be098(self, a1);
    av1_s7ac_002bdf98(self, a1, av1_s7ac_0018e1c0(a0, a1p, a2, a3));
}

extern void av1_s7ac_001fc760(void *a0);
extern void av1_s7ac_001fc7a0(void *a0);
extern void av1_s7ac_001fdfe0(void *a0);

/* 0x001fdfe8 (196 B) */
void av1_s7ac_001fdfe8(u8 *self, u8 *a1, s32 a2) {
    if (a2 != 0) {
        AV1_S7_WR_F32(a1, 0x10, AV1_S7_RD_F32(self, 0xe0));
        AV1_S7_WR_F32(a1, 0x14, AV1_S7_RD_F32(self, 0xe4));
        AV1_S7_WR_F32(a1, 0x18, AV1_S7_RD_F32(self, 0xe8));
        AV1_S7_WR_F32(a1, 0x1c, AV1_S7_RD_F32(self, 0xf0));
        AV1_S7_WR_F32(a1, 0x20, AV1_S7_RD_F32(self, 0xf4));
        AV1_S7_WR_F32(a1, 0x24, AV1_S7_RD_F32(self, 0xf8));
        AV1_S7_WR_S32(a1, 0x28, AV1_S7_RD_S32(self, 0xfc));
    } else {
        AV1_S7_WR_F32(self, 0xe0, AV1_S7_RD_F32(a1, 0x10));
        AV1_S7_WR_F32(self, 0xe4, AV1_S7_RD_F32(a1, 0x14));
        AV1_S7_WR_F32(self, 0xe8, AV1_S7_RD_F32(a1, 0x18));
        AV1_S7_WR_F32(self, 0xf0, AV1_S7_RD_F32(a1, 0x1c));
        AV1_S7_WR_F32(self, 0xf4, AV1_S7_RD_F32(a1, 0x20));
        AV1_S7_WR_F32(self, 0xf8, AV1_S7_RD_F32(a1, 0x24));
        AV1_S7_WR_S32(self, 0xfc, AV1_S7_RD_S32(a1, 0x28));
        if (AV1_S7_RD_S32(self, 0xfc) == 0) {
            av1_s7ac_001fc760(self);
        } else {
            av1_s7ac_001fc7a0(self);
        }
        AV1_S7_WR_U8(self, 0x101, 1U);
    }
    av1_s7ac_001fdfe0(self);
}

/* 0x001d21d0 (200 B) */
void av1_s7ac_001d21d0(u8 *self) {
    av1_s7ac_00100240(self + 0x1050);
    if (AV1_S7_RD_PTR32(self, 0xf74) != NULL) av1_s7ac_00288480(self + 0xf74);
    if (AV1_S7_RD_PTR32(self, 0xf78) != NULL) av1_s7ac_00288480(self + 0xf78);
    if (AV1_S7_RD_PTR32(self, 0xf60) != NULL) av1_s7ac_00288480(self + 0xf60);
    if (AV1_S7_RD_PTR32(self, 0xf64) != NULL) av1_s7ac_00288480(self + 0xf64);
    if (AV1_S7_RD_PTR32(self, 0xf6c) != NULL) av1_s7ac_00288480(self + 0xf6c);
    if (AV1_S7_RD_PTR32(self, 0xf70) != NULL) av1_s7ac_00288480(self + 0xf70);
    if (AV1_S7_RD_PTR32(self, 0xf68) != NULL) av1_s7ac_00288480(self + 0xf68);
    if (AV1_S7_RD_PTR32(self, 0xf7c) != NULL) av1_s7ac_00288480(self + 0xf7c);
}

/* 0x00160890 (216 B) */
void av1_s7ac_00160890(void *self, void *a1) {
    u8 flag;
    void *p1, *p2, *d1, *d2, *sub, *res;
    AV1_S7_HOST_ZERO(flag);
    av1_s7ac_002be098(self, a1);
    p1 = av1_s7ac_002be150(self, a1, &flag);
    p2 = av1_s7ac_002be150(self, a1, &flag);
    d1 = av1_s7ac_002d2be0();
    d2 = av1_s7ac_002d2be0();
    sub = av1_s7ac_002d2d98(d2, p1);
    res = av1_s7ac_002d2fc8(d1, p2, sub);
    if (flag != 0U) {
        if (p2 != NULL) av1_s7ac_0021d348(p2);
        if (p1 != NULL) av1_s7ac_0021d348(p1);
    }
    av1_s7ac_002bdf98(self, a1, res);
}

/* 0x001719c0 (228 B) */
void av1_s7ac_001719c0(u8 *self, void *a1) {
    u8 flag;
    void *s4, *s3, *s0;
    u8 *c8;
    AV1_S7_HOST_ZERO(flag);
    av1_s7ac_002be098(self, a1);
    s4 = av1_s7ac_002be098(self, a1);
    s3 = av1_s7ac_002be150(self, a1, &flag);
    c8 = AV1_S7_RD_U8P(self, 0xc8);
    s0 = av1_s7ac_002a8610(s3, c8 + 0x40, NULL, 0, 0, 0, 1, 0, -1);
    if (s0 != NULL && s4 == NULL) {
        av1_s7ac_002a8ba0(s0);
    }
    av1_s7ac_002bdf98(self, a1, s0);
    if (flag != 0U && s3 != NULL) {
        av1_s7ac_0021d348(s3);
    }
}

/* 0x0016bdf0 (232 B) */
extern s32 av1_s7ac_00288340(void *a0);
extern void *av1_s7ac_00151640(void *a0, s32 a1);
extern void av1_s7ac_00182e08(void *a0);
extern void av1_s7ac_00183548(void *a0, s32 a1, f32 f);
extern void av1_s7ac_001847e8(void *a0, s32 a1);
extern void av1_s7ac_001b9cb0(void *a0, f32 f);
extern void av1_s7ac_001c7128(void *a0, s32 a1);
extern void av1_s7ac_001eb498(void *a0);
extern void av1_s7ac_001f22e8(void *a0);
extern void av1_s7ac_001f2348_3f(void *a0, f32 f0, f32 f1, f32 f2);
extern s32 av1_s7ac_00207848(void *a0);
extern void av1_s7ac_00252e90(void *a0, u16 a1);
extern void av1_s7ac_0029cf08(void *a0);
extern void av1_s7ac_002bdf98_i(void *a0, void *a1, s32 a2);
extern s32 av1_s7ac_002be8c8(void *a0, s32 a1);
extern void av1_s7ac_002db908(void *a0);
extern void av1_s7ac_002db940(void *a0);
extern void av1_s7ac_0030b688(void *a0, s32 a1);
extern void av1_s7ac_0032ee80(void *a0);
extern void av1_s7ac_0033f990(void *a0);
extern void av1_s7ac_0018f860(void *a0, void *a1, void *a2, void *a3, void *a4);
extern void av1_s7ac_0019b9c8(void *a0);
extern f32 av1_s7ac_001be1b8(void *a0, void *a1);
extern u8 *av1_s7ac_0020e9c8(void *a0);
extern Av1S7U128 av1_s7ac_g_700023c0;
extern void av1_s7ac_001a04d0(void *a0);
extern void av1_s7ac_001a07a8(void *a0);
extern void av1_s7ac_001a07f8(void *a0);
extern void av1_s7ac_001a0e98(void *a0);
extern void av1_s7ac_001a0f78(void *a0);
extern void av1_s7ac_002059f0(void);
void av1_s7ac_0016bdf0(u8 *self, void *a1) {
    u8 flag;
    void *s4 = AV1_S7_RD_PTR(self, 0xc8);
    void *s3, *s1;
    f32 f20;
    AV1_S7_HOST_ZERO(flag);
    s3 = av1_s7ac_002be150(self, a1, &flag);
    f20 = av1_s7ac_002be0f8(self, a1);
    s1 = av1_s7ac_002be098(self, a1);
    if (av1_s7ac_00288340(s1) != 0) {
        av1_s7ac_002bdf98(self, a1, s1);
    } else {
        void *out = NULL;
        av1_s7ac_00288208(s3, s4, &out, f20, 0.0f);
        av1_s7ac_002bdf98(self, a1, out);
    }
    if (flag != 0U && s3 != NULL) {
        av1_s7ac_0021d348(s3);
    }
}

/* 0x001dc630 (240 B) */
void av1_s7ac_001dc630(u8 *self, u8 *a1, s32 a2) {
    if (a2 != 0) {
        AV1_S7_WR_F32(a1, 0x00, AV1_S7_RD_F32(self, 0xd8));
        AV1_S7_WR_F32(a1, 0x04, AV1_S7_RD_F32(self, 0xdc));
        AV1_S7_WR_F32(a1, 0x08, AV1_S7_RD_F32(self, 0xe0));
        AV1_S7_WR_F32(a1, 0x0c, AV1_S7_RD_F32(self, 0xe4));
        AV1_S7_WR_F32(a1, 0x10, AV1_S7_RD_F32(self, 0xe8));
        AV1_S7_WR_F32(a1, 0x14, AV1_S7_RD_F32(self, 0xec));
        AV1_S7_WR_F32(a1, 0x18, AV1_S7_RD_F32(self, 0xf0));
        AV1_S7_WR_F32(a1, 0x1c, AV1_S7_RD_F32(self, 0xf4));
        AV1_S7_WR_F32(a1, 0x20, AV1_S7_RD_F32(self, 0xf8));
        AV1_S7_WR_U8(a1, 0x24, *(u8 *)(self + 0xfc));
    } else {
        const u8 *vt = AV1_S7_RD_CPTR(self, 4);
        AV1_S7_VCALL_V0(vt, 0x34, self + AV1_S7_RD_S16(vt, 0x30));
        AV1_S7_WR_F32(self, 0xd8, AV1_S7_RD_F32(a1, 0x00));
        AV1_S7_WR_F32(self, 0xdc, AV1_S7_RD_F32(a1, 0x04));
        AV1_S7_WR_F32(self, 0xe0, AV1_S7_RD_F32(a1, 0x08));
        AV1_S7_WR_F32(self, 0xe4, AV1_S7_RD_F32(a1, 0x0c));
        AV1_S7_WR_F32(self, 0xe8, AV1_S7_RD_F32(a1, 0x10));
        AV1_S7_WR_F32(self, 0xec, AV1_S7_RD_F32(a1, 0x14));
        AV1_S7_WR_F32(self, 0xf0, AV1_S7_RD_F32(a1, 0x18));
        AV1_S7_WR_F32(self, 0xf4, AV1_S7_RD_F32(a1, 0x1c));
        AV1_S7_WR_F32(self, 0xf8, AV1_S7_RD_F32(a1, 0x20));
        AV1_S7_WR_U8(self, 0xfc, *(u8 *)(a1 + 0x24));
    }
    av1_s7ac_001dc628(self);
}

#if defined(__mips__)
typedef struct { f32 f[10]; u8 b0, b1, b2, b3; s32 w2c; } Av1S7S1d4e;
typedef struct { u8 pad[0x16c]; u32 b0 : 1; u32 b1 : 1; u32 b2 : 1; u32 b3 : 1; } Av1S7B1d4e;
typedef struct {
    f32 a, b, c; void *p0c; s32 d, e;
    u32 b0 : 1; u32 b1 : 1; u32 b2 : 1; u32 b3 : 1; u32 b4 : 1; u32 b5 : 1;
} Av1S7S19ef;
#endif

/* 0x001d4e78 (428 B) */
void av1_s7ac_001d4e78(u8 *self, u8 *a1, s32 a2) {
#if defined(__mips__)
    Av1S7S1d4e *s = (Av1S7S1d4e *)a1;
    if (a2 != 0) {
        s->f[0] = *(f32 *)(self + 0x144);
        s->f[1] = *(f32 *)(self + 0x148);
        s->f[2] = *(f32 *)(self + 0x14c);
        s->f[3] = *(f32 *)(self + 0x150);
        s->f[4] = *(f32 *)(self + 0x154);
        s->f[5] = *(f32 *)(self + 0x158);
        s->f[6] = *(f32 *)(self + 0x15c);
        s->f[7] = *(f32 *)(self + 0x160);
        s->f[8] = *(f32 *)(self + 0x164);
        s->f[9] = *(f32 *)(self + 0x168);
        s->b0 = *(u8 *)(self + 0x16c) & 1U;
        s->b1 = ((Av1S7B1d4e *)self)->b1;
        s->b2 = ((Av1S7B1d4e *)self)->b2;
        s->b3 = ((Av1S7B1d4e *)self)->b3;
        s->w2c = *(s32 *)(self + 0x170);
    } else {
        const u8 *vt = *(const u8 **)(self + 4);
        (*(void (**)(void *))(vt + 0x34))(self + *(const s16 *)(vt + 0x30));
        *(f32 *)(self + 0x144) = s->f[0];
        *(f32 *)(self + 0x148) = s->f[1];
        *(f32 *)(self + 0x14c) = s->f[2];
        *(f32 *)(self + 0x150) = s->f[3];
        *(f32 *)(self + 0x154) = s->f[4];
        *(f32 *)(self + 0x158) = s->f[5];
        *(f32 *)(self + 0x15c) = s->f[6];
        *(f32 *)(self + 0x160) = s->f[7];
        *(f32 *)(self + 0x164) = s->f[8];
        *(f32 *)(self + 0x168) = s->f[9];
        ((Av1S7B1d4e *)self)->b0 = s->b0;
        ((Av1S7B1d4e *)self)->b1 = s->b1;
        ((Av1S7B1d4e *)self)->b2 = s->b2;
        ((Av1S7B1d4e *)self)->b3 = s->b3;
        *(s32 *)(self + 0x170) = s->w2c;
    }
#else
    (void)a1; (void)a2;
#endif
    av1_s7ac_001d4e70(self);
}

/* 0x0019efc8 (484 B) */
void av1_s7ac_0019efc8(u8 *self, u8 *a1, s32 a2) {
#if defined(__mips__)
    Av1S7S19ef *s = (Av1S7S19ef *)a1;
    if (a2 != 0) {
        s->a = *(f32 *)(self + 0x564);
        s->b = *(f32 *)(self + 0x590);
        s->c = *(f32 *)(self + 0x594);
        s->p0c = NULL;
        s->d = *(s32 *)(self + 0x598);
        s->e = *(s32 *)(self + 0x5a8);
        s->b0 = *(u8 *)(self + 0x5a0);
        s->b1 = *(u8 *)(self + 0x5a1);
        s->b2 = *(u8 *)(self + 0x5a2);
        s->b3 = *(u8 *)(self + 0x5a3);
        s->b4 = *(u8 *)(self + 0x5a4);
        s->b5 = *(u8 *)(self + 0x5b0);
        if (*(void **)(self + 0x568) != NULL) {
            s->p0c = *(void **)(*(u8 **)(self + 0x568) + 0x160);
        }
    } else {
        *(f32 *)(self + 0x564) = s->a;
        *(f32 *)(self + 0x590) = s->b;
        *(f32 *)(self + 0x594) = s->c;
        *(s32 *)(self + 0x598) = s->d;
        *(s32 *)(self + 0x5a8) = s->e;
        *(u8 *)(self + 0x5a0) = *(u8 *)(a1 + 0x18) & 1U;
        *(u8 *)(self + 0x5a1) = s->b1;
        *(u8 *)(self + 0x5a2) = s->b2;
        *(u8 *)(self + 0x5a3) = s->b3;
        *(u8 *)(self + 0x5a4) = s->b4;
        *(u8 *)(self + 0x5b0) = s->b5;
        if (s->p0c != NULL) {
            *(void **)(self + 0x568) = av1_s7ac_002b8c28(s->p0c);
        }
    }
#else
    (void)a2;
#endif
    av1_s7ac_0030d438(self, a1 + av1_s7ac_0019ef80(self), a2);
    av1_s7ac_0019ef88(self);
}

/* 0x00206ae0 (76 B) */
void av1_s7ac_00206ae0(u8 *self) {
    u8 *a1;
    u8 *vt;
    av1_s7ac_001eb498(AV1_S7_RD_PTR(self, 0x9c));
    av1_s7ac_001b9cb0(AV1_S7_RD_PTR(self, 0), 0.0f);
    a1 = AV1_S7_RD_U8P(self, 0);
    vt = AV1_S7_RD_U8P(a1, 0x30);
    AV1_S7_VCALL_V0(vt, 0x94, a1 + AV1_S7_RD_S16(vt, 0x90));
}

/* 0x00207850 (76 B) */
s32 av1_s7ac_00207850(u8 *self) {
    s32 r = av1_s7ac_00207848(self);
    u8 *a1 = AV1_S7_RD_U8P(self, 8);
    u8 *vt = AV1_S7_RD_U8P(a1, 4);
    return r + AV1_S7_VCALL_I0(vt, 0xcc, a1 + AV1_S7_RD_S16(vt, 200));
}

/* 0x00182db8 (80 B) */
void av1_s7ac_00182db8(u8 *self) {
    u8 f = *(u8 *)(self + 0x808);
    av1_s7ac_001847e8(self, -1);
    av1_s7ac_00182e08(self);
    if (f != 0U) {
        av1_s7ac_00183548(self, 0, 0.0f);
    }
}

/* 0x001c2b60 (80 B) */
struct Av1S7SmallC2b {
    s32 arr[2];
};

u8 *av1_s7ac_001c2b60(u8 *self) {
    struct Av1S7SmallC2b *arr = (struct Av1S7SmallC2b *)self;
    s32 i;
    for (i = 0; i < 18; i++) {
        s32 j = 1;
        do {
            arr[i].arr[j] = 0;
            j--;
        } while (j >= 0);
    }
    AV1_S7_WR_S32(self, 0x90, 0);
    return self;
}

/* 0x00174860 (84 B) */
void av1_s7ac_00174860(u8 *self, void *a1) {
    u32 x = AV1_S7_PTR2U32(av1_s7ac_002be098(self, a1));
    u8 *p;
    self = AV1_S7_RD_U8P(self, 0xc8);
    p = AV1_S7_RD_U8P(AV1_S7_RD_U8P(self, 0xa4), 0x90);
    if (p != NULL) {
        av1_s7ac_00252e90(p, (u16)x);
        AV1_S7_WR_S16(AV1_S7_RD_U8P(AV1_S7_RD_U8P(self, 0xa4), 0x90), 10, -1);
    }
}

/* 0x00176148 (84 B) */
void av1_s7ac_00176148(u8 *self, void *a1) {
    s32 p = AV1_S7_PTR2S32(av1_s7ac_002be098(self, a1));
    if (p != 0) {
        av1_s7ac_0030b688(AV1_S7_INT2PTR(p), 3);
        p = 0;
    }
    av1_s7ac_002bdf98_i(self, a1, p);
}

/* 0x001ed808 (84 B) */
void av1_s7ac_001ed808(u8 *self) {
#if defined(__mips__)
    void **p = (void **)(self + 0x1154);
    u32 i = 0;
    do {
        void *q = *p;
        if (q != NULL) {
            av1_s7ac_0029cf08(q);
            *p = NULL;
        }
        i++;
        p++;
    } while (i < 2);
#else
    u32 i = 0;
    do {
        u32 off = 0x1154U + i * 4U;
        void *q = AV1_S7_RD_PTR(self, off);
        if (q != NULL) {
            av1_s7ac_0029cf08(q);
            AV1_S7_WR_PTR32(self, off, NULL);
        }
        i++;
    } while (i < 2);
#endif
}

/* 0x00160088 (88 B) */
void av1_s7ac_00160088(void *a0, void *a1) {
    s32 one = 1;
    u8 *p = (u8 *)av1_s7ac_002be098(a0, a1);
    u8 *q = p + 0x3e50;
    av1_s7ac_001c7128(q, 0);
    av1_s7ac_00151640(p + 0x3e90, 0x3f);
    AV1_S7_WR_S32(q, 0x23c, one);
}

/* 0x0016e9c8 (88 B) */
void av1_s7ac_0016e9c8(void *self, void *a1) {
    u8 f = (av1_s7ac_002be098(self, a1) == (void *)1) ? 1U : 0U;
    u8 *p = (u8 *)av1_s7ac_002be098(self, a1);
    AV1_S7_WR_U8(p, 0x5a0, f);
    av1_s7ac_0032ee80(p);
}

/* 0x0017cbb0 (88 B) */
void av1_s7ac_0017cbb0(u8 *self, void *a1) {
    void *r = av1_s7ac_002be098(self, a1);
    void *q = AV1_S7_RD_PTR(AV1_S7_RD_U8P(self, 0xc8), 0xbc);
    if (q != NULL) {
        if (r != NULL) {
            av1_s7ac_002db940(q);
        } else {
            av1_s7ac_002db908(q);
        }
    }
}

/* 0x001d4c60 (88 B) */
void av1_s7ac_001d4c60(u8 *self, f32 f0, f32 f1) {
    u8 *p = AV1_S7_RD_U8P(self, 0x9c);
    if (*(u8 *)(p + 0xfec) != 0U) {
        av1_s7ac_001f22e8(self);
    } else if ((*(u8 *)(self + 0x16c) & 1U) != 0U) {
        av1_s7ac_001f2348_3f(self, f0, f1, AV1_S7_RD_F32(p, 0x30c));
    } else {
        av1_s7ac_001f2348_3f(self, f0, f1, AV1_S7_RD_F32(p, 0x310));
    }
}

/* 0x0016a260 (92 B) */
void av1_s7ac_0016a260(void *self, void *a1) {
    u8 *p = (u8 *)av1_s7ac_002be098(self, a1);
    if (*(u8 *)(p + 0x5cf) != 0U) {
        av1_s7ac_002bdf98_i(self, a1, 1);
    } else {
        av1_s7ac_002bdf98_i(self, a1, 0);
    }
}

/* 0x00187d68 (92 B) */
s32 av1_s7ac_00187d68(void *a0, u8 *a1) {
    s16 x = (s16)av1_s7ac_002be8c8(AV1_S7_RD_PTR(a1, 0xa4), 0);
    (void)a0;
    switch (x) {
    case 0x3600:
    case 0x3900:
    case 0x3a00:
        return 0;
    default:
        return 1;
    }
}

/* 0x0016e098 (96 B) */
void av1_s7ac_0016e098(void *self, void *a1) {
    u8 *p = (u8 *)av1_s7ac_002be098(self, a1);
    s32 r = 0;
    if (AV1_S7_RD_S32(p, 0x32c) == 9) {
        if (av1_s7ac_001f19c0(AV1_S7_RD_PTR(p, 0x450)) == 3) {
            r = 1;
        }
    }
    av1_s7ac_002bdf98_i(self, a1, r);
}

/* 0x00209088 (96 B) */
void av1_s7ac_00209088(u8 *self) {
    f32 f12, f0, f1, f13;
    u8 *vt;
    av1_s7ac_0033f990(self);
    f12 = (f32)AV1_S7_RD_S32(self, 0x753c);
    f0 = (f32)AV1_S7_RD_S32(self, 0x76ec);
    f1 = (f32)AV1_S7_RD_S32(self, 0x7bfc);
    f13 = (f32)AV1_S7_RD_S32(self, 0x7540);
    vt = AV1_S7_RD_U8P(self, 0x1a0);
    AV1_S7_VCALL_V2FF(vt, 0x84, self + AV1_S7_RD_S16(vt, 0x80), f12 + f0 + f1, f13);
}

/* 0x0019b910 (100 B) */
struct Av1S7Small9b9 {
    void *p;
    s32 x;
};

void av1_s7ac_0019b910(u8 *self, void *a1) {
    if (a1 != NULL) {
        s32 i = 0;
        s32 one = 1;
#if defined(__mips__)
        struct Av1S7Small9b9 *it = (struct Av1S7Small9b9 *)(self + 0x590);
        do {
            if (a1 == it->p) {
                it->p = NULL;
                if (*(u8 *)(self + 0x1e0) != 0U) {
                    *(u8 *)(self + 0x5a8) = (u8)one;
                    return;
                }
                av1_s7ac_0019b9c8(self);
                return;
            }
            i++;
            it++;
        } while (i < 3);
#else
        do {
            u32 off = 0x590U + (u32)i * 8U;
            if (a1 == AV1_S7_RD_PTR(self, off)) {
                AV1_S7_WR_PTR32(self, off, NULL);
                if (*(u8 *)(self + 0x1e0) != 0U) {
                    *(u8 *)(self + 0x5a8) = (u8)one;
                    return;
                }
                av1_s7ac_0019b9c8(self);
                return;
            }
            i++;
        } while (i < 3);
#endif
    }
}

/* 0x001c6590 (108 B) */
f32 av1_s7ac_001c6590(u8 *self) {
    u8 *p = (u8 *)av1_s7ac_00151690(self + 0x40, 1);
    if (p != NULL) {
        u8 *q = AV1_S7_RD_U8P(p, 0);
        u8 *vt = AV1_S7_RD_U8P(q, 0x60);
        if (AV1_S7_VCALL_I0(vt, 0x14, q + AV1_S7_RD_S16(vt, 0x10)) == 1) {
            return AV1_S7_RD_F32(av1_s7ac_0020e9c8(p), 0x90);
        }
    }
    return 0.0f;
}

/* 0x001c6670 (108 B) */
f32 av1_s7ac_001c6670(u8 *self) {
    u8 *p = (u8 *)av1_s7ac_00151690(self + 0x40, 1);
    if (p != NULL) {
        u8 *q = AV1_S7_RD_U8P(p, 0);
        u8 *vt = AV1_S7_RD_U8P(q, 0x60);
        if (AV1_S7_VCALL_I0(vt, 0x14, q + AV1_S7_RD_S16(vt, 0x10)) == 1) {
            return AV1_S7_RD_F32(av1_s7ac_0020e9c8(p), 0x10c);
        }
    }
    return 0.0f;
}

/* 0x0016b3d0 (112 B) */
void av1_s7ac_0016b3d0(void *self, void *a1) {
    u8 *p = (u8 *)av1_s7ac_002be098(self, a1);
    if (p != NULL) {
        if (*(u8 *)(p + 0x660) != 0U) {
            av1_s7ac_002bdf98_i(self, a1, 1);
        } else {
            av1_s7ac_002bdf98_i(self, a1, 0);
        }
    } else {
        av1_s7ac_002bdf98_i(self, a1, 1);
    }
}

/* 0x0016bad0 (112 B) */
struct Av1S7VecPad16b {
    s32 a;
    s32 b[3];
};

void av1_s7ac_0016bad0(void *self, void *a1) {
    void *p = av1_s7ac_002be098(self, a1);
    u8 b = (av1_s7ac_002be098(self, a1) != NULL) ? 1U : 0U;
    struct Av1S7VecPad16b v0;
    Av1S7U128 v1, v2;
    u8 *out;
#if !defined(__mips__)
    u8 dummy = 0;
#endif
    AV1_S7_HOST_ZERO(v0);
    AV1_S7_HOST_ZERO(v1);
    AV1_S7_HOST_ZERO(v2);
#if !defined(__mips__)
    out = &dummy;
#endif
    v0.a = 0;
    av1_s7ac_0018f860(p, &v0, &v1, &v2, &out);
    *out = b;
}

/* 0x001c5f10 (112 B) */
void av1_s7ac_001c5f10(u8 *self, void *a1) {
    f32 f;
    AV1_S7_WR_F32(self, 0x40, av1_s7ac_001be1b8(AV1_S7_RD_PTR(self, 0x58), a1));
    AV1_S7_WR_F32(self, 0x3c, av1_s7ac_001be1b8(AV1_S7_RD_PTR(self, 0x58), a1));
    AV1_S7_WR_F32(self, 0x30, av1_s7ac_001be1b8(AV1_S7_RD_PTR(self, 0x58), a1));
    f = av1_s7ac_001be1b8(AV1_S7_RD_PTR(self, 0x58), a1);
    AV1_S7_WR_F32(self, 0x34, f);
    AV1_S7_WR_F32(self, 0x38, -f);
}

/* 0x001c6600 (112 B) */
Av1S7U128 av1_s7ac_001c6600(u8 *self) {
    u8 *p = (u8 *)av1_s7ac_00151690(self + 0x40, 1);
    if (p != NULL) {
        u8 *q = AV1_S7_RD_U8P(p, 0);
        u8 *vt = AV1_S7_RD_U8P(q, 0x60);
        if (AV1_S7_VCALL_I0(vt, 0x14, q + AV1_S7_RD_S16(vt, 0x10)) == 1) {
            return AV1_S7_RD_U128(av1_s7ac_0020e9c8(p), 0x80);
        }
    }
    return av1_s7ac_g_700023c0;
}

/* 0x001e15c8 (116 B) */
void *av1_s7ac_001e15c8(u8 *self) {
    u8 *a1 = (u8 *)AV1_S7_RD_PTR32(self, 8);
    if ((u8 *)AV1_S7_RD_PTR32(self, 0xc) != a1) {
        u8 *vt = AV1_S7_RD_U8P(a1, 4);
        u8 *b;
        u8 *vt2;
        AV1_S7_VCALL_V0(vt, 0x3c, a1 + AV1_S7_RD_S16(vt, 0x38));
        b = (u8 *)AV1_S7_RD_PTR32(self, 0xc);
        vt2 = AV1_S7_RD_U8P(b, 4);
        AV1_S7_VCALL_V0(vt2, 0x34, b + AV1_S7_RD_S16(vt2, 0x30));
        AV1_S7_WR_PTR32(self, 8, AV1_S7_RD_PTR32(self, 0xc));
    }
    AV1_S7_WR_PTR32(AV1_S7_RD_U8P(self, 0), 0x28, AV1_S7_RD_PTR(self, 0x380));
    return AV1_S7_RD_PTR32(self, 8);
}

/* 0x0019fc88 (120 B) */
void av1_s7ac_0019fc88(u8 *self) {
    switch (AV1_S7_RD_S32(self, 0x4a8)) {
    case 1:
        av1_s7ac_001a04d0(self);
        break;
    case 2:
        av1_s7ac_001a07f8(self);
        break;
    case 11:
        av1_s7ac_001a0ed0(self);
        break;
    }
}

/* 0x0019fc08 (124 B) */
void av1_s7ac_0019fc08(u8 *self) {
    AV1_S7_WR_U8(self, 0x4ac, 0);
    switch (AV1_S7_RD_S32(self, 0x4a8)) {
    case 1:
        av1_s7ac_001a07a8(self);
        break;
    case 10:
        av1_s7ac_001a0e98(self);
        break;
    case 11:
        av1_s7ac_001a0f78(self);
        break;
    }
}

/* 0x00201f40 (152 B) */
void *av1_s7ac_00201f40(u8 *self) {
    if ((u8 *)AV1_S7_RD_PTR32(self, 0x5c) != self + 0x3a0) {
        if (*(u8 *)(self + 0x584) == 0U || *(u8 *)(self + 0x587) != 0U) {
            AV1_S7_WR_PTR32(self, 0x60, self + 0x200);
        } else {
            AV1_S7_WR_PTR32(self, 0x60, self + 0x70);
        }
    }
    if ((u8 *)AV1_S7_RD_PTR32(self, 0x60) != (u8 *)AV1_S7_RD_PTR32(self, 0x5c)) {
        u8 *a1 = (u8 *)AV1_S7_RD_PTR32(self, 0x5c);
        u8 *vt = AV1_S7_RD_U8P(a1, 4);
        u8 *b;
        u8 *vt2;
        AV1_S7_VCALL_V0(vt, 0x3c, a1 + AV1_S7_RD_S16(vt, 0x38));
        b = (u8 *)AV1_S7_RD_PTR32(self, 0x60);
        vt2 = AV1_S7_RD_U8P(b, 4);
        AV1_S7_VCALL_V0(vt2, 0x34, b + AV1_S7_RD_S16(vt2, 0x30));
        AV1_S7_WR_PTR32(self, 0x5c, AV1_S7_RD_PTR32(self, 0x60));
    }
    return AV1_S7_RD_PTR32(self, 0x5c);
}

/* 0x002034c0 (156 B) */
void av1_s7ac_002034c0(u8 *self, s32 idx) {
    u8 *a1 = (u8 *)AV1_S7_RD_PTR32(self, 0x5c);
    u8 *vt = AV1_S7_RD_U8P(a1, 4);
    u8 *b;
    u8 *vt2;
    AV1_S7_VCALL_V0(vt, 0x3c, a1 + AV1_S7_RD_S16(vt, 0x38));
    switch (idx) {
    case 0:
        AV1_S7_WR_PTR32(self, 0x60, self + 0x70);
        AV1_S7_WR_PTR32(self, 0x5c, self + 0x70);
        break;
    case 1:
        AV1_S7_WR_PTR32(self, 0x60, self + 0x200);
        AV1_S7_WR_PTR32(self, 0x5c, self + 0x200);
        break;
    case 2:
        AV1_S7_WR_PTR32(self, 0x60, self + 0x3a0);
        AV1_S7_WR_PTR32(self, 0x5c, self + 0x3a0);
        break;
    }
    b = (u8 *)AV1_S7_RD_PTR32(self, 0x5c);
    vt2 = AV1_S7_RD_U8P(b, 4);
    AV1_S7_VCALL_V0(vt2, 0x34, b + AV1_S7_RD_S16(vt2, 0x30));
}

/* 0x002060c0 (156 B) */
void av1_s7ac_002060c0(u8 *self, const Av1S7U128 *a1) {
    if (AV1_S7_RD_PTR(AV1_S7_RD_U8P(self, 0), 0x290) == NULL) {
        u8 *p = (u8 *)av1_s7ac_0021f688(av1_s7ac_002059f0, 0, 0x1b000020, 1, 0x1000, 0x40, 0);
        u8 *a0;
        AV1_S7_WR_PTR32(AV1_S7_RD_U8P(self, 0), 0x290, p);
        a0 = AV1_S7_RD_U8P(p, 0);
        AV1_S7_WR_PTR32(a0, 4, AV1_S7_RD_PTR(self, 0));
        AV1_S7_WR_PTR32(a0, 0, AV1_S7_RD_PTR(AV1_S7_RD_U8P(self, 0), 0xa4));
        AV1_S7_WR_U8(a0, 8, 1U);
        AV1_S7_WR_U128(a0, 0x10, *a1);
        AV1_S7_WR_U8(self, 0x1c7, 1U);
        AV1_S7_WR_U128(self, 0x180, *a1);
    }
}
