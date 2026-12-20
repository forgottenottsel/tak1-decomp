#include "ps2_types.h"

/* Tak 1 (SLUS-20519) Sprint 7.2 Engine & Physics (-O2 -G0 -fno-common). */

#if defined(__mips__)
#define AV1_RD_PTR(b, o)      (*(void *const *)((const u8 *)(b) + (o)))
#define AV1_RD_PTR32(b, o)    (*(u8 *const *)((const u8 *)(b) + (o)))
#define AV1_RD_CPTR(b, o)     (*(const u8 *const *)((const u8 *)(b) + (o)))
#define AV1_RD_S16(b, o)      (*(const s16 *)((const u8 *)(b) + (o)))
#define AV1_RD_U16(b, o)      (*(const u16 *)((const u8 *)(b) + (o)))
#define AV1_RD_S32(b, o)      (*(const s32 *)((const u8 *)(b) + (o)))
#define AV1_RD_U32(b, o)      (*(const u32 *)((const u8 *)(b) + (o)))
#define AV1_RD_U64(b, o)      (*(const u64 *)((const u8 *)(b) + (o)))
#define AV1_RD_F32(b, o)      (*(const f32 *)((const u8 *)(b) + (o)))
#define AV1_RD_U8(b, o)       (*(const u8 *)((const u8 *)(b) + (o)))
#define AV1_RD_S8(b, o)       (*(const s8 *)((const u8 *)(b) + (o)))
#define AV1_WR_S16(b, o, v)   (*(s16 *)((u8 *)(b) + (o)) = (v))
#define AV1_WR_U16(b, o, v)   (*(u16 *)((u8 *)(b) + (o)) = (v))
#define AV1_WR_S32(b, o, v)   (*(s32 *)((u8 *)(b) + (o)) = (v))
#define AV1_WR_U32(b, o, v)   (*(u32 *)((u8 *)(b) + (o)) = (v))
#define AV1_WR_U64(b, o, v)   (*(u64 *)((u8 *)(b) + (o)) = (v))
#define AV1_WR_F32(b, o, v)   (*(f32 *)((u8 *)(b) + (o)) = (v))
#define AV1_WR_U8(b, o, v)    (*(u8 *)((u8 *)(b) + (o)) = (v))
#define AV1_WR_S8(b, o, v)    (*(s8 *)((u8 *)(b) + (o)) = (v))
#define AV1_WR_PTR(b, o, v)   (*(const void **)((u8 *)(b) + (o)) = (v))
#define AV1_WR_PTR32(b, o, v) (*(const void **)((u8 *)(b) + (o)) = (v))
#define AV1_VCALL_V1(vt, o, obj, a1)   ((*(void (*const *)(void *, s32))((const u8 *)(vt) + (o)))((obj), (a1)))
#define AV1_VCALL_R0(vt, o, obj)       ((*(s32 (*const *)(void *))((const u8 *)(vt) + (o)))((obj)))
#define AV1_VCALL_R1(vt, o, obj, a1)   ((*(s32 (*const *)(void *, s32))((const u8 *)(vt) + (o)))((obj), (a1)))
#define AV1_SPR_U8P           ((u8 *)0x70000000)
#if !defined(__mips__)
#define AV1_HOST_GUARD(cond)  if (cond) { return 0; }
#define AV1_LOOP_GUARD(steps) && ((steps) < 4096U)
#endif

#if defined(__mips__)
typedef struct {
    u8 pad0[0x10];
    u32 f10;
    u32 f14;
    u32 f18;
    u32 f1c;
    u32 f20;
    u32 f24;
    u8 pad28[0x2080 - 0x28];
    u32 f2080;
    u32 f2084;
    u32 f2088;
} Av1S72PhSpr;
#define AV1_SPR_V ((volatile Av1S72PhSpr *)0x70000000)
#define AV1_HOST_GUARD(cond)
#define AV1_LOOP_GUARD(steps)
#endif
#else
#include <stdint.h>
#include <string.h>
extern void av1_s72ph_ptr32_write(void *base, s32 off, const void *val);
extern void *av1_s72ph_ptr32_read(const void *base, s32 off);
extern void *av1_s72ph_ptr_read(const void *base, s32 off);
extern u8 av1_s72ph_host_spr[16384];
static inline s16 av1_s72ph_rd_s16(const void *b, s32 o) { s16 v = 0; if (b == NULL) { return 0; } memcpy(&v, (const u8 *)b + (s64)o, sizeof(v)); return v; }
static inline u16 av1_s72ph_rd_u16(const void *b, s32 o) { u16 v = 0; if (b == NULL) { return 0; } memcpy(&v, (const u8 *)b + (s64)o, sizeof(v)); return v; }
static inline s32 av1_s72ph_rd_s32(const void *b, s32 o) { s32 v = 0; if (b == NULL) { return 0; } memcpy(&v, (const u8 *)b + (s64)o, sizeof(v)); return v; }
static inline u32 av1_s72ph_rd_u32(const void *b, s32 o) { u32 v = 0; if (b == NULL) { return 0; } memcpy(&v, (const u8 *)b + (s64)o, sizeof(v)); return v; }
static inline f32 av1_s72ph_rd_f32(const void *b, s32 o) { f32 v = 0.0f; if (b == NULL) { return 0.0f; } memcpy(&v, (const u8 *)b + (s64)o, sizeof(v)); return v; }
static inline u8  av1_s72ph_rd_u8(const void *b, s32 o)  { if (b == NULL) { return 0U; } return *((const u8 *)b + (s64)o); }
static inline void av1_s72ph_wr_s32(void *b, s32 o, s32 v) { if (b == NULL) { return; } memcpy((u8 *)b + (s64)o, &v, sizeof(v)); }
static inline void av1_s72ph_wr_u32(void *b, s32 o, u32 v) { if (b == NULL) { return; } memcpy((u8 *)b + (s64)o, &v, sizeof(v)); }
static inline void av1_s72ph_wr_f32(void *b, s32 o, f32 v) { if (b == NULL) { return; } memcpy((u8 *)b + (s64)o, &v, sizeof(v)); }
static inline void av1_s72ph_wr_u8(void *b, s32 o, u8 v)   { if (b == NULL) { return; } *((u8 *)b + (s64)o) = v; }
typedef void (*Av1S72PhVFnV1)(void *, s32);
typedef s32  (*Av1S72PhVFnR0)(void *);
static inline void av1_s72ph_vcall_v1(const void *vt, s32 o, void *obj, s32 a1) {
    Av1S72PhVFnV1 fn = NULL;
    if (vt == NULL) { return; }
    memcpy(&fn, (const u8 *)vt + (s64)o, sizeof(fn));
    if (fn != NULL) { fn(obj, a1); }
}
static inline s32 av1_s72ph_vcall_r0(const void *vt, s32 o, void *obj) {
    Av1S72PhVFnR0 fn = NULL;
    if (vt == NULL) { return 0; }
    memcpy(&fn, (const u8 *)vt + (s64)o, sizeof(fn));
    return (fn != NULL) ? fn(obj) : 0;
}
#define AV1_RD_PTR(b, o)      av1_s72ph_ptr_read((b), (o))
#define AV1_RD_PTR32(b, o)    ((u8 *)av1_s72ph_ptr32_read((b), (o)))
#define AV1_RD_CPTR(b, o)     ((const u8 *)av1_s72ph_ptr_read((b), (o)))
#define AV1_RD_S16(b, o)      av1_s72ph_rd_s16((b), (o))
#define AV1_RD_U16(b, o)      av1_s72ph_rd_u16((b), (o))
#define AV1_RD_S32(b, o)      av1_s72ph_rd_s32((b), (o))
#define AV1_RD_U32(b, o)      av1_s72ph_rd_u32((b), (o))
#define AV1_RD_U64(b, o)      av1_s72ph_rd_u64((b), (o))
#define AV1_RD_F32(b, o)      av1_s72ph_rd_f32((b), (o))
#define AV1_RD_U8(b, o)       av1_s72ph_rd_u8((b), (o))
#define AV1_RD_S8(b, o)       av1_s72ph_rd_s8((b), (o))
#define AV1_WR_U16(b, o, v)   av1_s72ph_wr_u16((b), (o), (v))
#define AV1_WR_S32(b, o, v)   av1_s72ph_wr_s32((b), (o), (v))
#define AV1_WR_U32(b, o, v)   av1_s72ph_wr_u32((b), (o), (v))
#define AV1_WR_U64(b, o, v)   av1_s72ph_wr_u64((b), (o), (v))
#define AV1_WR_F32(b, o, v)   av1_s72ph_wr_f32((b), (o), (v))
#define AV1_WR_U8(b, o, v)    av1_s72ph_wr_u8((b), (o), (v))
#define AV1_WR_PTR(b, o, v)   av1_s72ph_ptr32_write((b), (o), (v))
#define AV1_WR_PTR32(b, o, v) av1_s72ph_ptr32_write((b), (o), (v))
#define AV1_VCALL_V1(vt, o, obj, a1)   av1_s72ph_vcall_v1((vt), (o), (obj), (a1))
#define AV1_VCALL_R0(vt, o, obj)       av1_s72ph_vcall_r0((vt), (o), (obj))
#define AV1_VCALL_R1(vt, o, obj, a1)   av1_s72ph_vcall_r1((vt), (o), (obj), (a1))
#define AV1_SPR_U8P           (av1_s72ph_host_spr)
#define AV1_HOST_GUARD(cond)  if (cond) { return 0; }
#define AV1_LOOP_GUARD(steps) && ((steps) < 4096U)
#endif

extern u8 av1_s72ph_g_003e5700[];
extern u8 av1_s72ph_g_00437330[];
extern u8 av1_s72ph_g_004374b0[];
extern u8 av1_s72ph_g_00437580[];
extern u8 av1_s72ph_g_00441118[];
extern u8 av1_s72ph_g_004442a8[];
extern const u8 av1_s72ph_ro_0040d3c0[];
extern const u8 av1_s72ph_ro_0040d5a8[];
extern const u8 av1_s72ph_ro_0040e788[];
extern const u8 av1_s72ph_ro_0040e9c8[];
extern const u8 av1_s72ph_ro_0040ea10[];
extern const u8 av1_s72ph_ro_0040ea58[];
extern const u8 av1_s72ph_ro_00428578[];
extern const u8 av1_s72ph_ro_00428580[];
extern const u8 av1_s72ph_ro_00428588[];
extern const u8 av1_s72ph_ro_00428628[];
extern const u8 av1_s72ph_ro_004288c8[];

extern f64   av1_s72ph_c_00212798_pf(f32);
extern f32   av1_s72ph_c_00214640_fp(void *);
extern void *av1_s72ph_c_0021d158_pi(s32);
extern void *av1_s72ph_c_0021d208_ret(s32);
extern void av1_s72ph_c_0021d2b8_vp(void *);
extern void av1_s72ph_c_0021d348_vp(void *);
extern void av1_s72ph_c_0021f1c8_vpp(void *, void *);
extern void av1_s72ph_c_00223568_vi(s32);
extern void av1_s72ph_c_00223af8_vp(void *);
extern void *av1_s72ph_c_0022aa80_pp(void *, const void *);
extern void av1_s72ph_c_0022adc8_vpp(void *, const void *);
extern s32  av1_s72ph_c_0022d6c0_ip(void *);
extern void av1_s72ph_c_0022d870_viipp(void *, s32, void *, s32);
extern void *av1_s72ph_c_0022de00_vipppp(void *, s32, void *, void *, void *, void *);
extern s32  av1_s72ph_c_0022f2b0_ipp(void *, const void *);
extern void av1_s72ph_c_002308a8_vp(void *);
extern void av1_s72ph_c_00241290_vp(void *);
extern void *av1_s72ph_c_00245ee8_vpppp(void *, void *, void *, void *);
extern void av1_s72ph_c_00246508_vppp(void *, void *, void *);
extern void av1_s72ph_c_00248c90_vp(void *);
extern void *av1_s72ph_c_0024b518_vppppp(void *, void *, void *, void *, void *);
extern void av1_s72ph_c_0024be98_vpi(void *, s32);
extern void *av1_s72ph_c_0024c1a0_vp(void *);
extern s32  av1_s72ph_c_0024d570_i0(void);
extern void av1_s72ph_c_0024d998_vii(s32, s32);
extern void av1_s72ph_c_0024f668_vpppp(void *, void *, void *, void *);
extern f32  av1_s72ph_c_00250598_f0(void);
extern void av1_s72ph_c_00252c30_vpi(void *, s32);
extern void av1_s72ph_c_0025adc0_vip(s32, void *);
extern void *av1_s72ph_c_0025b0d0_pppp(void *, void *, void *);
extern void *av1_s72ph_c_0028d5c0_pippp(s32, const void *, void *, void *);
extern void av1_s72ph_c_002c3920_vpiiii(void *, s32, s32, s32, s32);
extern void av1_s72ph_c_0038131c_vpp(void *, const void *);
extern s32  av1_s72ph_c_00381438_ip(const void *);
extern void av1_s72ph_c_00381908_vppi(void *, const void *, s32);
extern s32  av1_s72ph_c_003821d0_vppp(void *, const void *, ...);
extern void *av1_s72ph_c_00383178_pp(const void *);
extern void av1_s72ph_c_003949b0_v0(void);

extern void av1_s72ph_0022d480(void *self, const char *s);
extern void av1_s72ph_002468a8(void *self, s32 a1);

/* 0x00215e98 (36B) */
void av1_s72ph_00215e98(void *a0, void *a1, void *a2, void *a3) {
    if (a0 != NULL) {
        AV1_WR_PTR32(a0, 0x0, a1);
        AV1_WR_PTR32(a0, 0x4, av1_s72ph_ro_0040d3c0);
        AV1_WR_PTR32(a0, 0x8, a2);
        AV1_WR_PTR32(a0, 0xc, a3);
    }
}

/* 0x00216a58 (36B) */
void av1_s72ph_00216a58(void *a0, void *a1, void *a2, void *a3) {
    if (a0 != NULL) {
        AV1_WR_PTR32(a0, 0x0, a1);
        AV1_WR_PTR32(a0, 0x4, av1_s72ph_ro_0040d5a8);
        AV1_WR_PTR32(a0, 0x8, a3);
        AV1_WR_PTR32(a0, 0xc, a2);
    }
}

/* 0x002231c8 (16B) */
u32 av1_s72ph_002231c8(void) {
#if defined(__mips__)
    return AV1_SPR_V->f10 == 0U;
#else
    return (AV1_RD_U32(AV1_SPR_U8P, 0x10) == 0U) ? 1U : 0U;
#endif
}

/* 0x00224310 (68B) */
void av1_s72ph_00224310(void *self, void *a1) {
    const u8 *vt;
    s16 d;
    AV1_WR_PTR32(self, 0x10, a1);
    vt = AV1_RD_CPTR(self, 0xc);
    d = AV1_RD_S16(vt, 0x30);
    AV1_VCALL_V1(vt, 0x34, (u8 *)self + d, 0);
    av1_s72ph_c_00223af8_vp((u8 *)self + 0xd0);
}

/* 0x00227370 (80B) */
void av1_s72ph_00227370(void *self, f32 x, f32 y, f32 z) {
    if (AV1_RD_U8(self, 0xe4) != 0U) {
        if (AV1_RD_F32(self, 0xd4) <= y) {
            AV1_WR_F32(self, 0xd4, y);
        }
        if (AV1_RD_F32(self, 0xdc) <= x) {
            AV1_WR_F32(self, 0xdc, x);
        }
        if (AV1_RD_F32(self, 0xd8) <= z) {
            AV1_WR_F32(self, 0xd8, z);
        }
    }
}

/* 0x0022aae0 (52B) */
s32 av1_s72ph_0022aae0(void *self, const void *key) {
    void *found = av1_s72ph_c_0022aa80_pp(self, key);
    if (found == NULL) {
        return 0;
    }
    AV1_WR_PTR32(self, 0x10, found);
    return 1;
}

/* 0x0022af58 (68B) */
void av1_s72ph_0022af58(void *self, const void *key) {
    void *found = av1_s72ph_c_0022aa80_pp(self, key);
    const void *arg = (found != NULL) ? AV1_RD_PTR32(found, 0x24) : key;
    av1_s72ph_c_0022adc8_vpp(self, arg);
}

/* 0x0022ce28 (68B) */
s32 av1_s72ph_0022ce28(s8 ch, const char *s) {
    const char *p = s;
#if !defined(__mips__)
    if (p == NULL) { return 0; }
#endif
    while (*p != '\0') {
        if ((s8)*p == ch) {
            return 1;
        }
        p++;
    }
    return 0;
}

/* 0x0022d220 (104B) */
void *av1_s72ph_0022d220(void *self, u32 f0, const void *name, s32 f38, s32 f3c) {
    AV1_WR_U32(self, 0x0, f0);
    AV1_WR_PTR32(self, 0x4, av1_s72ph_ro_0040ea10);
    av1_s72ph_c_00381908_vppi((u8 *)self + 8, name, 0x2f);
    AV1_WR_S32(self, 0x38, f38);
    AV1_WR_S32(self, 0x3c, f3c);
    AV1_WR_U8(self, 0x37, 0U);
    return self;
}

/* 0x0022d288 (100B) */
void av1_s72ph_0022d288(void *self) {
    if (AV1_RD_S32(self, 0x38) >= 0) {
        const u8 *vt = AV1_RD_CPTR(self, 4);
        av1_s72ph_c_002c3920_vpiiii(
            av1_s72ph_g_004442a8,
            AV1_RD_S32(self, 0x38),
            AV1_VCALL_R0(vt, 0x3c, (u8 *)self + AV1_RD_S16(vt, 0x38)),
            0,
            AV1_RD_S32(self, 0x3c));
    }
}

/* 0x0022d2f0 (136B) */
void *av1_s72ph_0022d2f0(void *self, u32 f0, const void *name, s32 f40, const char *s,
                         s32 f50, s32 f54, s32 f38, s32 f3c) {
    av1_s72ph_0022d220(self, f0, name, f38, f3c);
    AV1_WR_S32(self, 0x40, f40);
    AV1_WR_PTR32(self, 0x4, av1_s72ph_ro_0040e9c8);
    av1_s72ph_0022d480(self, s);
    AV1_WR_S32(self, 0x50, f50);
    AV1_WR_S32(self, 0x54, f54);
    AV1_WR_U8(self, 0x48, 0U);
    return self;
}

/* 0x0022d378 (156B) */
void *av1_s72ph_0022d378(void *self, u32 f0, const void *name, s32 f40, const char *s,
                         s32 f50, s32 f54, s32 f4c, s32 f38, s32 f3c) {
    av1_s72ph_0022d220(self, f0, name, f38, f3c);
    AV1_WR_S32(self, 0x40, f40);
    AV1_WR_PTR32(self, 0x4, av1_s72ph_ro_0040e9c8);
    av1_s72ph_0022d480(self, s);
    AV1_WR_S32(self, 0x4c, f4c);
    AV1_WR_U8(self, 0x48, 1U);
    AV1_WR_S32(self, 0x50, f50);
    AV1_WR_S32(self, 0x54, f54);
    return self;
}

/* 0x0022d418 (100B) */
void av1_s72ph_0022d418(void *self, u32 flags) {
    void *p;
    AV1_WR_PTR32(self, 0x4, av1_s72ph_ro_0040e9c8);
    p = AV1_RD_PTR32(self, 0x44);
    if (p != NULL) {
        av1_s72ph_c_0021d348_vp(p);
    }
    AV1_WR_PTR32(self, 0x4, av1_s72ph_ro_0040ea58);
    if ((flags & 1U) != 0U) {
        av1_s72ph_c_0021d2b8_vp(self);
    }
}

/* ---- Wave 2A ---- */

#if defined(__mips__)
typedef f32 (*Av1S72PhFnF1)(f32);
typedef f32 (*Av1S72PhFnF2)(void *, f32);
#define AV1_CALL_F50_2(fn, a0, f) ((*(Av1S72PhFnF2)(fn))((a0), (f)))
#define AV1_CALL_F50_1(fn, f)     ((*(Av1S72PhFnF1)(fn))((f)))
#define AV1_CALL_CB3(fn, a, b, c) ((*(void (*)(s32, s32, s32))(fn))((a), (b), (c)))
#else
static inline f32 av1_s72ph_call_f50_2(void *p, void *a0, f32 f) {
    f32 (*fn)(void *, f32) = NULL;
    if (p == NULL) { return 0.0f; }
    memcpy(&fn, &p, sizeof(fn));
    return fn(a0, f);
}
static inline f32 av1_s72ph_call_f50_1(void *p, f32 f) {
    f32 (*fn)(f32) = NULL;
    if (p == NULL) { return 0.0f; }
    memcpy(&fn, &p, sizeof(fn));
    return fn(f);
}
static inline void av1_s72ph_call_cb3(void *p, s32 a, s32 b, s32 c) {
    void (*fn)(s32, s32, s32) = NULL;
    if (p != NULL) {
        memcpy(&fn, &p, sizeof(fn));
        fn(a, b, c);
    }
}
#define AV1_CALL_F50_2(fn, a0, f) av1_s72ph_call_f50_2((fn), (a0), (f))
#define AV1_CALL_F50_1(fn, f)     av1_s72ph_call_f50_1((fn), (f))
#define AV1_CALL_CB3(fn, a, b, c) av1_s72ph_call_cb3((fn), (a), (b), (c))
#endif

/* 0x0022d510 (148B) */
s32 av1_s72ph_0022d510(void *self, const char *s) {
    if ((AV1_RD_U32(self, 0) & 1U) != 0U) {
        return 0;
    }
    if (AV1_RD_U8(self, 0x48) != 0U) {
        f32 x = av1_s72ph_c_00214640_fp(av1_s72ph_c_00383178_pp(s));
        f32 v = AV1_CALL_F50_2(AV1_RD_PTR(self, 0x50), AV1_RD_PTR32(self, 0x4c), x);
        AV1_WR_F32(AV1_RD_PTR32(self, 0x40), 0, v);
    } else {
        f32 x = av1_s72ph_c_00214640_fp(av1_s72ph_c_00383178_pp(s));
        f32 v = AV1_CALL_F50_1(AV1_RD_PTR(self, 0x50), x);
        AV1_WR_F32(AV1_RD_PTR32(self, 0x40), 0, v);
    }
    return 1;
}

/* 0x0022d978 (68B) */
s32 av1_s72ph_0022d978(void *self) {
    s32 v;
    if ((AV1_RD_U32(self, 0) & 1U) != 0U) {
        return 0;
    }
    v = av1_s72ph_c_0022d6c0_ip(self);
    AV1_WR_S32(AV1_RD_PTR32(self, 0x44), 0, v);
    return 1;
}

/* 0x0022da68 (68B) */
s32 av1_s72ph_0022da68(void *self) {
    s32 v;
    if ((AV1_RD_U32(self, 0) & 1U) != 0U) {
        return 0;
    }
    v = av1_s72ph_c_0022d6c0_ip(self);
    AV1_WR_S32(AV1_RD_PTR32(self, 0x44), 0, v);
    return 1;
}

/* 0x0022dd50 (80B) */
s32 av1_s72ph_0022dd50(void *self, const char *s) {
    if ((AV1_RD_U32(self, 0) & 1U) != 0U) {
        return 0;
    }
    av1_s72ph_c_00381908_vppi(AV1_RD_PTR32(self, 0x40), s, AV1_RD_S32(self, 0x44));
    AV1_WR_U8(AV1_RD_PTR32(self, 0x40), AV1_RD_S32(self, 0x44) - 1, 0U);
    return 1;
}

/* 0x0022def8 (100B) */
void *av1_s72ph_0022def8(void *self, void *buf) {
    if (((AV1_RD_S32(self, 0) >> 1) & 1) != 0) {
        return NULL;
    }
    av1_s72ph_c_0038131c_vpp(buf,
        (AV1_RD_U8(AV1_RD_PTR32(self, 0x40), 0) != 0U) ? av1_s72ph_ro_00428580 : av1_s72ph_ro_00428588);
    return buf;
}

/* 0x002324b8 (68B) */
void av1_s72ph_002324b8(void *self) {
    if ((AV1_RD_U32(self, 0x38) & 1U) == 0U) {
        av1_s72ph_c_002308a8_vp(self);
    }
    av1_s72ph_c_0024be98_vpi((u8 *)self + 0x40, 1);
}

/* 0x00245cc0 (68B) */
void av1_s72ph_00245cc0(void *self) {
    if ((AV1_RD_U32(self, 0x38) & 1U) == 0U) {
        av1_s72ph_c_00241290_vp(self);
    }
    av1_s72ph_c_0024be98_vpi((u8 *)self + 0x40, 1);
}

/* 0x00245e58 (144B) */
void av1_s72ph_00245e58(void *self, void *a1, void *a2) {
    s32 i;
    for (i = 0; i < AV1_RD_S32(self, 0x104); i++) {
        u8 *cur = (u8 *)self + 8 + i * 8;
        if ((AV1_RD_U32(AV1_RD_PTR32(self, 0), 0) & AV1_RD_U32(cur, -4)) != 0U) {
            av1_s72ph_c_00246508_vppp(AV1_RD_PTR32(cur, 0), a1, a2);
        }
    }
}

/* 0x00246880 (36B) */
void av1_s72ph_00246880(void *self) {
    if (AV1_RD_S32(self, 0) == 2) {
        AV1_WR_PTR32(self, 0x20, (u8 *)self + 0x28);
        AV1_WR_PTR32(self, 0x24, (u8 *)self + 0x4c);
    }
}

/* 0x0024b600 (124B) */
void av1_s72ph_0024b600(void *self, u32 flags) {
    s32 i;
    for (i = 0; i < AV1_RD_S32(self, 0x484); i++) {
        av1_s72ph_c_00248c90_vp((u8 *)self + 4 + i * 0x24);
    }
    if ((flags & 1U) != 0U) {
        av1_s72ph_c_0021d2b8_vp(self);
    }
}

/* 0x0024d7e0 (56B) */
void av1_s72ph_0024d7e0(s32 row, s32 col) {
    u8 *ent = av1_s72ph_g_00437330 + row * 0x54 + col * 0xc;
    if (AV1_RD_U8(ent, 8) == 0U) {
        AV1_WR_U32(ent, 4, 1U);
    }
}

/* 0x0024dea8 (68B) */
s32 av1_s72ph_0024dea8(void) {
    u8 *g = av1_s72ph_g_003e5700;
    s32 changed = 0;
    if (AV1_RD_S32(g, 0x78) != AV1_RD_S32(g, 0x7c) ||
        AV1_RD_S32(g, 0x90) != AV1_RD_S32(g, 4) ||
        AV1_RD_S32(g, 0x8c) != AV1_RD_S32(g, 0)) {
        changed = 1;
    }
    return changed;
}

/* 0x0024e188 (80B) */
void av1_s72ph_0024e188(void) {
    av1_s72ph_c_00223568_vi((s32)AV1_RD_U8(av1_s72ph_g_00441118, 0));
    if (av1_s72ph_0024dea8() != 0) {
        AV1_WR_U32(av1_s72ph_g_003e5700, 0x58, 0U);
    } else {
#if defined(__mips__)
        AV1_WR_U32(av1_s72ph_g_003e5700, 0x58, AV1_SPR_V->f2080 & 1U);
#else
        AV1_WR_U32(av1_s72ph_g_003e5700, 0x58, AV1_RD_U32(AV1_SPR_U8P, 0x2080) & 1U);
#endif
    }
}

#if defined(__mips__)
typedef struct {
    void *f0;
    void *f4;
    u8 pad8[0x48];
    void *f50[2];
    s32 f58;
    u8 pad5c[0x1c];
    void *f78[2];
} Av1S72PhG3e5700;
#endif

/* 0x00250290 (120B) */
void av1_s72ph_00250290(void) {
#if defined(__mips__)
    if (av1_s72ph_0024dea8() != 0) {
        Av1S72PhG3e5700 *g = (Av1S72PhG3e5700 *)av1_s72ph_g_003e5700;
        av1_s72ph_c_0024f668_vpppp(g->f50[1], g->f0, g->f4, g->f78[1]);
    } else {
        Av1S72PhG3e5700 *g = (Av1S72PhG3e5700 *)av1_s72ph_g_003e5700;
        s32 idx = g->f58;
        av1_s72ph_c_0024f668_vpppp(g->f50[idx], g->f0, g->f4, g->f78[idx]);
    }
#else
    u8 *g = av1_s72ph_g_003e5700;
    s32 idx = (av1_s72ph_0024dea8() != 0) ? 1 : AV1_RD_S32(g, 0x58);
    av1_s72ph_c_0024f668_vpppp(
        AV1_RD_PTR32(g, 0x50 + idx * 4),
        AV1_RD_PTR32(g, 0x0),
        AV1_RD_PTR32(g, 0x4),
        AV1_RD_PTR32(g, 0x78 + idx * 4));
#endif
    av1_s72ph_c_003949b0_v0();
}

/* 0x00252a00 (156B) */
void av1_s72ph_00252a00(void *self, f32 x, f32 y, f32 w, f32 h) {
    u8 *g = av1_s72ph_g_003e5700;
    f32 aspect;
    AV1_WR_F32(self, 0x74, x);
    AV1_WR_F32(self, 0x78, y);
    AV1_WR_F32(self, 0x7c, w);
    AV1_WR_F32(self, 0x80, h);
    AV1_WR_S32(self, 0x88, (s32)((f32)AV1_RD_S32(g, 0) * w));
    AV1_WR_S32(self, 0x8c, (s32)((f32)AV1_RD_S32(g, 4) * h));
    aspect = av1_s72ph_c_00250598_f0();
    AV1_WR_U8(self, 0x70, 1U);
    AV1_WR_U8(self, 0x84, 1U);
    AV1_WR_U8(self, 0x90, 1U);
    AV1_WR_F32(self, 0xc, aspect * (w / h));
}

/* 0x00252f70 (96B) */
void av1_s72ph_00252f70(void *self) {
    u8 *p = AV1_RD_PTR32(self, 0x10);
    if (p != NULL && AV1_RD_U32(p, 8) != (u32)AV1_RD_U16(self, 0xc)) {
        av1_s72ph_c_0025adc0_vip((s32)AV1_RD_U16(p, 0x10), p + (AV1_RD_U16(self, 0xc) * 0x48 + 0x18));
        AV1_WR_U32(AV1_RD_PTR32(self, 0x10), 8, AV1_RD_U16(self, 0xc));
    }
}

/* 0x0022d810 (96B) */
s32 av1_s72ph_0022d810(void *self, s8 ch, s32 allow_hex, s32 *out_val) {
    s32 d;
    (void)self;
    d = ch - 48;
    if ((u8)d < 10U) {
        *out_val = d;
        return 1;
    }
    if (allow_hex != 0) {
        if ((u32)(ch - 97) < 6U) {
            *out_val = ch - 87;
            return 1;
        }
        if ((u32)(ch - 65) < 6U) {
            *out_val = ch - 55;
            return 1;
        }
    }
    return 0;
}

/* 0x0022d9c0 (80B) */
void *av1_s72ph_0022d9c0(void *self, void *buf, s32 a2) {
    if (((AV1_RD_S32(self, 0) >> 1) & 1) != 0) {
        return NULL;
    }
    av1_s72ph_c_0022d870_viipp(self, AV1_RD_S32(AV1_RD_PTR32(self, 0x44), 0), buf, a2);
    return buf;
}

/* 0x0022dab0 (80B) */
void *av1_s72ph_0022dab0(void *self, void *buf, s32 a2) {
    if (((AV1_RD_S32(self, 0) >> 1) & 1) != 0) {
        return NULL;
    }
    av1_s72ph_c_0022d870_viipp(self, AV1_RD_S32(AV1_RD_PTR32(self, 0x44), 0), buf, a2);
    return buf;
}

/* 0x0022db80 (80B) */
void *av1_s72ph_0022db80(void *self, void *buf, s32 a2) {
    if (((AV1_RD_S32(self, 0) >> 1) & 1) != 0) {
        return NULL;
    }
    av1_s72ph_c_0022d870_viipp(self, (s32)AV1_RD_U16(AV1_RD_PTR32(self, 0x44), 0), buf, a2);
    return buf;
}

/* 0x0022dca0 (80B) */
void *av1_s72ph_0022dca0(void *self, void *buf, s32 a2) {
    if (((AV1_RD_S32(self, 0) >> 1) & 1) != 0) {
        return NULL;
    }
    av1_s72ph_c_0022d870_viipp(self, (s32)AV1_RD_U8(AV1_RD_PTR32(self, 0x44), 0), buf, a2);
    return buf;
}

/* 0x0022dda0 (96B) */
void *av1_s72ph_0022dda0(void *self, void *buf, s32 n) {
    if (((AV1_RD_S32(self, 0) >> 1) & 1) != 0) {
        return NULL;
    }
    av1_s72ph_c_00381908_vppi(buf, AV1_RD_PTR32(self, 0x40), n - 1);
    AV1_WR_U8(buf, n - 1, 0U);
    return buf;
}

/* 0x0022df60 (80B) */
void *av1_s72ph_0022df60(void *self, void *a1, void *a2, void *a3, void *a4) {
    av1_s72ph_c_0022de00_vipppp(self, 0xc, a1, a2, a3, a4);
    AV1_WR_PTR32(self, 4, av1_s72ph_ro_0040e788);
    return self;
}

/* 0x0022e1f0 (152B) */
void *av1_s72ph_0022e1f0(void *self, void *buf) {
    f32 scale;
    f32 val;
    if (((AV1_RD_S32(self, 0) >> 1) & 1) != 0) {
        return NULL;
    }
    scale = AV1_RD_F32(self, 0x48);
    if (scale != 1.0f) {
        val = AV1_RD_F32(AV1_RD_PTR32(self, 0x40), 0) / scale;
    } else {
        val = AV1_RD_F32(AV1_RD_PTR32(self, 0x40), 0);
    }
    av1_s72ph_c_003821d0_vppp(buf, av1_s72ph_ro_00428578, av1_s72ph_c_00212798_pf(val));
    return buf;
}

/* 0x0022efe8 (136B) */
s32 av1_s72ph_0022efe8(void *self, const char *s) {
    void *old = AV1_RD_PTR32(self, 0x24);
    if (old != NULL) {
        av1_s72ph_c_0021d348_vp(old);
    }
    if (s == NULL || *s == '\0') {
        AV1_WR_PTR32(self, 0x24, NULL);
    } else {
        void *p = av1_s72ph_c_0021d208_ret(av1_s72ph_c_00381438_ip(s) + 1);
        AV1_WR_PTR32(self, 0x24, p);
        if (p == NULL) {
            return 0;
        }
        av1_s72ph_c_0038131c_vpp(p, s);
    }
    return 1;
}

#if defined(__mips__)
static __inline__ void **av1_s72ph_vec_slot(void *vec, s32 idx) {
    if (idx >= AV1_RD_S32(vec, 4)) {
        return NULL;
    }
    return (void **)(AV1_RD_PTR32(vec, 0) + idx * 4);
}
static __inline__ void **av1_s72ph_vec_slot_wrap(void *vec, s32 idx) {
    if (idx < 0) {
        idx = AV1_RD_S32(vec, 4) - 1;
    } else if (idx >= AV1_RD_S32(vec, 4)) {
        return NULL;
    }
    return (void **)(AV1_RD_PTR32(vec, 0) + idx * 4);
}
#define AV1_VEC_DEREF(slot) (*(slot))
#else
static inline void *av1_s72ph_vec_at(void *vec, s32 idx) {
    if (vec == NULL || idx < 0 || idx >= AV1_RD_S32(vec, 4)) { return NULL; }
    return AV1_RD_PTR32(AV1_RD_PTR32(vec, 0), idx * 4);
}
static inline void *av1_s72ph_vec_at_wrap(void *vec, s32 idx) {
    s32 n;
    if (vec == NULL) { return NULL; }
    n = AV1_RD_S32(vec, 4);
    if (idx < 0) { idx = n - 1; }
    if (idx < 0 || idx >= n) { return NULL; }
    return AV1_RD_PTR32(AV1_RD_PTR32(vec, 0), idx * 4);
}
#endif

/* 0x0022f1f0 (92B) */
void *av1_s72ph_0022f1f0(void *self, const void *key) {
    s32 idx = av1_s72ph_c_0022f2b0_ipp(self, key);
    if (idx < 0) {
        return NULL;
    }
#if defined(__mips__)
    return AV1_VEC_DEREF(av1_s72ph_vec_slot(AV1_RD_PTR32(self, 0x28), idx));
#else
    return av1_s72ph_vec_at(AV1_RD_PTR32(self, 0x28), idx);
#endif
}

/* 0x0022f250 (96B) */
void *av1_s72ph_0022f250(void *self, s32 *it) {
    u8 *vec = AV1_RD_PTR32(self, 0x28);
    s32 idx = *it;
    if (idx >= AV1_RD_S32(vec, 4)) {
        return NULL;
    }
    *it = idx + 1;
#if defined(__mips__)
    return AV1_VEC_DEREF(av1_s72ph_vec_slot_wrap(AV1_RD_PTR32(self, 0x28), idx));
#else
    return av1_s72ph_vec_at_wrap(AV1_RD_PTR32(self, 0x28), idx);
#endif
}

/* 0x0022f510 (76B) */
void *av1_s72ph_0022f510(void *self, s32 idx) {
    u8 *vec = AV1_RD_PTR32(self, 0x30);
    if ((u32)idx >= (u32)AV1_RD_S32(vec, 4)) {
        return NULL;
    }
#if defined(__mips__)
    return AV1_VEC_DEREF(av1_s72ph_vec_slot_wrap(vec, idx));
#else
    return av1_s72ph_vec_at_wrap(vec, idx);
#endif
}

/* 0x0022fce8 (16B) */
f32 av1_s72ph_0022fce8(u32 a0, f32 a1) {
    union { u32 u; f32 f; } cvt;
    cvt.u = a0;
    return a1 * cvt.f;
}

/* 0x00233cd0 (112B) */
s32 av1_s72ph_00233cd0(void *self, u32 bit, s32 set) {
    u32 mask;
    if (bit >= 32U) {
        return 0;
    }
    mask = 1U << bit;
    if (set != 0) {
        AV1_WR_U32(self, 0x10f4, AV1_RD_U32(self, 0x10f4) | mask);
    } else {
        AV1_WR_U32(self, 0x10f4, AV1_RD_U32(self, 0x10f4) & ~mask);
    }
    if (AV1_RD_PTR(self, 0x10f8) != NULL) {
        AV1_CALL_CB3(AV1_RD_PTR(self, 0x10f8), (s32)bit, set, AV1_RD_S32(self, 0x10fc));
    }
    return 1;
}

/* 0x00245d40 (120B) */
void *av1_s72ph_00245d40(void *self, void *a1) {
    s32 flag;
    void *p = av1_s72ph_c_0028d5c0_pippp(0x281, av1_s72ph_ro_00428628, self, &flag);
    if (p == NULL || flag == 0) {
        return NULL;
    }
    return av1_s72ph_c_00245ee8_vpppp(av1_s72ph_c_0021d158_pi(0x110), a1, p, (u8 *)p + 0xa0);
}

#if defined(__mips__)
#define AV1_INLINE __inline__
#else
#define AV1_INLINE inline
#endif

static AV1_INLINE s32 av1_s72ph_has_item(u8 *p, void *val) {
    if (p != NULL && val != NULL) {
        s32 n = AV1_RD_S32(p, 0x24);
        s32 i;
        for (i = 0; i < n; i++) {
            if (val == AV1_RD_PTR32(AV1_RD_PTR32(p, 0x2c), i * 4)) {
                return 1;
            }
        }
    }
    return 0;
}

/* 0x002468e8 (108B) */
void *av1_s72ph_002468e8(void *self, void *val) {
    if ((u8)av1_s72ph_has_item(AV1_RD_PTR32(self, 0x40), val) != 0U) {
        return NULL;
    }
    return (u8 *)self + 0x38;
}

/* 0x00248b20 (76B) */
void av1_s72ph_00248b20(void *unused, void *obj) {
    u8 *cur = AV1_RD_PTR32(obj, 0x28);
    (void)unused;
    if (cur != NULL) {
        do {
            av1_s72ph_002468a8(AV1_RD_PTR32(cur, 0x24), 5);
            cur = AV1_RD_PTR32(cur, 0x34);
        } while (cur != NULL);
    }
}

/* 0x00248b80 (76B) */
typedef struct {
    u32 a;
    u32 b;
    u32 c;
} Av1S72PhSub10;

typedef struct {
    u32 a;
    u32 b;
    u32 c;
    u32 d;
    Av1S72PhSub10 s;
    u8 rest[16];
} Av1S72PhObj48;

#if defined(__mips__)
static __inline__ void av1_s72ph_init_sub10(Av1S72PhSub10 *s) {
    s->a = 0U;
    s->b = 0U;
    s->c = 0U;
}
#endif

void *av1_s72ph_00248b80(void *self) {
#if defined(__mips__)
    Av1S72PhObj48 *o = (Av1S72PhObj48 *)self;
    av1_s72ph_init_sub10(&o->s);
    av1_s72ph_c_0024c1a0_vp(o->rest);
    o->a = 0U;
    o->b = 0U;
    o->c = 0U;
    o->d = 0U;
#else
    AV1_WR_U32(self, 0x10, 0U);
    AV1_WR_U32(self, 0x14, 0U);
    AV1_WR_U32(self, 0x18, 0U);
    av1_s72ph_c_0024c1a0_vp((u8 *)self + 0x1c);
    AV1_WR_U32(self, 0, 0U);
    AV1_WR_U32(self, 4, 0U);
    AV1_WR_U32(self, 8, 0U);
    AV1_WR_U32(self, 0xc, 0U);
#endif
    return self;
}

/* 0x002496e0 (140B) */
void av1_s72ph_002496e0(f32 *r) {
    f32 w = r[2] - r[0];
    f32 h = r[3] - r[1];
    if (h < w) {
        f32 d = (w - h) * 0.5f;
        r[1] -= d;
        r[3] += d;
    } else if (w < h) {
        f32 d = (h - w) * 0.5f;
        r[0] -= d;
        r[2] += d;
    }
}

/* 0x002497d0 (80B) */
s32 av1_s72ph_002497d0(f32 x) {
    if (x < -0.001f) {
        return 0;
    }
    if (x > 0.001f) {
        return 2;
    }
    return 1;
}

/* 0x0024b490 (136B) */
void *av1_s72ph_0024b490(void *self, void *a1) {
    s32 flag;
    void *p = av1_s72ph_c_0028d5c0_pippp(0x280, av1_s72ph_ro_004288c8, self, &flag);
    if (p == NULL || flag == 0) {
        return NULL;
    }
    return av1_s72ph_c_0024b518_vppppp(av1_s72ph_c_0021d158_pi(0x490), a1, p, (u8 *)p + 0x80, self);
}

/* 0x0024d818 (116B) */
void av1_s72ph_0024d818(void) {
    s32 i;
    s32 j;
    for (i = 0; i < av1_s72ph_c_0024d570_i0(); i++) {
        for (j = 0; j < 7; j++) {
            av1_s72ph_0024d7e0(i, j);
        }
    }
}

/* 0x0024d9c8 (116B) */
void av1_s72ph_0024d9c8(void) {
    s32 i;
    s32 j;
    for (i = 0; i < av1_s72ph_c_0024d570_i0(); i++) {
        for (j = 0; j < 7; j++) {
            av1_s72ph_c_0024d998_vii(i, j);
        }
    }
}

/* 0x00253b78 (40B) */
void *av1_s72ph_00253b78(void *a0, void *a1) {
    return av1_s72ph_c_0025b0d0_pppp(av1_s72ph_g_004374b0, a0, a1);
}

/* 0x00253ec8 (124B) */
void av1_s72ph_00253ec8(void *self) {
    void *p;
    if (self == NULL) {
        return;
    }
    av1_s72ph_c_0021f1c8_vpp(av1_s72ph_g_00437580, self);
    p = AV1_RD_PTR32(self, 0x10);
    if (p != NULL) {
        void *a2 = AV1_RD_PTR32(self, 0x14);
        s32 idx = AV1_RD_S32((u8 *)p + (u32)AV1_RD_U16(self, 0xc) * 0x48U, 0x30);
        av1_s72ph_c_0021f1c8_vpp(AV1_RD_PTR32(a2, 0x48) + idx * 0x24 + 0x18, self);
    }
    av1_s72ph_c_00252c30_vpi(self, 3);
}

/* 0x002678b8 (44B) */
typedef struct {
    u32 f0;
    u32 f4;
    u8  f8;
    u8  pad[3];
    u32 fc;
} Av1S72PhSub16;

typedef struct {
    Av1S72PhSub16 a;
    Av1S72PhSub16 b;
} Av1S72PhPair32;

static AV1_INLINE void av1_s72ph_init_sub16(Av1S72PhSub16 *s) {
    s->f4 = 0U;
    s->f0 = 0U;
    s->f8 = 0U;
    s->fc = 0U;
}

void *av1_s72ph_002678b8(Av1S72PhPair32 *pair) {
    av1_s72ph_init_sub16(&pair->a);
    av1_s72ph_init_sub16(&pair->b);
    return pair;
}

/* 0x0026d1c0 (52B) */
typedef struct {
    u16 f0;
    u16 f2;
    u8  pad[0x21c];
} Av1S72PhEnt220;

void av1_s72ph_0026d1c0(void *unused, Av1S72PhEnt220 *arr, s32 n, s32 flag) {
    (void)unused;
    if (n > 0) {
        do {
            if (flag != 0) {
                arr->f2 &= (u16)~1U;
            } else {
                arr->f2 |= 1U;
            }
            n--;
            arr++;
        } while (n != 0);
    }
}
