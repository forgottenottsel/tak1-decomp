#include "ps2_types.h"

/* Tak 1 (SLUS-20519) Sprint 8 Debug/Pool -G0 Helpers (ee-gcc-2.95.3-136 -O0 -G0 -fno-common). */

#if defined(__mips__)
typedef struct Av1S8PhO0G0Item {
    struct Av1S8PhO0G0Item *f0;
    u8 pad4[8];
    void (*fc)(void *a0);
    u8 pad10[8];
    void *f18;
    u32 f1c;
    s32 f20;
    u32 f24;
    f32 f28;
    u8 pad2c[16];
} Av1S8PhO0G0Item;
#define AV1_O0G0_RD_F0(p)      (((const Av1S8PhO0G0Item *)(p))->f0)
#define AV1_O0G0_RD_FC(p)      (((const Av1S8PhO0G0Item *)(p))->fc)
#define AV1_O0G0_WR_F18(p, v)  (((Av1S8PhO0G0Item *)(p))->f18 = (void *)(v))
#define AV1_O0G0_RD_F1C(p)     (((Av1S8PhO0G0Item *)(p))->f1c)
#define AV1_O0G0_WR_F1C(p, v)  (((Av1S8PhO0G0Item *)(p))->f1c = (u32)(v))
#define AV1_O0G0_RD_F20(p)     (((const Av1S8PhO0G0Item *)(p))->f20)
#define AV1_O0G0_RD_F20_P(p)   ((void *)(((const Av1S8PhO0G0Item *)(p))->f20))
#define AV1_O0G0_RD_F24(p)     (((const Av1S8PhO0G0Item *)(p))->f24)
#define AV1_O0G0_WR_F24(p, v)  (((Av1S8PhO0G0Item *)(p))->f24 = (u32)(v))
#define AV1_O0G0_WR_F28(p, v)  (((Av1S8PhO0G0Item *)(p))->f28 = (f32)(v))
#define AV1_O0G0_OFF(p, o)     ((void *)((u8 *)(p) + (o)))
#else
#include <stdint.h>
#include <string.h>
#if defined(__GNUC__) || defined(__clang__)
#define AV1_S8PH_O0G0_UNUSED __attribute__((unused))
#else
#define AV1_S8PH_O0G0_UNUSED
#endif
extern void *av1_s8ph_ptr32_read(const void *base, s32 off);
extern void  av1_s8ph_ptr32_write(void *base, s32 off, const void *val);
static inline AV1_S8PH_O0G0_UNUSED s32 av1_s8ph_o0g0_rd_s32(const void *b, s32 o) {
    s32 v = 0;
    if (b == NULL) { return 0; }
    memcpy(&v, (const u8 *)b + (s64)o, sizeof(v));
    return v;
}
static inline AV1_S8PH_O0G0_UNUSED u32 av1_s8ph_o0g0_rd_u32(const void *b, s32 o) {
    u32 v = 0U;
    if (b == NULL) { return 0U; }
    memcpy(&v, (const u8 *)b + (s64)o, sizeof(v));
    return v;
}
static inline AV1_S8PH_O0G0_UNUSED void av1_s8ph_o0g0_wr_u32(void *b, s32 o, u32 v) {
    if (b == NULL) { return; }
    memcpy((u8 *)b + (s64)o, &v, sizeof(v));
}
static inline AV1_S8PH_O0G0_UNUSED void av1_s8ph_o0g0_wr_f32(void *b, s32 o, f32 v) {
    if (b == NULL) { return; }
    memcpy((u8 *)b + (s64)o, &v, sizeof(v));
}
#define AV1_O0G0_RD_F0(p)      av1_s8ph_ptr32_read((p), 0)
#define AV1_O0G0_RD_FC(p)      ((void (*)(void *))0)
#define AV1_O0G0_WR_F18(p, v)  av1_s8ph_ptr32_write((p), 24, (v))
#define AV1_O0G0_RD_F1C(p)     av1_s8ph_o0g0_rd_u32((p), 28)
#define AV1_O0G0_WR_F1C(p, v)  av1_s8ph_o0g0_wr_u32((p), 28, (u32)(v))
#define AV1_O0G0_RD_F20(p)     av1_s8ph_o0g0_rd_s32((p), 32)
#define AV1_O0G0_RD_F20_P(p)   av1_s8ph_ptr32_read((p), 32)
#define AV1_O0G0_RD_F24(p)     av1_s8ph_o0g0_rd_u32((p), 36)
#define AV1_O0G0_WR_F24(p, v)  av1_s8ph_o0g0_wr_u32((p), 36, (u32)(v))
#define AV1_O0G0_WR_F28(p, v)  av1_s8ph_o0g0_wr_f32((p), 40, (f32)(v))
#define AV1_O0G0_OFF(p, o)     ((p != NULL) ? ((u8 *)(p) + (s64)(o)) : NULL)
#endif

extern void *av1_s8ph_g_003e53c0;
extern void *av1_s8ph_g_003e53c4;
extern void *av1_s8ph_g_003e53c8;
extern void *av1_s8ph_g_003e53cc;
extern void *av1_s8ph_g_003e53d8;
extern u32   av1_s8ph_g_003e53e8;
extern u8    av1_s8ph_g_0042cae0[32];
extern u8    av1_s8ph_g_0042cb00[32];
extern void *av1_s8ph_g_0042cb10;
extern void *av1_s8ph_g_0042cb24;
extern void *av1_s8ph_g_0042cb2c;
extern u8    av1_s8ph_g_0042cb30[32];
extern u8    av1_s8ph_g_0042cb14;
extern s32   av1_s8ph_g_00435618[320];
extern void *av1_s8ph_gp_00427e0c;

extern void  av1_s8ph_c_00217c88_v0(void);
extern void *av1_s8ph_c_0021cd30_pppi(void *a0, void *a1, s32 a2);
extern void  av1_s8ph_c_0021d098_vp(void *a0);
extern void *av1_s8ph_c_0021d778_p4(void *a0, void *a1, u32 a2, u16 a3);
extern void *av1_s8ph_c_0021e0e8_pp(void *a0, void *a1);
extern void  av1_s8ph_c_0021e990_v5(void *a0, s32 a1, s32 a2, s32 a3, s32 a4);
extern void  av1_s8ph_c_0021ecb0_vppp(void *a0, void *a1, void *a2);
extern s32   av1_s8ph_c_0021eda0_ip(void *a0);
extern u8    av1_s8ph_c_0021eef0_up(void *a0);
extern void  av1_s8ph_c_002204c0_v0(void);
extern s32   av1_s8ph_c_002215d8_i0(void);
extern s32   av1_s8ph_c_00221618_i0(void);
extern void  av1_s8ph_c_002218f0_vpp(void *a0, void *a1);
extern void  av1_s8ph_c_002219c0_vpp(void *a0, void *a1);
extern void  av1_s8ph_c_002220e4_vp(void *a0);
extern void  av1_s8ph_c_00383290_vp(void *a0);

extern void  av1_s8ph_002173c8(void *a0, void *a1);
extern s32   av1_s8ph_0021ead0(void *a0);
extern u8    av1_s8ph_c_0021ebe0_up(void *a0);
extern void  av1_s8ph_0021ec58(void *a0);
extern void  av1_s8ph_0021f628(void);
extern void  av1_s8ph_0021ff10(void);

void *av1_s8ph_0021d5a0(void *a0);
void  av1_s8ph_0021a138(void);

/* 0x0021a018 (136B) */
void av1_s8ph_0021a018(void) {
    av1_s8ph_g_003e53e8 = 0x12345678U;
    av1_s8ph_c_002204c0_v0();
    av1_s8ph_0021ff10();
    av1_s8ph_0021f628();
    av1_s8ph_c_00217c88_v0();
    if (av1_s8ph_g_003e53c8 != NULL) {
        av1_s8ph_c_00383290_vp(av1_s8ph_g_003e53c8);
        av1_s8ph_g_003e53c8 = NULL;
    }
    av1_s8ph_g_003e53cc = NULL;
}

/* 0x0021a0a0 (48B) */
void av1_s8ph_0021a0a0(void *a0) {
    av1_s8ph_g_003e53c0 = a0;
}

/* 0x0021a0d0 (48B) */
void av1_s8ph_0021a0d0(void *a0) {
    av1_s8ph_g_003e53c4 = a0;
}

/* 0x0021a108 (48B) */
void av1_s8ph_0021a108(void *a0) {
    av1_s8ph_g_003e53d8 = a0;
}

/* 0x0021a138 (48B) */
void av1_s8ph_0021a138(void) {
    if (av1_s8ph_g_003e53cc != NULL) {
    }
}

/* 0x0021a168 (100B) */
s32 av1_s8ph_0021a168(void) {
    if (av1_s8ph_g_003e53cc != NULL) {
        return av1_s8ph_c_0021eda0_ip(av1_s8ph_g_003e53cc);
    }
    return 1;
}

/* 0x0021a288 (88B) */
void av1_s8ph_0021a288(s32 a0, s32 a1, s32 a2, s32 a3) {
    av1_s8ph_c_0021e990_v5(av1_s8ph_g_003e53cc, a0, a1, a2, a3);
}

/* 0x0021a2e0 (72B) */
u8 av1_s8ph_0021a2e0(void) {
    return av1_s8ph_c_0021ebe0_up(av1_s8ph_g_003e53cc);
}

/* 0x0021a328 (56B) */
void av1_s8ph_0021a328(void) {
    av1_s8ph_0021ec58(av1_s8ph_g_003e53cc);
}

/* 0x0021a360 (72B) */
void av1_s8ph_0021a360(void *a0, void *a1) {
    av1_s8ph_c_0021ecb0_vppp(av1_s8ph_g_003e53cc, a0, a1);
}

/* 0x0021a3a8 (72B) */
s32 av1_s8ph_0021a3a8(void) {
    return av1_s8ph_0021ead0(av1_s8ph_g_003e53cc);
}

/* 0x0021ac30 (52B) */
void *av1_s8ph_0021ac30(void) {
    return av1_s8ph_gp_00427e0c;
}

/* 0x0021ca78 (132B) */
void *av1_s8ph_0021ca78(void *a0, u32 a1, u16 a2) {
    void *res;
    if (a1 < 16U) {
        a1 = 16U;
    }
    res = av1_s8ph_c_0021d778_p4(av1_s8ph_g_0042cb24, a0, a1, a2);
    return res;
}

/* 0x0021ccd8 (84B) */
void *av1_s8ph_0021ccd8(void *a0, void *a1) {
    return av1_s8ph_c_0021cd30_pppi(a0, a1, 16);
}

/* 0x0021cfe8 (124B) */
u32 av1_s8ph_0021cfe8(void *a0) {
    u32 res = 0xffffffffU;
    if (av1_s8ph_g_0042cb24 != NULL) {
        res = (u32)AV1_O0G0_RD_F20(av1_s8ph_g_0042cb24);
    }
    av1_s8ph_g_0042cb24 = av1_s8ph_0021d5a0(a0);
    return res;
}

/* 0x0021d2b8 (144B) */
void av1_s8ph_0021d2b8(void *a0) {
    if (av1_s8ph_c_002215d8_i0() != 0) {
        void *p = av1_s8ph_c_0021e0e8_pp(av1_s8ph_g_0042cb2c, a0);
        if (p != NULL) {
            av1_s8ph_c_0021d098_vp(a0);
        }
    } else {
        if (av1_s8ph_c_00221618_i0() == 0) {
            av1_s8ph_c_00383290_vp(a0);
        }
    }
}

/* 0x0021d348 (144B) */
void av1_s8ph_0021d348(void *a0) {
    if (av1_s8ph_c_002215d8_i0() != 0) {
        void *p = av1_s8ph_c_0021e0e8_pp(av1_s8ph_g_0042cb2c, a0);
        if (p != NULL) {
            av1_s8ph_c_0021d098_vp(a0);
        }
    } else {
        if (av1_s8ph_c_00221618_i0() == 0) {
            av1_s8ph_c_00383290_vp(a0);
        }
    }
}

/* 0x0021d5a0 (140B) */
void *av1_s8ph_0021d5a0(void *a0) {
    void *p = av1_s8ph_g_0042cb2c;
    while (p != NULL) {
        if (AV1_O0G0_RD_F20_P(p) == a0) {
            return p;
        }
        p = AV1_O0G0_RD_F0(p);
    }
    return NULL;
}

/* 0x0021eb40 (160B) */
void av1_s8ph_0021eb40(void *a0, u8 a1) {
    void *p = av1_s8ph_0021d5a0(a0);
    if (p != NULL) {
        if (a1 != 0U) {
            AV1_O0G0_WR_F1C(p, AV1_O0G0_RD_F1C(p) | 1U);
        } else {
            AV1_O0G0_WR_F1C(p, AV1_O0G0_RD_F1C(p) & ~1U);
        }
        av1_s8ph_0021ec58(a0);
    }
}

/* 0x00217408 (180B) */
void av1_s8ph_00217408(u8 a0, u8 a1) {
    u32 i;
    u32 val;
    if (a1 != 0U) {
        val = 0xffffffffU;
    } else {
        val = 0U;
    }
    i = 0U;
    while (i < 320U) {
        av1_s8ph_g_00435618[i] = (s32)val;
        i++;
    }
    av1_s8ph_g_0042cb14 = a0;
}

/* 0x0021f800 (160B) */
void av1_s8ph_0021f800(void *a0) {
    AV1_O0G0_WR_F18(av1_s8ph_g_0042cb10, a0);
    AV1_O0G0_WR_F24(av1_s8ph_g_0042cb10, AV1_O0G0_RD_F24(av1_s8ph_g_0042cb10) & 0x3fffffffU);
    AV1_O0G0_WR_F24(av1_s8ph_g_0042cb10, AV1_O0G0_RD_F24(av1_s8ph_g_0042cb10) | 0x80000000U);
    av1_s8ph_002173c8(av1_s8ph_g_0042cb30, AV1_O0G0_OFF(av1_s8ph_g_0042cb10, 0x2c));
}

/* 0x0021f8a0 (160B) */
void av1_s8ph_0021f8a0(f32 a0) {
    AV1_O0G0_WR_F28(av1_s8ph_g_0042cb10, a0);
    AV1_O0G0_WR_F24(av1_s8ph_g_0042cb10, AV1_O0G0_RD_F24(av1_s8ph_g_0042cb10) & 0x3fffffffU);
    AV1_O0G0_WR_F24(av1_s8ph_g_0042cb10, AV1_O0G0_RD_F24(av1_s8ph_g_0042cb10) | 0x40000000U);
    av1_s8ph_002173c8(av1_s8ph_g_0042cb30, AV1_O0G0_OFF(av1_s8ph_g_0042cb10, 0x2c));
}

/* 0x0021f948 (144B) */
void av1_s8ph_0021f948(void) {
    void *p = av1_s8ph_g_0042cb10;
    if (AV1_O0G0_RD_FC(p) != NULL) {
        AV1_O0G0_RD_FC(p)(p);
    }
    av1_s8ph_c_002219c0_vpp(av1_s8ph_g_0042cae0, p);
    av1_s8ph_c_002218f0_vpp(av1_s8ph_g_0042cb00, p);
    av1_s8ph_c_002220e4_vp(av1_s8ph_g_0042cb30);
}
