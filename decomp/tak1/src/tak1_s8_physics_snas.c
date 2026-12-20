#include "ps2_types.h"

/* Tak 1 (SLUS-20519) Sprint 8 Core Physics & Collision (-O2 -G0 -snas -fno-common). */

#if defined(__mips__)
#define AV1_S8PH_RD_U8(b, o)      (*(const u8 *)((const u8 *)(b) + (o)))
#define AV1_S8PH_RD_PTR32(b, o)   (*(u8 *const *)((const u8 *)(b) + (o)))

typedef void (*Av1S8PhV0)(void *self);
typedef void (*Av1S8PhVp)(void *self, void *a1);

#define AV1_S8PH_VCALL_V0(vt, off, obj) \
    ((*(const Av1S8PhV0 *)((const u8 *)(vt) + (off) + 4))((u8 *)(obj) + *(const s16 *)((const u8 *)(vt) + (off))))
#define AV1_S8PH_VCALL_VP(vt, off, obj, a1) \
    ((*(const Av1S8PhVp *)((const u8 *)(vt) + (off) + 4))((u8 *)(obj) + *(const s16 *)((const u8 *)(vt) + (off)), (a1)))
#else
#if defined(__GNUC__) || defined(__clang__)
#define AV1_S8PH_SNAS_UNUSED __attribute__((unused))
#else
#define AV1_S8PH_SNAS_UNUSED
#endif
extern void *av1_s8ph_ptr32_read(const void *base, s32 off);
static inline AV1_S8PH_SNAS_UNUSED u8 av1_s8ph_sn_rd_u8(const void *b, s32 o) {
    return (b != NULL) ? *((const u8 *)b + (s64)o) : 0U;
}
#define AV1_S8PH_RD_U8(b, o)       av1_s8ph_sn_rd_u8((b), (o))
#define AV1_S8PH_RD_PTR32(b, o)    ((u8 *)av1_s8ph_ptr32_read((b), (o)))
#define AV1_S8PH_VCALL_V0(vt, off, obj)        do { (void)(vt); (void)(off); (void)(obj); } while (0)
#define AV1_S8PH_VCALL_VP(vt, off, obj, a1)    do { (void)(vt); (void)(off); (void)(obj); (void)(a1); } while (0)
#endif

typedef struct {
    u32 f0;
    u8 f4;
    u8 pad5[3];
} Av1S8PhTbl8;

extern const u8 av1_s8ph_ro_003fc0b0[256];

extern s32 av1_s8ph_c_00122c08_i3(void *a0, u32 a1, u8 a2);
extern s32 av1_s8ph_c_00122d18_i3(void *a0, u32 a1, u8 a2);
extern s32 av1_s8ph_c_00122e28_i3(void *a0, u32 a1, u8 a2);

/* 0x001c2978 (68B) */
s32 av1_s8ph_001c2978(u8 *a0, s32 a1) {
    if (AV1_S8PH_RD_U8(a0, 8) != 0U) {
        return av1_s8ph_c_00122e28_i3(
            AV1_S8PH_RD_PTR32(a0, 4),
            ((const Av1S8PhTbl8 *)av1_s8ph_ro_003fc0b0)[a1].f0,
            ((const Av1S8PhTbl8 *)av1_s8ph_ro_003fc0b0)[a1].f4
        );
    }
    return 0;
}

/* 0x001c29c0 (68B) */
s32 av1_s8ph_001c29c0(u8 *a0, s32 a1) {
    if (AV1_S8PH_RD_U8(a0, 8) != 0U) {
        return av1_s8ph_c_00122c08_i3(
            AV1_S8PH_RD_PTR32(a0, 4),
            ((const Av1S8PhTbl8 *)av1_s8ph_ro_003fc0b0)[a1].f0,
            ((const Av1S8PhTbl8 *)av1_s8ph_ro_003fc0b0)[a1].f4
        );
    }
    return 0;
}

/* 0x001c2a08 (68B) */
s32 av1_s8ph_001c2a08(u8 *a0, s32 a1) {
    if (AV1_S8PH_RD_U8(a0, 8) != 0U) {
        return av1_s8ph_c_00122d18_i3(
            AV1_S8PH_RD_PTR32(a0, 4),
            ((const Av1S8PhTbl8 *)av1_s8ph_ro_003fc0b0)[a1].f0,
            ((const Av1S8PhTbl8 *)av1_s8ph_ro_003fc0b0)[a1].f4
        );
    }
    return 0;
}

/* 0x001c53ac (8B) */
s32 av1_s8ph_001c53ac(void) {
    return 0;
}

/* 0x001e1568 (92B) */
void av1_s8ph_001e1568(u8 *a0) {
    u8 flag = 0U;
    u8 *p = AV1_S8PH_RD_PTR32(AV1_S8PH_RD_PTR32(a0, 0), 0x3f0);
    u8 *sub;
    AV1_S8PH_VCALL_VP(AV1_S8PH_RD_PTR32(p, 4), 8, p, &flag);
    sub = AV1_S8PH_RD_PTR32(a0, 8);
    AV1_S8PH_VCALL_V0(AV1_S8PH_RD_PTR32(sub, 4), 0x38, sub);
}

/* 0x00206fa8 (92B) */
void av1_s8ph_00206fa8(u8 *a0) {
    s32 v;
    u8 *sub = AV1_S8PH_RD_PTR32(a0, 8);
    u8 *p;
    AV1_S8PH_VCALL_V0(AV1_S8PH_RD_PTR32(sub, 4), 0x38, sub);
    v = 0;
    p = AV1_S8PH_RD_PTR32(AV1_S8PH_RD_PTR32(a0, 0), 0x41c);
    AV1_S8PH_VCALL_VP(AV1_S8PH_RD_PTR32(p, 4), 8, p, &v);
}
