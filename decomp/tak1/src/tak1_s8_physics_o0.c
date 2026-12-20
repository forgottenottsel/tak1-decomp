#include "ps2_types.h"

/* Tak 1 (SLUS-20519) Sprint 8 Memory/Pool & Debug Helpers (ee-gcc-2.95.3-136 -O0 -G8 -mgpopt -fno-common). */

#if defined(__mips__)
typedef u32 av1_s8ph_o0_uptr;
typedef struct Av1S8PhO0Node {
    struct Av1S8PhO0Node *f0;
    s32 f4;
    void *f8;
    s32 fc;
    void *f10;
    u32 f14;
    s32 f18;
    u32 f1c;
    u8 pad20[12];
    u32 f2c;
} Av1S8PhO0Node;

typedef struct {
    void *f0;
    void *f4;
    u16 f8;
    u16 fa;
    s32 fc;
} Av1S8PhD6E0Node;

typedef struct {
    u8 pad0[24];
    s32 f18;
    u8 pad1c[8];
} Av1S8PhSlot36;

typedef struct {
    s32 f0;
    u8 pad4[20];
} Av1S8PhSlot24;

typedef struct {
    void *f0;
    u32 f4;
    u32 f8;
} Av1S8PhSlot12;

typedef struct Av1S8PhSlot16 {
    struct Av1S8PhSlot16 *f0;
    u32 f4;
    u32 f8;
    u32 fc;
} Av1S8PhSlot16;

typedef struct {
    u32 f0;
    u32 f4;
} Av1S8PhSlot8;

typedef struct {
    u8 pad0[0x34];
} Av1S8PhSlot52;

#define AV1_S8PH_O0_REG register

typedef struct {
    u32 f0;
    u32 f4;
    u16 f8;
} Av1S8PhO0Align;

#define AV1_O0_NODE(p)                 ((Av1S8PhO0Node *)(p))
#define AV1_O0_ALIGN(p)                ((const Av1S8PhO0Align *)(p))
#define AV1_O0_RD_F0(p)                (AV1_O0_NODE(p)->f0)
#define AV1_O0_RD_F4(p)                ((void *)AV1_O0_NODE(p)->f4)
#define AV1_O0_RD_F8(p)                (AV1_O0_NODE(p)->f8)
#define AV1_O0_RD_FC(p)                (AV1_O0_NODE(p)->fc)
#define AV1_O0_RD_F10(p)               (AV1_O0_NODE(p)->f10)
#define AV1_O0_RD_F10_S32(p)           ((s32)AV1_O0_NODE(p)->f10)
#define AV1_O0_RD_F14(p)               (AV1_O0_NODE(p)->f14)
#define AV1_O0_RD_F18(p)               (AV1_O0_NODE(p)->f18)
#define AV1_O0_RD_F18_U32(p)           ((u32)AV1_O0_NODE(p)->f18)
#define AV1_O0_RD_F18_P(p)             ((void *)AV1_O0_NODE(p)->f18)
#define AV1_O0_RD_F1C(p)               (AV1_O0_NODE(p)->f1c)
#define AV1_O0_RD_F20(p)               (AV1_O0_NODE(p)->f20)
#define AV1_O0_WR_F0(p, v)             (AV1_O0_NODE(p)->f0 = (Av1S8PhO0Node *)(v))
#define AV1_O0_WR_F4(p, v)             (AV1_O0_NODE(p)->f4 = (s32)(v))
#define AV1_O0_WR_F8(p, v)             (AV1_O0_NODE(p)->f8 = (void *)(v))
#define AV1_O0_WR_FC(p, v)             (AV1_O0_NODE(p)->fc = (s32)(v))
#define AV1_O0_WR_FC_S32(p, v)         (AV1_O0_NODE(p)->fc = (s32)(v))
#define AV1_O0_WR_F8_U16(p, v)         (((Av1S8PhD6E0Node *)(p))->f8 = (u16)(v))
#define AV1_O0_WR_FA_U16(p, v)         (((Av1S8PhD6E0Node *)(p))->fa = (u16)(v))
#define AV1_O0_RD_F4_S32(p)            (AV1_O0_NODE(p)->f4)
#define AV1_O0_RD_F8_S32(p)            ((s32)AV1_O0_NODE(p)->f8)
#define AV1_O0_SLOT36_F18(b, i)        (((Av1S8PhSlot36 *)(b))[i].f18)
#define AV1_O0_SLOT36_PTR(b, i)        ((void *)&((Av1S8PhSlot36 *)(b))[i])
#define AV1_O0_SLOT24_F0(b, i)         (((Av1S8PhSlot24 *)(b))[i].f0)
#define AV1_O0_SLOT24_PTR(b, i)        ((void *)&((Av1S8PhSlot24 *)(b))[i])
#define AV1_O0_SLOT12_F0(b, i)         (((Av1S8PhSlot12 *)(b))[i].f0)
#define AV1_O0_RD_NEXT_OFF(b, o)       (*(void *const *)((const u8 *)(b) + (o)))
#define AV1_O0_WR_F2C(p, v)            (AV1_O0_NODE(p)->f2c = (u32)(v))
#define AV1_O0_WR_NEXT_OFF(b, o, v)    (*(void **)((u8 *)(b) + (o)) = (void *)(v))
#define AV1_O0_AL_F4(p)                (AV1_O0_ALIGN(p)->f4)
#define AV1_O0_AL_F8(p)                (AV1_O0_ALIGN(p)->f8)
#define AV1_S8PH_O0_LOOP_INIT(s)
#define AV1_S8PH_O0_LOOP_GUARD(s)
#define AV1_S8PH_O0_LOOP_STEP(s)
#else
#include <stdint.h>
#include <string.h>
typedef uintptr_t av1_s8ph_o0_uptr;
#if defined(__GNUC__) || defined(__clang__)
#define AV1_S8PH_O0_UNUSED __attribute__((unused))
#else
#define AV1_S8PH_O0_UNUSED
#endif
extern void av1_s8ph_ptr32_write(void *base, s32 off, const void *val);
extern void *av1_s8ph_ptr32_read(const void *base, s32 off);
static inline AV1_S8PH_O0_UNUSED u16 av1_s8ph_o0_rd_u16(const void *b, s32 o) {
    u16 v = 0U;
    if (b == NULL) { return 0U; }
    memcpy(&v, (const u8 *)b + (s64)o, sizeof(v));
    return v;
}
static inline AV1_S8PH_O0_UNUSED s32 av1_s8ph_o0_rd_s32(const void *b, s32 o) {
    s32 v = 0;
    if (b == NULL) { return 0; }
    memcpy(&v, (const u8 *)b + (s64)o, sizeof(v));
    return v;
}
static inline AV1_S8PH_O0_UNUSED u32 av1_s8ph_o0_rd_u32(const void *b, s32 o) {
    u32 v = 0U;
    if (b == NULL) { return 0U; }
    memcpy(&v, (const u8 *)b + (s64)o, sizeof(v));
    return v;
}
static inline AV1_S8PH_O0_UNUSED void av1_s8ph_o0_wr_u16(void *b, s32 o, u16 v) {
    if (b == NULL) { return; }
    memcpy((u8 *)b + (s64)o, &v, sizeof(v));
}
static inline AV1_S8PH_O0_UNUSED void av1_s8ph_o0_wr_s32(void *b, s32 o, s32 v) {
    if (b == NULL) { return; }
    memcpy((u8 *)b + (s64)o, &v, sizeof(v));
}
static inline AV1_S8PH_O0_UNUSED void av1_s8ph_o0_wr_u32(void *b, s32 o, u32 v) {
    if (b == NULL) { return; }
    memcpy((u8 *)b + (s64)o, &v, sizeof(v));
}
static inline AV1_S8PH_O0_UNUSED void av1_s8ph_o0_wr_next_off(void *b, s32 o, const void *v) {
    if (b == NULL) { return; }
    av1_s8ph_ptr32_write((u8 *)b + (s64)o, 0, v);
}
#define AV1_O0_RD_F0(p)                av1_s8ph_ptr32_read((p), 0)
#define AV1_O0_RD_F4(p)                av1_s8ph_ptr32_read((p), 4)
#define AV1_O0_RD_F8(p)                av1_s8ph_ptr32_read((p), 8)
#define AV1_O0_RD_FC(p)                av1_s8ph_o0_rd_s32((p), 12)
#define AV1_O0_RD_F10(p)               av1_s8ph_ptr32_read((p), 16)
#define AV1_O0_RD_F10_S32(p)           av1_s8ph_o0_rd_s32((p), 16)
#define AV1_O0_RD_F14(p)               av1_s8ph_o0_rd_u32((p), 20)
#define AV1_O0_RD_F18(p)               av1_s8ph_o0_rd_s32((p), 24)
#define AV1_O0_RD_F18_U32(p)           av1_s8ph_o0_rd_u32((p), 24)
#define AV1_O0_RD_F18_P(p)             av1_s8ph_ptr32_read((p), 24)
#define AV1_O0_RD_F1C(p)               av1_s8ph_o0_rd_u32((p), 28)
#define AV1_O0_RD_F20(p)               av1_s8ph_o0_rd_s32((p), 32)
#define AV1_O0_WR_F0(p, v)             av1_s8ph_ptr32_write((p), 0, (v))
#define AV1_O0_WR_F4(p, v)             av1_s8ph_ptr32_write((p), 4, (v))
#define AV1_O0_WR_F8(p, v)             av1_s8ph_ptr32_write((p), 8, (v))
#define AV1_O0_WR_FC(p, v)             av1_s8ph_ptr32_write((p), 12, (v))
#define AV1_O0_WR_FC_S32(p, v)         av1_s8ph_o0_wr_s32((p), 12, (s32)(v))
#define AV1_O0_WR_F8_U16(p, v)         av1_s8ph_o0_wr_u16((p), 8, (u16)(v))
#define AV1_O0_WR_FA_U16(p, v)         av1_s8ph_o0_wr_u16((p), 10, (u16)(v))
#define AV1_O0_RD_F4_S32(p)            av1_s8ph_o0_rd_s32((p), 4)
#define AV1_O0_RD_F8_S32(p)            av1_s8ph_o0_rd_s32((p), 8)
#define AV1_O0_SLOT36_F18(b, i)        av1_s8ph_o0_rd_s32((b), (i) * 36 + 24)
#define AV1_O0_SLOT36_PTR(b, i)        ((void *)((u8 *)(b) + (s64)(i) * 36))
#define AV1_O0_SLOT24_F0(b, i)         av1_s8ph_o0_rd_s32((b), (i) * 24)
#define AV1_O0_SLOT24_PTR(b, i)        ((void *)((u8 *)(b) + (s64)(i) * 24))
#define AV1_O0_SLOT12_F0(b, i)         av1_s8ph_ptr32_read((b), (i) * 12)
#define AV1_O0_RD_NEXT_OFF(b, o)       av1_s8ph_ptr32_read((b), (o))
#define AV1_O0_WR_F2C(p, v)            av1_s8ph_o0_wr_u32((p), 44, (v))
#define AV1_O0_WR_NEXT_OFF(b, o, v)    av1_s8ph_o0_wr_next_off((b), (o), (v))
#define AV1_O0_AL_F4(p)                av1_s8ph_o0_rd_u32((p), 4)
#define AV1_O0_AL_F8(p)                av1_s8ph_o0_rd_u16((p), 8)
#define AV1_S8PH_O0_REG
#define AV1_S8PH_O0_LOOP_INIT(s)       u32 s = 0U
#define AV1_S8PH_O0_LOOP_GUARD(s)      && ((s) < 4096U)
#define AV1_S8PH_O0_LOOP_STEP(s)       (s)++
#endif

typedef struct {
    void *f0;
    u32 f4;
} Av1S8PhDf58Best;

extern void *av1_s8ph_gp_00427cd8;
extern s32 av1_s8ph_gp_00427cdc;
extern void *av1_s8ph_gp_00427ce0;
extern s32 av1_s8ph_gp_00427ce4;
extern s32 av1_s8ph_gp_00427cec;
extern void *av1_s8ph_gp_00427e14;
extern void *av1_s8ph_gp_00427e18;
extern void *av1_s8ph_gp_00427e40;
extern void *av1_s8ph_gp_00427e48[2];
extern void *av1_s8ph_gp_00427e50;
extern u8 av1_s8ph_gp_00427e5a;
extern void *av1_s8ph_gp_00427e88;
extern s32 av1_s8ph_gp_00427dcc;
#if defined(__mips__)
extern Av1S8PhSlot8 *av1_s8ph_gp_00427dd0;
#else
extern void *av1_s8ph_gp_00427dd0;
#endif
extern u32 av1_s8ph_gp_00427e54;
extern u16 av1_s8ph_gp_00427e58;
extern s32 av1_s8ph_gp_00427e98;
extern u8 av1_s8ph_gp_00427f19;
#if defined(__mips__)
extern const Av1S8PhDf58Best av1_s8ph_gp_00427e70;
#else
extern const u8 av1_s8ph_gp_00427e70[8];
#endif

#if defined(__mips__)
extern void *av1_s8ph_g_003e53cc[4];
extern void *av1_s8ph_g_0042cb10[4];
extern s32 av1_s8ph_gp_00427e0c[4];
#define AV1_O0_G_003E53CC av1_s8ph_g_003e53cc[0]
#define AV1_O0_WR_CB10(v) (av1_s8ph_g_0042cb10[0] = (v))
#define AV1_O0_WR_E0C(v)  (av1_s8ph_gp_00427e0c[0] = (v))
#else
extern void *av1_s8ph_g_003e53cc;
extern void *av1_s8ph_g_0042cb10;
extern void *av1_s8ph_gp_00427e0c;
#define AV1_O0_G_003E53CC av1_s8ph_g_003e53cc
#define AV1_O0_WR_CB10(v) (av1_s8ph_g_0042cb10 = (v))
#define AV1_O0_WR_E0C(v)  (av1_s8ph_gp_00427e0c = (void *)(uintptr_t)(v))
#endif

extern u8 av1_s8ph_g_003e54f0[16];
extern void *av1_s8ph_g_003e5550[4];
extern u8 av1_s8ph_g_0042cad0[32];
extern u8 av1_s8ph_g_0042caf0[32];
extern void *av1_s8ph_g_0042cb40[4];
extern u64 av1_s8ph_g_0042cb48[2];
extern s32 av1_s8ph_g_0042cb60[4];
extern u8 av1_s8ph_g_00435300[256];
extern u8 av1_s8ph_g_00435400[256];
extern s32 av1_s8ph_g_00436610[15];

extern void  av1_s8ph_c_00217798_vpp(void *a0, void *a1);
extern s32   av1_s8ph_c_00218a68_vp(void *a0);
extern void  av1_s8ph_c_00218d50_vp(void *a0);
extern void *av1_s8ph_c_00218e28_p4(void *a0, void *a1, u8 a2, s32 a3);
extern void  av1_s8ph_c_002194c0_vp(void *a0);
extern void *av1_s8ph_c_0021b3e0_p0(void);
extern s32   av1_s8ph_c_0021b438_ip(void *a0);
extern void  av1_s8ph_c_0021b658_vp(void *a0);
extern void  av1_s8ph_c_0021c0a8_vp(void *a0);
extern void  av1_s8ph_c_0021c0f8_vppi(void *a0, void *a1, s32 a2);
extern void *av1_s8ph_0021ca78(void *a0, u32 a1, u16 a2);
extern u32   av1_s8ph_0021cfe8(void *a0);
extern void  av1_s8ph_c_0021d098_vp(void *a0);
extern void  av1_s8ph_c_0021d2b8_vp(void *a0);
extern void  av1_s8ph_c_0021d3d8_v0(void);
extern void *av1_s8ph_c_0021d5a0_pp(void *a0);
extern void  av1_s8ph_c_0021f1c8_vpp(void *a0, void *a1);
extern void  av1_s8ph_c_0021f4f0_v0(void);
extern s32   av1_s8ph_c_0021ff30_i0(void);
extern void  av1_s8ph_c_002202a8_v0(void);
extern void  av1_s8ph_c_002213c8_vu(u8 a0);
extern s32   av1_s8ph_c_002213f0_i0(void);
extern s32   av1_s8ph_c_00221518_ip(void *a0);
extern s32   av1_s8ph_c_00221558_ip(void *a0);
extern s32   av1_s8ph_c_002215d8_i0(void);
extern void  av1_s8ph_c_00221778_vpp(void *a0, void *a1);
extern void  av1_s8ph_c_00221820_vpp(void *a0, void *a1);
extern void  av1_s8ph_c_002218f0_vpp(void *a0, void *a1);
extern void  av1_s8ph_c_00221a50_vp(void *a0);
extern void  av1_s8ph_c_00221d70_vpp(void *a0, void *a1);
extern void  av1_s8ph_c_0038131c_vpp(void *a0, void *a1);
extern void *av1_s8ph_c_00383240_pp(void *a0);

s32   av1_s8ph_0021ead0(void *a0);
void  av1_s8ph_0021ec58(void *a0);

/* 0x002173c8 (64B) */
void av1_s8ph_002173c8(void *a0, void *a1) {
    av1_s8ph_c_00221d70_vpp(a0, a1);
}

/* 0x002175c8 (84B) */
void av1_s8ph_002175c8(void *a0, void *a1, void *a2) {
    AV1_O0_WR_F0(a0, NULL);
    AV1_O0_WR_F4(a0, NULL);
    AV1_O0_WR_F8(a0, a1);
    AV1_O0_WR_FC(a0, a2);
}

/* 0x002178f0 (108B) */
void *av1_s8ph_002178f0(void *a0) {
    void *p;
    if ((p = AV1_O0_RD_F0(a0)) == NULL) {
        return NULL;
    }
    av1_s8ph_c_00217798_vpp(a0, p);
    return p;
}

/* 0x00217da8 (48B) */
s32 av1_s8ph_00217da8(void) {
    return av1_s8ph_gp_00427cdc;
}

/* 0x00217dd8 (48B) */
s32 av1_s8ph_00217dd8(void) {
    return av1_s8ph_gp_00427cec;
}

/* 0x00217e08 (76B) */
void av1_s8ph_00217e08(s32 a0) {
    if (a0 == 3) {
        av1_s8ph_gp_00427cec = 2;
    } else {
        av1_s8ph_gp_00427cec = a0;
    }
}

/* 0x00218208 (84B) */
void av1_s8ph_00218208(void *a0) {
    void *p = a0;
    if (p == NULL) {
        return;
    }
    av1_s8ph_c_00218d50_vp(p);
}

/* 0x00218260 (80B) */
void av1_s8ph_00218260(void *a0, void *a1) {
    void *p = a0;
    if (p == NULL) {
        return;
    }
    AV1_O0_WR_F4(p, a1);
}

/* 0x002182b0 (124B) */
s32 av1_s8ph_002182b0(void *a0, void *a1) {
    void *p = av1_s8ph_c_00218e28_p4(a0, a1, 0U, 0);
    if (p == NULL) {
        return 0;
    }
    av1_s8ph_c_002194c0_vp(p);
    return 1;
}

/* 0x00218330 (140B) */
s32 av1_s8ph_00218330(void *a0, void *a1) {
    s32 res;
    void *p = av1_s8ph_c_00218e28_p4(a0, a1, 0U, 0);
    if (p == NULL) {
        return -1;
    }
    res = AV1_O0_RD_F4_S32(p);
    av1_s8ph_c_002194c0_vp(p);
    return res;
}

/* 0x00218490 (108B) */
void *av1_s8ph_00218490(void *a0, void *a1, u8 a2, s32 a3) {
    void *p = av1_s8ph_c_00218e28_p4(a0, a1, a2, a3);
    return p;
}

/* 0x00218bb0 (88B) */
void *av1_s8ph_00218bb0(void *a0) {
    void *p = a0;
    if (p == NULL) {
        return NULL;
    }
    return AV1_O0_RD_F10(p);
}

/* 0x00218cb0 (160B) */
void *av1_s8ph_00218cb0(void) {
    s32 i = 0;
    while (i < av1_s8ph_gp_00427cdc) {
        if (AV1_O0_SLOT36_F18(av1_s8ph_gp_00427cd8, i) == 0) {
            return AV1_O0_SLOT36_PTR(av1_s8ph_gp_00427cd8, i);
        }
        i++;
    }
    return NULL;
}

/* 0x00219420 (160B) */
void *av1_s8ph_00219420(void) {
    s32 i = 0;
    while (i < av1_s8ph_gp_00427ce4) {
        if (AV1_O0_SLOT24_F0(av1_s8ph_gp_00427ce0, i) == 0) {
            return AV1_O0_SLOT24_PTR(av1_s8ph_gp_00427ce0, i);
        }
        i++;
    }
    return NULL;
}

/* 0x00219fe0 (56B) */
void av1_s8ph_00219fe0(void) {
    av1_s8ph_c_002202a8_v0();
    av1_s8ph_c_0021f4f0_v0();
}

/* 0x0021a260 (36B) */
void av1_s8ph_0021a260(s32 a0) {
    (void)a0;
}

/* 0x0021a5b8 (56B) */
void av1_s8ph_0021a5b8(void *a0) {
    av1_s8ph_c_0021c0a8_vp(a0);
}

/* 0x0021a610 (68B) */
void av1_s8ph_0021a610(void *a0, void *a1) {
    av1_s8ph_c_0021c0f8_vppi(a0, a1, 1);
}

/* 0x0021a658 (84B) */
void *av1_s8ph_0021a658(void *a0) {
    av1_s8ph_c_0021c0f8_vppi(a0, av1_s8ph_g_00435300, 1);
    return av1_s8ph_g_00435300;
}

/* 0x0021a6b0 (84B) */
void *av1_s8ph_0021a6b0(void *a0) {
    av1_s8ph_c_0021c0f8_vppi(a0, av1_s8ph_g_00435400, 0);
    return av1_s8ph_g_00435400;
}

/* 0x0021a708 (64B) */
void av1_s8ph_0021a708(u8 a0) {
    av1_s8ph_c_002213c8_vu(a0);
}

/* 0x0021a748 (64B) */
s32 av1_s8ph_0021a748(void) {
    return av1_s8ph_c_002213f0_i0();
}

/* 0x0021a788 (76B) */
s32 av1_s8ph_0021a788(void *a0) {
    return av1_s8ph_002182b0(NULL, a0);
}

/* 0x0021a7d8 (100B) */
s32 av1_s8ph_0021a7d8(void *a0) {
    u8 buf[256];
    av1_s8ph_c_0021c0f8_vppi(a0, buf, 1);
    return av1_s8ph_c_0021b438_ip(buf);
}

/* 0x0021a840 (76B) */
s32 av1_s8ph_0021a840(void *a0) {
    return av1_s8ph_00218330(NULL, a0);
}

/* 0x0021b238 (124B) */
s32 av1_s8ph_0021b238(AV1_S8PH_O0_REG void *a0, s32 a1) {
    (void)a1;
    if (av1_s8ph_c_00221558_ip(a0) != 0) {
        av1_s8ph_c_00218a68_vp(AV1_O0_RD_F4(a0));
    } else {
        av1_s8ph_c_0021b658_vp(AV1_O0_RD_F4(a0));
    }
    AV1_O0_WR_F0(a0, NULL);
    return 1;
}

/* 0x0021c8d0 (112B) */
void *av1_s8ph_0021c8d0(void) {
    void *p = av1_s8ph_c_0021b3e0_p0();
    if (p == NULL) {
        return NULL;
    }
    av1_s8ph_c_00221778_vpp(av1_s8ph_g_0042cad0, p);
    return p;
}

/* 0x0021c940 (96B) */
void av1_s8ph_0021c940(void *a0) {
    if (a0 == NULL) {
        return;
    }
    av1_s8ph_c_00221820_vpp(av1_s8ph_g_0042cad0, a0);
    av1_s8ph_c_0021d2b8_vp(a0);
}

/* 0x0021c9f0 (68B) */
void av1_s8ph_0021c9f0(s32 a0) {
    av1_s8ph_gp_00427e40 = av1_s8ph_g_003e5550[a0];
}

/* 0x0021ca38 (64B) */
void av1_s8ph_0021ca38(s32 a0) {
    av1_s8ph_gp_00427e50 = av1_s8ph_gp_00427e48[a0];
}

/* 0x0021c9a0 (72B) */
void av1_s8ph_0021c9a0(void) {
    av1_s8ph_c_0021d3d8_v0();
    av1_s8ph_0021c9f0(1);
    av1_s8ph_0021ca38(0);
}

/* 0x0021d068 (48B) */
void av1_s8ph_0021d068(u8 a0) {
    av1_s8ph_gp_00427e5a = a0;
}

/* 0x0021d6e0 (148B) */
void *av1_s8ph_0021d6e0(void *a0, void *a1, s32 a2, u32 a3) {
    void *p = AV1_O0_RD_F4(a0);
    AV1_O0_WR_F4(a0, AV1_O0_RD_F0(AV1_O0_RD_F4(a0)));
    AV1_O0_WR_F0(p, NULL);
    AV1_O0_WR_F4(p, a1);
    AV1_O0_WR_FC_S32(p, a2);
    AV1_O0_WR_F8_U16(p, a3);
    AV1_O0_WR_FA_U16(p, 0U);
    return p;
}

/* 0x0021dd58 (136B) */
void *av1_s8ph_0021dd58(void *a0, u32 a1) {
    AV1_S8PH_O0_LOOP_INIT(steps);
    while (a0 != NULL AV1_S8PH_O0_LOOP_GUARD(steps)) {
        if ((u32)AV1_O0_RD_FC(a0) >= a1) {
            return a0;
        }
        a0 = AV1_O0_RD_F0(a0);
        AV1_S8PH_O0_LOOP_STEP(steps);
    }
    return NULL;
}

/* 0x0021ded0 (132B) */
void *av1_s8ph_0021ded0(void *a0, u32 a1) {
    void *best = NULL;
    AV1_S8PH_O0_LOOP_INIT(steps);
    while (a0 != NULL AV1_S8PH_O0_LOOP_GUARD(steps)) {
        if ((u32)AV1_O0_RD_FC(a0) >= a1) {
            best = a0;
        }
        a0 = AV1_O0_RD_F0(a0);
        AV1_S8PH_O0_LOOP_STEP(steps);
    }
    return best;
}

/* 0x0021e288 (132B) */
void *av1_s8ph_0021e288(void *a0, void *a1) {
    AV1_S8PH_O0_LOOP_INIT(steps);
    while (a0 != NULL AV1_S8PH_O0_LOOP_GUARD(steps)) {
        if (a1 == AV1_O0_RD_F4(a0)) {
            return a0;
        }
        a0 = AV1_O0_RD_F0(a0);
        AV1_S8PH_O0_LOOP_STEP(steps);
    }
    return NULL;
}

/* 0x0021e470 (132B) */
void av1_s8ph_0021e470(void *a0, void *a1) {
    AV1_S8PH_O0_LOOP_INIT(steps);
    while (AV1_O0_RD_F0(a0) != NULL AV1_S8PH_O0_LOOP_GUARD(steps)) {
        if (AV1_O0_RD_F0(a0) == a1) {
            AV1_O0_WR_F0(a0, AV1_O0_RD_F0(a1));
            break;
        }
        a0 = AV1_O0_RD_F0(a0);
        AV1_S8PH_O0_LOOP_STEP(steps);
    }
}

/* 0x0021e4f8 (68B) */
void av1_s8ph_0021e4f8(void *a0, void *a1) {
    AV1_O0_WR_F0(a1, AV1_O0_RD_F0(a0));
    AV1_O0_WR_F0(a0, a1);
}

/* 0x0021e8a8 (120B) */
s32 av1_s8ph_0021e8a8(void *a0) {
    s32 sum = 0;
    AV1_S8PH_O0_LOOP_INIT(steps);
    while (a0 != NULL AV1_S8PH_O0_LOOP_GUARD(steps)) {
        sum += AV1_O0_RD_FC(a0);
        a0 = AV1_O0_RD_F0(a0);
        AV1_S8PH_O0_LOOP_STEP(steps);
    }
    return sum;
}

/* 0x0021e920 (112B) */
s32 av1_s8ph_0021e920(void *a0) {
    s32 cnt = 0;
    AV1_S8PH_O0_LOOP_INIT(steps);
    while (a0 != NULL AV1_S8PH_O0_LOOP_GUARD(steps)) {
        cnt++;
        a0 = AV1_O0_RD_F0(a0);
        AV1_S8PH_O0_LOOP_STEP(steps);
    }
    return cnt;
}

/* 0x0021ead0 (112B) */
s32 av1_s8ph_0021ead0(void *a0) {
    void *p = av1_s8ph_c_0021d5a0_pp(a0);
    if (p != NULL) {
        return AV1_O0_RD_F18(p);
    } else {
        return 0;
    }
}

/* 0x0021ec58 (88B) */
void av1_s8ph_0021ec58(void *a0) {
    void *p = av1_s8ph_c_0021d5a0_pp(a0);
    if (p != NULL) {
        AV1_O0_WR_F2C(p, 0x7fffffffU);
    }
}

/* 0x0021f030 (68B) */
void av1_s8ph_0021f030(void *a0, void *a1) {
    AV1_O0_WR_F0(a0, NULL);
    AV1_O0_WR_F4(a0, a1);
    AV1_O0_WR_F8(a0, NULL);
}

/* 0x0021f320 (108B) */
void *av1_s8ph_0021f320(void *a0) {
    void *p;
    if ((p = AV1_O0_RD_F0(a0)) == NULL) {
        return NULL;
    }
    av1_s8ph_c_0021f1c8_vpp(a0, p);
    return p;
}

/* 0x0021f390 (108B) */
void av1_s8ph_0021f390(void *a0, void *a1) {
#if defined(__mips__)
    AV1_O0_WR_NEXT_OFF(a1, (s32)AV1_O0_RD_F4(a0), AV1_O0_RD_F0(a0));
#else
    AV1_O0_WR_NEXT_OFF(a1, (s32)(uintptr_t)AV1_O0_RD_F4(a0), AV1_O0_RD_F0(a0));
#endif
    AV1_O0_WR_F0(a0, a1);
    if (AV1_O0_RD_F8(a0) == NULL) {
        AV1_O0_WR_F8(a0, a1);
    }
}

/* 0x0021f628 (92B) */
void av1_s8ph_0021f628(void) {
    av1_s8ph_c_0021f4f0_v0();
    av1_s8ph_c_00221a50_vp(av1_s8ph_g_0042caf0);
    if (av1_s8ph_gp_00427e88 != NULL) {
        av1_s8ph_c_0021d098_vp(av1_s8ph_gp_00427e88);
        av1_s8ph_gp_00427e88 = NULL;
    }
}

/* 0x0021ff10 (32B) */
void av1_s8ph_0021ff10(void) {
}

/* 0x00217960 (184B) */
void av1_s8ph_00217960(void *a0, void *a1) {
    AV1_O0_WR_NEXT_OFF(a1, AV1_O0_RD_F8_S32(a0), AV1_O0_RD_F0(a0));
    if (AV1_O0_RD_F0(a0) != NULL) {
        AV1_O0_WR_NEXT_OFF(AV1_O0_RD_NEXT_OFF(a1, AV1_O0_RD_F8_S32(a0)), AV1_O0_RD_FC(a0), a1);
    }
    AV1_O0_WR_NEXT_OFF(a1, AV1_O0_RD_FC(a0), NULL);
    AV1_O0_WR_F0(a0, a1);
    if (AV1_O0_RD_F4(a0) == NULL) {
        AV1_O0_WR_F4(a0, a1);
    }
}

/* 0x002183c8 (196B) */
s32 av1_s8ph_002183c8(void *a0, void *a1, s32 *a2, s32 *a3) {
    void *p = av1_s8ph_c_00218e28_p4(a0, a1, 0U, 0);
    if (p == NULL) {
        return 0;
    }
    if (AV1_O0_SLOT24_F0(p, 0) != 19) {
        return 0;
    }
    *a3 = AV1_O0_RD_F4_S32(p);
    *a2 = AV1_O0_RD_F10_S32(p);
    av1_s8ph_c_002194c0_vp(p);
    return 1;
}

/* 0x00218c08 (168B) */
void *av1_s8ph_00218c08(void *a0, s32 a1) {
    void *p = a0;
    if (p == NULL) {
        return NULL;
    }
    if (a1 < 0 || a1 >= AV1_O0_RD_F10_S32(p)) {
        return NULL;
    }
    return AV1_O0_SLOT12_F0(AV1_O0_RD_F18_P(p), a1);
}

/* 0x0021ac68 (192B) */
void *av1_s8ph_0021ac68(void) {
    s32 i = 0;
    while (i < av1_s8ph_gp_00427dcc) {
#if defined(__mips__)
        if (av1_s8ph_c_00221518_ip(&av1_s8ph_gp_00427dd0[i]) == 0) {
            return &av1_s8ph_gp_00427dd0[i];
        }
#else
        if (av1_s8ph_c_00221518_ip((u8 *)av1_s8ph_gp_00427dd0 + (s64)i * 8) == 0) {
            return (u8 *)av1_s8ph_gp_00427dd0 + (s64)i * 8;
        }
#endif
        i++;
    }
    AV1_O0_WR_E0C(4);
    return NULL;
}

/* 0x0021d630 (172B) */
void av1_s8ph_0021d630(void *a0, s32 a1) {
    s32 i;
    for (i = 0; (u32)i < (u32)(a1 - 1); i++) {
#if defined(__mips__)
        ((Av1S8PhSlot16 *)a0)[i].f0 = &((Av1S8PhSlot16 *)a0)[i + 1];
#else
        av1_s8ph_ptr32_write((u8 *)a0 + (s64)i * 16, 0, (u8 *)a0 + (s64)i * 16 + 16);
#endif
    }
#if defined(__mips__)
    *(Av1S8PhSlot16 **)((u8 *)(&((Av1S8PhSlot16 *)a0)[a1]) - 16) = NULL;
#else
    av1_s8ph_ptr32_write((u8 *)a0 + (s64)a1 * 16 - 16, 0, NULL);
#endif
}

/* 0x0021e0e8 (172B) */
void *av1_s8ph_0021e0e8(void *a0, u32 a1) {
    while (a0 != NULL) {
        if (a1 >= AV1_O0_RD_F14(a0) && a1 < AV1_O0_RD_F14(a0) + AV1_O0_RD_F18_U32(a0)) {
            return a0;
        }
        a0 = AV1_O0_RD_F0(a0);
    }
    return NULL;
}

/* 0x0021fe50 (180B) */
void av1_s8ph_0021fe50(void) {
    s32 i;
    av1_s8ph_g_0042cb48[0] = 0ULL;
    av1_s8ph_gp_00427e98 = av1_s8ph_c_0021ff30_i0();
    if (av1_s8ph_gp_00427f19 != 0U) {
        av1_s8ph_g_0042cb60[0] = av1_s8ph_gp_00427e98;
        av1_s8ph_gp_00427f19 = 0U;
    }
    av1_s8ph_g_0042cb40[0] = NULL;
    for (i = 0; i < 15; i++) {
        av1_s8ph_g_00436610[i] = av1_s8ph_gp_00427e98;
    }
}

/* 0x0021df58 (192B) */
void *av1_s8ph_0021df58(void *a0, u32 a1) {
#if defined(__mips__)
    Av1S8PhDf58Best best = av1_s8ph_gp_00427e70;
#else
    Av1S8PhDf58Best best = { NULL, 0xffffffffU };
    (void)av1_s8ph_gp_00427e70;
#endif
    while (a0 != NULL) {
        if ((u32)AV1_O0_RD_FC(a0) >= a1 && (u32)AV1_O0_RD_F4_S32(a0) < best.f4) {
            best.f0 = a0;
            best.f4 = (u32)AV1_O0_RD_F4_S32(a0);
        }
        a0 = AV1_O0_RD_F0(a0);
    }
    return best.f0;
}

/* 0x0021f428 (196B) */
s32 av1_s8ph_0021f428(s32 a0) {
    s32 i;
    av1_s8ph_gp_00427e88 = av1_s8ph_0021ca78((void *)(av1_s8ph_o0_uptr)(a0 * 0x34), 16U, 0U);
    i = 0;
    while (i < a0) {
#if defined(__mips__)
        av1_s8ph_c_002218f0_vpp(av1_s8ph_g_0042caf0, &((Av1S8PhSlot52 *)av1_s8ph_gp_00427e88)[i]);
#else
        av1_s8ph_c_002218f0_vpp(av1_s8ph_g_0042caf0, (u8 *)av1_s8ph_gp_00427e88 + (s64)i * 0x34);
#endif
        i++;
    }
    AV1_O0_WR_CB10(NULL);
    return 0;
}
