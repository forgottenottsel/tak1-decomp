#include "ps2_types.h"

/* Tak 1 (SLUS-20519) Sprint 7.2 Engine & Physics (-O2 -G8 -fno-common). */

#if defined(__mips__)
#define AV1_RD_PTR32(b, o)    (*(u8 *const *)((const u8 *)(b) + (o)))
#define AV1_RD_CPTR(b, o)     (*(const u8 *const *)((const u8 *)(b) + (o)))
#define AV1_RD_S16(b, o)      (*(const s16 *)((const u8 *)(b) + (o)))
#define AV1_RD_U16(b, o)      (*(const u16 *)((const u8 *)(b) + (o)))
#define AV1_RD_U32(b, o)      (*(const u32 *)((const u8 *)(b) + (o)))
#define AV1_RD_S32(b, o)      (*(const s32 *)((const u8 *)(b) + (o)))
#define AV1_RD_F32(b, o)      (*(const f32 *)((const u8 *)(b) + (o)))
#define AV1_RD_U8(b, o)       (*(const u8 *)((const u8 *)(b) + (o)))
#define AV1_WR_S16(b, o, v)   (*(s16 *)((u8 *)(b) + (o)) = (v))
#define AV1_WR_U16(b, o, v)   (*(u16 *)((u8 *)(b) + (o)) = (v))
#define AV1_WR_U32(b, o, v)   (*(u32 *)((u8 *)(b) + (o)) = (v))
#define AV1_WR_S32(b, o, v)   (*(s32 *)((u8 *)(b) + (o)) = (v))
#define AV1_WR_F32(b, o, v)   (*(f32 *)((u8 *)(b) + (o)) = (v))
#define AV1_WR_PTR32(b, o, v) (*(const void **)((u8 *)(b) + (o)) = (v))
#define AV1_VCALL_V1(vt, o, obj, a1) ((*(void (*const *)(void *, s32))((const u8 *)(vt) + (o)))((obj), (a1)))
#define AV1_SPR_U8P           ((u8 *)0x70000000)
#define AV1_SYNC_EI()         __asm__ __volatile__("sync\n\tei")
#define AV1_LOOP_GUARD(steps)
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
} Av1S72PhG8Spr;
#define AV1_SPR_V ((volatile Av1S72PhG8Spr *)0x70000000)
#else
#include <stdint.h>
#include <string.h>
extern void av1_s72ph_ptr32_write(void *base, s32 off, const void *val);
extern void *av1_s72ph_ptr32_read(const void *base, s32 off);
extern u8 av1_s72ph_host_spr[16384];
static inline s16 av1_s72ph_g8_rd_s16(const void *b, s32 o) { s16 v = 0; if (b == NULL) { return 0; } memcpy(&v, (const u8 *)b + (s64)o, sizeof(v)); return v; }
static inline u16 av1_s72ph_g8_rd_u16(const void *b, s32 o) { u16 v = 0; if (b == NULL) { return 0U; } memcpy(&v, (const u8 *)b + (s64)o, sizeof(v)); return v; }
static inline s32 av1_s72ph_g8_rd_s32(const void *b, s32 o) { s32 v = 0; if (b == NULL) { return 0; } memcpy(&v, (const u8 *)b + (s64)o, sizeof(v)); return v; }
static inline u64 av1_s72ph_g8_rd_u64(const void *b, s32 o) { u64 v = 0ULL; if (b == NULL) { return 0ULL; } memcpy(&v, (const u8 *)b + (s64)o, sizeof(v)); return v; }
static inline void av1_s72ph_g8_wr_s16(void *b, s32 o, s16 v) { if (b == NULL) { return; } memcpy((u8 *)b + (s64)o, &v, sizeof(v)); }
static inline void av1_s72ph_g8_wr_u16(void *b, s32 o, u16 v) { if (b == NULL) { return; } memcpy((u8 *)b + (s64)o, &v, sizeof(v)); }
static inline void av1_s72ph_g8_wr_u32(void *b, s32 o, u32 v) { if (b == NULL) { return; } memcpy((u8 *)b + (s64)o, &v, sizeof(v)); }
static inline void av1_s72ph_g8_wr_u64(void *b, s32 o, u64 v) { if (b == NULL) { return; } memcpy((u8 *)b + (s64)o, &v, sizeof(v)); }
typedef void (*Av1S72PhG8VFnV1)(void *, s32);
static inline void av1_s72ph_g8_vcall_v1(const void *vt, s32 o, void *obj, s32 a1) {
    Av1S72PhG8VFnV1 fn = NULL;
    if (vt == NULL) { return; }
    memcpy(&fn, (const u8 *)vt + (s64)o, sizeof(fn));
    if (fn != NULL) { fn(obj, a1); }
}
#define AV1_RD_PTR32(b, o)    ((u8 *)av1_s72ph_ptr32_read((b), (o)))
#define AV1_RD_CPTR(b, o)     ((const u8 *)av1_s72ph_ptr32_read((b), (o)))
#define AV1_RD_S16(b, o)      av1_s72ph_g8_rd_s16((b), (o))
#define AV1_RD_U16(b, o)      av1_s72ph_g8_rd_u16((b), (o))
#define AV1_RD_U32(b, o)      av1_s72ph_g8_rd_u32((b), (o))
#define AV1_RD_S32(b, o)      av1_s72ph_g8_rd_s32((b), (o))
#define AV1_RD_U64(b, o)      av1_s72ph_g8_rd_u64((b), (o))
#define AV1_RD_F32(b, o)      av1_s72ph_g8_rd_f32((b), (o))
#define AV1_RD_U8(b, o)       av1_s72ph_g8_rd_u8((b), (o))
#define AV1_WR_S16(b, o, v)   av1_s72ph_g8_wr_s16((b), (o), (v))
#define AV1_WR_U16(b, o, v)   av1_s72ph_g8_wr_u16((b), (o), (v))
#define AV1_WR_U32(b, o, v)   av1_s72ph_g8_wr_u32((b), (o), (v))
#define AV1_WR_U64(b, o, v)   av1_s72ph_g8_wr_u64((b), (o), (v))
#define AV1_WR_S32(b, o, v)   av1_s72ph_g8_wr_s32((b), (o), (v))
#define AV1_WR_F32(b, o, v)   av1_s72ph_g8_wr_f32((b), (o), (v))
#define AV1_WR_PTR32(b, o, v) av1_s72ph_ptr32_write((b), (o), (v))
#define AV1_VCALL_V1(vt, o, obj, a1) av1_s72ph_g8_vcall_v1((vt), (o), (obj), (a1))
#define AV1_SPR_U8P           (av1_s72ph_host_spr)
#define AV1_SYNC_EI()         do {} while (0)
#define AV1_LOOP_GUARD(steps) && ((steps) < 4096U)
#endif

extern void *av1_s72ph_gp_0042806c;
extern void *av1_s72ph_gp_00428070;
extern void *av1_s72ph_gp_00428074;
extern u32   av1_s72ph_gp_00428210;
extern void *av1_s72ph_gp_004283ac;
extern void *av1_s72ph_gp_004285bc;
extern void *av1_s72ph_gp_004285c0;
extern u32   av1_s72ph_gp_00428a78;
extern s32   av1_s72ph_gp_004289e4;
extern f32   av1_s72ph_gp_00428aa8;
extern f32   av1_s72ph_g_00428aac[];
extern u8    av1_s72ph_gp_00428ac4;
extern u8    av1_s72ph_g_70000000[];

#if defined(__mips__)
typedef struct {
    u64 f0;
    u64 f8;
    u64 f10;
    u64 f18;
    u64 f20;
    u8 pad28[0x4c];
    u16 f74;
    u8 pad76[0xa];
} Av1S72PhSlot80;
extern Av1S72PhSlot80 *av1_s72ph_gp_00428b10;
#else
extern void *av1_s72ph_gp_00428b10;
#endif

extern const u8 av1_s72ph_ro_00408eb0[];
extern const u8 av1_s72ph_ro_0040df30[];
extern const u8 av1_s72ph_ro_0040e620[];
extern const u8 av1_s72ph_ro_004285c8[];

extern void  av1_s72ph_c_0021d2b8_vp(void *);
extern void *av1_s72ph_c_0022aa80_pp(void *, const void *);
extern s32   av1_s72ph_c_0022f730_ip(void);
extern void  av1_s72ph_c_00252e90_vpu(void *, u16);
extern s32   av1_s72ph_c_0028c110_ipii(void *, s32, s32);
extern void *av1_s72ph_c_0028d5c0_pipii(s32, const void *, s32, s32);
extern void  av1_s72ph_c_00343ab0_vpi(void *, s32);
extern void  av1_s72ph_c_00377330_vp(void *);
extern s32   av1_s72ph_c_003811d0_ipp(const void *, const void *);
extern s32   av1_s72ph_c_00381438_ip(const void *);
extern s32   av1_s72ph_c_003821d0_vppp(void *, const void *, ...);

/* 0x00223640 (64B) */
void av1_s72ph_00223640(void *node) {
    u8 *cur = (u8 *)node;
#if !defined(__mips__)
    u32 steps = 0U;
    if (cur == NULL) { return; }
#endif
    while (AV1_RD_PTR32(cur, 0) != NULL AV1_LOOP_GUARD(steps)) {
        cur = AV1_RD_PTR32(cur, 0);
#if !defined(__mips__)
        steps++;
#endif
    }
    AV1_WR_PTR32(cur, 0, av1_s72ph_gp_0042806c);
    av1_s72ph_gp_0042806c = node;
}

/* 0x00223680 (104B) */
void av1_s72ph_00223680(void) {
    u8 *p = (u8 *)av1_s72ph_gp_00428074;
#if !defined(__mips__)
    u32 steps = 0U;
#endif
    while (p != NULL AV1_LOOP_GUARD(steps)) {
        u8 *next = AV1_RD_PTR32(p, 0);
        if (p != NULL) {
            const u8 *vt = AV1_RD_CPTR(p, 0x24);
            AV1_VCALL_V1(vt, 0xc, p + AV1_RD_S16(vt, 8), 3);
        }
        p = next;
#if !defined(__mips__)
        steps++;
#endif
    }
    av1_s72ph_gp_00428074 = av1_s72ph_gp_00428070;
    av1_s72ph_gp_00428070 = av1_s72ph_gp_0042806c;
    av1_s72ph_gp_0042806c = NULL;
}

/* 0x0022a230 (112B) */
void av1_s72ph_0022a230(void *self, u32 flags) {
    AV1_WR_PTR32(self, 0xc, av1_s72ph_ro_0040df30);
    av1_s72ph_gp_00428210 = 0U;
    av1_s72ph_c_00343ab0_vpi((u8 *)self + 0x240, 2);
    av1_s72ph_c_00343ab0_vpi((u8 *)self + 0x40, 2);
    AV1_WR_PTR32(self, 0xc, av1_s72ph_ro_00408eb0);
    if ((flags & 1U) != 0U) {
        av1_s72ph_c_0021d2b8_vp(self);
    }
}

/* 0x0022f660 (48B) */
s32 av1_s72ph_0022f660(const char *s) {
    const u8 *p = (const u8 *)av1_s72ph_gp_004285bc;
    if (p == NULL) {
        return 0;
    }
    return (av1_s72ph_c_003811d0_ipp(s, p + 4) == 0) ? 1 : 0;
}

/* 0x0022f560 (100B) */
void av1_s72ph_0022f560(const void *arg) {
    char buf[200];
    s32 sz;
    av1_s72ph_c_003821d0_vppp(buf, av1_s72ph_ro_0040e620, arg, arg);
    sz = av1_s72ph_c_0028c110_ipii(buf, 0, 0);
    if (sz == 0) {
        av1_s72ph_gp_004285bc = NULL;
    } else {
        av1_s72ph_gp_004285bc = av1_s72ph_c_0028d5c0_pipii(0x404, av1_s72ph_ro_004285c8, sz, 0);
    }
}

/* 0x0022f5d0 (140B) */
void av1_s72ph_0022f5d0(void) {
    u8 *p = (u8 *)av1_s72ph_gp_004285bc;
    if (p != NULL) {
        while (AV1_RD_S32(p, 0) == 1) {
            av1_s72ph_gp_004285bc = p + 4;
            av1_s72ph_gp_004285c0 = av1_s72ph_c_0022aa80_pp(av1_s72ph_gp_004283ac, p + 4);
            av1_s72ph_gp_004285bc = (u8 *)av1_s72ph_gp_004285bc + ((u32)(av1_s72ph_c_00381438_ip(av1_s72ph_gp_004285bc) + 4) & 0xfffffffcU);
            p = (u8 *)av1_s72ph_gp_004285bc;
        }
    }
}

/* 0x0022f690 (156B) */
void av1_s72ph_0022f690(const char *s) {
    if (av1_s72ph_0022f660(s) != 0) {
        av1_s72ph_gp_004285bc = (u8 *)av1_s72ph_gp_004285bc + 4;
        av1_s72ph_gp_004285bc = (u8 *)av1_s72ph_gp_004285bc + ((u32)(av1_s72ph_c_00381438_ip(av1_s72ph_gp_004285bc) + 4) & 0xfffffffcU);
        while (AV1_RD_S32(av1_s72ph_gp_004285bc, 0) != 0 && av1_s72ph_c_0022f730_ip() != 0) {
        }
        av1_s72ph_gp_004285bc = (u8 *)av1_s72ph_gp_004285bc + 4;
        av1_s72ph_gp_004285bc = (u8 *)av1_s72ph_gp_004285bc + ((u32)(av1_s72ph_c_00381438_ip(av1_s72ph_gp_004285bc) + 4) & 0xfffffffcU);
    }
}

/* 0x00252bb0 (128B) */
void *av1_s72ph_00252bb0(void *self, void *a1, void *a2, u16 a3, s16 a4) {
    AV1_WR_S16(self, 0x8, a4);
    AV1_WR_U16(self, 0xc, 0xffffU);
    AV1_WR_S16(self, 0xa, a4);
    AV1_WR_PTR32(self, 0x10, a2);
    AV1_WR_PTR32(self, 0x14, a1);
    AV1_WR_U32(self, 0x18, 0U);
    AV1_WR_U32(self, 0x1c, 0U);
    AV1_WR_U32(self, 0x20, 0U);
    AV1_WR_U32(self, 0x24, 0U);
    AV1_WR_U32(self, 0x28, 0U);
    AV1_WR_U32(self, 0x2c, 0U);
    AV1_WR_S16(self, 0xe, 0);
    if (av1_s72ph_gp_00428ac4 != 0U) {
        AV1_WR_S16(self, 0xe, 2);
    }
    av1_s72ph_c_00252e90_vpu(self, a3);
    return self;
}

/* 0x00257f10 (40B) */
void av1_s72ph_00257f10(void) {
#if defined(__mips__)
    av1_s72ph_c_00377330_vp(av1_s72ph_g_70000000 + 0x2300);
#else
    av1_s72ph_c_00377330_vp(AV1_SPR_U8P + 0x2300);
#endif
    av1_s72ph_gp_004289e4 = 1;
}

/* 0x0025ac28 (36B) */
s32 av1_s72ph_0025ac28(u16 id, u16 mask) {
#if defined(__mips__)
    return (av1_s72ph_gp_00428b10[id].f74 & mask) != 0U;
#else
    const u8 *arr = (const u8 *)av1_s72ph_gp_00428b10;
    if (arr == NULL) { return 0; }
    return (AV1_RD_U16(arr + (s32)id * 0x80, 0x74) & mask) != 0U;
#endif
}

/* 0x0025cc00 (64B) */
void av1_s72ph_0025cc00(u16 id, s32 clear_only) {
    if (id != 0U) {
#if defined(__mips__)
        u64 v = av1_s72ph_gp_00428b10[id].f10 & ~3ULL;
        av1_s72ph_gp_00428b10[id].f10 = v;
        if (clear_only == 0) {
            av1_s72ph_gp_00428b10[id].f10 = v | 1ULL;
        }
#else
        u8 *arr = (u8 *)av1_s72ph_gp_00428b10;
        if (arr != NULL) {
            u8 *slot = arr + (s32)id * 0x80;
            u64 v = AV1_RD_U64(slot, 0x10) & ~3ULL;
            AV1_WR_U64(slot, 0x10, v);
            if (clear_only == 0) {
                AV1_WR_U64(slot, 0x10, v | 1ULL);
            }
        }
#endif
    }
}

/* 0x0025cc40 (64B) */
void av1_s72ph_0025cc40(u16 id, s32 clear_only) {
    if (id != 0U) {
#if defined(__mips__)
        u64 v = av1_s72ph_gp_00428b10[id].f10 & ~12ULL;
        av1_s72ph_gp_00428b10[id].f10 = v;
        if (clear_only == 0) {
            av1_s72ph_gp_00428b10[id].f10 = v | 4ULL;
        }
#else
        u8 *arr = (u8 *)av1_s72ph_gp_00428b10;
        if (arr != NULL) {
            u8 *slot = arr + (s32)id * 0x80;
            u64 v = AV1_RD_U64(slot, 0x10) & ~12ULL;
            AV1_WR_U64(slot, 0x10, v);
            if (clear_only == 0) {
                AV1_WR_U64(slot, 0x10, v | 4ULL);
            }
        }
#endif
    }
}

