#include "ps2_types.h"

/* Tak 1 (SLUS-20519) Sprint 7.2 Engine & Physics (-O2 -G0 -mno-split-addresses -fno-common). */

#if defined(__mips__)
#define AV1_RD_PTR32(b, o)    (*(u8 *const *)((const u8 *)(b) + (o)))
#define AV1_RD_S16(b, o)      (*(const s16 *)((const u8 *)(b) + (o)))
#define AV1_RD_S32(b, o)      (*(const s32 *)((const u8 *)(b) + (o)))
#define AV1_RD_U32(b, o)      (*(const u32 *)((const u8 *)(b) + (o)))
#define AV1_RD_U16(b, o)      (*(const u16 *)((const u8 *)(b) + (o)))
#define AV1_RD_U8(b, o)       (*(const u8 *)((const u8 *)(b) + (o)))
#define AV1_WR_U8(b, o, v)    (*(u8 *)((u8 *)(b) + (o)) = (v))
#define AV1_WR_S32(b, o, v)   (*(s32 *)((u8 *)(b) + (o)) = (v))
#define AV1_WR_PTR32(b, o, v) (*(const void **)((u8 *)(b) + (o)) = (v))
#else
#include <string.h>
extern void av1_s72ph_ptr32_write(void *base, s32 off, const void *val);
extern void *av1_s72ph_ptr32_read(const void *base, s32 off);
static inline s16 av1_s72ph_mno_rd_s16(const void *b, s32 o) { s16 v = 0; if (b == NULL) { return 0; } memcpy(&v, (const u8 *)b + (s64)o, sizeof(v)); return v; }
static inline s32 av1_s72ph_mno_rd_s32(const void *b, s32 o) { s32 v = 0; if (b == NULL) { return 0; } memcpy(&v, (const u8 *)b + (s64)o, sizeof(v)); return v; }
static inline u16 av1_s72ph_mno_rd_u16(const void *b, s32 o) { u16 v = 0; if (b == NULL) { return 0U; } memcpy(&v, (const u8 *)b + (s64)o, sizeof(v)); return v; }
static inline u8  av1_s72ph_mno_rd_u8(const void *b, s32 o)  { if (b == NULL) { return 0U; } return *((const u8 *)b + (s64)o); }
static inline void av1_s72ph_mno_wr_u8(void *b, s32 o, u8 v) { if (b == NULL) { return; } *((u8 *)b + (s64)o) = v; }
static inline void av1_s72ph_mno_wr_u16(void *b, s32 o, u16 v) { if (b == NULL) { return; } memcpy((u8 *)b + (s64)o, &v, sizeof(v)); }
static inline void av1_s72ph_mno_wr_s32(void *b, s32 o, s32 v) { if (b == NULL) { return; } memcpy((u8 *)b + (s64)o, &v, sizeof(v)); }
typedef void (*Av1S72PhMnoVFnV0)(void *);
typedef void (*Av1S72PhMnoVFnV1)(void *, s32);
static inline void av1_s72ph_mno_vcall_v0(const void *vt, s32 o, void *obj) {
    Av1S72PhMnoVFnV0 fn = NULL;
    if (vt == NULL) { return; }
    memcpy(&fn, (const u8 *)vt + (s64)o, sizeof(fn));
    if (fn != NULL) { fn(obj); }
}
static inline void av1_s72ph_mno_vcall_v1(const void *vt, s32 o, void *obj, s32 a1) {
    Av1S72PhMnoVFnV1 fn = NULL;
    if (vt == NULL) { return; }
    memcpy(&fn, (const u8 *)vt + (s64)o, sizeof(fn));
    if (fn != NULL) { fn(obj, a1); }
}
#define AV1_RD_PTR32(b, o)    ((u8 *)av1_s72ph_ptr32_read((b), (o)))
#define AV1_RD_S16(b, o)      av1_s72ph_mno_rd_s16((b), (o))
#define AV1_RD_S32(b, o)      av1_s72ph_mno_rd_s32((b), (o))
#define AV1_RD_U16(b, o)      av1_s72ph_mno_rd_u16((b), (o))
#define AV1_RD_U8(b, o)       av1_s72ph_mno_rd_u8((b), (o))
#define AV1_WR_U8(b, o, v)    av1_s72ph_mno_wr_u8((b), (o), (v))
#define AV1_WR_U16(b, o, v)   av1_s72ph_mno_wr_u16((b), (o), (v))
#define AV1_WR_S32(b, o, v)   av1_s72ph_mno_wr_s32((b), (o), (v))
#define AV1_WR_PTR32(b, o, v) av1_s72ph_ptr32_write((b), (o), (v))
#endif

extern s32   av1_s72ph_g_004285bc;

extern void *av1_s72ph_c_00212b58_p0(void);
extern void *av1_s72ph_c_0021d158_pi(s32);
extern void *av1_s72ph_c_00226b80_pp(void *);
extern void *av1_s72ph_c_0022cf20_ppp(void *, void *);
extern void *av1_s72ph_c_0022d2f0_p9(void *, void *, void *, void *, const void *, void *, void *, void *, void *);
extern void *av1_s72ph_c_0022d378_p10(void *, void *, void *, void *, const void *, void *, void *, u32, void *, void *);
extern void *av1_s72ph_c_0022de00_vipppp(void *, s32, void *, void *, void *, void *);
extern void *av1_s72ph_c_0022df60_p5(void *, void *, void *, void *, void *);
extern s32   av1_s72ph_c_0022f070_ipp(void *, void *);
extern void  av1_s72ph_c_0022f380_vppp(void *, void *, void *);
extern void  av1_s72ph_c_0025ac08_iu(u16, s32);
extern void *av1_s72ph_c_0025d3d8_p4(void *, void *, void *, void *);
extern f32   av1_s72ph_c_00271858_fpf(void *, f32);
extern void *av1_s72ph_c_0028c110_ppp(void *, s32, s32);
extern s32   av1_s72ph_c_002f49d8_ip(void *);
extern s32   av1_s72ph_c_00385298_ipp(const char *, const char *);

#if defined(__mips__)
typedef void (*Av1S72PhMnoDtorVFn)(void *, s32);
typedef void (*Av1S72PhMnoVFn0)(void *);
#define AV1_MNO_VCALL_DTOR(inst) { \
    const u8 *vt = *(const u8 **)((inst) + 4); \
    (*(const Av1S72PhMnoDtorVFn *)(vt + 12))((inst) + *(const s16 *)(vt + 8), 3); \
}
#else
#define AV1_MNO_VCALL_DTOR(inst) { \
    const u8 *vt = AV1_RD_PTR32((inst), 4); \
    if (vt != NULL) { \
        av1_s72ph_mno_vcall_v1(vt, 12, (inst) + AV1_RD_S16(vt, 8), 3); \
    } \
}
#endif

/* 0x00214740 (56B) */

/* 0x00226b30 (76B) */
s32 av1_s72ph_00226b30(void *self) {
    u8 *p = (u8 *)av1_s72ph_c_00226b80_pp(self);
    if (p == NULL) {
        return 0;
    }
    AV1_WR_PTR32(self, 0x10, p);
#if defined(__mips__)
    {
        const u8 *vt = *(const u8 **)(p + 0xc);
        (*(const Av1S72PhMnoVFn0 *)(vt + 0x1c))(p + *(const s16 *)(vt + 0x18));
    }
#else
    {
        const u8 *vt = AV1_RD_PTR32(p, 0xc);
        if (vt != NULL) {
            av1_s72ph_mno_vcall_v0(vt, 0x1c, p + AV1_RD_S16(vt, 0x18));
        }
    }
#endif
    return 1;
}

/* 0x0022b828 (252B) */
s32 av1_s72ph_0022b828(void *a0, void *a1, void *a2, void *a3, const void *t0, void *t1, void *t2, void *t3, void *sp0, void *sp4) {
    void *obj = av1_s72ph_c_0022cf20_ppp(a0, a1);
    u8 *inst;
    if (obj == NULL) {
        return 0;
    }
    av1_s72ph_c_0022f380_vppp(obj, a3, a2);
    if (av1_s72ph_g_004285bc != 0) {
        return 1;
    }
    inst = (u8 *)av1_s72ph_c_0022d2f0_p9(av1_s72ph_c_0021d158_pi(88), t3, a2, a3, t0, t1, t2, sp0, sp4);
    if (inst == NULL) {
        return 0;
    }
    if (av1_s72ph_c_0022f070_ipp(obj, inst) != 0) {
        return 1;
    }
    AV1_MNO_VCALL_DTOR(inst);
    return 0;
}

/* 0x0022b928 (260B) */
s32 av1_s72ph_0022b928(void *a0, void *a1, void *a2, void *a3, const void *t0, void *t1, void *t2, u32 t3, void *sp0, void *sp4, void *sp8) {
    void *obj = av1_s72ph_c_0022cf20_ppp(a0, a1);
    u8 *inst;
    if (obj == NULL) {
        return 0;
    }
    av1_s72ph_c_0022f380_vppp(obj, a3, a2);
    if (av1_s72ph_g_004285bc != 0) {
        return 1;
    }
    inst = (u8 *)av1_s72ph_c_0022d378_p10(av1_s72ph_c_0021d158_pi(88), sp0, a2, a3, t0, t1, t2, t3, sp4, sp8);
    if (inst == NULL) {
        return 0;
    }
    if (av1_s72ph_c_0022f070_ipp(obj, inst) != 0) {
        return 1;
    }
    AV1_MNO_VCALL_DTOR(inst);
    return 0;
}

/* 0x0022ba38 (224B) */
s32 av1_s72ph_0022ba38(void *a0, void *a1, void *a2, void *a3, s32 t0, void *t1, void *t2) {
    void *obj = av1_s72ph_c_0022cf20_ppp(a0, a1);
    u8 *inst;
    if (obj == NULL) {
        return 0;
    }
    av1_s72ph_c_0022f380_vppp(obj, a3, a2);
    if (av1_s72ph_g_004285bc != 0) {
        return 1;
    }
    inst = (u8 *)av1_s72ph_c_0022de00_vipppp(av1_s72ph_c_0021d158_pi(68), t0, a2, a3, t1, t2);
    if (inst == NULL) {
        return 0;
    }
    if (av1_s72ph_c_0022f070_ipp(obj, inst) != 0) {
        return 1;
    }
    AV1_MNO_VCALL_DTOR(inst);
    return 0;
}

/* 0x0022bb18 (208B) */
s32 av1_s72ph_0022bb18(void *a0, void *a1, void *a2, void *a3, void *t0, void *t1) {
    void *obj = av1_s72ph_c_0022cf20_ppp(a0, a1);
    u8 *inst;
    if (obj == NULL) {
        return 0;
    }
    av1_s72ph_c_0022f380_vppp(obj, a3, a2);
    if (av1_s72ph_g_004285bc != 0) {
        return 1;
    }
    inst = (u8 *)av1_s72ph_c_0022df60_p5(av1_s72ph_c_0021d158_pi(68), a2, a3, t0, t1);
    if (inst == NULL) {
        return 0;
    }
    if (av1_s72ph_c_0022f070_ipp(obj, inst) != 0) {
        return 1;
    }
    AV1_MNO_VCALL_DTOR(inst);
    return 0;
}

/* 0x00253cf0 (108B) */
void av1_s72ph_00253cf0(void *self) {
    s32 i;
    AV1_WR_U8(self, 0x34, 1U);
    for (i = 0; i < AV1_RD_S32(self, 0x24); i++) {
#if defined(__mips__)
        av1_s72ph_c_0025ac08_iu(((const u16 *)AV1_RD_PTR32(self, 0x2c))[i], 0x20);
#else
        av1_s72ph_c_0025ac08_iu(AV1_RD_U16(AV1_RD_PTR32(self, 0x2c), i * 2), 0x20);
#endif
    }
}

/* 0x0025d2d8 (100B) */
void av1_s72ph_0025d2d8(void *out, void *a1, void *a2, void *a3) {
    void *p = av1_s72ph_c_0021d158_pi(0x60);
#if defined(__mips__)
    *(void **)out = p;
#else
    AV1_WR_PTR32(out, 0, p);
#endif
    av1_s72ph_c_0025d3d8_p4(p, a1, a2, a3);
}

/* 0x0025dc10 (88B) */
void *av1_s72ph_0025dc10(void *self, const char *name) {
    u8 *cur = AV1_RD_PTR32(self, 4);
    while (cur != NULL) {
        if (av1_s72ph_c_00385298_ipp(name, (const char *)(cur + 0x128)) == 0) {
            return cur;
        }
        cur = AV1_RD_PTR32(cur, 0x3d4);
    }
    return NULL;
}

/* 0x002677c8 (80B) */
void av1_s72ph_002677c8(void *self, void *a1, void *a2, const u16 *a3) {
    s32 idx;
    (void)a1;
    (void)a2;
    idx = av1_s72ph_c_002f49d8_ip(AV1_RD_PTR32(self, 0));
    if (idx >= 0) {
#if defined(__mips__)
        ((u16 *)AV1_RD_PTR32(self, 0x2c))[idx] = *a3;
#else
        AV1_WR_U16(AV1_RD_PTR32(self, 0x2c), idx * 2, *a3);
#endif
    }
}

/* 0x0026ae68 (68B) */
s32 av1_s72ph_0026ae68(void *self, void *a1) {
    if (a1 == NULL) {
        return 0;
    }
    {
        void *p = av1_s72ph_c_0028c110_ppp(a1, 0, 0);
        AV1_WR_PTR32(self, 0xc, p);
        return p != NULL;
    }
}

/* 0x0026feb8 (68B) */
s32 av1_s72ph_0026feb8(void *self, void *a1) {
    if (a1 == NULL) {
        return 0;
    }
    {
        void *p = av1_s72ph_c_0028c110_ppp(a1, 0, 0);
        AV1_WR_PTR32(self, 0xc, p);
        return p != NULL;
    }
}

/* 0x00271a88 (104B) */
f32 av1_s72ph_00271a88(void *self, f32 x, f32 y) {
    f32 a = av1_s72ph_c_00271858_fpf(self, x);
    f32 b = av1_s72ph_c_00271858_fpf(self, x - y);
    return ((y - x) * a + x * b) / y;
}

/* 0x002747a0 (112B) */
void av1_s72ph_002747a0(void *self, u8 *obj) {
    if (obj != NULL) {
        if (AV1_RD_U8(obj, 0x78) != 0U) {
            AV1_WR_U8(obj, 0x78, (u8)(AV1_RD_U8(obj, 0x78) - 1U));
        }
#if defined(__mips__)
        {
            const u8 *vt = *(const u8 **)obj;
            (*(const Av1S72PhMnoDtorVFn *)(vt + 12))(obj + *(const s16 *)(vt + 8), 2);
        }
        *(void **)obj = *(void **)self;
        *(void **)self = obj;
#else
        {
            const u8 *vt = AV1_RD_PTR32(obj, 0);
            if (vt != NULL) {
                av1_s72ph_mno_vcall_v1(vt, 12, obj + AV1_RD_S16(vt, 8), 2);
            }
        }
        AV1_WR_PTR32(obj, 0, AV1_RD_PTR32(self, 0));
        AV1_WR_PTR32(self, 0, obj);
#endif
        AV1_WR_S32(self, 0x14, AV1_RD_S32(self, 0x14) + 1);
    }
}
