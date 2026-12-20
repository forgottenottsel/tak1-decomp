#include "ps2_types.h"

/*
 * Tak 1 (SLUS-20519) Sprint 8 GameCore functions in 0x00100000..0x0015ffff
 * compiled with ee-gcc 2.95.3-136 (-O2 -G8 -fno-common -snas).
 */

#if defined(__mips__)
#define AV1_S8G8S_RD_PTR(base, off) (*(u8 *const *)((const u8 *)(base) + (off)))
#define AV1_S8G8S_WR_PTR(base, off, val) (*(u8 **)((u8 *)(base) + (off)) = (u8 *)(val))
#else
#include <stddef.h>

u8 *av1_s8gc_ptr32_read(const void *base, s32 off);
void av1_s8gc_ptr32_write(void *base, s32 off, const void *p);

#define AV1_S8G8S_RD_PTR(base, off) av1_s8gc_ptr32_read((base), (off))
#define AV1_S8G8S_WR_PTR(base, off, val) av1_s8gc_ptr32_write((base), (off), (val))
#endif

typedef struct {
    s16 delta;
    u16 pad;
    void (*fn)(void);
} Av1S8GcG8SnasVtSlot;

#define AV1_S8G8S_VT_ENTRY(vt, off) ((const Av1S8GcG8SnasVtSlot *)((const u8 *)(vt) + (off)))
#define AV1_S8G8S_INV_V0(fn_type, obj, vt, off) \
    ((fn_type)AV1_S8G8S_VT_ENTRY((vt), (off))->fn)( \
        (void *)((u8 *)(obj) + (s32)AV1_S8G8S_VT_ENTRY((vt), (off))->delta))
#define AV1_S8G8S_WR_U8(base, off, val) (*(u8 *)((u8 *)(base) + (off)) = (val))

typedef struct {
    s16 delta;
    u16 pad;
    void *(*fn)(void *, u32);
} Av1S8GcG8SnasAllocSlot;

typedef struct {
    u32 f0;
    s32 f4;
    s32 f8;
    u8 padc[4];
    s16 f10;
    u8 pad12[2];
    u8 f14;
    u8 f15;
    u8 pad16[2];
} Av1S8GcG8Snas434930;

extern u8 *av1_s8gc_g_00421628;
extern u8 *av1_s8gc_g_00421f38;
extern u8 *av1_s8gc_g_0042820c;
extern u8 *av1_s8gc_g_0042a8f8;
extern u32 av1_s8gc_g_0042c820;
extern u32 av1_s8gc_g_0042c824;
extern Av1S8GcG8Snas434930 av1_s8gc_g_00434930;
extern const char av1_s8gc_ro_003f36b8[];
extern const char av1_s8gc_ro_00420b78[];
extern const char av1_s8gc_ro_00420b88[];
extern const char av1_s8gc_ro_00420b90[];
extern const char av1_s8gc_ro_00420b98[];
extern const char av1_s8gc_ro_00420ba8[];
extern const char av1_s8gc_ro_004227c0[];

extern s32 av1_s8gc_c_001238f8_ipp(void *a0, const char *a1);
extern void av1_s8gc_c_00140670_vpi(void *a0, s32 a1);
extern void av1_s8gc_c_001154f8_vp(void *a0);
extern void av1_s8gc_c_00136f88_vp(void *a0);
extern void av1_s8gc_c_001401e0_vpu(void *a0, u32 a1);
#if defined(__mips__)
extern void av1_s8gc_c_002174f0_vppp();
#else
extern void av1_s8gc_c_002174f0_vppp(const char *a0, void *a1, void *a2, ...);
#endif
extern void av1_s8gc_c_0021f8a0_vf(f32 f1);
extern void av1_s8gc_c_00226b80_vpi(void *a0, s32 a1);
extern void av1_s8gc_c_00227370_vpfff(void *a0, f32 f1, f32 f2, f32 f3);
extern void av1_s8gc_c_0033b0f8_vpfu(void *a0, f32 f1, u32 a1);
extern void av1_s8gc_c_00380e38_vpui(void *a0, s32 a1, u32 a2);

void av1_s8gc_00115ea0(u8 *a0) {
    av1_s8gc_c_0033b0f8_vpfu(a0 + 0x185f0, 0.2f, 0U);
    AV1_S8G8S_WR_U8(AV1_S8G8S_RD_PTR(av1_s8gc_g_00421628, 0x51e0), 0x4c, 0U);
    av1_s8gc_c_001401e0_vpu(av1_s8gc_g_00421f38, 1U);
}

void av1_s8gc_00117750(u8 *a0) {
    typedef void (*FnVoid)(void *);
    const u8 *vt;
    av1_s8gc_c_001154f8_vp(a0);
    AV1_S8G8S_WR_U8(av1_s8gc_g_00421628, 0xb8, 0U);
    av1_s8gc_c_0033b0f8_vpfu(a0 + 0xd2b0, 0.2f, 0U);
    vt = AV1_S8G8S_RD_PTR(a0, 0x1a0);
    AV1_S8G8S_INV_V0(FnVoid, a0, vt, 0x3c8);
    av1_s8gc_c_00136f88_vp(av1_s8gc_g_00421f38);
}

void av1_s8gc_00149e20(void) {
    u8 *p = av1_s8gc_g_0042820c + 0x74;
    av1_s8gc_c_00226b80_vpi(p, 13);
    av1_s8gc_c_00226b80_vpi(p, 10);
    av1_s8gc_c_00227370_vpfff(av1_s8gc_g_0042820c, 1.0f, 0.08f, 20.0f);
}

s32 av1_s8gc_001120e0(void) {
    if (av1_s8gc_c_001238f8_ipp(av1_s8gc_g_00421628 + 0x104, av1_s8gc_ro_00420b78) != 0) {
        return 1;
    }
    if (av1_s8gc_c_001238f8_ipp(av1_s8gc_g_00421628 + 0x104, av1_s8gc_ro_00420b88) != 0) {
        return 1;
    }
    if (av1_s8gc_c_001238f8_ipp(av1_s8gc_g_00421628 + 0x104, av1_s8gc_ro_00420b90) != 0) {
        return 1;
    }
    if (av1_s8gc_c_001238f8_ipp(av1_s8gc_g_00421628 + 0x104, av1_s8gc_ro_00420b98) != 0) {
        return 1;
    }
    return av1_s8gc_c_001238f8_ipp(av1_s8gc_g_00421628 + 0x104, av1_s8gc_ro_00420ba8) != 0;
}

void av1_s8gc_00119b20(u8 *a0) {
    av1_s8gc_g_00421628[0xfc] = 0U;
    av1_s8gc_c_0021f8a0_vf(0.25f);
    a0[0x4a040] = 1U;
}

void av1_s8gc_00140840(u8 *a0, u32 a1) {
    const u8 *vt;
    const Av1S8GcG8SnasAllocSlot *slot;
    void *mem;
    u8 *mgr;
    av1_s8gc_c_00140670_vpi(a0, av1_s8gc_g_00434930.f4);
    mgr = av1_s8gc_g_0042a8f8;
    vt = AV1_S8G8S_RD_PTR(mgr, 8);
    slot = (const Av1S8GcG8SnasAllocSlot *)(vt + 0x98);
    mem = slot->fn(mgr + (s32)slot->delta, a1);
    AV1_S8G8S_WR_PTR(a0, 0x18, mem);
    AV1_S8G8S_WR_PTR(a0, 0x1c, AV1_S8G8S_RD_PTR(a0, 0x30));
    if (a1 != 0U) {
        u8 *sub = AV1_S8G8S_RD_PTR(a0, 0x20);
        *(u32 *)(sub + 4) = a1;
        av1_s8gc_c_00380e38_vpui(AV1_S8G8S_RD_PTR(a0, 0x18), 0, a1);
    }
}

void av1_s8gc_00143d90(void *a0, void *a1, u8 *a2) {
    (void)a0;
    if ((*(const u32 *)a2 & av1_s8gc_g_0042c824) == av1_s8gc_g_0042c820) {
        av1_s8gc_c_002174f0_vppp(av1_s8gc_ro_003f36b8, a1, a2 + 0x224, AV1_S8G8S_RD_PTR(a2, 0x160));
    } else {
        av1_s8gc_c_002174f0_vppp(av1_s8gc_ro_004227c0, a1, AV1_S8G8S_RD_PTR(a2, 0x160));
    }
}
