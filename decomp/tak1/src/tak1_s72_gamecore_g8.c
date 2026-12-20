#include "ps2_types.h"

/* Tak 1 (SLUS-20519) Sprint 7.2 GameCore/Cutscene (-G8 -fno-common). */

typedef struct {
    u32 f0;
    u32 f4;
    u32 f8;
    u32 fc;
    s32 f10;
    u32 f14;
    u32 f18;
} Av1S72GcG83DED38;

typedef struct {
    u32 f0;
    s32 f4;
    s32 f8;
    u8 padc[4];
    s16 f10;
    s16 pad12;
} Av1S72GcG800434930;

typedef struct {
    u32 f0;
    u32 pad[4];
} Av1S72GcG8LuiU32;

#if !defined(__mips__)
#include <string.h>

typedef struct {
    uintptr_t key;
    u8 *val;
    u32 lo32;
    u8 used;
} Av1S72G8PtrSlot;

enum { AV1_S72G8_PTR_TAB_CAP = 512 };
static Av1S72G8PtrSlot av1_s72gc_g8_ptr_tab[AV1_S72G8_PTR_TAB_CAP];
static u32 av1_s72gc_g8_ptr_next = 0U;

static inline u8 *av1_s72gc_ptr32_read_g8(const void *base, s32 off) {
    uintptr_t key;
    u32 raw32 = 0U;
    u32 i;
    if (base == NULL) {
        return NULL;
    }
    memcpy(&raw32, (const u8 *)base + off, sizeof(raw32));
    if (raw32 == 0U) {
        return NULL;
    }
    key = (uintptr_t)((const u8 *)base + off);
    for (i = 0U; i < (u32)AV1_S72G8_PTR_TAB_CAP; i++) {
        if (av1_s72gc_g8_ptr_tab[i].used != 0U &&
            av1_s72gc_g8_ptr_tab[i].key == key &&
            av1_s72gc_g8_ptr_tab[i].lo32 == raw32) {
            return av1_s72gc_g8_ptr_tab[i].val;
        }
    }
    return NULL;
}

static inline void av1_s72gc_ptr32_write_g8(void *base, s32 off, const void *p) {
    uintptr_t key;
    u32 lo32;
    u32 i;
    if (base == NULL) {
        return;
    }
    key = (uintptr_t)((const u8 *)base + off);
    lo32 = (u32)(uintptr_t)p;
    memcpy((u8 *)base + off, &lo32, sizeof(lo32));
    for (i = 0U; i < (u32)AV1_S72G8_PTR_TAB_CAP; i++) {
        if (av1_s72gc_g8_ptr_tab[i].used != 0U && av1_s72gc_g8_ptr_tab[i].key == key) {
            av1_s72gc_g8_ptr_tab[i].val = (u8 *)(uintptr_t)p;
            av1_s72gc_g8_ptr_tab[i].lo32 = lo32;
            return;
        }
    }
    for (i = 0U; i < (u32)AV1_S72G8_PTR_TAB_CAP; i++) {
        if (av1_s72gc_g8_ptr_tab[i].used == 0U) {
            av1_s72gc_g8_ptr_tab[i].key = key;
            av1_s72gc_g8_ptr_tab[i].val = (u8 *)(uintptr_t)p;
            av1_s72gc_g8_ptr_tab[i].lo32 = lo32;
            av1_s72gc_g8_ptr_tab[i].used = 1U;
            return;
        }
    }
    av1_s72gc_g8_ptr_tab[av1_s72gc_g8_ptr_next].key = key;
    av1_s72gc_g8_ptr_tab[av1_s72gc_g8_ptr_next].val = (u8 *)(uintptr_t)p;
    av1_s72gc_g8_ptr_tab[av1_s72gc_g8_ptr_next].lo32 = lo32;
    av1_s72gc_g8_ptr_tab[av1_s72gc_g8_ptr_next].used = 1U;
    av1_s72gc_g8_ptr_next = (av1_s72gc_g8_ptr_next + 1U) & (u32)(AV1_S72G8_PTR_TAB_CAP - 1);
}

static inline s16 av1_s72gc_g8_rd_s16(const void *b, s32 o) { s16 v; if (b == NULL) return 0; memcpy(&v, (const u8 *)b + o, sizeof(v)); return v; }
static inline u8 av1_s72gc_g8_rd_u8(const void *b, s32 o) { if (b == NULL) return 0U; return *((const u8 *)b + o); }
static inline void av1_s72gc_g8_wr_u32(void *b, s32 o, u32 v) { if (b != NULL) memcpy((u8 *)b + o, &v, sizeof(v)); }
static inline void av1_s72gc_g8_wr_s32(void *b, s32 o, s32 v) { if (b != NULL) memcpy((u8 *)b + o, &v, sizeof(v)); }
static inline void av1_s72gc_g8_wr_u8(void *b, s32 o, u8 v) { if (b != NULL) *((u8 *)b + o) = v; }

typedef void (*Av1S72G8V0Fn)(void *self);
typedef void (*Av1S72G8V1SFn)(void *self, s32 a1);
static inline Av1S72G8V0Fn av1_s72gc_g8_fn_v0(const void *vt, s32 o) { Av1S72G8V0Fn fn; if (vt == NULL) return NULL; memcpy(&fn, (const u8 *)vt + o, sizeof(fn)); return fn; }
static inline Av1S72G8V1SFn av1_s72gc_g8_fn_v1s(const void *vt, s32 o) { Av1S72G8V1SFn fn; if (vt == NULL) return NULL; memcpy(&fn, (const u8 *)vt + o, sizeof(fn)); return fn; }

#define AV1_S72G8_RD_PTR(b, o)       av1_s72gc_ptr32_read_g8((b), (o))
#define AV1_S72G8_WR_PTR(b, o, v)    av1_s72gc_ptr32_write_g8((b), (o), (v))
#define AV1_S72G8_RD_S16(b, o)       av1_s72gc_g8_rd_s16((b), (o))
#define AV1_S72G8_RD_U8(b, o)        av1_s72gc_g8_rd_u8((b), (o))
#define AV1_S72G8_WR_U32(b, o, v)    av1_s72gc_g8_wr_u32((b), (o), (v))
#define AV1_S72G8_WR_S32(b, o, v)    av1_s72gc_g8_wr_s32((b), (o), (v))
#define AV1_S72G8_WR_U8(b, o, v)     av1_s72gc_g8_wr_u8((b), (o), (v))
#define AV1_S72G8_VCALL_V0(vt, o)    av1_s72gc_g8_fn_v0((vt), (o))
#define AV1_S72G8_VCALL_V1S(vt, o)   av1_s72gc_g8_fn_v1s((vt), (o))
#else
typedef void (*Av1S72G8V0Fn)(void *self);
typedef void (*Av1S72G8V1SFn)(void *self, s32 a1);
#define AV1_S72G8_RD_PTR(b, o)       (*(u8 **)((u8 *)(b) + (o)))
#define AV1_S72G8_WR_PTR(b, o, v)    (*(const void **)((u8 *)(b) + (o)) = (const void *)(v))
#define AV1_S72G8_RD_S16(b, o)       (*(s16 *)((const u8 *)(b) + (o)))
#define AV1_S72G8_RD_U8(b, o)        (*(u8 *)((const u8 *)(b) + (o)))
#define AV1_S72G8_WR_U32(b, o, v)    (*(u32 *)((u8 *)(b) + (o)) = (v))
#define AV1_S72G8_WR_S32(b, o, v)    (*(s32 *)((u8 *)(b) + (o)) = (v))
#define AV1_S72G8_WR_U8(b, o, v)     (*(u8 *)((u8 *)(b) + (o)) = (v))
#define AV1_S72G8_VCALL_V0(vt, o)    (*(Av1S72G8V0Fn *)((const u8 *)(vt) + (o)))
#define AV1_S72G8_VCALL_V1S(vt, o)   (*(Av1S72G8V1SFn *)((const u8 *)(vt) + (o)))
#endif

extern Av1S72GcG83DED38 av1_s72gc_ro_003ded38[];
extern u8 av1_s72gc_ro_003efe70[];
extern u8 av1_s72gc_ro_003f0ed0[];
extern u8 av1_s72gc_ro_00407b38[];
extern u8 av1_s72gc_ro_00421b50[];
extern u8 *av1_s72gc_gp_00421628;
extern u8 av1_s72gc_gp_00421634;
extern u8 av1_s72gc_gp_00421635;
extern u8 *av1_s72gc_gp_00421f38;
extern Av1S72GcG8LuiU32 av1_s72gc_lui_004345a0;
extern Av1S72GcG8LuiU32 av1_s72gc_lui_00434934;
extern Av1S72GcG800434930 av1_s72gc_g_00434930;

extern s32 av1_s72gc_c_00121418_ip(void *);
extern void av1_s72gc_c_00123278_vp(void *);
extern void av1_s72gc_c_00123920_vppp(void *, const void *, void *);
extern void av1_s72gc_c_00138808_vpuu(void *, u32, u32);
extern void av1_s72gc_c_00140410_vp(void *);
extern void av1_s72gc_c_001c34d0_vp(void *);
extern void *av1_s72gc_c_0028c110_ppu(void *, u32, u32);
extern void av1_s72gc_c_0033b730_vpu(void *, u32);
extern void av1_s72gc_c_0033b8c0_vp(void *);
extern void av1_s72gc_c_00340ea8_vp(void *);
extern void av1_s72gc_c_00340f18_vp(void *);
extern s32 av1_s72gc_c_00385298_ipp(const void *, const void *);

void av1_s72gc_0012fe58(u8 *a0) {
    u8 *vt;
#if !defined(__mips__)
    if (a0 == NULL) {
        return;
    }
#endif
    AV1_S72G8_WR_U8(a0, 0x1b0, 0U);
    vt = AV1_S72G8_RD_PTR(a0, 0x1a0);
#if !defined(__mips__)
    if (vt != NULL && AV1_S72G8_VCALL_V0(vt, 0x1bc) != NULL)
#endif
    {
        AV1_S72G8_VCALL_V0(vt, 0x1bc)(a0 + AV1_S72G8_RD_S16(vt, 0x1b8));
    }
    if (AV1_S72G8_RD_U8(a0, 0xa028) != 0U) {
        u8 *g = av1_s72gc_gp_00421f38;
#if !defined(__mips__)
        if (g == NULL || AV1_S72G8_RD_PTR(g, 0x38d8) == NULL) {
            return;
        }
#endif
        av1_s72gc_c_00340ea8_vp(AV1_S72G8_RD_PTR(g, 0x38d8) + 0x807f0);
        AV1_S72G8_WR_U8(a0, 0xa028, 0U);
    }
}

void av1_s72gc_00140070(u8 *a0) {
    u8 *g;
#if !defined(__mips__)
    u8 *p;
    if (a0 == NULL) {
        return;
    }
#endif
    av1_s72gc_g_00434930.f8 = av1_s72gc_g_00434930.f4;
    if (av1_s72gc_gp_00421635 != 0U) {
#if !defined(__mips__)
        p = AV1_S72G8_RD_PTR(a0, 0x21c);
        if (p != NULL) {
            AV1_S72G8_WR_U32(p, 0x20, 3U);
        }
#else
        AV1_S72G8_WR_U32(AV1_S72G8_RD_PTR(a0, 0x21c), 0x20, 3U);
#endif
    } else {
#if !defined(__mips__)
        p = AV1_S72G8_RD_PTR(a0, 0x21c);
        if (p != NULL) {
            AV1_S72G8_WR_U32(p, 0x20, 1U);
        }
#else
        AV1_S72G8_WR_U32(AV1_S72G8_RD_PTR(a0, 0x21c), 0x20, 1U);
#endif
    }
    g = av1_s72gc_gp_00421628;
    av1_s72gc_g_00434930.f4 = 33U;
#if !defined(__mips__)
    if (g != NULL)
#endif
    {
        AV1_S72G8_WR_U32(g, 0xb4, 0U);
        AV1_S72G8_WR_U8(g, 0xb8, 0U);
    }
    av1_s72gc_gp_00421634 = 0U;
    av1_s72gc_c_00138808_vpuu(a0, 33U, 0U);
}

void av1_s72gc_00122218(u8 *a0) {
    s32 r;
#if !defined(__mips__)
    if (a0 == NULL) {
        return;
    }
#endif
    av1_s72gc_g_00434930.f4 = -1;
    av1_s72gc_g_00434930.f8 = -1;
    r = av1_s72gc_c_00121418_ip(av1_s72gc_gp_00421628);
    AV1_S72G8_WR_S32(a0, 0xd0, r);
    av1_s72gc_g_00434930.f10 = (s16)r;
    AV1_S72G8_WR_U32(a0, 0xc8, 0U);
    AV1_S72G8_WR_U32(a0, 0xec, 0U);
    AV1_S72G8_WR_U32(a0, 0xdc, 0U);
    AV1_S72G8_WR_U32(a0, 0xd8, 1U);
    av1_s72gc_c_00123920_vppp(a0 + 0x104, av1_s72gc_ro_00421b50, AV1_S72G8_RD_PTR(a0, 0x51e4));
}

void av1_s72gc_001401e0(u8 *a0, s32 a1) {
    u8 *p = av1_s72gc_gp_00421628;
#if !defined(__mips__)
    u8 *sub;
    if (a0 == NULL || p == NULL) {
        return;
    }
    sub = AV1_S72G8_RD_PTR(a0, 0x21c);
    if (sub != NULL) {
        AV1_S72G8_WR_U32(sub, 0x20, 5U);
    }
#else
    AV1_S72G8_WR_U32(AV1_S72G8_RD_PTR(a0, 0x21c), 0x20, 5U);
#endif
    av1_s72gc_c_00123278_vp(p + 0x104);
    av1_s72gc_c_001c34d0_vp(&av1_s72gc_lui_004345a0);
    av1_s72gc_c_00140410_vp(AV1_S72G8_RD_PTR(av1_s72gc_gp_00421628, 0x51e0));
    if (a1 != 0) {
        av1_s72gc_c_00138808_vpuu(a0, av1_s72gc_lui_00434934.f0, 0U);
    }
}

void av1_s72gc_00126448(u8 *a0) {
    u8 *p;
#if !defined(__mips__)
    if (a0 == NULL) {
        return;
    }
#endif
    p = AV1_S72G8_RD_PTR(a0, 0x77ad0);
    if (p != NULL) {
        u8 *vt = AV1_S72G8_RD_PTR(p, 0x1a0);
#if !defined(__mips__)
        if (vt != NULL && AV1_S72G8_VCALL_V1S(vt, 0xc) != NULL)
#endif
        {
            AV1_S72G8_VCALL_V1S(vt, 0xc)(p + AV1_S72G8_RD_S16(vt, 0x8), 3);
        }
    }
    AV1_S72G8_WR_PTR(a0, 0x77ad0, NULL);
}

void av1_s72gc_0011c698(u8 *a0, u32 a1) {
#if !defined(__mips__)
    if (a0 == NULL) {
        return;
    }
#endif
    AV1_S72G8_WR_PTR(a0, 0x1a0, av1_s72gc_ro_00407b38);
    av1_s72gc_c_0033b8c0_vp(a0);
    av1_s72gc_c_0033b730_vpu(a0 + 0xb340, 2U);
    av1_s72gc_c_0033b730_vpu(a0, a1);
}

void av1_s72gc_00128310(u8 *a0) {
#if !defined(__mips__)
    if (a0 == NULL) {
        return;
    }
#endif
    AV1_S72G8_WR_U8(a0, 0x77ad9, 0U);
    av1_s72gc_c_00340f18_vp(a0 + 0x29970);
    av1_s72gc_c_00340f18_vp(a0 + 0x293f0);
    av1_s72gc_c_00340f18_vp(a0 + 0x28e70);
}

void av1_s72gc_00130c78(u8 *a0, void *a1) {
    u8 *vt;
    void *r;
#if !defined(__mips__)
    if (a0 == NULL) {
        return;
    }
#endif
    vt = AV1_S72G8_RD_PTR(a0, 0x1a0);
#if !defined(__mips__)
    if (vt == NULL || AV1_S72G8_VCALL_V0(vt, 0x354) == NULL) {
        return;
    }
#endif
    AV1_S72G8_VCALL_V0(vt, 0x354)(a0 + AV1_S72G8_RD_S16(vt, 0x350));
    r = av1_s72gc_c_0028c110_ppu(a1, 0U, 0U);
    AV1_S72G8_WR_PTR(a0, 0xa1e0, r);
}

void av1_s72gc_001149b8(u8 *a0, void *a1) {
    u8 *vt;
    void *r;
#if !defined(__mips__)
    if (a0 == NULL) {
        return;
    }
#endif
    vt = AV1_S72G8_RD_PTR(a0, 0x1a0);
#if !defined(__mips__)
    if (vt == NULL || AV1_S72G8_VCALL_V0(vt, 0x354) == NULL) {
        return;
    }
#endif
    AV1_S72G8_VCALL_V0(vt, 0x354)(a0 + AV1_S72G8_RD_S16(vt, 0x350));
    r = av1_s72gc_c_0028c110_ppu(a1, 0U, 0U);
    AV1_S72G8_WR_PTR(a0, 0x49c74, r);
}

void av1_s72gc_0012bab8(u8 *a0) {
    u8 *vt;
#if !defined(__mips__)
    if (a0 == NULL) {
        return;
    }
#endif
    vt = AV1_S72G8_RD_PTR(a0, 0x1a0);
#if !defined(__mips__)
    if (vt != NULL && AV1_S72G8_VCALL_V0(vt, 0x354) != NULL)
#endif
    {
        AV1_S72G8_VCALL_V0(vt, 0x354)(a0 + AV1_S72G8_RD_S16(vt, 0x350));
    }
    AV1_S72G8_WR_PTR(a0, 0x1b0, av1_s72gc_c_0028c110_ppu(av1_s72gc_ro_003efe70, 0U, 0U));
    AV1_S72G8_WR_PTR(a0, 0x1bc, av1_s72gc_c_0028c110_ppu(av1_s72gc_ro_003f0ed0, 0U, 0U));
}

s32 av1_s72gc_00122298(void *a0, const void *a1) {
    s32 i;
    Av1S72GcG83DED38 *p = av1_s72gc_ro_003ded38;
    (void)a0;
    for (i = 0; i < 54; i++) {
        if (av1_s72gc_c_00385298_ipp(AV1_S72G8_RD_PTR(p, 0), a1) == 0) {
            return i;
        }
        p++;
    }
    return -1;
}
