#include "ps2_types.h"

/* Tak 1 (SLUS-20519) Sprint 7.3 Engine & Physics (-O2 -G0 -mno-split-addresses -fno-common). */

#if defined(__mips__)
#define AV1_OFF(b, o)           ((u8 *)(b) + (o))
#define AV1_RD_PTR32(b, o)      (*(u8 *const *)((const u8 *)(b) + (o)))
#define AV1_RD_S16(b, o)        (*(const s16 *)((const u8 *)(b) + (o)))
#define AV1_RD_U16(b, o)        (*(const u16 *)((const u8 *)(b) + (o)))
#define AV1_RD_S32(b, o)        (*(const s32 *)((const u8 *)(b) + (o)))
#define AV1_RD_U32(b, o)        (*(const u32 *)((const u8 *)(b) + (o)))
#define AV1_RD_F32(b, o)        (*(const f32 *)((const u8 *)(b) + (o)))
#define AV1_WR_S16(b, o, v)     (*(s16 *)((u8 *)(b) + (o)) = (v))
#define AV1_WR_U32(b, o, v)     (*(u32 *)((u8 *)(b) + (o)) = (v))
#define AV1_WR_F32(b, o, v)     (*(f32 *)((u8 *)(b) + (o)) = (v))
#else
#include <stdint.h>
#include <string.h>
#if defined(__GNUC__) || defined(__clang__)
#define AV1_S73PH_MNO_UNUSED __attribute__((unused))
#else
#define AV1_S73PH_MNO_UNUSED
#endif
static inline AV1_S73PH_MNO_UNUSED u8 *av1_s73ph_mno_off(void *b, s32 o) {
    return (b != NULL) ? ((u8 *)b + (s64)o) : NULL;
}
static inline AV1_S73PH_MNO_UNUSED u32 av1_s73ph_mno_rd_u32(const void *b, s32 o) {
    u32 v = 0U;
    if (b == NULL) { return 0U; }
    memcpy(&v, (const u8 *)b + (s64)o, sizeof(v));
    return v;
}
static inline AV1_S73PH_MNO_UNUSED f32 av1_s73ph_mno_rd_f32(const void *b, s32 o) {
    f32 v = 0.0f;
    if (b == NULL) { return 0.0f; }
    memcpy(&v, (const u8 *)b + (s64)o, sizeof(v));
    return v;
}
static inline AV1_S73PH_MNO_UNUSED void av1_s73ph_mno_wr_u32(void *b, s32 o, u32 v) {
    if (b == NULL) { return; }
    memcpy((u8 *)b + (s64)o, &v, sizeof(v));
}
static inline AV1_S73PH_MNO_UNUSED void av1_s73ph_mno_wr_f32(void *b, s32 o, f32 v) {
    if (b == NULL) { return; }
    memcpy((u8 *)b + (s64)o, &v, sizeof(v));
}
#define AV1_OFF(b, o)           av1_s73ph_mno_off((b), (o))
#define AV1_RD_U32(b, o)        av1_s73ph_mno_rd_u32((b), (o))
#define AV1_RD_F32(b, o)        av1_s73ph_mno_rd_f32((b), (o))
#define AV1_WR_U32(b, o, v)     av1_s73ph_mno_wr_u32((b), (o), (v))
#define AV1_WR_F32(b, o, v)     av1_s73ph_mno_wr_f32((b), (o), (v))
#endif

extern u8 av1_s73ph_g_003e5700[256];
extern void *av1_s73ph_g_004283ac;

extern void  av1_s73ph_0027e9f8(const char *, const char *, char *);
extern void  av1_s73ph_c_0022a950_vpp(void *, void *);
extern void  av1_s73ph_c_0022ad28_vp3(void *, void *, void *);
extern void *av1_s73ph_c_0022af58_pp2(void *, void *);
extern void  av1_s73ph_c_00253438_vi(s32);
extern void  av1_s73ph_c_0027d390_vpp(void *, void *);

/* 0x00253a48 (60B) */
void av1_s73ph_00253a48(u32 used) {
    u32 avail = 0x4000U - used;
    if (avail < AV1_RD_U32(av1_s73ph_g_003e5700, 0x70)) {
        AV1_WR_U32(av1_s73ph_g_003e5700, 0x70, avail);
    }
    av1_s73ph_c_00253438_vi(0);
}

/* 0x0027a730 (60B) */
s32 av1_s73ph_0027a730(void *self, f32 dt) {
    f32 t = AV1_RD_F32(self, 0x1c);
    if (t != 0.0f) {
        t -= dt;
        AV1_WR_F32(self, 0x1c, t);
        if (t <= 0.0f) {
            return 1;
        }
    }
    return 0;
}

/* 0x0027d308 (132B) */
void *av1_s73ph_0027d308(void *a0, void *a1, void *a2) {
    u8 buf[256];
    void *res;
    av1_s73ph_c_0027d390_vpp(a1, a2);
    av1_s73ph_0027e9f8((const char *)a0, (const char *)a1, (char *)buf);
    av1_s73ph_c_0022ad28_vp3(av1_s73ph_g_004283ac, a1, buf);
    res = av1_s73ph_c_0022af58_pp2(av1_s73ph_g_004283ac, a1);
    av1_s73ph_c_0022a950_vpp(av1_s73ph_g_004283ac, a1);
    return res;
}
