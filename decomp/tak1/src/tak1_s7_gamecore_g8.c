#include "ps2_types.h"

/* Tak 1 (SLUS-20519) Sprint 7 GameCore/Cutscene (-G8 -fno-common). */

#ifdef __mips__
typedef u32 (*Av1S7G8Ret0Fn)(void *);
#define AV1_S7G8_RD_PTR(p, o)    (*(void **)((u8 *)(p) + (o)))
#define AV1_S7G8_RD_S16(p, o)    (*(s16 *)((u8 *)(p) + (o)))
#define AV1_S7G8_VCALL_R0(vt, o) (*(Av1S7G8Ret0Fn *)((const u8 *)(vt) + (o)))
#else
#include <string.h>
typedef u32 (*Av1S7G8Ret0Fn)(void *);
static inline void *av1_s7g8_rd_ptr(const void *p, u32 o) {
    u32 lo32;
    void *vp;
    if (p == NULL) {
        return NULL;
    }
    memcpy(&lo32, (const u8 *)p + o, sizeof(lo32));
    if (lo32 == 0U) {
        return NULL;
    }
    memcpy(&vp, (const u8 *)p + o, sizeof(vp));
    return vp;
}
static inline s16 av1_s7g8_rd_s16(const void *p, u32 o) {
    s16 v;
    memcpy(&v, (const u8 *)p + o, sizeof(v));
    return v;
}
static inline Av1S7G8Ret0Fn av1_s7g8_rdfn_r0(const void *vt, u32 o) {
    Av1S7G8Ret0Fn fn;
    memcpy(&fn, (const u8 *)vt + o, sizeof(fn));
    return fn;
}
#define AV1_S7G8_RD_PTR(p, o)    av1_s7g8_rd_ptr((p), (o))
#define AV1_S7G8_RD_S16(p, o)    av1_s7g8_rd_s16((p), (o))
#define AV1_S7G8_VCALL_R0(vt, o) (av1_s7g8_rdfn_r0((vt), (o)))
#endif

typedef struct {
    u32 f0;
    u32 f4;
    u8 pad8[0xd];
    u8 f15;
    u8 pad16[16];
} Av1S7Gc00434930;

extern u8 av1_s7gc_g_00421c18[];
extern u8 *av1_s7gc_gp_00421628;
extern u8 *av1_s7gc_gp_00421be8;
extern u8 *av1_s7gc_gp_00421f38;
extern Av1S7Gc00434930 av1_s7gc_g_00434930;

extern void av1_s7gc_c_001228b8_p(void *);
extern void av1_s7gc_c_00122938_p(void *);
extern void av1_s7gc_c_001237a0_vpppuu(void *, void *, void *, u32, u32);
extern void av1_s7gc_c_0012ce48_vpp(void *, void *);
extern void av1_s7gc_c_00141998_vi(s32);
extern u32 av1_s7gc_c_00141e38_up(void *);
extern u32 av1_s7gc_c_00141ef0_up(void *);
extern void av1_s7gc_c_001e5fb0_vi(s32);
extern u32 av1_s7gc_c_0028e0b0_u0(void);

void av1_s7gc_00122870(void) {
    u32 i = 0U;
    s32 off = 0;
#if !defined(__mips__)
    if (av1_s7gc_gp_00421be8 == NULL) {
        return;
    }
#endif
    do {
        av1_s7gc_c_001228b8_p(av1_s7gc_gp_00421be8 + off);
        off += 0xe8;
        i++;
    } while (i < 2U);
}

void av1_s7gc_001228f0(void) {
    u32 i = 0U;
    s32 off = 0;
#if !defined(__mips__)
    if (av1_s7gc_gp_00421be8 == NULL) {
        return;
    }
#endif
    do {
        av1_s7gc_c_00122938_p(av1_s7gc_gp_00421be8 + off);
        off += 0xe8;
        i++;
    } while (i < 2U);
}

void av1_s7gc_0013ffb0(void) {
    if (av1_s7gc_g_00434930.f15 != 0U) {
#if !defined(__mips__)
        if (av1_s7gc_gp_00421628 == NULL) {
            return;
        }
#endif
        av1_s7gc_c_00141998_vi(*(s32 *)(av1_s7gc_gp_00421628 + 0x51e0));
        av1_s7gc_g_00434930.f15 = 0U;
    }
}

void av1_s7gc_0015f450(void) {
    u8 *g = av1_s7gc_gp_00421f38;
    u8 *p;
#if !defined(__mips__)
    if (g == NULL) {
        return;
    }
#endif
    p = (*(s32 *)(g + 0x254) != 0) ? (u8 *)AV1_S7G8_RD_PTR(g, 0x24c) : NULL;
#if !defined(__mips__)
    if (p == NULL) {
        return;
    }
#endif
    if (*(s32 *)(p + 0x32c) == 9) {
        av1_s7gc_c_001e5fb0_vi(*(s32 *)(p + 0x450));
    }
}

void av1_s7gc_001521e8(u8 *a0) {
    s32 st;
    u32 flags;
#if !defined(__mips__)
    if (a0 == NULL) {
        return;
    }
#endif
    st = *(s32 *)(a0 + 0x560);
    if (st == 3) {
        return;
    }
    if (st < 4) {
        if (st == 2) {
            goto set_flag;
        }
        return;
    }
    if (st != 4) {
        return;
    }
#if !defined(__mips__)
    if (av1_s7gc_gp_00421f38 == NULL || AV1_S7G8_RD_PTR(av1_s7gc_gp_00421f38, 0x21c) == NULL) {
        return;
    }
#endif
    flags = 0U;
    if (*(s32 *)((u8 *)AV1_S7G8_RD_PTR(av1_s7gc_gp_00421f38, 0x21c) + 4) != 0) {
        u8 *g = av1_s7gc_gp_00421f38;
        u8 *p = (*(s32 *)(g + 0x254) != 0) ? (u8 *)AV1_S7G8_RD_PTR(g, 0x24c) : NULL;
#if !defined(__mips__)
        if (p == NULL || AV1_S7G8_RD_PTR(p, 0x3e48) == NULL) {
            goto skip_check;
        }
#endif
        if (*(s32 *)((u8 *)AV1_S7G8_RD_PTR(p, 0x3e48) + 0x300) == 0) {
            goto do_call;
        }
    }
#if !defined(__mips__)
skip_check:
#endif
    flags = 2U;
do_call:
#if !defined(__mips__)
    if (av1_s7gc_gp_00421628 == NULL || AV1_S7G8_RD_PTR(a0, 0xa4) == NULL ||
        AV1_S7G8_RD_PTR(AV1_S7G8_RD_PTR(a0, 0xa4), 0x94) == NULL) {
        return;
    }
#endif
    av1_s7gc_c_001237a0_vpppuu(
        av1_s7gc_gp_00421628 + 0x104,
        av1_s7gc_g_00421c18,
        (u8 *)AV1_S7G8_RD_PTR(AV1_S7G8_RD_PTR(a0, 0xa4), 0x94) + 0x20,
        *(u32 *)((u8 *)AV1_S7G8_RD_PTR(av1_s7gc_gp_00421f38, 0x21c) + 4),
        flags | 4U);
    av1_s7gc_c_0012ce48_vpp(AV1_S7G8_RD_PTR(av1_s7gc_gp_00421f38, 0x38d8), a0);
    return;
set_flag:
    a0[0x58c] = 1U;
}

s32 av1_s7gc_00140578(u8 *a0) {
    u8 *g = av1_s7gc_gp_00421f38;
    u8 *vt;
    s16 off;
    u32 r0;
#if !defined(__mips__)
    if (a0 == NULL || g == NULL) {
        return 0;
    }
#endif
    vt = (u8 *)AV1_S7G8_RD_PTR(g, 0);
#if !defined(__mips__)
    if (vt == NULL || AV1_S7G8_VCALL_R0(vt, 0x34) == NULL || AV1_S7G8_RD_PTR(a0, 0x20) == NULL) {
        return 0;
    }
#endif
    off = AV1_S7G8_RD_S16(vt, 0x30);
    r0 = AV1_S7G8_VCALL_R0(vt, 0x34)(g + off);
    *(u32 *)((u8 *)AV1_S7G8_RD_PTR(a0, 0x20) + 0xc) = r0;
    *(u32 *)((u8 *)AV1_S7G8_RD_PTR(a0, 0x20) + 0x20) = 0U;
    r0 = av1_s7gc_c_00141e38_up(a0);
    *(u32 *)((u8 *)AV1_S7G8_RD_PTR(a0, 0x20) + 0x10) = r0;
    {
        u8 *sub = (u8 *)AV1_S7G8_RD_PTR(a0, 0x20);
        *(u32 *)(sub + 0x24) = *(u32 *)(sub + 0x20) + *(u32 *)(sub + 0xc);
    }
    r0 = av1_s7gc_c_00141ef0_up(a0);
    *(u32 *)((u8 *)AV1_S7G8_RD_PTR(a0, 0x20) + 0x14) = r0;
    {
        u8 *sub = (u8 *)AV1_S7G8_RD_PTR(a0, 0x20);
        *(u32 *)(sub + 0x28) = *(u32 *)(sub + 0x24) + *(u32 *)(sub + 0x10);
    }
    r0 = av1_s7gc_c_0028e0b0_u0();
    *(u32 *)((u8 *)AV1_S7G8_RD_PTR(a0, 0x20) + 0x18) = r0;
    {
        u8 *sub = (u8 *)AV1_S7G8_RD_PTR(a0, 0x20);
        *(u32 *)(sub + 0x34) = *(u32 *)(sub + 0x14) + *(u32 *)(sub + 0x28);
    }
    *(u32 *)((u8 *)AV1_S7G8_RD_PTR(a0, 0x20) + 0x1c) = 0x50U;
    {
        u8 *sub = (u8 *)AV1_S7G8_RD_PTR(a0, 0x20);
        *(u32 *)(sub + 0x38) = *(u32 *)(sub + 0x18) + *(u32 *)(sub + 0x34);
    }
    {
        u8 *sub = (u8 *)AV1_S7G8_RD_PTR(a0, 0x20);
        return (s32)(*(u32 *)(sub + 0xc) + *(u32 *)(sub + 0x10) + *(u32 *)(sub + 0x14) +
                     *(u32 *)(sub + 0x18) + *(u32 *)(sub + 0x1c));
    }
}
