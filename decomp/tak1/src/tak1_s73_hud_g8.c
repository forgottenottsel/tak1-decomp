#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

/* Tak 1 (SLUS-20519) Sprint 7.3 HUD / UI (-G8 -fno-common -snas). */

#if defined(__mips__)
#define AV1_RD_PTR(b, o)      (*(u8 *const *)((const u8 *)(b) + (o)))
#define AV1_RD_CPTR(b, o)     (*(const u8 *const *)((const u8 *)(b) + (o)))
#define AV1_RD_S8(b, o)       (*(const s8 *)((const u8 *)(b) + (o)))
#define AV1_RD_U8(b, o)       (*(const u8 *)((const u8 *)(b) + (o)))
#define AV1_RD_S16(b, o)      (*(const s16 *)((const u8 *)(b) + (o)))
#define AV1_RD_S32(b, o)      (*(const s32 *)((const u8 *)(b) + (o)))
#define AV1_WR_U8(b, o, v)    (*(u8 *)((u8 *)(b) + (o)) = (v))
#define AV1_WR_S32(b, o, v)   (*(s32 *)((u8 *)(b) + (o)) = (v))
#define AV1_WR_F32(b, o, v)   (*(f32 *)((u8 *)(b) + (o)) = (v))
#define AV1_WR_PTR32(b, o, v) (*(const void **)((u8 *)(b) + (o)) = (v))
#define AV1_OFF(b, o)         ((u8 *)(b) + (o))
#define AV1_VCALL(vt, o, T)   (*(const T *)((const u8 *)(vt) + (o)))
#else
#include <stdint.h>
#include <string.h>
extern void av1_s73wh_ptr32_write(void *base, s32 off, const void *val);
extern u8 *av1_s73wh_ptr32_read(const void *base, s32 off);
extern const u8 *av1_s73wh_cptr_read(const void *base, s32 off);
static inline u8 *av1_s73wh_hg8_off(void *b, s32 o) { return (b != NULL) ? ((u8 *)b + o) : NULL; }
static inline s8 av1_s73wh_hg8_rd_s8(const void *b, s32 o) { s8 v; if (b == NULL) { return 0; } memcpy(&v, (const u8 *)b + o, sizeof(v)); return v; }
static __attribute__((unused)) inline u8 av1_s73wh_hg8_rd_u8(const void *b, s32 o) { u8 v; if (b == NULL) { return 0U; } memcpy(&v, (const u8 *)b + o, sizeof(v)); return v; }
static inline s16 av1_s73wh_hg8_rd_s16(const void *b, s32 o) { s16 v; if (b == NULL) { return 0; } memcpy(&v, (const u8 *)b + o, sizeof(v)); return v; }
static __attribute__((unused)) inline s32 av1_s73wh_hg8_rd_s32(const void *b, s32 o) { s32 v; if (b == NULL) { return 0; } memcpy(&v, (const u8 *)b + o, sizeof(v)); return v; }
static __attribute__((unused)) inline void av1_s73wh_hg8_wr_u8(void *b, s32 o, u8 v) { if (b == NULL) { return; } memcpy((u8 *)b + o, &v, sizeof(v)); }
static __attribute__((unused)) inline void av1_s73wh_hg8_wr_s32(void *b, s32 o, s32 v) { if (b == NULL) { return; } memcpy((u8 *)b + o, &v, sizeof(v)); }
static __attribute__((unused)) inline void av1_s73wh_hg8_wr_f32(void *b, s32 o, f32 v) { if (b == NULL) { return; } memcpy((u8 *)b + o, &v, sizeof(v)); }
#define AV1_RD_PTR(b, o)      av1_s73wh_ptr32_read((b), (o))
#define AV1_RD_CPTR(b, o)     av1_s73wh_cptr_read((b), (o))
#define AV1_RD_S8(b, o)       av1_s73wh_hg8_rd_s8((b), (o))
#define AV1_RD_U8(b, o)       av1_s73wh_hg8_rd_u8((b), (o))
#define AV1_RD_S16(b, o)      av1_s73wh_hg8_rd_s16((b), (o))
#define AV1_RD_S32(b, o)      av1_s73wh_hg8_rd_s32((b), (o))
#define AV1_WR_U8(b, o, v)    av1_s73wh_hg8_wr_u8((b), (o), (v))
#define AV1_WR_S32(b, o, v)   av1_s73wh_hg8_wr_s32((b), (o), (v))
#define AV1_WR_F32(b, o, v)   av1_s73wh_hg8_wr_f32((b), (o), (v))
#define AV1_WR_PTR32(b, o, v) av1_s73wh_ptr32_write((b), (o), (v))
#define AV1_OFF(b, o)         av1_s73wh_hg8_off((b), (o))
#endif

typedef void (*Av1S73whHg8VtF1)(void *self, f32 a1);
typedef s32 (*Av1S73whHg8VtI0)(void *self);
#if !defined(__mips__)
static void av1_s73wh_hg8_noop_f1(void *self, f32 a1) { (void)self; (void)a1; }
static s32 av1_s73wh_hg8_noop_i0(void *self) { (void)self; return 0; }
static inline Av1S73whHg8VtF1 av1_s73wh_hg8_rdfn_f1(const void *vt, s32 o) { Av1S73whHg8VtF1 fn; if (vt == NULL) { return av1_s73wh_hg8_noop_f1; } memcpy(&fn, (const u8 *)vt + o, sizeof(fn)); return (fn != NULL) ? fn : av1_s73wh_hg8_noop_f1; }
static __attribute__((unused)) inline Av1S73whHg8VtI0 av1_s73wh_hg8_rdfn_i0(const void *vt, s32 o) { Av1S73whHg8VtI0 fn; if (vt == NULL) { return av1_s73wh_hg8_noop_i0; } memcpy(&fn, (const u8 *)vt + o, sizeof(fn)); return (fn != NULL) ? fn : av1_s73wh_hg8_noop_i0; }
#define AV1_VCALL_F1(vt, o)   (av1_s73wh_hg8_rdfn_f1((vt), (o)))
#define AV1_VCALL_I0(vt, o)   (av1_s73wh_hg8_rdfn_i0((vt), (o)))
#else
#define AV1_VCALL_F1(vt, o)   AV1_VCALL((vt), (o), Av1S73whHg8VtF1)
#define AV1_VCALL_I0(vt, o)   AV1_VCALL((vt), (o), Av1S73whHg8VtI0)
#endif
#define AV1_TF1(obj, vo, so, f1) AV1_VCALL_F1(AV1_RD_CPTR((obj), (vo)), (so) + 4)(AV1_OFF((obj), AV1_RD_S16(AV1_RD_CPTR((obj), (vo)), (so))), (f1))
#define AV1_TI0(obj, vo, so)     AV1_VCALL_I0(AV1_RD_CPTR((obj), (vo)), (so) + 4)(AV1_OFF((obj), AV1_RD_S16(AV1_RD_CPTR((obj), (vo)), (so))))

extern char *av1_s73wh_g_0042b7fc;
extern s8 av1_s73wh_g_0042b8a8;
extern void *av1_s73wh_g_0042b8a4;
extern void *av1_s73wh_g_0042b8e8;
extern void *av1_s73wh_g_0042d2c4;
typedef struct { s32 ptr; u8 pad[12]; } Av1S73whPtr16;
extern Av1S73whPtr16 av1_s73wh_g_0042d2c8;
extern const u8 av1_s73wh_vt_00417a20[];

extern void av1_s73wh_c_00331128(const char *s);
extern s32 av1_s73wh_c_003311c0(const char *s);
extern u8 *av1_s73wh_c_003312c8(const char *s);
extern void av1_s73wh_c_003376c0(void *p);
extern void av1_s73wh_c_00381908(void *dst, const void *src, s32 len);

/* 0x00334320 (104 B) */
void av1_s73wh_00334320(f32 dt) {
    u8 *p = (u8 *)av1_s73wh_g_0042b8a4;
    while (p != NULL) {
        if (AV1_RD_S8(p, 0x13) >= av1_s73wh_g_0042b8a8) {
            AV1_TF1(p, 0x2c, 0x18, dt);
        }
        p = AV1_RD_PTR(p, 0x1c);
    }
}

