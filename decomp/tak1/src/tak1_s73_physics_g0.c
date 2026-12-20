#include "ps2_types.h"

/* Tak 1 (SLUS-20519) Sprint 7.3 Engine & Physics (-O2 -G0 -fno-common). */

#if defined(__mips__)
#define AV1_OFF(b, o)           ((u8 *)(b) + (o))
#define AV1_RD_PTR32(b, o)      (*(u8 *const *)((const u8 *)(b) + (o)))
#define AV1_RD_S32(b, o)        (*(const s32 *)((const u8 *)(b) + (o)))
#define AV1_RD_U32(b, o)        (*(const u32 *)((const u8 *)(b) + (o)))
#define AV1_WR_U8(b, o, v)      (*(u8 *)((u8 *)(b) + (o)) = (v))
#define AV1_WR_S16(b, o, v)     (*(s16 *)((u8 *)(b) + (o)) = (v))
#define AV1_WR_U32(b, o, v)     (*(u32 *)((u8 *)(b) + (o)) = (v))
#else
#include <stdint.h>
#include <string.h>
#if defined(__GNUC__) || defined(__clang__)
#define AV1_S73PH_G0_UNUSED __attribute__((unused))
#else
#define AV1_S73PH_G0_UNUSED
#endif
extern void *av1_s73ph_ptr32_read(const void *base, s32 off);
static inline AV1_S73PH_G0_UNUSED u8 *av1_s73ph_g0_off(void *b, s32 o) {
    return (b != NULL) ? ((u8 *)b + (s64)o) : NULL;
}
static inline AV1_S73PH_G0_UNUSED void av1_s73ph_g0_wr_u8(void *b, s32 o, u8 v) {
    if (b == NULL) { return; }
    memcpy((u8 *)b + (s64)o, &v, sizeof(v));
}
#define AV1_OFF(b, o)           av1_s73ph_g0_off((b), (o))
#define AV1_RD_PTR32(b, o)      ((u8 *)av1_s73ph_ptr32_read((b), (o)))
#define AV1_WR_U8(b, o, v)      av1_s73ph_g0_wr_u8((b), (o), (v))
#endif

typedef struct {
    u8 pad0[0xe];
    char f0e[0x24];
    s16 f32;
    u8 pad34[0x64];
    void *f98[4];
} Av1S73PhG4374b0;

#if defined(__mips__)
extern Av1S73PhG4374b0 av1_s73ph_g_004374b0;
#else
extern OPENTAK_ALIGNED(8) u8 av1_s73ph_g_004374b0[256];
#endif

/* 0x00254ec0 (48B) */
void av1_s73ph_00254ec0(s32 idx, u16 sub) {
    s32 off = (sub & 0x7fffU) * 24;
#if defined(__mips__)
    u8 *p = (u8 *)av1_s73ph_g_004374b0.f98[idx] + off;
    *(u8 *)(p + 0x14) = 1U;
#else
    u8 *p = AV1_RD_PTR32(av1_s73ph_g_004374b0, 0x98 + idx * 4);
    AV1_WR_U8(AV1_OFF(p, off), 0x14, 1U);
#endif
}
