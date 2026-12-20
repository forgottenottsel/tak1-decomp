#include "ps2_types.h"

#if !defined(__mips__)
#include <stdint.h>
#include <string.h>

void *av1_s73as_ptr_read(const void *base, s32 off);

static inline s32 av1_s73as_rd_s32_g8s(const void *b, s32 o) {
    s32 v = 0;
    if (b != NULL) { memcpy(&v, (const u8 *)b + o, sizeof(v)); }
    return v;
}
static inline u32 av1_s73as_rd_u32_g8s(const void *b, s32 o) {
    u32 v = 0U;
    if (b != NULL) { memcpy(&v, (const u8 *)b + o, sizeof(v)); }
    return v;
}
static inline f32 av1_s73as_rd_f32_g8s(const void *b, s32 o) {
    f32 v = 0.0f;
    if (b != NULL) { memcpy(&v, (const u8 *)b + o, sizeof(v)); }
    return v;
}
static inline void av1_s73as_wr_u8_g8s(void *b, s32 o, u8 v) {
    if (b != NULL) { memcpy((u8 *)b + o, &v, sizeof(v)); }
}
static inline void av1_s73as_wr_f32_g8s(void *b, s32 o, f32 v) {
    if (b != NULL) { memcpy((u8 *)b + o, &v, sizeof(v)); }
}
static inline f32 av1_s73as_fmax_g8s(f32 a, f32 b) { return (a > b) ? a : b; }
static inline f32 av1_s73as_fmin_g8s(f32 a, f32 b) { return (a < b) ? a : b; }
static inline s32 av1_s73as_clamp_g8s(s32 x, s32 lo, s32 hi) {
    if (x < lo) { return lo; }
    if (x > hi) { return hi; }
    return x;
}
#else
static __inline__ f32 av1_s73as_fmax_g8s(f32 a, f32 b) {
    f32 res;
    __asm__("max.s %0, %1, %2" : "=f"(res) : "f"(a), "f"(b));
    return res;
}
static __inline__ f32 av1_s73as_fmin_g8s(f32 a, f32 b) {
    f32 res;
    __asm__("min.s %0, %1, %2" : "=f"(res) : "f"(a), "f"(b));
    return res;
}
static __inline__ s32 av1_s73as_clamp_g8s(s32 x, s32 lo, s32 hi) {
    s32 t = x;
    __asm__("pmaxw %0, %1, %2" : "=r"(t) : "r"(t), "r"(lo));
    __asm__("pminw %0, %1, %2" : "=r"(t) : "r"(t), "r"(hi));
    return t;
}
#endif

/* Tak 1 (SLUS-20519) Sprint 7.3 Audio Unit (-G8 -snas):
 * ee-gcc-2.95.3-136 -O2 -G8 -fno-common -mno-check-zero-division -snas
 */

extern f32 av1_s73as_0042bb2c;
extern f32 av1_s73as_0042bb30;
extern f32 av1_s73as_0042bb34;
extern s32 av1_s73as_0042b9c0;

extern s32 av1_s73as_00355f48(void *p, s32 flag);
extern f32 av1_s73as_0037d440(f32 x, f32 y);
extern void av1_s73as_0034f940(void *p, s32 v);
extern void av1_s73as_0034f6f8(void);
extern void av1_s73as_00356130(s32 *l, s32 *r, f32 a, f32 b);
extern void av1_s73as_003587b8(u32 a0, u32 a1, void *a2, s32 l, s32 r, s32 p);

/* 0x0034f4c8 (36 B): clamp and store global master audio factor */
void av1_s73as_0034f4c8(f32 v)
{
    av1_s73as_0042bb2c = av1_s73as_fmin_g8s(av1_s73as_fmax_g8s(v, 0.0f), 1.0f);
}

/* 0x0034f524 (16 B): set stereo pan direction -1.0f */
void av1_s73as_0034f524(void)
{
    av1_s73as_0042bb34 = -1.0f;
}

/* 0x0034f534 (24 B): set stereo pan direction +1.0f */
void av1_s73as_0034f534(void)
{
    av1_s73as_0042bb34 = 1.0f;
}

/* 0x0034f8a8 (148 B): set voice pitch ratio and update SPU pitch */
void av1_s73as_0034f8a8(u8 *voice, f32 semi)
{
#if !defined(__mips__)
    if (voice == NULL) {
        return;
    }
    av1_s73as_wr_f32_g8s(voice, 0x0c, semi);
    av1_s73as_0037d440(2.0f, 0.0f);
    {
        u8 *snd = (u8 *)av1_s73as_ptr_read(voice, 0x18);
        s32 rate = (snd != NULL) ? av1_s73as_rd_s32_g8s(snd, 0x0c) : 0;
        s32 pitch = av1_s73as_clamp_g8s((s32)((f32)rate * ((semi + av1_s73as_0042bb30) * (1.0f / 12.0f))), 0, 100000);
        av1_s73as_0034f940(voice, pitch);
    }
#else
    f32 p = (semi + av1_s73as_0042bb30) * (1.0f / 12.0f);
    f32 mul;
    s32 rate;
    *(f32 *)(voice + 0x0c) = semi;
    mul = av1_s73as_0037d440(2.0f, p);
    rate = *(s32 *)(*(u8 **)(voice + 0x18) + 0x0c);
    av1_s73as_0034f940(voice, av1_s73as_clamp_g8s((s32)((f32)rate * mul), 0, 100000));
#endif
}

/* 0x0034f550 (216 B): sync voice flags, stereo gain, and pitch to IOP */
void av1_s73as_0034f550(u8 *voice, s32 muted)
{
#if !defined(__mips__)
    s32 l = 0;
    s32 r = 0;
    u8 *snd;
    if (voice == NULL) {
        return;
    }
    av1_s73as_0034f6f8();
    snd = (u8 *)av1_s73as_ptr_read(voice, 0x18);
    if (muted != 0 || (snd != NULL && (av1_s73as_00355f48(snd + 8, av1_s73as_0042b9c0) & 0xff) != 0)) {
        av1_s73as_wr_u8_g8s(voice, 1, 1U);
    } else {
        av1_s73as_wr_u8_g8s(voice, 1, 0U);
    }
    av1_s73as_00356130(&l, &r,
                       av1_s73as_rd_f32_g8s(voice, 4) * av1_s73as_0042bb2c,
                       av1_s73as_rd_f32_g8s(voice, 8) * av1_s73as_0042bb34);
    if (snd != NULL) {
        s32 p = av1_s73as_clamp_g8s((av1_s73as_rd_s32_g8s(voice, 0x10) << 12) / 48000, 0, 16383);
        av1_s73as_003587b8(av1_s73as_rd_u32_g8s(snd, 0),
                           av1_s73as_rd_u32_g8s(snd, 4),
                           av1_s73as_ptr_read(voice, 0x20),
                           l, r, p);
    }
#else
    s32 l;
    s32 r;
    u8 *snd;
    s32 p;
    av1_s73as_0034f6f8();
    if (muted != 0 || (av1_s73as_00355f48(*(u8 **)(voice + 0x18) + 8, av1_s73as_0042b9c0) & 0xff) != 0) {
        *(u8 *)(voice + 1) = 1U;
    } else {
        *(u8 *)(voice + 1) = 0U;
    }
    av1_s73as_00356130(&l, &r,
                       *(f32 *)(voice + 4) * av1_s73as_0042bb2c,
                       *(f32 *)(voice + 8) * av1_s73as_0042bb34);
    p = av1_s73as_clamp_g8s((*(s32 *)(voice + 0x10) << 12) / 48000, 0, 16383);
    snd = *(u8 **)(voice + 0x18);
    av1_s73as_003587b8(*(u32 *)(snd + 0), *(u32 *)(snd + 4), *(void **)(voice + 0x20), l, r, p);
#endif
}
