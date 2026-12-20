#include "ps2_types.h"

/* Tak 1 (SLUS-20519) Sprint 7 Cutscene/Devices (-G0 -fno-common). */

typedef struct {
    u32 lo;
    u32 hi;
} Av1S7G0U64Pair;

#if !defined(__mips__)
#include <string.h>

typedef struct { u64 lo, hi; } av1_s7gc_u128;

typedef struct {
    uintptr_t key;
    u8 *val;
    u32 lo32;
    u8 used;
} Av1S7G0PtrSlot;

enum { AV1_S7G0_PTR_TAB_CAP = 256 };
static Av1S7G0PtrSlot av1_s7gc_g0_ptr_tab[AV1_S7G0_PTR_TAB_CAP];
static u32 av1_s7gc_g0_ptr_next = 0U;

static inline u8 *av1_s7gc_g0_rd_ptr32(const void *base, s32 off) {
    uintptr_t key;
    u32 lo32;
    void *vp;
    u32 i;
    if (base == NULL) {
        return NULL;
    }
    key = (uintptr_t)((const u8 *)base + off);
    memcpy(&lo32, (const u8 *)base + off, sizeof(lo32));
    for (i = 0U; i < (u32)AV1_S7G0_PTR_TAB_CAP; i++) {
        if (av1_s7gc_g0_ptr_tab[i].used != 0U &&
            av1_s7gc_g0_ptr_tab[i].key == key &&
            av1_s7gc_g0_ptr_tab[i].lo32 == lo32) {
            return av1_s7gc_g0_ptr_tab[i].val;
        }
    }
    if (lo32 == 0U) {
        return NULL;
    }
    memcpy(&vp, (const u8 *)base + off, sizeof(vp));
    return (u8 *)vp;
}
static inline void av1_s7gc_g0_wr_ptr32(void *base, s32 off, const void *p) {
    uintptr_t key;
    u32 lo32;
    u32 i;
    if (base == NULL) {
        return;
    }
    key = (uintptr_t)((const u8 *)base + off);
    lo32 = (u32)(uintptr_t)p;
    memcpy((u8 *)base + off, &lo32, sizeof(lo32));
    for (i = 0U; i < (u32)AV1_S7G0_PTR_TAB_CAP; i++) {
        if (av1_s7gc_g0_ptr_tab[i].used != 0U && av1_s7gc_g0_ptr_tab[i].key == key) {
            av1_s7gc_g0_ptr_tab[i].val = (u8 *)(uintptr_t)p;
            av1_s7gc_g0_ptr_tab[i].lo32 = lo32;
            return;
        }
    }
    for (i = 0U; i < (u32)AV1_S7G0_PTR_TAB_CAP; i++) {
        if (av1_s7gc_g0_ptr_tab[i].used == 0U) {
            av1_s7gc_g0_ptr_tab[i].key = key;
            av1_s7gc_g0_ptr_tab[i].val = (u8 *)(uintptr_t)p;
            av1_s7gc_g0_ptr_tab[i].lo32 = lo32;
            av1_s7gc_g0_ptr_tab[i].used = 1U;
            return;
        }
    }
    av1_s7gc_g0_ptr_tab[av1_s7gc_g0_ptr_next].key = key;
    av1_s7gc_g0_ptr_tab[av1_s7gc_g0_ptr_next].val = (u8 *)(uintptr_t)p;
    av1_s7gc_g0_ptr_tab[av1_s7gc_g0_ptr_next].lo32 = lo32;
    av1_s7gc_g0_ptr_tab[av1_s7gc_g0_ptr_next].used = 1U;
    av1_s7gc_g0_ptr_next = (av1_s7gc_g0_ptr_next + 1U) & (u32)(AV1_S7G0_PTR_TAB_CAP - 1);
}
static inline s16 av1_s7gc_g0_rd_s16(const void *base, s32 off) {
    s16 v;
    memcpy(&v, (const u8 *)base + off, sizeof(v));
    return v;
}
typedef void (*Av1S7G0Void0Fn)(void *self);
typedef void (*Av1S7G0Void1Fn)(void *self, s32 a1);
typedef void (*Av1S7G0VoidU64Fn)(void *self, Av1S7G0U64Pair a1);
typedef u64 (*Av1S7G0U64Ret0Fn)(void *self);
typedef f32 (*Av1S7G0Flt1U128Fn)(void *self, av1_s7gc_u128 a1);
static inline Av1S7G0Void0Fn av1_s7gc_g0_rdfn_v0(const void *vt, s32 off) {
    Av1S7G0Void0Fn fn;
    memcpy(&fn, (const u8 *)vt + off, sizeof(fn));
    return fn;
}
static inline Av1S7G0Void1Fn av1_s7gc_g0_rdfn_v1(const void *vt, s32 off) {
    Av1S7G0Void1Fn fn;
    memcpy(&fn, (const u8 *)vt + off, sizeof(fn));
    return fn;
}
static inline Av1S7G0VoidU64Fn av1_s7gc_g0_rdfn_vu64(const void *vt, s32 off) {
    Av1S7G0VoidU64Fn fn;
    memcpy(&fn, (const u8 *)vt + off, sizeof(fn));
    return fn;
}
static inline Av1S7G0U64Ret0Fn av1_s7gc_g0_rdfn_u64_0(const void *vt, s32 off) {
    Av1S7G0U64Ret0Fn fn;
    memcpy(&fn, (const u8 *)vt + off, sizeof(fn));
    return fn;
}
static inline Av1S7G0Flt1U128Fn av1_s7gc_g0_rdfn_f1q(const void *vt, s32 off) {
    Av1S7G0Flt1U128Fn fn;
    memcpy(&fn, (const u8 *)vt + off, sizeof(fn));
    return fn;
}
#define AV1_S7G0_INLINE             static inline
#define AV1_S7G0_RD_PTR(b, o)       av1_s7gc_g0_rd_ptr32((b), (o))
#define AV1_S7G0_WR_PTR(b, o, v)    av1_s7gc_g0_wr_ptr32((b), (o), (v))
#define AV1_S7G0_RD_S16(b, o)       av1_s7gc_g0_rd_s16((b), (o))
#define AV1_S7G0_RD_U128(b, o, dst) memcpy(&(dst), (const u8 *)(b) + (o), sizeof(dst))
#define AV1_S7G0_RD_PTR_ARR(b, f, i) av1_s7gc_g0_rd_ptr32((const u8 *)(b) + 4, (i) * 4)
#define AV1_S7G0_WR_PTR_ARR(b, f, i, v) av1_s7gc_g0_wr_ptr32((u8 *)(b) + 4, (i) * 4, (v))
#define AV1_S7G0_RD_PTR_F0_ARR(b, i) av1_s7gc_g0_rd_ptr32((const u8 *)(b) + 0xf0, (i) * 4)
#define AV1_S7G0_VCALL_V0(vt, o)    (av1_s7gc_g0_rdfn_v0((vt), (o)))
#define AV1_S7G0_VCALL_V1(vt, o)    (av1_s7gc_g0_rdfn_v1((vt), (o)))
#define AV1_S7G0_VCALL_VU64(vt, o)  (av1_s7gc_g0_rdfn_vu64((vt), (o)))
#define AV1_S7G0_VCALL_U64_0(vt, o) (av1_s7gc_g0_rdfn_u64_0((vt), (o)))
#define AV1_S7G0_VCALL_F1Q(vt, o)   (av1_s7gc_g0_rdfn_f1q((vt), (o)))
#else
typedef unsigned int av1_s7gc_u128 __attribute__((mode(TI)));
typedef void (*Av1S7G0Void0Fn)(void *self);
typedef void (*Av1S7G0Void1Fn)(void *self, s32 a1);
typedef void (*Av1S7G0VoidU64Fn)(void *self, Av1S7G0U64Pair a1);
typedef u64 (*Av1S7G0U64Ret0Fn)(void *self);
typedef f32 (*Av1S7G0Flt1U128Fn)(void *self, av1_s7gc_u128 a1);
#define AV1_S7G0_INLINE             static __inline__
#define AV1_S7G0_RD_PTR(b, o)       (*(u8 **)((u8 *)(b) + (o)))
#define AV1_S7G0_WR_PTR(b, o, v)    (*(const void **)((u8 *)(b) + (o)) = (const void *)(v))
#define AV1_S7G0_RD_S16(b, o)       (*(s16 *)((const u8 *)(b) + (o)))
#define AV1_S7G0_RD_U128(b, o, dst) ((dst) = *(av1_s7gc_u128 *)((const u8 *)(b) + (o)))
#define AV1_S7G0_RD_PTR_ARR(b, f, i) ((b)->f[(i)])
#define AV1_S7G0_WR_PTR_ARR(b, f, i, v) ((b)->f[(i)] = (u8 *)(v))
#define AV1_S7G0_RD_PTR_F0_ARR(b, i) (((Av1S7Gc15F4E8Sub *)(b))->f0[(i)])
#define AV1_S7G0_VCALL_V0(vt, o)    (*(Av1S7G0Void0Fn *)((const u8 *)(vt) + (o)))
#define AV1_S7G0_VCALL_V1(vt, o)    (*(Av1S7G0Void1Fn *)((const u8 *)(vt) + (o)))
#define AV1_S7G0_VCALL_V3(vt, o)    (*(Av1S7G0Void3Fn *)((const u8 *)(vt) + (o)))
#define AV1_S7G0_VCALL_VP(vt, o)    (*(Av1S7G0VoidPFn *)((const u8 *)(vt) + (o)))
#define AV1_S7G0_VCALL_VU64(vt, o)  (*(Av1S7G0VoidU64Fn *)((const u8 *)(vt) + (o)))
#define AV1_S7G0_VCALL_I1(vt, o)    (*(Av1S7G0Int1Fn *)((const u8 *)(vt) + (o)))
#define AV1_S7G0_VCALL_I2(vt, o)    (*(Av1S7G0Int2Fn *)((const u8 *)(vt) + (o)))
#define AV1_S7G0_VCALL_P1(vt, o)    (*(Av1S7G0Ptr1Fn *)((const u8 *)(vt) + (o)))
#define AV1_S7G0_VCALL_U64_0(vt, o) (*(Av1S7G0U64Ret0Fn *)((const u8 *)(vt) + (o)))
#define AV1_S7G0_VCALL_F1Q(vt, o)   (*(Av1S7G0Flt1U128Fn *)((const u8 *)(vt) + (o)))
#endif

typedef struct {
    av1_s7gc_u128 q[11];
} Av1S7Gc0014Slot;

typedef struct {
    u32 f0;
    u8 *f4[1];
} Av1S7Gc151868;

typedef struct {
    u8 pad0[0xf0];
    u8 *f0[1];
} Av1S7Gc15F4E8Sub;

typedef struct {
    u32 f0;
    u32 f4;
    u8 pad8[0xd];
    u8 f15;
    u8 pad16[16];
} Av1S7Gc00434930;

extern u8 av1_s7gc_ro_003f01f8[];
extern u8 av1_s7gc_ro_003f3a58[];
extern u8 av1_s7gc_ro_003f3a70[];
extern u8 av1_s7gc_g_003ff5b0[];
extern u8 av1_s7gc_g_00404ca8[];
extern u8 av1_s7gc_g_00405860[];
extern u8 av1_s7gc_g_00420f48[];
extern u8 av1_s7gc_g_00420f58[];
extern u8 *av1_s7gc_g_00421628;
extern u8 av1_s7gc_g_00422ef8[];
extern u8 av1_s7gc_g_00423130[];
extern u8 av1_s7gc_g_00423150[];
extern u8 av1_s7gc_g_00423160[];
extern u8 *av1_s7gc_g_0042a8f8;
extern u8 *av1_s7gc_g_0042a8fc;
extern u8 *av1_s7gc_g_0042b988;
extern u8 av1_s7gc_g_0042cf10[];
extern Av1S7Gc00434930 av1_s7gc_g_00434930;
extern u8 av1_s7gc_g_00444350[];
extern Av1S7G0U64Pair av1_s7gc_g_00420f88;

extern void *av1_s7gc_c_00107fd8_pp(void *);
extern void av1_s7gc_c_001080e0_vp(void *);
extern void *av1_s7gc_c_0010fad8_ppu(void *, u32);
extern void av1_s7gc_c_0011a348_vp(void *);
extern void av1_s7gc_c_0011c640_vp(void *);
extern void av1_s7gc_c_0012f4d0_vp(void *);
extern u32 av1_s7gc_c_001404b0_up(void *);
extern void av1_s7gc_c_00140518_vp(void *);
extern s32 av1_s7gc_c_00140578_ip(void *);
extern s32 av1_s7gc_c_00140670_ips(void *, s32);
extern void av1_s7gc_c_00140840_vpi(void *, u32);
extern void av1_s7gc_c_00140a80_vp(void *);
extern s32 av1_s7gc_c_001415f8_ippp(void *, void *, void *);
extern void av1_s7gc_c_0014c2c8_vpi(void *, s32);
extern void *av1_s7gc_c_0014fbf8_vp(void *);
extern void *av1_s7gc_c_0014fc30_vp(void *);
extern void *av1_s7gc_c_00151690_ppi(void *, s32);
extern void av1_s7gc_c_00151730_vp(void *);
extern u32 av1_s7gc_c_001517a8_p(void *);
extern u32 av1_s7gc_c_00151828_pi(void *);
extern u32 av1_s7gc_c_00151828_pip(void *, void *);
extern u32 av1_s7gc_c_00151868_pi(void *, s32);
extern void *av1_s7gc_c_00151cc8_p0(void);
extern void *av1_s7gc_c_00151d68_pp(void *, void *);
extern void av1_s7gc_c_00151db0_vp(void *, void *);
extern void av1_s7gc_c_001b93c0_pi(void *, s32);
extern void av1_s7gc_c_001c21a8_pi(void *, s32);
extern void av1_s7gc_c_001c42c8_vi(s32);
extern void av1_s7gc_c_002174f0_vpp(void *, void *);
extern void *av1_s7gc_c_0021d158_pi(s32);
extern void av1_s7gc_c_0021d2b8_vp(void *);
extern void av1_s7gc_c_0021d348_vp(void *);
extern void av1_s7gc_c_00254bf8_v8i(s32, s32, s32, s32, s32, s32, s32, s32);
extern void av1_s7gc_c_00254cf8_v0(void);
extern void av1_s7gc_c_002c3688_vpp(void *, void *);
extern s32 av1_s7gc_c_002c4db0_ippi(void *, void *, s32);
extern u32 av1_s7gc_c_002c7210_upuuu(u32, u32, u32, u32);
extern void av1_s7gc_c_002884e8_v0(void);
extern void av1_s7gc_c_002bdf98_ppi(void *, void *, s32);
extern void av1_s7gc_c_002bdfe0_ppf(void *, void *, f32);
extern s32 av1_s7gc_c_002be098_i0(void);
extern s32 av1_s7gc_c_002be098_ipp(void *, void *);
extern void *av1_s7gc_c_002be098_pp(void *, void *);
extern void av1_s7gc_c_0030ba78_vppp(void *, void *, void *);
extern s8 *av1_s7gc_c_0030baa0_pppp(void *, void *, void *);
extern void *av1_s7gc_c_0030bb68_pp(void *);
extern void av1_s7gc_c_003355d8_vp(void *);
extern void *av1_s7gc_c_00336790_pp(void *);
extern void av1_s7gc_c_00339a40_vp(void *);
extern void av1_s7gc_c_0033aaa8_fpi(f32, void *, s32);
extern void av1_s7gc_c_0033b0f8_fpi(f32, void *, s32);
extern void av1_s7gc_c_0033b310_vpp(void *, void *);
extern s32 av1_s7gc_c_0033b3e0_ip(void *);
extern void *av1_s7gc_c_0033b5d0_pp(void *);
extern void av1_s7gc_c_0033bc00_vppi(void *, void *, s32);
extern void av1_s7gc_c_0033bd40_vp(void *);
extern void av1_s7gc_c_0033bfb8_vpp(void *, void *);
extern void av1_s7gc_c_0033c630_vpi(void *, s32);
extern void av1_s7gc_c_0033d468_vp(void *);
extern void av1_s7gc_c_0033d9c0_vp(void *);
extern void av1_s7gc_c_0033f410_vp(void *);
extern void av1_s7gc_c_0033f5a8_vpp(void *, void *);
extern void av1_s7gc_c_00340200_vpiiii(void *, s32, s32, s32, s32);
extern void av1_s7gc_c_00343a58_vp(void *);
extern void av1_s7gc_c_00343d20_vpp(void *, void *);
extern void av1_s7gc_c_0034ab30_vpp(void *, void *);
extern void av1_s7gc_c_0034b260_vppi(void *, void *, s32);
extern void av1_s7gc_c_00380c84_vppi(void *, void *, s32);
extern void av1_s7gc_c_00380e38_vpii(void *, s32, s32);

void av1_s7gc_00151530(u8 *a0, u32 a1) {
    u8 *p;
    u32 i = 0U;
#if !defined(__mips__)
    if (a0 == NULL) {
        return;
    }
#endif
    p = a0 + 4;
    do {
        void *f0 = AV1_S7G0_RD_PTR(a0, 0);
        i++;
        av1_s7gc_c_00151db0_vp(f0, p);
        p += 4;
    } while (i < 0x3fU);
    if ((a1 & 1U) != 0U) {
        av1_s7gc_c_0021d2b8_vp(a0);
    }
}

u32 av1_s7gc_001515b0(Av1S7Gc151868 *a0, void *a1) {
    s32 idx;
#if !defined(__mips__)
    if (a0 == NULL) {
        return 0U;
    }
#endif
    idx = (s32)av1_s7gc_c_00151828_pip(a0, a1);
    if (idx != 0x3f) {
        return av1_s7gc_c_00151868_pi(a0, idx);
    }
    {
        u32 slot = av1_s7gc_c_001517a8_p(a0);
        if (slot == 0U) {
            return 0U;
        }
#if !defined(__mips__)
        if (slot >= 0x3fU) {
            return 0U;
        }
#endif
        {
            u8 *item = (u8 *)av1_s7gc_c_00151d68_pp(AV1_S7G0_RD_PTR(a0, 0), a1);
            u32 res = (item != NULL);
            AV1_S7G0_WR_PTR_ARR(a0, f4, slot, item);
            return res;
        }
    }
}

void *av1_s7gc_00151640(Av1S7Gc151868 *a0) {
    s32 idx;
#if !defined(__mips__)
    if (a0 == NULL) {
        return NULL;
    }
#endif
    idx = (s32)av1_s7gc_c_00151828_pi(a0);
    if (idx == 0x3f) {
        *(s32 *)((u8 *)a0 + 0x100) = idx;
        return NULL;
    }
    *(s32 *)((u8 *)a0 + 0x100) = idx;
    return AV1_S7G0_RD_PTR_ARR(a0, f4, idx);
}

void *av1_s7gc_00151690(Av1S7Gc151868 *a0) {
    u32 idx;
#if !defined(__mips__)
    if (a0 == NULL) {
        return NULL;
    }
#endif
    idx = *(u32 *)((u8 *)a0 + 0x100);
    if (idx == 0x3fU) {
        return NULL;
    }
    if (AV1_S7G0_RD_PTR_ARR(a0, f4, idx) == NULL) {
        av1_s7gc_c_00151730_vp(a0);
    }
    return AV1_S7G0_RD_PTR_ARR(a0, f4, *(u32 *)((u8 *)a0 + 0x100));
}

void *av1_s7gc_00151730(Av1S7Gc151868 *a0) {
    u32 u2;
    u32 u4;
#if !defined(__mips__)
    u32 steps = 0U;
    if (a0 == NULL) {
        return NULL;
    }
#endif
    u2 = *(u32 *)((u8 *)a0 + 0x100) + 1U;
    u4 = (u2 < 0x3fU) ? u2 : 1U;
    do {
        u8 *p = AV1_S7G0_RD_PTR_ARR(a0, f4, u4);
        if (p != NULL && *(s32 *)(p + 4) != 0) {
            *(u32 *)((u8 *)a0 + 0x100) = u4;
            return AV1_S7G0_RD_PTR_ARR(a0, f4, u4);
        }
        u4 = (u4 + 1U < 0x3fU) ? (u4 + 1U) : 1U;
#if !defined(__mips__)
        steps++;
    } while (u4 != *(u32 *)((u8 *)a0 + 0x100) && steps < 0x3fU);
#else
    } while (u4 != *(u32 *)((u8 *)a0 + 0x100));
#endif
    return NULL;
}

u32 av1_s7gc_00151828(u8 *a0, s32 a1) {
    u32 i;
    u8 *p;
#if !defined(__mips__)
    if (a0 == NULL) {
        return 0x3fU;
    }
#endif
    p = a0 + 4;
    for (i = 0U; i < 0x3fU; i++) {
        u8 *q = AV1_S7G0_RD_PTR(p, 0);
        if (q != NULL) {
            u8 *qq = AV1_S7G0_RD_PTR(q, 0);
#if !defined(__mips__)
            if (qq != NULL && *(s32 *)qq == a1) {
                return i;
            }
#else
            if (*(s32 *)qq == a1) {
                return i;
            }
#endif
        }
        p += 4;
    }
    return i;
}

s32 av1_s7gc_00151868(Av1S7Gc151868 *a0, s32 a1) {
    u8 *p;
#if !defined(__mips__)
    if (a0 == NULL || a1 < 0 || a1 >= 0x3f) {
        return 0;
    }
#endif
    if (a1 == 0) {
        goto ret0;
    }
    p = AV1_S7G0_RD_PTR_ARR(a0, f4, a1);
    if (p == NULL) {
    ret0:
        return 0;
    }
#if !defined(__mips__)
    if (AV1_S7G0_RD_PTR(p, 0) == NULL) {
        return 0;
    }
#endif
    *(s32 *)(p + 4) = *(s32 *)(AV1_S7G0_RD_PTR(p, 0) + 0x50);
    return 1;
}

u64 av1_s7gc_00151d68(void) {
    u8 *p = (u8 *)av1_s7gc_c_00151cc8_p0();
    if (p == NULL) {
        return 0ULL;
    }
    {
        u8 *vt = AV1_S7G0_RD_PTR(p, 0x60);
        s16 off;
#if !defined(__mips__)
        if (vt == NULL || AV1_S7G0_VCALL_U64_0(vt, 0x24) == NULL) {
            return 0ULL;
        }
#endif
        off = AV1_S7G0_RD_S16(vt, 0x20);
        return AV1_S7G0_VCALL_U64_0(vt, 0x24)(p + off);
    }
}

AV1_S7G0_INLINE u8 *av1_s7gc_1533_elem(u8 *hdr, s32 idx) {
    if (idx < 0) {
        idx = *(s32 *)(hdr + 4) - 1;
    } else if (idx >= *(s32 *)(hdr + 4)) {
        return NULL;
    }
    return AV1_S7G0_RD_PTR(hdr, 0) + idx * 0x24;
}

s32 av1_s7gc_001533b0(void *a0, s32 a1) {
    u8 *el;
    s32 *p;
    s32 sum;
    s32 i;
#if !defined(__mips__)
    if (a0 == NULL) {
        return 0;
    }
#endif
    if (*((u8 *)a0 + 4) == 0U) {
        return 0;
    }
#if !defined(__mips__)
    if (AV1_S7G0_RD_PTR(a0, 0) == NULL) {
        return 0;
    }
#endif
    el = av1_s7gc_1533_elem(AV1_S7G0_RD_PTR(a0, 0), a1);
#if !defined(__mips__)
    if (el == NULL) {
        return 0;
    }
#endif
    p = (s32 *)(el + 0x14);
    sum = 0;
    for (i = 3; i >= 0; i--) {
        sum += *p;
        p++;
    }
    return sum;
}

void av1_s7gc_00158448(u8 *a0, s32 a1) {
    void *p;
    *(u8 *)(a0 + 0x758) = (u8)a1;
    p = av1_s7gc_c_00151690_ppi(a0 + 0x650, 1);
    if (p != NULL) {
        if (a1 != 0) {
            av1_s7gc_c_0014fc30_vp(p);
        } else {
            av1_s7gc_c_0014fbf8_vp(p);
        }
    }
}

void av1_s7gc_0015f4e8(void *a0, void *a1) {
    s32 idx;
    u8 *p;
    av1_s7gc_c_002be098_pp(a0, a1);
    idx = av1_s7gc_c_002be098_ipp(a0, a1);
    p = (u8 *)av1_s7gc_c_002be098_pp(a0, a1);
#if !defined(__mips__)
    if (p == NULL || AV1_S7G0_RD_PTR(p, 0xa4) == NULL ||
        AV1_S7G0_RD_PTR_F0_ARR(AV1_S7G0_RD_PTR(p, 0xa4), idx) == NULL) {
        return;
    }
#endif
    av1_s7gc_c_002bdf98_ppi(a0, a1, *(s16 *)(AV1_S7G0_RD_PTR_F0_ARR(AV1_S7G0_RD_PTR(p, 0xa4), idx) + 10));
}

void av1_s7gc_0015f560(void *a0, void *a1) {
    u8 *p1 = (u8 *)av1_s7gc_c_002be098_pp(a0, a1);
    u8 *p2 = (u8 *)av1_s7gc_c_002be098_pp(a0, a1);
    u8 *vt;
    av1_s7gc_u128 q;
    s16 off;
    f32 f;
#if !defined(__mips__)
    if (p1 == NULL || p2 == NULL) {
        return;
    }
#endif
    vt = AV1_S7G0_RD_PTR(p1, 0x14);
#if !defined(__mips__)
    if (vt == NULL || AV1_S7G0_VCALL_F1Q(vt, 0x24) == NULL) {
        return;
    }
#endif
    off = AV1_S7G0_RD_S16(vt, 0x20);
    AV1_S7G0_RD_U128(p2, 0x40, q);
    f = AV1_S7G0_VCALL_F1Q(vt, 0x24)(p1 + off, q);
    av1_s7gc_c_002bdfe0_ppf(a0, a1, f);
}

void av1_s7gc_0015f6e8(void *a0, void *a1) {
    void *v = av1_s7gc_c_002be098_pp(a0, a1);
    void *p = av1_s7gc_c_002be098_pp(a0, a1);
    av1_s7gc_c_001b93c0_pi(p, v == (void *)1);
}

void av1_s7gc_0015f810(void *a0, void *a1) {
    u8 *p = (u8 *)av1_s7gc_c_002be098_pp(a0, a1);
    s32 ok = (av1_s7gc_c_002be098_pp(a0, a1) != NULL);
    av1_s7gc_c_001c21a8_pi(p, ok);
    if (ok != 0) {
        av1_s7gc_c_001c42c8_vi(*(s32 *)(p + 0x3e48));
    }
}

u8 *av1_s7gc_0010ccf0(u8 *a0) {
    s32 i = 4;
    u8 *arr = a0 + 0x90;
    *(u32 *)(a0 + 0) = 0U;
    *(u32 *)(a0 + 4) = 0U;
    *(u32 *)(a0 + 0xc) = 0U;
    *(u32 *)(a0 + 0x20) = 0U;
    *(u32 *)(a0 + 0x24) = 0U;
    *(u32 *)(a0 + 0x28) = 0U;
    *(u32 *)(a0 + 0x38) = 0U;
    *(u32 *)(a0 + 0x30) = 0U;
    *(u32 *)(a0 + 0x34) = 0U;
    *(u32 *)(a0 + 0x2c) = 0U;
    do {
        void *p = av1_s7gc_c_00107fd8_pp(av1_s7gc_c_0021d158_pi(0x1d0));
        i--;
        AV1_S7G0_WR_PTR(arr, 0, p);
        av1_s7gc_c_001080e0_vp(p);
        arr += 4;
    } while (i >= 0);
    return a0;
}

void av1_s7gc_0010fc60(u8 *a0, void *a1, u32 a2) {
    u8 *p;
    u8 *vt;
#if !defined(__mips__)
    if (a0 == NULL) {
        return;
    }
#endif
    p = (u8 *)av1_s7gc_c_0010fad8_ppu(av1_s7gc_c_0021d158_pi(0xa80), a2);
    if (p != NULL) {
        av1_s7gc_c_0033f5a8_vpp(a0, p);
        av1_s7gc_c_00343d20_vpp(p + 0x1b0, a1);
    }
    vt = AV1_S7G0_RD_PTR(a0, 0x1a0);
#if !defined(__mips__)
    if (vt == NULL || AV1_S7G0_VCALL_V0(vt, 0x37c) == NULL) {
        return;
    }
#endif
    AV1_S7G0_VCALL_V0(vt, 0x37c)(a0 + AV1_S7G0_RD_S16(vt, 0x378));
}

void av1_s7gc_00114f18(u8 *a0) {
    u8 *vt;
#if !defined(__mips__)
    if (a0 == NULL) {
        return;
    }
#endif
    vt = AV1_S7G0_RD_PTR(a0, 0x1a0);
#if !defined(__mips__)
    if (vt == NULL || AV1_S7G0_VCALL_V0(vt, 0x36c) == NULL) {
        return;
    }
#endif
    AV1_S7G0_VCALL_V0(vt, 0x36c)(a0 + AV1_S7G0_RD_S16(vt, 0x368));
    a0 += 0xd2b0;
    av1_s7gc_c_0033bd40_vp(a0);
    av1_s7gc_c_0033c630_vpi(a0, 1);
    av1_s7gc_c_0033b310_vpp(a0, av1_s7gc_g_00420f48);
    av1_s7gc_c_0033bfb8_vpp(a0, av1_s7gc_ro_003f01f8);
    av1_s7gc_c_0033bc00_vppi(a0, av1_s7gc_g_00420f58, 0x201);
}

void av1_s7gc_00140258(u8 *a0) {
#if !defined(__mips__)
    if (a0 == NULL || AV1_S7G0_RD_PTR(a0, 0x21c) == NULL) {
        return;
    }
#endif
    if (*(s32 *)(AV1_S7G0_RD_PTR(a0, 0x21c) + 4) != 0xb) {
        av1_s7gc_c_00254bf8_v8i(0, 1, 10, 0x80, 0x80, 0, 0, 0);
        av1_s7gc_c_00254bf8_v8i(1, 0, 0, 0, 0, 0, 0, 0);
        av1_s7gc_c_00254bf8_v8i(2, 0, 0, 0, 0, 0, 0, 0);
    } else {
        av1_s7gc_c_00254bf8_v8i(0, 1, 10, 0x80, 0x80, 0, 0, 0);
        av1_s7gc_c_00254bf8_v8i(1, 0, 0, 0, 0, 0, 0, 0);
        av1_s7gc_c_00254bf8_v8i(2, 1, 10, 0x100, 0x100, 0, 0, 0);
    }
    av1_s7gc_c_00254cf8_v0();
}

void av1_s7gc_00115660(u8 *a0) {
    u8 *s1;
    u8 *vt;
#if !defined(__mips__)
    if (a0 == NULL) {
        return;
    }
#endif
    s1 = a0 + 0x185f0;
    if (av1_s7gc_c_0033b3e0_ip(s1) != 0) {
        av1_s7gc_c_0033b0f8_fpi(0.2f, s1, 0);
    }
    vt = AV1_S7G0_RD_PTR(a0, 0x1a0);
#if !defined(__mips__)
    if (vt == NULL || AV1_S7G0_VCALL_V0(vt, 0x32c) == NULL) {
        return;
    }
#endif
    AV1_S7G0_VCALL_V0(vt, 0x32c)(a0 + AV1_S7G0_RD_S16(vt, 0x328));
}

void av1_s7gc_001156f8(u8 *a0) {
    u8 *vt;
#if !defined(__mips__)
    if (a0 == NULL) {
        return;
    }
#endif
    av1_s7gc_c_0033b0f8_fpi(0.2f, a0 + 0x3e570, 0);
    vt = AV1_S7G0_RD_PTR(a0, 0x1a0);
#if !defined(__mips__)
    if (vt == NULL || AV1_S7G0_VCALL_V0(vt, 0x33c) == NULL) {
        return;
    }
#endif
    AV1_S7G0_VCALL_V0(vt, 0x33c)(a0 + AV1_S7G0_RD_S16(vt, 0x338));
}

void av1_s7gc_00115750(u8 *a0) {
    u8 *vt;
#if !defined(__mips__)
    if (a0 == NULL) {
        return;
    }
#endif
    av1_s7gc_c_0033b0f8_fpi(0.2f, a0 + 0x3e570, 0);
    vt = AV1_S7G0_RD_PTR(a0, 0x1a0);
#if !defined(__mips__)
    if (vt == NULL || AV1_S7G0_VCALL_V0(vt, 0x32c) == NULL) {
        return;
    }
#endif
    AV1_S7G0_VCALL_V0(vt, 0x32c)(a0 + AV1_S7G0_RD_S16(vt, 0x328));
}

void av1_s7gc_00115bd8(u8 *a0) {
#if !defined(__mips__)
    if (a0 == NULL) {
        return;
    }
#endif
    av1_s7gc_c_0033b0f8_fpi(0.2f, a0 + 0x3e570, 0);
    av1_s7gc_c_0033aaa8_fpi(0.75f, a0 + 0x185f0, 0);
}

void av1_s7gc_00115da8(u8 *a0) {
    u8 *vt;
#if !defined(__mips__)
    if (a0 == NULL) {
        return;
    }
#endif
    av1_s7gc_c_0033b0f8_fpi(0.2f, a0 + 0x3e570, 0);
    vt = AV1_S7G0_RD_PTR(a0, 0x1a0);
#if !defined(__mips__)
    if (vt == NULL || AV1_S7G0_VCALL_VU64(vt, 0x3c4) == NULL) {
        return;
    }
#endif
    AV1_S7G0_VCALL_VU64(vt, 0x3c4)(a0 + AV1_S7G0_RD_S16(vt, 0x3c0), av1_s7gc_g_00420f88);
}

void av1_s7gc_00115e08(u8 *a0) {
#if !defined(__mips__)
    if (a0 == NULL) {
        return;
    }
#endif
    av1_s7gc_c_0033b0f8_fpi(0.2f, a0 + 0x3e570, 0);
    av1_s7gc_c_0033aaa8_fpi(0.75f, a0 + 0x185f0, 0);
}

AV1_S7G0_INLINE u8 *av1_s7gc_1519_elem(u8 *hdr, s32 idx) {
    if (idx < 0) {
        idx = *(s32 *)(hdr + 4) - 1;
    } else if (idx >= *(s32 *)(hdr + 4)) {
        return NULL;
    }
    return AV1_S7G0_RD_PTR(hdr, 0) + idx * 4;
}

void av1_s7gc_00151910(u8 *a0, u32 a1) {
    u8 *hdr;
#if !defined(__mips__)
    if (a0 == NULL || AV1_S7G0_RD_PTR(a0, 0) == NULL) {
        return;
    }
#endif
    if (*(s32 *)(a0 + 4) != 0) {
        u32 n = *(u32 *)(AV1_S7G0_RD_PTR(a0, 0) + 4);
        u32 i = 0U;
        if (n != 0U) {
            do {
                u8 *slot = av1_s7gc_1519_elem(AV1_S7G0_RD_PTR(a0, 0), (s32)i);
                u8 *obj;
#if !defined(__mips__)
                if (slot == NULL) {
                    break;
                }
#endif
                obj = AV1_S7G0_RD_PTR(slot, 0);
                if (obj != NULL) {
                    u8 *vt = AV1_S7G0_RD_PTR(obj, 0x60);
#if !defined(__mips__)
                    if (vt != NULL && AV1_S7G0_VCALL_V1(vt, 0xc) != NULL) {
                        AV1_S7G0_VCALL_V1(vt, 0xc)(obj + AV1_S7G0_RD_S16(vt, 8), 3);
                    }
#else
                    AV1_S7G0_VCALL_V1(vt, 0xc)(obj + AV1_S7G0_RD_S16(vt, 8), 3);
#endif
                }
                i++;
            } while (i < n);
        }
    }
    hdr = AV1_S7G0_RD_PTR(a0, 0);
    if (*(hdr + 0x10) == 0U) {
        *(u32 *)(hdr + 4) = 0U;
    } else {
        void *buf = AV1_S7G0_RD_PTR(hdr, 0);
        if (buf != NULL) {
            av1_s7gc_c_00380e38_vpii(buf, 0, *(s32 *)(hdr + 8) << 2);
        }
        *(u32 *)(hdr + 4) = 0U;
    }
    hdr = AV1_S7G0_RD_PTR(a0, 0);
    if (hdr != NULL) {
        void *buf = AV1_S7G0_RD_PTR(hdr, 0);
        if (buf != NULL) {
            av1_s7gc_c_0021d2b8_vp(buf);
        }
        av1_s7gc_c_0021d2b8_vp(hdr);
    }
    if ((a1 & 1U) != 0U) {
        av1_s7gc_c_0021d2b8_vp(a0);
    }
}

void av1_s7gc_0015f740(void *a0, void *a1) {
    s32 ok = av1_s7gc_c_002be098_i0();
    u8 *p = (u8 *)av1_s7gc_c_002be098_pp(a0, a1);
#if !defined(__mips__)
    if (p == NULL) {
        return;
    }
#endif
    if (ok == 1) {
        u8 *vt = AV1_S7G0_RD_PTR(p, 0x30);
        s16 off;
#if !defined(__mips__)
        if (vt == NULL || AV1_S7G0_VCALL_V1(vt, 100) == NULL) {
            return;
        }
#endif
        off = AV1_S7G0_RD_S16(vt, 0x60);
        AV1_S7G0_VCALL_V1(vt, 100)(p + off, 1);
    } else {
        u8 *vt = AV1_S7G0_RD_PTR(p, 0x30);
        s16 off;
#if !defined(__mips__)
        if (vt == NULL || AV1_S7G0_VCALL_V1(vt, 100) == NULL) {
            return;
        }
#endif
        off = AV1_S7G0_RD_S16(vt, 0x60);
        AV1_S7G0_VCALL_V1(vt, 100)(p + off, 0);
    }
}

void av1_s7gc_00143360(u8 *a0, s32 a1) {
    u8 *base;
#if !defined(__mips__)
    if (a0 == NULL || AV1_S7G0_RD_PTR(a0, 0x2c) == NULL) {
        return;
    }
#endif
    base = (u8 *)AV1_S7G0_RD_PTR(a0, 0x2c);
    if (a1 != 99) {
        s32 idx = av1_s7gc_c_00140670_ips(a0, a1);
        u8 *sub;
#if !defined(__mips__)
        if (idx < 0 || idx >= 0x19) {
            return;
        }
#endif
        sub = base + idx * 0xb0;
        if (*(s32 *)(sub + 0x60) != 0) {
            u32 u1 = *(u32 *)(sub + 0x68);
            u32 len = *(u32 *)(sub + 8);
            u32 sz = len + (((len ^ 0xfU) + 1U) & 0xfU);
            u32 end = u1 + sz;
            s32 i = 0;
            u8 *slot = base;
            do {
                if ((i != idx) && (*(s32 *)(slot + 0x3c) != 99) &&
                    (*(s32 *)(slot + 0x60) != 0) && (*(u32 *)(slot + 0x68) >= end)) {
                    *(u32 *)(slot + 0x68) -= sz;
                }
                i++;
                slot += 0xb0;
            } while (i < 0x19);
            {
                u32 total = *(u32 *)(a0 + 8) - sz;
                *(u32 *)(a0 + 8) = total;
                if (u1 < total) {
                    u8 *dst = (u8 *)AV1_S7G0_RD_PTR(a0, 0x30) + u1;
                    av1_s7gc_c_00380c84_vppi(dst, dst + sz, (s32)(total - u1));
                }
            }
        }
    }
}

void av1_s7gc_00143448(u8 *a0, s32 a1) {
#if !defined(__mips__)
    if (a0 == NULL || AV1_S7G0_RD_PTR(a0, 0x20) == NULL) {
        return;
    }
#endif
    if (a1 != 99) {
        u32 arg;
        u32 res;
        if (*(s32 *)((u8 *)AV1_S7G0_RD_PTR(a0, 0x20) + 0x60) != 0) {
            av1_s7gc_00143360(a0, a1);
        }
        arg = *(u32 *)((u8 *)AV1_S7G0_RD_PTR(a0, 0x20) + 4);
        res = av1_s7gc_c_002c7210_upuuu(*(u32 *)(a0 + 0x18), arg, *(u32 *)(a0 + 0x1c) + *(u32 *)(a0 + 8), arg);
        *(u32 *)((u8 *)AV1_S7G0_RD_PTR(a0, 0x20) + 8) = res;
        *(u32 *)((u8 *)AV1_S7G0_RD_PTR(a0, 0x20) + 0x68) = *(u32 *)(a0 + 8);
        {
            u8 *sub = (u8 *)AV1_S7G0_RD_PTR(a0, 0x20);
            u32 len = *(u32 *)(sub + 8);
            *(u32 *)(a0 + 8) += len + (((len ^ 0xfU) + 1U) & 0xfU);
            *(u32 *)(sub + 0x60) = 1U;
        }
    } else {
        u32 arg = *(u32 *)((u8 *)AV1_S7G0_RD_PTR(a0, 0x20) + 4);
        u32 res = av1_s7gc_c_002c7210_upuuu(*(u32 *)(a0 + 0x18), arg, *(u32 *)(a0 + 0x1c) + 0x48800U, arg);
        *(u32 *)((u8 *)AV1_S7G0_RD_PTR(a0, 0x20) + 8) = res;
        *(u32 *)((u8 *)AV1_S7G0_RD_PTR(a0, 0x20) + 0x68) = 0x48800U;
        *(u32 *)((u8 *)AV1_S7G0_RD_PTR(a0, 0x20) + 0x60) = 1U;
    }
}

void av1_s7gc_00140d68(u8 *a0, u32 a1) {
    u8 s2;
    u8 s3;
    u32 s4;
    s32 n;
    Av1S7Gc00434930 *g;
#if !defined(__mips__)
    if (a0 == NULL || AV1_S7G0_RD_PTR(a0, 0x2c) == NULL) {
        return;
    }
#endif
    *(u32 *)(a0 + 0x34) = a1;
    av1_s7gc_c_00140518_vp(a0);
    g = &av1_s7gc_g_00434930;
    s2 = a0[0x48];
    s3 = a0[0x49];
    s4 = g->f4;
    g->f4 = 99U;
    a0[0x48] = 0U;
    a0[0x49] = 1U;
    AV1_S7G0_WR_PTR(a0, 0x20, (u8 *)AV1_S7G0_RD_PTR(a0, 0x2c) + 0x1080);
    n = av1_s7gc_c_00140578_ip(a0);
    av1_s7gc_c_00140840_vpi(a0, (u32)n);
    av1_s7gc_c_00140a80_vp(a0);
    a0[0x48] = s2;
    a0[0x49] = s3;
    g->f4 = s4;
    av1_s7gc_c_00140518_vp(a0);
}

void *av1_s7gc_00125dd8(u8 *a0) {
    u8 *sub1;
    u8 *sub2;
#if !defined(__mips__)
    if (a0 == NULL) {
        return NULL;
    }
#endif
    av1_s7gc_c_00336790_pp(a0);
    AV1_S7G0_WR_PTR(a0, 0x1a0, av1_s7gc_g_00404ca8);
    av1_s7gc_c_0033f410_vp(a0 + 0x1c0);
    av1_s7gc_c_00339a40_vp(a0 + 0x370);
    av1_s7gc_c_0033b5d0_pp(a0 + 0x7300);
    sub1 = a0 + 0x12640;
    av1_s7gc_c_0033b5d0_pp(sub1);
    AV1_S7G0_WR_PTR(sub1, 0x1a0, av1_s7gc_g_00405860);
    av1_s7gc_c_0033f410_vp(a0 + 0x1d980);
    sub2 = a0 + 0x1db30;
    av1_s7gc_c_0033b5d0_pp(sub2);
    AV1_S7G0_WR_PTR(sub2, 0x1a0, av1_s7gc_g_00405860);
    av1_s7gc_c_003355d8_vp(a0 + 0x28e70);
    av1_s7gc_c_003355d8_vp(a0 + 0x293f0);
    av1_s7gc_c_003355d8_vp(a0 + 0x29970);
    av1_s7gc_c_0012f4d0_vp(a0 + 0x29ef0);
    av1_s7gc_c_0033d468_vp(a0 + 0x340e0);
    av1_s7gc_c_0011a348_vp(a0 + 0x3a960);
    av1_s7gc_c_0011c640_vp(a0 + 0x55bf0);
    av1_s7gc_c_0033b5d0_pp(a0 + 0x6c280);
    av1_s7gc_c_0033f410_vp(a0 + 0x775c0);
    av1_s7gc_c_0033f410_vp(a0 + 0x77770);
    av1_s7gc_c_0033f410_vp(a0 + 0x77920);
    av1_s7gc_c_00343a58_vp(a0 + 0x77ae0);
    av1_s7gc_c_00343a58_vp(a0 + 0x77ce0);
    av1_s7gc_c_00343a58_vp(a0 + 0x77ee0);
    av1_s7gc_c_0033d9c0_vp(a0 + 0x780e0);
    av1_s7gc_c_0033b5d0_pp(a0 + 0x807f0);
    av1_s7gc_c_0033b5d0_pp(a0 + 0x8bb30);
    *(u32 *)(a0 + 0x77ad0) = 0U;
    a0[0x77adb] = 1U;
    *(u32 *)(a0 + 0x807e0) = 0U;
    return a0;
}

void av1_s7gc_00153da0(void) {
    void *p = av1_s7gc_c_0030bb68_pp(av1_s7gc_g_0042cf10);
    if (p != NULL && av1_s7gc_c_002c4db0_ippi(av1_s7gc_g_00444350, p, 0) != 0) {
        s8 *s = av1_s7gc_c_0030baa0_pppp(av1_s7gc_g_0042cf10, av1_s7gc_g_00423150, av1_s7gc_g_00423130);
        av1_s7gc_c_0030ba78_vppp(av1_s7gc_g_0042cf10, av1_s7gc_ro_003f3a58, av1_s7gc_g_00423130);
        av1_s7gc_c_0030ba78_vppp(av1_s7gc_g_0042cf10, av1_s7gc_g_00423160, av1_s7gc_g_00423130);
        av1_s7gc_c_002884e8_v0();
        if (s != NULL && *s != 0) {
            av1_s7gc_c_002174f0_vpp(av1_s7gc_ro_003f3a70, s);
        }
    }
}
