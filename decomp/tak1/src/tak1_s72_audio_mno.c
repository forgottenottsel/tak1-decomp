#include "ps2_types.h"
#if !defined(__mips__)
#include <stddef.h>
#include <string.h>

static inline u32 av1_s72as_rd_u32_mno(const void *base, s32 off) {
    u32 v = 0U;
    if (base != NULL) {
        memcpy(&v, (const u8 *)base + off, sizeof(v));
    }
    return v;
}

static inline void av1_s72as_wr_u32_mno(void *base, s32 off, u32 val) {
    if (base != NULL) {
        memcpy((u8 *)base + off, &val, sizeof(val));
    }
}

static inline f32 av1_s72as_rd_f32_mno(const void *base, s32 off) {
    f32 v = 0.0f;
    if (base != NULL) {
        memcpy(&v, (const u8 *)base + off, sizeof(v));
    }
    return v;
}

static inline void av1_s72as_wr_f32_mno(void *base, s32 off, f32 val) {
    if (base != NULL) {
        memcpy((u8 *)base + off, &val, sizeof(val));
    }
}
#endif

/* Tak 1 (SLUS-20519) Sprint 7.2 Audio split unit:
 * ee-gcc-2.95.3-136 -O2 -G0 -fno-common -mno-split-addresses -snas
 */

extern u32 av1_s72as_00428668;

/* 0x00364968 (80 B) */
void av1_s72as_00364968(u8 *self) {
    u8 *p;
#if !defined(__mips__)
    if (self == NULL) {
        return;
    }
    p = self + 0x60;
    p[0x44] = 1U;
    {
        u32 flags = av1_s72as_rd_u32_mno(p, 0x30) & av1_s72as_00428668;
        av1_s72as_wr_u32_mno(p, 0x40, 0U);
        switch (flags) {
            case 0x10U:
                av1_s72as_wr_f32_mno(p, 0x3c, av1_s72as_rd_f32_mno(p, 0x38));
                break;
            case 0x20U:
                av1_s72as_wr_f32_mno(p, 0x3c, av1_s72as_rd_f32_mno(p, 0x34));
                break;
            default:
                break;
        }
    }
#else
    p = self + 0x60;
    p[0x44] = 1U;
    {
        u32 flags = *(u32 *)(p + 0x30) & av1_s72as_00428668;
        *(u32 *)(p + 0x40) = 0U;
        switch (flags) {
            case 0x10U:
                *(f32 *)(p + 0x3c) = *(f32 *)(p + 0x38);
                break;
            case 0x20U:
                *(f32 *)(p + 0x3c) = *(f32 *)(p + 0x34);
                break;
            default:
                break;
        }
    }
#endif
}

/* 0x00364258 (88 B) */
void av1_s72as_00364258(u8 *self) {
    u8 *p;
#if !defined(__mips__)
    if (self == NULL) {
        return;
    }
    p = self + 0x60;
    p[0x44] = 0U;
    switch (av1_s72as_rd_u32_mno(p, 0x30) & av1_s72as_00428668) {
        case 0x10U: {
            f32 a = av1_s72as_rd_f32_mno(p, 0x38);
            f32 b = av1_s72as_rd_f32_mno(p, 0x3c);
            av1_s72as_wr_f32_mno(p, 0x3c, a);
            av1_s72as_wr_f32_mno(p, 0x38, b);
            break;
        }
        case 0x20U: {
            f32 a = av1_s72as_rd_f32_mno(p, 0x34);
            f32 b = av1_s72as_rd_f32_mno(p, 0x3c);
            av1_s72as_wr_f32_mno(p, 0x3c, a);
            av1_s72as_wr_f32_mno(p, 0x34, b);
            break;
        }
        default:
            break;
    }
#else
    p = self + 0x60;
    p[0x44] = 0U;
    switch (*(u32 *)(p + 0x30) & av1_s72as_00428668) {
        case 0x10U: {
            f32 a = *(f32 *)(p + 0x38);
            f32 b = *(f32 *)(p + 0x3c);
            *(f32 *)(p + 0x3c) = a;
            *(f32 *)(p + 0x38) = b;
            break;
        }
        case 0x20U: {
            f32 a = *(f32 *)(p + 0x34);
            f32 b = *(f32 *)(p + 0x3c);
            *(f32 *)(p + 0x3c) = a;
            *(f32 *)(p + 0x34) = b;
            break;
        }
        default:
            break;
    }
#endif
}
