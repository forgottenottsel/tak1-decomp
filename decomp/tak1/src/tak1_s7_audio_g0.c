#include "ps2_types.h"
#if !defined(__mips__)
#include <stdint.h>
#include <string.h>
#endif

/* Tak 1 (SLUS-20519) Sprint 7.1 Audio / SoundDriver / IOP / FMV (-G0 -fno-common, ee-gcc 2.95.3-136). */

#if defined(__mips__)
#define AV1_S7AS_INLINE_G0 static __inline__
typedef unsigned int Av1S7AsU128 __attribute__((mode(TI)));
typedef u32 av1_s7as_uptr;
#define AV1_S7AS_WR_PTR32(base, off, ptr) (*(const void **)((u8 *)(base) + (off)) = (ptr))
#define AV1_S7AS_RD_PTR(base, off) (*(u8 **)((u8 *)(base) + (off)))
#define AV1_S7AS_RD_CPTR(base, off) (*(const u8 **)((const u8 *)(base) + (off)))
#define AV1_S7AS_REG32_NV_G0(addr) (*(u32 *)(addr))
static __inline__ f32 av1_s7as_fmax_g0(f32 a, f32 b) {
    f32 res;
    __asm__("max.s %0, %1, %2" : "=f"(res) : "f"(a), "f"(b));
    return res;
}
static __inline__ f32 av1_s7as_fmin_g0(f32 a, f32 b) {
    f32 res;
    __asm__("min.s %0, %1, %2" : "=f"(res) : "f"(a), "f"(b));
    return res;
}
#else
#define AV1_S7AS_INLINE_G0 static inline
__extension__ typedef unsigned __int128 Av1S7AsU128;
typedef uintptr_t av1_s7as_uptr;
extern volatile u32 av1_s7as_mmio_dummy;
#define AV1_S7AS_REG32_NV_G0(addr) (*((void)(addr), &av1_s7as_mmio_dummy))
extern void av1_s7as_ptr32_write(void *base, s32 off, const void *p);
extern void *av1_s7as_ptr32_read(const void *base, s32 off);
#define AV1_S7AS_WR_PTR32(base, off, ptr) av1_s7as_ptr32_write((base), (off), (ptr))
#define AV1_S7AS_RD_PTR(base, off) ((u8 *)av1_s7as_ptr32_read((base), (off)))
static inline f32 av1_s7as_fmax_g0(f32 a, f32 b) { return (a > b) ? a : b; }
static inline f32 av1_s7as_fmin_g0(f32 a, f32 b) { return (a < b) ? a : b; }
#endif

typedef struct Av1S7AsUnalignedU64 {
    u64 v;
} OPENTAK_PACKED Av1S7AsUnalignedU64;

/* --- External symbols (relocated in s7_audio_sdk_units.json) --- */
extern void av1_s7as_0033a8e8_ext(void *p, s32 flags);
extern void av1_s7as_0033f4a0_ext(void *p, s32 flags);
extern void av1_s7as_00343ab0_ext(void *p, s32 flags);
extern void av1_s7as_0034b940_ext(void *p, void *obj);
extern void av1_s7as_0034b978_ext(void *p);
extern s32 av1_s7as_0034cfb8_ext(void *p);
extern void av1_s7as_0034dc60_ext(void *p);
extern void av1_s7as_0034dd20_ext(void *p, s32 flags);
extern void av1_s7as_0034de08_ext(void *p, void *obj);
extern void av1_s7as_0034e768_ext(void *p, void *a1, char *dst);
extern void av1_s7as_0034e840_ext(void *p);
extern void *av1_s7as_0034ef40_ext(void *node, s32 key);
extern s32 av1_s7as_0034f6c0_ext(void *p);
extern s32 av1_s7as_0034f750_ext(void *p, f32 v);
extern s32 av1_s7as_0034f830_ext(void *p, f32 v);
extern void av1_s7as_0034f940_ext(void *p, u32 a1);
extern void av1_s7as_00350990_ext(void *a0, void **ptr);
extern void *av1_s7as_00350b38_ext(void *a0, void *a1);
extern void av1_s7as_00350d18_ext(void *p, s32 flags);
extern s32 av1_s7as_00352408_ext(void *p, u32 id);
extern void av1_s7as_00353480_ext(void *p);
extern void *av1_s7as_003535c0_ext(void *p);
extern void av1_s7as_003536f0_ext(void *p);
extern void *av1_s7as_003538e8_ext(void *p);
extern f32 av1_s7as_00353ae8_ext(void *p);
extern f32 av1_s7as_00353b38_ext(void *p);
extern void *av1_s7as_00353ee0_ext(void *a0, void *a1, s32 a2);
extern void *av1_s7as_003543e0_ext(void *a0, void *a1);
extern void *av1_s7as_00354400_ext(void *a0, void *a1, void *a2);
extern void av1_s7as_003553c8_ext(void);
extern void av1_s7as_00355698_ext(void *node, s32 mode);
extern void *av1_s7as_003556e8_ext(void *node);
extern void *av1_s7as_00356388_ext(s32 a0);
extern void *av1_s7as_003505f8_ext(void *a0, void *a1);
extern void av1_s7as_00358758_ext(u32 a0, u32 a1);
extern s32 av1_s7as_00358858_ext(u32 a0, u32 a1);
extern s32 av1_s7as_003588d0_ext(u32 a0, u32 a1);
extern void av1_s7as_00358950_ext(u32 a0, u32 a1, u32 a2);
extern void av1_s7as_00358cf8_ext(s32 a0);
extern void av1_s7as_0035a248_ext(void *p, s32 mode);
extern void av1_s7as_0035a440_ext(void *p);
extern void av1_s7as_0035a5c0_ext(void *p, f32 val);
extern s32 av1_s7as_003656b8_ext(void *p);
extern void *av1_s7as_0021d208_ext(s32 size);
extern void av1_s7as_0021d2b8_ext(void *p);
extern void av1_s7as_0021d348_ext(void *p);
extern char *av1_s7as_00380ef8_ext(char *dst, const char *src);
extern void av1_s7as_00380e38_ext(void *dst, s32 c, s32 n);
extern void av1_s7as_0038131c_ext(char *dst, const char *src);
extern s32 av1_s7as_00381438_ext(const char *s);
extern void av1_s7as_00381908_ext(void *dst, const void *src, s32 n);
extern const u8 av1_s7as_ro_00419e38[16];
extern const u8 av1_s7as_ro_00419f18[16];
extern const u8 av1_s7as_ro_00419f80[16];
extern const u8 av1_s7as_ro_0041a178[16];
extern const u8 av1_s7as_ro_0041a1b0[16];
extern const u8 av1_s7as_ro_0041a428[16];
extern const u8 av1_s7as_ro_0041cd48[16];
extern const u8 av1_s7as_ro_0041cd88[16];
extern const char av1_s7as_str_0042b9d8[16];
extern const char av1_s7as_str_0042c1f8[16];
extern const char av1_s7as_str_0042c200[16];
extern const char av1_s7as_str_0042c208[16];
extern const char av1_s7as_str_0041d0d0[16];
extern u32 av1_s7as_003e5700[32];
extern u32 av1_s7as_gp_0042cff0;
extern void av1_s7as_00349470_ext(void *p, s32 a1);
extern void av1_s7as_0034de18_ext(void *p);
extern void av1_s7as_003555a8_ext(void);
extern f32 av1_s7as_0034c328_ext(u32 id);
extern f32 av1_s7as_0034c368_ext(u32 id);
extern void av1_s7as_00352998_ext(void *p);
extern void av1_s7as_00352f70_ext(void *p, s32 v);
extern u32 av1_s7as_00331648_ext(u32 a, u32 b);
extern f32 av1_s7as_00350750_ext(void *p);
extern f32 av1_s7as_00350758_ext(void *p);
extern void av1_s7as_0034f8a8_ext(void *p, f32 v);
extern void av1_s7as_00363700_ext(void *p);
extern void av1_s7as_00363d78_ext(void *p);
extern s32 av1_s7as_003811d0_ext(const void *a, const void *b);
extern void av1_s7as_0023e978_ext(void *a, void *b, s32 c);
extern void *av1_s7as_0021a658_ext(void *p);
extern void av1_s7as_0021a7d8_ext(void *p);
extern void av1_s7as_00368dc0_ext(void *a0, void *a1, u32 a2, u32 a3, u32 t0);
extern s32 av1_s7as_00368620_ext(void);
extern s32 av1_s7as_00368750_ext(void);
extern void *av1_s7as_0021ca78_ext(s32 sz, s32 al, s32 f);
extern void av1_s7as_0021d098_ext(void *p);
extern void av1_s7as_00396578_ext(void *a0, s32 n);
extern void av1_s7as_003696e0_ext(void *p, s32 a1);
extern void av1_s7as_002174f0_ext(const char *s, u32 v);
extern void av1_s7as_00360c20_ext(u32 a, u32 b);
extern void av1_s7as_00360cb0_ext(u32 a, u32 b, u32 c, u32 d, u32 e);
extern void av1_s7as_0035da78_ext(u32 a);
extern void *av1_s7as_00380c84_ext(void *dst, const void *src, s32 n);
extern void av1_s7as_003660b8_ext(void *self, f32 x, f32 y, s32 *ox, s32 *oy);
extern const u8 av1_s7as_ro_00419ef0[16];
extern u32 av1_s7as_00428668[4];
extern const char av1_s7as_str_0041d060[16];
extern const char av1_s7as_str_00369a88[16];
extern s32 av1_s7as_00456840[4];
extern f32 av1_s7as_00331598_ext(void);
extern void av1_s7as_0034f6c8_ext(void *p);
extern void av1_s7as_0034f6f8_ext(void *p);
extern void av1_s7as_00358aa8_ext(u32 a0, u32 a1, u32 a2, u32 a3);
extern s32 av1_s7as_00353600_ext(void *p);
extern s32 av1_s7as_00353aa0_ext(void *p);
extern void *av1_s7as_00352458_ext(void *self, void *p);
extern void av1_s7as_003522c0_ext(void *a0, void *p);
extern void av1_s7as_00353ab0_ext(void *p);
extern f32 av1_s7as_0034c3a8_ext(u32 a0);
extern void av1_s7as_0034f628_ext(void *p, s32 m);
extern void av1_s7as_0034fb78_ext(void *a0, void *a1);
extern void av1_s7as_00353698_ext(void *p, u32 a1);
extern void av1_s7as_003539f8_ext(void *p);
extern void av1_s7as_00353a40_ext(void *p);
extern void av1_s7as_00354110_ext(void *self, void *p);
extern void av1_s7as_00362bd0_ext(void *p);
extern u32 av1_s7as_00362d50_ext(void *p);
extern u32 av1_s7as_00362d58_ext(void *p);
extern void av1_s7as_0036c018_ext(s32 a0);
extern void av1_s7as_00368ab8_ext(void *p);
extern void av1_s7as_0024dd30_ext(void);
extern void av1_s7as_0024da40_ext(void);
extern void av1_s7as_003605b0_ext(void);
extern void av1_s7as_0035ff28_ext(void);
extern void av1_s7as_0038fb28_p_ext(void *p);
extern s32 av1_s7as_00369838_ext(void *a0);
extern void av1_s7as_00368e50_ext(const char *s, void *a1, u32 a2, u32 a3, u32 t0);
extern void av1_s7as_00369798_ext(u32 a0);
extern void av1_s7as_0038b8f0_ext(void);
extern void av1_s7as_0035c078_ext(s32 ch);
extern void av1_s7as_0035e2e0_ext(s32 ch);
extern void av1_s7as_00361ae0_ext(void *p);
extern void av1_s7as_0038b6e0_ext(s32 a0, void *a1);
extern s32 av1_s7as_0038b820_ext(void *p, s32 a1);
extern s32 av1_s7as_0038b800_ext(s32 id);
extern const char av1_s7as_str_0042b9e0[16];
extern const u8 av1_s7as_ro_00419e78[16];
extern const u8 av1_s7as_ro_0041c6b0[16];
extern const u8 av1_s7as_ro_0041c6d8[16];
extern const u8 av1_s7as_ro_00419ff0[16];
extern const u8 av1_s7as_ro_00419eb8[16];
extern const u8 av1_s7as_ro_0041a1e0[16];
extern void av1_s7as_0034e2e0_ext(void *p, s32 a1);
extern void av1_s7as_003541c8_ext(void *p);
extern s32 av1_s7as_00353ed0_ext(void *p);
extern void *av1_s7as_0034b530_ext(void *self, s32 a1);
extern void *av1_s7as_0021d158_ext(s32 sz);
extern void *av1_s7as_0034fee0_ext(void *p, u32 a1, void *a2, void *a3);
extern void *av1_s7as_0034ffa0_ext(void *p, u32 a1, void *a2, void *a3);
extern void *av1_s7as_00350370_ext(void *p, u32 a1, void *a2, void *a3);
extern s32 av1_s7as_00385298_ext(const char *a, const char *b);
extern void *av1_s7as_0034c868_ext(void *self, void *a1);
extern void av1_s7as_0034fcf8_ext(void *p, s32 m);
extern void av1_s7as_0034ecc8_ext(void *p);
extern void *av1_s7as_00287280_ext(const char *s, u32 m, s32 a2, s32 a3);
extern s32 av1_s7as_002872b8_ext(void *f);
extern s32 av1_s7as_002872d8_ext(void *dst, s32 n, void *f);
extern void av1_s7as_00287308_ext(void *f);
extern void av1_s7as_0035e8e8_ext(void *buf, void *out, s32 z);
extern void *av1_s7as_0034eda8_ext(void *p);
extern s32 av1_s7as_0034edc0_ext(void *p, void *a1);
extern void av1_s7as_0034eef8_ext(void *p);
extern void av1_s7as_0034fa28_ext(void *p, s32 m);
extern void av1_s7as_0034fff0_ext(void *self, void *a1);
extern s32 av1_s7as_003536e0_ext(void *p);
extern const char *av1_s7as_003535d0_ext(void *p);
extern f32 av1_s7as_00353838_ext(void *p);
extern u32 av1_s7as_00353770_ext(void *p);
extern s32 av1_s7as_003535e0_ext(void *p);
extern void av1_s7as_00362ca0_ext(void *a0, void *a1);
extern s32 av1_s7as_00362d08_ext(void *p);
extern u32 av1_s7as_00362b08_ext(void *p);
extern void av1_s7as_00362738_ext(void *p, f32 f);
extern f32 av1_s7as_00362d48_ext(void *p);
extern void av1_s7as_00362918_ext(void *p, void *a1, f32 f);
extern void av1_s7as_0023e978_2_ext(void *p, s32 v);
extern void av1_s7as_00353780_ext(void *p);
extern void av1_s7as_003534d0_ext(void *p);
extern void *av1_s7as_00350020_ext(void *p);
extern s32 av1_s7as_00353fc8_ext(void *a0, void *a1);
extern const u8 av1_s7as_ro_0041cd68[16];
extern void av1_s7as_00363c70_ext(void *p, s32 m);
extern void av1_s7as_003539a8_ext(void *p);
extern s32 av1_s7as_0034f9b8_ext(void *p);
extern void av1_s7as_0034f550_ext(void *p, s32 v);
extern void av1_s7as_003556f0_ext(void *p);
extern void av1_s7as_00354520_ext(void *a0, void *a1);
extern s32 av1_s7as_00353a88_ext(void *p);
extern void av1_s7as_00353618_ext(void *a0, s32 a1);
extern const u8 av1_s7as_ro_0041ce20[16];
extern const u8 av1_s7as_ro_0041ce50[16];
extern u32 av1_s7as_00331600_ext(void);
extern void *av1_s7as_0034c9d0_ext(void *self, const char *s);
extern void av1_s7as_00369a00_ext(void);
extern u8 *av1_s7as_00351348_ext(u8 *mem, u32 a1, void *a2, void *a3);

/* Forward declarations for same-unit calls */
s32 av1_s7as_0034f6f8(u8 *self);
s32 av1_s7as_0034f688(u8 *self);
s32 av1_s7as_0034f628(u8 *self, s32 flag);
s32 av1_s7as_0034c6d8(u8 *self, const char *s);
s32 av1_s7as_0034c7a0(u8 *self, const char *s);

/* 0x00348150 (104 B) */
void av1_s7as_00348150(u8 *self, s32 flags) {
    av1_s7as_0033f4a0_ext(self + 0x6c0, 2);
    av1_s7as_0033f4a0_ext(self + 0x510, 2);
    av1_s7as_0033f4a0_ext(self + 0x360, 2);
    av1_s7as_0033f4a0_ext(self + 0x1b0, 2);
    av1_s7as_0033f4a0_ext(self, flags);
}

/* 0x00348388 (116 B) */
void av1_s7as_00348388(u8 *self, s32 flags) {
    u8 *p6300 = self + 0x6300;
    av1_s7as_00343ab0_ext(self + 0x6670, 2);
    av1_s7as_0033f4a0_ext(self + 0x64c0, 2);
    av1_s7as_0033f4a0_ext(p6300, 2);
    av1_s7as_00343ab0_ext(self + 0x6100, 2);
    av1_s7as_0033a8e8_ext(self, flags);
}

/* 0x00348598 (52 B) */
void av1_s7as_00348598(u32 *dst) {
    s32 i = 0xff;
    f32 one = 1.0f;
    do {
        dst[0] = 0U;
        i--;
        *((f32 *)&dst[1]) = one;
        dst += 2;
    } while (i >= 0);
}

/* 0x003485d0 (32 B) */
void av1_s7as_003485d0(u8 *base, u32 idx, const Av1S7AsUnalignedU64 *src) {
    Av1S7AsUnalignedU64 *arr = (Av1S7AsUnalignedU64 *)base;
    arr[idx & 0xffU] = *src;
}

/* 0x00349220 (92 B) */
s32 av1_s7as_00349220(u8 *self, s32 a1) {
    void *obj = av1_s7as_00356388_ext(a1);
    AV1_S7AS_WR_PTR32(self, 0x17c, obj);
    if (obj == NULL) {
        return 0;
    }
    av1_s7as_003553c8_ext();
    av1_s7as_0034b940_ext(self, AV1_S7AS_RD_PTR(self, 0x17c));
    av1_s7as_0034de08_ext(self + 0xc8, AV1_S7AS_RD_PTR(self, 0x17c));
    return 1;
}

/* 0x00349b40 (48 B) */
s32 av1_s7as_00349b40(u8 *self) {
    u8 *obj = AV1_S7AS_RD_PTR(self, 0x17c);
    if (obj == NULL) {
        return 0;
    }
    return av1_s7as_0034cfb8_ext(obj);
}

/* 0x0034b860 (124 B) */
static __inline__ void av1_s7as_init_b4_g0(u8 *sub, s32 sz, s32 a, s32 b) {
    AV1_S7AS_WR_PTR32(sub, 0, av1_s7as_0021d208_ext(sz));
    sub[0x11] = 1U;
    *(s32 *)(sub + 0x08) = a;
    *(s32 *)(sub + 0x0c) = b;
    sub[0x10] = 0U;
    *(s32 *)(sub + 0x04) = 0;
}

void *av1_s7as_0034b860(u8 *self) {
    u8 *sub = self + 0xb4;
    av1_s7as_0034dc60_ext(self);
    AV1_S7AS_WR_PTR32(self, 0xb0, av1_s7as_ro_00419e38);
    av1_s7as_init_b4_g0(sub, 0x280, 8, 4);
    return self;
}

/* 0x0034b8e0 (92 B) */
void av1_s7as_0034b8e0(u8 *self, s32 flags) {
    void *buf;
    AV1_S7AS_WR_PTR32(self, 0xb0, av1_s7as_ro_00419e38);
    av1_s7as_0034b978_ext(self);
    buf = AV1_S7AS_RD_PTR(self, 0xb4);
    if (buf != NULL) {
        av1_s7as_0021d2b8_ext(buf);
    }
    av1_s7as_0034dd20_ext(self, flags);
}

/* 0x0034cdc0 (84 B) */
s32 av1_s7as_0034cdc0(u8 *self, u32 a1) {
#if defined(__mips__)
    const u8 *vt = AV1_S7AS_RD_CPTR(self, 0x20);
    s16 off = *(const s16 *)(vt + 0x38);
    s32 (*fn)(void *) = *(s32 (**)(void *))(vt + 0x3c);
    if (fn(self + off) == 0) {
        return 0;
    }
    *(u32 *)(self + 8) = a1;
    return 1;
#else
    (void)self;
    (void)a1;
    return 0;
#endif
}

/* 0x0034ce68 (116 B) */
void av1_s7as_0034ce68(u8 *self) {
    s32 i;
#if !defined(__mips__)
    s32 cnt;
    if (self == NULL) {
        return;
    }
    cnt = *(s32 *)(self + 0xc);
    for (i = 0; i < cnt && i < 4096; i++) {
        u8 *item = AV1_S7AS_RD_PTR(self, 0x10 + i * 4);
        (void)item;
    }
#else
    for (i = 0; i < *(s32 *)(self + 0xc); i++) {
        u8 *item = ((u8 **)(self + 0x10))[i];
        const u8 *vt = AV1_S7AS_RD_CPTR(item, 0x44);
        s16 off = *(const s16 *)(vt + 0x8);
        void (*fn)(void *) = *(void (**)(void *))(vt + 0xc);
        fn(item + off);
    }
#endif
}

/* 0x0034d190 (68 B) */
s32 av1_s7as_0034d190(u8 *self, u8 *item) {
    if (item == NULL) {
        return 0;
    }
    item[4] = 1U;
    {
#if defined(__mips__)
        const u8 *vt = AV1_S7AS_RD_CPTR(self, 0x20);
        s16 off = *(const s16 *)(vt + 0x148);
        void (*fn)(void *) = *(void (**)(void *))(vt + 0x14c);
        fn(self + off);
#else
        (void)self;
#endif
    }
    return 1;
}

/* 0x0034d278 (132 B) */
s32 av1_s7as_0034d278(u8 *self, void *a1) {
    if (a1 != NULL && *(s32 *)(self + 0xc) != 4) {
#if defined(__mips__)
        const u8 *vt = AV1_S7AS_RD_CPTR(self, 0x20);
        s16 off = *(const s16 *)(vt + 0x158);
        void *(*fn)(void *) = *(void *(**)(void *))(vt + 0x15c);
        void *res = fn(self + off);
        u8 *arr = self + 0x10;
        *(void **)((u32)(*(s32 *)(self + 0xc) << 2) + arr) = res;
        if (*(void **)(arr + (*(s32 *)(self + 0xc) << 2)) != NULL) {
            *(s32 *)(self + 0xc) += 1;
            return 1;
        }
#else
        (void)self;
#endif
    }
    return 0;
}

/* 0x0034d300 (120 B) */
s32 av1_s7as_0034d300(u8 *self) {
    s32 i = 0;
#if !defined(__mips__)
    if (self == NULL) {
        return 0;
    }
    if (*(s32 *)(self + 0xc) > 0) {
        s32 cnt = *(s32 *)(self + 0xc);
        do {
            AV1_S7AS_WR_PTR32(self, 0x10 + i * 4, NULL);
            i++;
        } while (i < cnt && i < 4096);
    }
#else
    if (*(s32 *)(self + 0xc) > 0) {
        void **arr = (void **)(self + 0x10);
        do {
            const u8 *vt = AV1_S7AS_RD_CPTR(self, 0x20);
            s16 off = *(const s16 *)(vt + 0x160);
            void (*fn)(void *, void *) = *(void (**)(void *, void *))(vt + 0x164);
            fn(self + off, arr[i]);
            arr[i] = NULL;
            i++;
        } while (i < *(s32 *)(self + 0xc));
    }
#endif
    *(s32 *)(self + 0xc) = 0;
    return 1;
}

/* 0x0034de38 (100 B) */
void av1_s7as_0034de38(u8 *self, const char *src) {
    char *dst;
    if (src == NULL) {
        self[4] = 0U;
        return;
    }
    dst = (char *)(self + 5);
    self[4] = 1U;
    av1_s7as_0038131c_ext(dst, src);
    if (dst[av1_s7as_00381438_ext(dst) - 1] != '\\') {
        av1_s7as_00380ef8_ext(dst, av1_s7as_str_0042b9d8);
    }
}

/* 0x0034e2a8 (52 B) */
s32 av1_s7as_0034e2a8(u8 *self, f32 val) {
    if (*(f32 *)(self + 0x4c) != val) {
        *(f32 *)(self + 0x4c) = val;
        av1_s7as_0034e840_ext(self);
    }
    return 1;
}

/* 0x0034eef8 (72 B) */
void av1_s7as_0034eef8(u8 *self) {
    void *buf;
    av1_s7as_00358cf8_ext(*(s32 *)(self + 0));
    *(s32 *)(self + 0) = -1;
    buf = AV1_S7AS_RD_PTR(self, 4);
    if (buf != NULL) {
        av1_s7as_0021d348_ext(buf);
    }
    AV1_S7AS_WR_PTR32(self, 4, NULL);
    *(u32 *)(self + 8) = 0U;
}

/* 0x0034f470 (84 B) */
void *av1_s7as_0034f470(u8 **head, s32 key) {
#if !defined(__mips__)
    s32 av1_guard = 0;
    u8 *p;
    if (head == NULL) {
        return NULL;
    }
    p = *head;
    while (p != NULL && av1_guard++ < 4096) {
#else
    u8 *p = *head;
    while (p != NULL) {
#endif
        void *res = av1_s7as_0034ef40_ext(p, key);
        if (res != NULL) {
            return res;
        }
        p = AV1_S7AS_RD_PTR(p, 0x10);
    }
    return NULL;
}

/* 0x0034f628 (96 B) */
s32 av1_s7as_0034f628(u8 *self, s32 flag) {
    s32 res = av1_s7as_00358858_ext(*(u32 *)AV1_S7AS_RD_PTR(self, 0x18), *(u32 *)(self + 0x20));
    av1_s7as_0034f6f8(self);
    if (flag != 0) {
        return av1_s7as_0034f6c0_ext(self);
    }
    return res;
}

/* 0x0034f688 (56 B) */
s32 av1_s7as_0034f688(u8 *self) {
    if (self[1] != 0U) {
        return 1;
    }
    return av1_s7as_003588d0_ext(*(u32 *)AV1_S7AS_RD_PTR(self, 0x18), *(u32 *)(self + 0x20));
}

/* 0x0034f6c8 (48 B) */
void av1_s7as_0034f6c8(u8 *self) {
    u32 *p;
    self[0] = 1U;
    p = (u32 *)AV1_S7AS_RD_PTR(self, 0x18);
    av1_s7as_00358950_ext(p[0], *(u32 *)(self + 0x20), 0U);
}

/* 0x0034f6f8 (84 B) */
s32 av1_s7as_0034f6f8(u8 *self) {
    if (self[0] != 0U) {
        self[0] = 0U;
        av1_s7as_0034f940_ext(self, *(u32 *)(self + 0x10));
        av1_s7as_0034f750_ext(self, *(f32 *)(self + 4));
        av1_s7as_0034f830_ext(self, *(f32 *)(self + 8));
    }
    return 1;
}

/* 0x0034fa28 (100 B) */
void av1_s7as_0034fa28(u8 *self, u32 flags) {
    if (av1_s7as_0034f688(self) != 0) {
        av1_s7as_0034f628(self, 1);
    }
    av1_s7as_00358758_ext(*(u32 *)AV1_S7AS_RD_PTR(self, 0x18), *(u32 *)(self + 0x20));
    if ((flags & 1U) != 0U) {
        av1_s7as_0021d2b8_ext(self);
    }
}

/* 0x0034fe50 (100 B) */
void *av1_s7as_0034fe50(u8 *self) {
    *(f32 *)(self + 0x00) = 1.0f;
    *(f32 *)(self + 0x04) = 1.0f;
    *(f32 *)(self + 0x08) = 50.0f;
    *(f32 *)(self + 0x0c) = 0.9f;
    *(f32 *)(self + 0x10) = 0.9f;
    self[0x14] = 0U;
    *(f32 *)(self + 0x18) = 343.0f;
    *(u32 *)(self + 0x1c) = 0x21U;
    *(u32 *)(self + 0x20) = 0U;
    *(u32 *)(self + 0x24) = 0xc8U;
    *(u32 *)(self + 0x28) = 0U;
    return self;
}

/* 0x00350320 (80 B) */
u8 *av1_s7as_00350320(u8 *a0, u8 *a1) {
    u8 *obj = (u8 *)av1_s7as_00350b38_ext(a0, a1);
    if (obj == NULL) {
        return NULL;
    }
#if defined(__mips__)
    {
        const u8 *vt = AV1_S7AS_RD_CPTR(obj, 0x50);
        s16 off = *(const s16 *)(vt + 0x10);
        s32 (*fn)(void *) = *(s32 (**)(void *))(vt + 0x14);
        if (fn(obj + off) != 1) {
            obj = NULL;
        }
    }
#endif
    return obj;
}

/* 0x003504e8 (96 B) */
s32 av1_s7as_003504e8(void *a0, void *a1) {
    void *obj = av1_s7as_003505f8_ext(a0, a1);
    void *sub;
    if (obj == NULL) {
        return 0;
    }
    sub = av1_s7as_003538e8_ext(obj);
    av1_s7as_003536f0_ext(obj);
    if (sub != NULL) {
        av1_s7as_00355698_ext(sub, 3);
    }
    return 1;
}

/* 0x00350698 (88 B) */
void *av1_s7as_00350698(u8 *self, const void *src, u32 a2, u32 a3) {
    *(u32 *)(self + 0x20) = a2;
    *(u32 *)(self + 0x24) = a3;
    AV1_S7AS_WR_PTR32(self, 0x3c, av1_s7as_ro_0041a178);
    av1_s7as_00381908_ext(self, src, 0x1f);
    self[0x1f] = 0U;
    *(f32 *)(self + 0x2c) = 1.0f;
    *(u32 *)(self + 0x28) = 0U;
    *(u32 *)(self + 0x30) = 0U;
    return self;
}

/* 0x00350990 (80 B) */
void av1_s7as_00350990(void *a0, void **ptr) {
    void *obj = av1_s7as_00350b38_ext(a0, *ptr);
    if (obj != NULL) {
        av1_s7as_003536f0_ext(obj);
    }
    if (*ptr != NULL) {
        av1_s7as_00355698_ext(*ptr, 3);
    }
    *ptr = NULL;
}

/* 0x003509e0 (104 B) */
void av1_s7as_003509e0(u8 *self) {
#if !defined(__mips__)
    s32 av1_guard = 0;
    void *p;
    if (self == NULL) {
        return;
    }
    p = av1_s7as_003543e0_ext(AV1_S7AS_RD_PTR(self, 0x24), self);
    while (p != NULL && av1_guard++ < 4096) {
#else
    void *p = av1_s7as_003543e0_ext(AV1_S7AS_RD_PTR(self, 0x24), self);
    while (p != NULL) {
#endif
        av1_s7as_003536f0_ext(p);
        p = av1_s7as_00354400_ext(AV1_S7AS_RD_PTR(self, 0x24), self, p);
    }
}

/* 0x00350d68 (108 B) */
void av1_s7as_00350d68(u8 *self) {
    if (AV1_S7AS_RD_PTR(self, 0x20) != NULL) {
        void *node = av1_s7as_003556e8_ext(AV1_S7AS_RD_PTR(self, 0x20));
        if (node != NULL) {
#if !defined(__mips__)
            void *p20 = AV1_S7AS_RD_PTR(self, 0x20);
            av1_s7as_00350990_ext(av1_s7as_003535c0_ext(node), &p20);
            AV1_S7AS_WR_PTR32(self, 0x20, p20);
#else
            av1_s7as_00350990_ext(av1_s7as_003535c0_ext(node), (void **)(self + 0x20));
#endif
            return;
        }
        if (AV1_S7AS_RD_PTR(self, 0x20) != NULL) {
            av1_s7as_00355698_ext(AV1_S7AS_RD_PTR(self, 0x20), 3);
        }
        AV1_S7AS_WR_PTR32(self, 0x20, NULL);
    }
}

/* 0x00351148 (100 B) */
void av1_s7as_00351148(u8 *self, s32 flags) {
    u8 *sub;
    AV1_S7AS_WR_PTR32(self, 0x28, av1_s7as_ro_00419f18);
    sub = AV1_S7AS_RD_PTR(self, 0x34);
    if (sub != NULL) {
#if defined(__mips__)
        const u8 *vt = AV1_S7AS_RD_CPTR(sub, 0);
        s16 off = *(const s16 *)(vt + 0x8);
        void (*fn)(void *, s32) = *(void (**)(void *, s32))(vt + 0xc);
        fn(sub + off, 3);
#endif
    }
    av1_s7as_00350d18_ext(self, flags);
}

/* 0x003517c8 (40 B) */
s32 av1_s7as_003517c8(u8 *self) {
    u8 *p = AV1_S7AS_RD_PTR(self, 0x1a0);
    if (p != NULL) {
        return av1_s7as_003656b8_ext(p);
    }
    return 1;
}

/* 0x00351ee0 (108 B) */
void av1_s7as_00351ee0(u8 *self, s32 new_cap) {
    if (*(s32 *)(self + 0xe0) < new_cap) {
        void *old_buf = AV1_S7AS_RD_PTR(self, 0xdc);
        void *new_buf;
        if (old_buf != NULL) {
            av1_s7as_0021d348_ext(old_buf);
        }
        new_buf = av1_s7as_0021d208_ext(new_cap * 4);
        *(s32 *)(self + 0xe0) = new_cap;
        AV1_S7AS_WR_PTR32(self, 0xdc, new_buf);
        if (new_buf == NULL) {
            AV1_S7AS_WR_PTR32(self, 0xdc, NULL);
            *(s32 *)(self + 0xe0) = 0;
        }
    }
}

/* 0x003522c0 (88 B) */
void av1_s7as_003522c0(u8 *self, u8 *buf) {
    u8 *b2 = buf + 8;
    (void)self;
    av1_s7as_00380e38_ext(buf, 0, 8);
    av1_s7as_00380e38_ext(b2, 0, 8);
    AV1_S7AS_WR_PTR32(buf, 0x10, buf);
    AV1_S7AS_WR_PTR32(buf, 0x14, b2);
    *(u32 *)(buf + 0x18) = 0U;
}

/* 0x00352458 (44 B) */
s32 av1_s7as_00352458(void *self, u8 *other) {
    if (other == NULL) {
        return 0;
    }
    return av1_s7as_00352408_ext(self, *(u32 *)(other + 0x4c));
}

/* 0x00352b10 (36 B) */
void av1_s7as_00352b10(u8 *self, Av1S7AsU128 pos) {
    *(Av1S7AsU128 *)(self + 0x70) = pos;
    *(u32 *)(self + 0x84) = 0U;
    av1_s7as_00353480_ext(self);
}

/* 0x00352dc0 (52 B) */
f32 av1_s7as_00352dc0(u8 *self) {
    f32 v = av1_s7as_00353ae8_ext(self);
    return (v * *(f32 *)(self + 0xbc)) * *(f32 *)(self + 0xc8);
}

/* 0x00352df8 (52 B) */
f32 av1_s7as_00352df8(u8 *self) {
    f32 v = av1_s7as_00353b38_ext(self);
    return v + (*(f32 *)(self + 0xc4) * *(f32 *)(self + 0xcc));
}

/* 0x00362d08 (36 B) */
s32 av1_s7as_00362d08(const u32 *self) {
    s32 r = 0;
    if (self[0x28 / 4] != 0U || self[0x2c / 4] != 0U) {
        r = 1;
    }
    return r;
}

/* --- Batch 3A: Audio + FMV (-G0 -fno-common, ee-gcc 2.95.3-136) --- */

/* 0x0034b7d0 (144 B) */
void av1_s7as_0034b7d0(u8 *self, u8 *obj) {
    if (obj != NULL) {
#if defined(__mips__)
        const u8 *vt = AV1_S7AS_RD_CPTR(obj, 0x64);
        s16 off = *(const s16 *)(vt + 0x8);
        s32 (*fn)(void *) = *(s32 (**)(void *))(vt + 0xc);
        if (fn(obj + off) == 0) {
            const u8 *vt2 = AV1_S7AS_RD_CPTR(obj, 0x64);
            s16 off2 = *(const s16 *)(vt2 + 0x20);
            void (*fn2)(void *, s32) = *(void (**)(void *, s32))(vt2 + 0x24);
            fn2(obj + off2, 2);
            AV1_S7AS_WR_PTR32(obj, 0, AV1_S7AS_RD_PTR(self, 0x194));
            AV1_S7AS_WR_PTR32(self, 0x194, obj);
        } else {
            const u8 *vt2 = AV1_S7AS_RD_CPTR(obj, 0x64);
            s16 off2 = *(const s16 *)(vt2 + 0x20);
            void (*fn2)(void *, s32) = *(void (**)(void *, s32))(vt2 + 0x24);
            fn2(obj + off2, 2);
            AV1_S7AS_WR_PTR32(obj, 0, AV1_S7AS_RD_PTR(self, 0x1a4));
            AV1_S7AS_WR_PTR32(self, 0x1a4, obj);
        }
#else
        (void)self;
#endif
    }
}

/* 0x00352488 (76 B) */
u8 *av1_s7as_00352488(void *a0, u8 *obj) {
    (void)a0;
    if (obj == NULL) {
        return NULL;
    }
#if defined(__mips__)
    {
        const u8 *vt = AV1_S7AS_RD_CPTR(obj, 0x50);
        s16 off = *(const s16 *)(vt + 0x10);
        s32 (*fn)(void *) = *(s32 (**)(void *))(vt + 0x14);
        if (fn(obj + off) != 1) {
            obj = NULL;
        }
    }
#endif
    return obj;
}

/* 0x00352540 (100 B) */
u8 *av1_s7as_00352540(void *a0, s32 a1, u8 *head, u8 *stop) {
    u8 *match;
    u8 *p;
    (void)a1;
    match = (u8 *)(av1_s7as_uptr)av1_s7as_00352408_ext(a0, (u32)(av1_s7as_uptr)head);
    p = head;
#if !defined(__mips__)
    {
        s32 av1_guard = 0;
        while (p != NULL && av1_guard++ < 4096) {
            if (p == stop) {
                return NULL;
            }
            if (p == match) {
                return p;
            }
            p = AV1_S7AS_RD_PTR(p, 0x4c);
        }
    }
#else
    while (p != NULL) {
        if (p == stop) {
            return NULL;
        }
        if (p == match) {
            return p;
        }
        p = AV1_S7AS_RD_PTR(p, 0x4c);
    }
#endif
    return NULL;
}

/* 0x00352960 (56 B) */
void av1_s7as_00352960(u8 *self, f32 val) {
    *(f32 *)(self + 0x54) = av1_s7as_fmin_g0(av1_s7as_fmax_g0(val, -1.0f), 1.0f);
    av1_s7as_00352998_ext(self);
}

/* 0x00352b70 (52 B) */
void av1_s7as_00352b70(u8 *self, f32 val) {
    *(f32 *)(self + 0xb0) = av1_s7as_fmin_g0(av1_s7as_fmax_g0(val, 0.0f), 1.0f);
    av1_s7as_00353480_ext(self);
}

/* 0x00352ba8 (52 B) */
void av1_s7as_00352ba8(u8 *self, f32 val) {
    *(f32 *)(self + 0xb4) = av1_s7as_fmin_g0(av1_s7as_fmax_g0(val, 0.0f), 1.0f);
    av1_s7as_00353480_ext(self);
}

/* 0x00352c98 (64 B) */
void av1_s7as_00352c98(u8 *self) {
#if defined(__mips__)
    const u8 *vt = AV1_S7AS_RD_CPTR(self, 0x50);
    s16 off = *(const s16 *)(vt + 0x30);
    void (*fn)(void *) = *(void (**)(void *))(vt + 0x34);
    fn(self + off);
#endif
    av1_s7as_00352f70_ext(self, 0);
}

/* 0x00352e30 (68 B) */
f32 av1_s7as_00352e30(u8 *self) {
    f32 v = av1_s7as_0034c328_ext(*(u32 *)(self + 4));
    return av1_s7as_fmin_g0(av1_s7as_fmax_g0(*(f32 *)(self + 0xb0) + v, 0.0f), 1.0f);
}

/* 0x00352e78 (68 B) */
f32 av1_s7as_00352e78(u8 *self) {
    f32 v = av1_s7as_0034c368_ext(*(u32 *)(self + 4));
    return av1_s7as_fmin_g0(av1_s7as_fmax_g0(*(f32 *)(self + 0xb4) + v, 0.0f), 1.0f);
}

/* 0x00353698 (68 B) */
void av1_s7as_00353698(u8 *self, u32 a1) {
    u32 n = *(u32 *)(self + 0x10);
    *(u32 *)(self + 0x14) = a1 + av1_s7as_00331648_ext(n >> 1, n);
}

/* 0x00353780 (112 B) */
void av1_s7as_00353780(u8 *self, u32 a1) {
    if (self[0xc] != 0U && a1 >= *(u32 *)(self + 0x24) && self[0x40] == 0U &&
        *(s32 *)(self + 0x1c) == 1 &&
        av1_s7as_0034f688(AV1_S7AS_RD_PTR(self, 8)) == 0) {
        av1_s7as_003536f0_ext(self);
    }
}

/* 0x00353860 (76 B) */
void av1_s7as_00353860(u8 *self, f32 a, f32 b) {
    *(f32 *)(self + 0x34) = av1_s7as_fmin_g0(av1_s7as_fmax_g0(a, 0.0f), 1.0f);
    *(f32 *)(self + 0x38) = av1_s7as_fmin_g0(av1_s7as_fmax_g0(b, 0.0f), 1.0f);
    {
#if defined(__mips__)
        const u8 *vt = AV1_S7AS_RD_CPTR(self, 0x50);
        s16 off = *(const s16 *)(vt + 0x50);
        void (*fn)(void *) = *(void (**)(void *))(vt + 0x54);
        fn(self + off);
#endif
    }
}

/* 0x003539a8 (76 B) */
void av1_s7as_003539a8(u8 *self) {
    if (*(s32 *)(self + 0x1c) == 1) {
        u8 *sub = AV1_S7AS_RD_PTR(self, 8);
        if (sub != NULL) {
            av1_s7as_0034f628(sub, 1);
        }
        *(s32 *)(self + 0x1c) = 2;
    }
}

/* 0x00353ae8 (76 B) */
f32 av1_s7as_00353ae8(u8 *self) {
    f32 v = av1_s7as_00350750_ext(AV1_S7AS_RD_PTR(self, 0));
    f32 s = (v * *(f32 *)(self + 0x28)) * *(f32 *)(self + 0x30);
    return av1_s7as_fmin_g0(av1_s7as_fmax_g0(s, 0.0f), 1.0f);
}

/* 0x00353b38 (56 B) */
f32 av1_s7as_00353b38(u8 *self) {
    return (av1_s7as_00350758_ext(AV1_S7AS_RD_PTR(self, 0)) + *(f32 *)(self + 0x2c)) +
           *(f32 *)(self + 0x3c);
}

/* 0x00353b70 (76 B) */
void av1_s7as_00353b70(u8 *self) {
    if (AV1_S7AS_RD_PTR(self, 8) != NULL) {
#if defined(__mips__)
        const u8 *vt = AV1_S7AS_RD_CPTR(self, 0x50);
        s16 off = *(const s16 *)(vt + 0x38);
        f32 (*fn)(void *) = *(f32 (**)(void *))(vt + 0x3c);
        av1_s7as_0034f750_ext(AV1_S7AS_RD_PTR(self, 8), fn(self + off));
#endif
    }
}

/* 0x00353bf0 (76 B) */
void av1_s7as_00353bf0(u8 *self) {
    if (AV1_S7AS_RD_PTR(self, 8) != NULL) {
#if defined(__mips__)
        const u8 *vt = AV1_S7AS_RD_CPTR(self, 0x50);
        s16 off = *(const s16 *)(vt + 0x40);
        f32 (*fn)(void *) = *(f32 (**)(void *))(vt + 0x44);
        av1_s7as_0034f8a8_ext(AV1_S7AS_RD_PTR(self, 8), fn(self + off));
#endif
    }
}

/* 0x00353cf0 (120 B) */
void *av1_s7as_00353cf0(u8 *self, const char *name, u32 a2, u32 a3, u32 t0) {
    u8 *sub = self + 0x48;
    *(u32 *)(self + 0x00) = a2;
    AV1_S7AS_WR_PTR32(self, 0x64, av1_s7as_ro_0041a1b0);
    *(u32 *)(self + 0x44) = t0;
    *(u32 *)(sub + 0x04) = 0U;
    *(u32 *)(self + 0x48) = 0U;
    sub[0x08] = 1U;
    *(u32 *)(sub + 0x0c) = 0U;
    av1_s7as_00381908_ext(self + 4, name, 0x3f);
    *(u32 *)(self + 0x58) = a3;
    self[0x43] = 0U;
    *(u32 *)(self + 0x5c) = 0U;
    *(u32 *)(self + 0x60) = 0U;
    return self;
}

/* 0x00362b60 (108 B) */
void *av1_s7as_00362b60(u8 *dst, const u8 *src) {
    u32 flags;
    av1_s7as_0038131c_ext((char *)dst, (const char *)(src + 0x64));
    flags = *(const u32 *)src;
    dst[0x20] = (u8)(flags & 1U);
    *(f32 *)(dst + 0x24) = *(const f32 *)(src + 0x84);
    *(u32 *)(dst + 0x28) = *(const u32 *)(src + 0x88);
    *(u32 *)(dst + 0x2c) = *(const u32 *)(src + 0x8c);
    *(f32 *)(dst + 0x30) = *(const f32 *)(src + 0x90);
    *(f32 *)(dst + 0x34) = *(const f32 *)(src + 0x94);
    return dst;
}

/* 0x00362ca0 (100 B) */
void *av1_s7as_00362ca0(u8 *dst, const u8 *src) {
    av1_s7as_0038131c_ext((char *)dst, (const char *)src);
    dst[0x20] = src[0x20];
    *(f32 *)(dst + 0x24) = *(const f32 *)(src + 0x24);
    *(u32 *)(dst + 0x28) = *(const u32 *)(src + 0x28);
    *(u32 *)(dst + 0x2c) = *(const u32 *)(src + 0x2c);
    *(f32 *)(dst + 0x30) = *(const f32 *)(src + 0x30);
    *(f32 *)(dst + 0x34) = *(const f32 *)(src + 0x34);
    return dst;
}

/* 0x003633b8 (124 B) */
void av1_s7as_003633b8(u8 *self) {
#if !defined(__mips__)
    if (self == NULL) {
        return;
    }
    if (*(s32 *)(self + 0x20) == 1) {
        u8 *arr = AV1_S7AS_RD_PTR(self, 0x1c);
        if (arr != NULL) {
            s32 i;
            s32 cnt = *(s32 *)(self + 0x18);
            for (i = 0; i < cnt && i < 4096; i++) {
                av1_s7as_00363700_ext(AV1_S7AS_RD_PTR(arr, i * 4));
            }
        }
    }
#else
    if (*(s32 *)(self + 0x20) == 1) {
        s32 i;
        for (i = 0; i < *(s32 *)(self + 0x18); i++) {
            av1_s7as_00363700_ext((*(void ***)(self + 0x1c))[i]);
        }
    }
#endif
    av1_s7as_00363700_ext(AV1_S7AS_RD_PTR(self, 0x1c));
    AV1_S7AS_WR_PTR32(self, 0x1c, NULL);
}

/* 0x00363c70 (108 B) */
void av1_s7as_00363c70(u8 *self, u32 flags) {
    AV1_S7AS_WR_PTR32(self, 0x14, av1_s7as_ro_0041cd88);
    av1_s7as_00363700_ext(AV1_S7AS_RD_PTR(self, 0));
    av1_s7as_00363700_ext(AV1_S7AS_RD_PTR(self, 4));
#if !defined(__mips__)
    AV1_S7AS_WR_PTR32(self, 0x00, NULL);
    AV1_S7AS_WR_PTR32(self, 0x04, NULL);
#else
    *(u32 *)(self + 0x00) = 0U;
    *(u32 *)(self + 0x04) = 0U;
#endif
    *(u32 *)(self + 0x10) = 0U;
    *(u32 *)(self + 0x0c) = 0U;
    *(u32 *)(self + 0x08) = 0U;
    if ((flags & 1U) != 0U) {
        av1_s7as_00363d78_ext(self);
    }
}

/* 0x00363340 (100 B) */
void av1_s7as_00363340(u8 *self, u32 flags) {
    AV1_S7AS_WR_PTR32(self, 0x14, av1_s7as_ro_0041cd48);
    av1_s7as_003633b8(self);
    *(u32 *)(self + 0x18) = 0U;
    *(u32 *)(self + 0x20) = 0U;
    av1_s7as_00363c70(self, 0U);
    if ((flags & 1U) != 0U) {
        av1_s7as_00363d78_ext(self);
    }
}

/* 0x00363ce0 (120 B) */
void av1_s7as_00363ce0(u8 *self) {
    if (AV1_S7AS_RD_PTR(self, 8) != NULL) {
        if (AV1_S7AS_RD_PTR(AV1_S7AS_RD_PTR(self, 8), 0x18) == self) {
            AV1_S7AS_WR_PTR32(AV1_S7AS_RD_PTR(self, 8), 0x18, AV1_S7AS_RD_PTR(self, 0xc));
        }
        if (AV1_S7AS_RD_PTR(self, 8) != NULL) {
            if (AV1_S7AS_RD_PTR(AV1_S7AS_RD_PTR(self, 8), 0x1c) == self) {
                AV1_S7AS_WR_PTR32(AV1_S7AS_RD_PTR(self, 8), 0x1c, AV1_S7AS_RD_PTR(self, 0x10));
            }
        }
    }
    if (AV1_S7AS_RD_PTR(self, 0x10) != NULL) {
        AV1_S7AS_WR_PTR32(AV1_S7AS_RD_PTR(self, 0x10), 0xc, AV1_S7AS_RD_PTR(self, 0xc));
    }
    if (AV1_S7AS_RD_PTR(self, 0xc) != NULL) {
        AV1_S7AS_WR_PTR32(AV1_S7AS_RD_PTR(self, 0xc), 0x10, AV1_S7AS_RD_PTR(self, 0x10));
    }
    AV1_S7AS_WR_PTR32(self, 8, NULL);
    AV1_S7AS_WR_PTR32(self, 0x10, NULL);
    AV1_S7AS_WR_PTR32(self, 0xc, NULL);
}

/* 0x00366198 (112 B) */
void av1_s7as_00366198(u8 *self, const f32 *pts, s32 *x0, s32 *y0, s32 *x1, s32 *y1) {
    av1_s7as_003660b8_ext(self, pts[0], pts[1], x0, y0);
    av1_s7as_003660b8_ext(self, pts[2], pts[3], x1, y1);
}

/* 0x003662b8 (64 B) */
void av1_s7as_003662b8(u8 *self, u32 *arr, s32 n) {
    s32 i = 0;
#if !defined(__mips__)
    if (self == NULL) {
        return;
    }
#endif
    AV1_S7AS_WR_PTR32(self, 0, arr);
    *(s32 *)(self + 4) = n;
    if (n > 0) {
#if !defined(__mips__)
        if (arr != NULL) {
            do {
                arr[i] = 0U;
                i++;
            } while (i < *(s32 *)(self + 4) && i < 4096);
        }
#else
        do {
            (*(u32 **)self)[i] = 0U;
            i++;
        } while (i < *(s32 *)(self + 4));
#endif
    }
}

/* 0x00368840 (104 B) */
void av1_s7as_00368840(const char *name, char *dst) {
    av1_s7as_0038131c_ext(dst, av1_s7as_str_0042c1f8);
    av1_s7as_00380ef8_ext(dst, name);
    av1_s7as_00380ef8_ext(dst, av1_s7as_str_0042c208);
    av1_s7as_00380ef8_ext(dst, av1_s7as_str_0042c200);
}

/* 0x003688a8 (36 B) */
void av1_s7as_003688a8(const char *name) {
    char buf[0x80];
    av1_s7as_00368840(name, buf);
    av1_s7as_0021a7d8_ext(buf);
}

/* 0x003689f8 (116 B) */
s32 av1_s7as_003689f8(void **ctx, const char *name, u32 a2, u32 a3, u32 t0) {
    char buf[0x80];
    void *fh;
    av1_s7as_00368840(name, buf);
    fh = av1_s7as_0021a658_ext(buf);
    av1_s7as_00368dc0_ext(*ctx, fh, a2, a3, t0);
    return 1;
}

/* 0x003685f0 (44 B) */
s32 av1_s7as_003685f0(s32 flag) {
    if (flag == 0) {
        return 0;
    }
    return av1_s7as_00368620_ext();
}

/* 0x00368720 (44 B) */
s32 av1_s7as_00368720(s32 flag) {
    if (flag == 0) {
        return 0;
    }
    return av1_s7as_00368750_ext();
}

/* 0x00368b60 (68 B) */
void av1_s7as_00368b60(u8 *self) {
    void *p = AV1_S7AS_RD_PTR(self, 4);
    if (p != NULL) {
        av1_s7as_00380c84_ext((void *)(av1_s7as_uptr)0x70000000U, p, 0x4000);
        av1_s7as_0021d098_ext(AV1_S7AS_RD_PTR(self, 4));
        AV1_S7AS_WR_PTR32(self, 4, NULL);
    }
}

/* 0x003696b8 (40 B) */
s32 av1_s7as_003696b8(s32 a0, const u32 *a1) {
    (void)a0;
    av1_s7as_002174f0_ext(av1_s7as_str_0041d0d0, a1[1]);
    return 1;
}

/* 0x0036a2e0 (64 B) */
void av1_s7as_0036a2e0(u16 val) {
    av1_s7as_00360c20_ext(0xf80U, val);
    av1_s7as_00360c20_ext(0x1080U, val);
    av1_s7as_0035da78_ext(0U);
}

/* 0x00369c78 (64 B) */
s32 av1_s7as_00369c78(void) {
    av1_s7as_0036a2e0(0U);
    av1_s7as_00360cb0_ext(0U, 2U, 0U, 0U, 0U);
    av1_s7as_0035da78_ext(0U);
    return 1;
}

/* 0x00369d48 (72 B) */
void av1_s7as_00369d48(u32 *self) {
    av1_s7as_0036a2e0(0U);
    self[0x00 / 4] = 0U;
    self[0x2c / 4] = 0U;
    self[0x34 / 4] = 0U;
    self[0x38 / 4] = 0U;
    self[0x40 / 4] = 0U;
    self[0x54 / 4] = 0U;
    self[0x4c / 4] = 0U;
    self[0x50 / 4] = 0U;
}

/* --- Batch 4A (ee-gcc-2.95.3-136 -G0) --- */

/* 0x0034e260 (72 B) */
s32 av1_s7as_0034e260(u8 *self, f32 v) {
    f32 c = av1_s7as_fmin_g0(av1_s7as_fmax_g0(v, 0.0f), 1.0f);
    if (*(f32 *)(self + 0x48) != c) {
        *(f32 *)(self + 0x48) = c;
        av1_s7as_0034e840_ext(self);
    }
    return 1;
}

/* 0x0034f7d0 (96 B) */
void av1_s7as_0034f7d0(u8 *self, f32 a, f32 b) {
    self[0x14] = (a > 0.0f) ? 1U : 0U;
    self[0x15] = (b > 0.0f) ? 1U : 0U;
    av1_s7as_00358aa8_ext(*(u32 *)AV1_S7AS_RD_PTR(self, 0x18), *(u32 *)(self + 0x20),
                          self[0x14], self[0x15]);
}

/* 0x00352318 (96 B) */
void av1_s7as_00352318(void *a0, u32 *p, s32 n) {
    (void)a0;
    if (p[6] == 0U && n != 0) {
        u32 sz = (u32)n << 2;
        void *b0 = av1_s7as_0021d208_ext((s32)sz);
        void *b2;
        AV1_S7AS_WR_PTR32(p, 0, b0);
        b2 = av1_s7as_0021d208_ext((s32)sz);
        AV1_S7AS_WR_PTR32(p, 8, b2);
        p[6] = (u32)n;
    }
}

/* 0x00352378 (96 B) */
void av1_s7as_00352378(void *a0, void *p) {
    if (AV1_S7AS_RD_PTR(p, 0) != NULL) {
        av1_s7as_0021d348_ext(AV1_S7AS_RD_PTR(p, 0));
    }
    if (AV1_S7AS_RD_PTR(p, 8) != NULL) {
        av1_s7as_0021d348_ext(AV1_S7AS_RD_PTR(p, 8));
    }
    av1_s7as_003522c0_ext(a0, p);
}

/* 0x00353618 (96 B) */
void av1_s7as_00353618(u8 *self, u32 a1) {
    if (AV1_S7AS_RD_PTR(self, 8) != NULL) {
        av1_s7as_0034f628(AV1_S7AS_RD_PTR(self, 8), 1);
        av1_s7as_0034fb78_ext(AV1_S7AS_RD_PTR(AV1_S7AS_RD_PTR(self, 8), 0x18),
                              AV1_S7AS_RD_PTR(self, 8));
        AV1_S7AS_WR_PTR32(self, 8, NULL);
    }
    *(u32 *)(self + 0x1c) = 2U;
    av1_s7as_00353698_ext(self, a1);
}

/* 0x003626e8 (76 B) */
void av1_s7as_003626e8(u8 *self) {
    if (AV1_S7AS_RD_PTR(self, 0) != NULL) {
#if !defined(__mips__)
        void *p4 = AV1_S7AS_RD_PTR(self, 4);
        void *p8 = AV1_S7AS_RD_PTR(self, 8);
        av1_s7as_00350990_ext(AV1_S7AS_RD_PTR(self, 0), &p4);
        AV1_S7AS_WR_PTR32(self, 4, p4);
        av1_s7as_00350990_ext(AV1_S7AS_RD_PTR(self, 0), &p8);
        AV1_S7AS_WR_PTR32(self, 8, p8);
#else
        av1_s7as_00350990_ext(AV1_S7AS_RD_PTR(self, 0), (void **)(self + 4));
        av1_s7as_00350990_ext(AV1_S7AS_RD_PTR(self, 0), (void **)(self + 8));
#endif
    }
    av1_s7as_00362bd0_ext(self + 0x38);
    *(u32 *)(self + 0xc) = 0U;
}

/* 0x003622e0 (80 B) */
void av1_s7as_003622e0(u8 *self, s32 flags) {
    av1_s7as_003626e8(self);
    AV1_S7AS_WR_PTR32(self, 0x2c, av1_s7as_ro_00419ef0);
    AV1_S7AS_WR_PTR32(self, 0x18, av1_s7as_ro_00419ef0);
    if ((flags & 1) != 0) {
        av1_s7as_0021d2b8_ext(self);
    }
}

/* 0x00362b08 (88 B) */
u32 av1_s7as_00362b08(u8 *self, u32 a1) {
    u32 a = av1_s7as_00362d50_ext(self + 0x38);
    u32 b = av1_s7as_00362d58_ext(self + 0x38);
    return a1 + av1_s7as_00331648_ext(a, b);
}

/* 0x00368d30 (140 B) */
void av1_s7as_00368d30(u8 *self) {
    if (self != NULL) {
        av1_s7as_003605b0_ext();
        av1_s7as_0035ff28_ext();
        av1_s7as_0035da78_ext(0U);
        av1_s7as_0021d098_ext(AV1_S7AS_RD_PTR(self, 0x00));
        av1_s7as_0021d098_ext(AV1_S7AS_RD_PTR(self, 0x08));
        av1_s7as_0021d098_ext(AV1_S7AS_RD_PTR(self, 0x0c));
        av1_s7as_0021d098_ext(AV1_S7AS_RD_PTR(self, 0x10));
        av1_s7as_0021d098_ext(AV1_S7AS_RD_PTR(self, 0x18));
        av1_s7as_0021d098_ext(AV1_S7AS_RD_PTR(self, 0x30));
        av1_s7as_0038fb28_p_ext(AV1_S7AS_RD_PTR(self, 0x20));
        av1_s7as_0021d098_ext(AV1_S7AS_RD_PTR(self, 0x28));
        av1_s7as_0038fb28_p_ext(AV1_S7AS_RD_PTR(self, 0x2c));
        av1_s7as_0021d098_ext(self);
    }
}

/* 0x00368dc0 (144 B) */
void av1_s7as_00368dc0(void *a0, void *a1, u32 a2, u32 a3, u32 t0) {
    if (a0 != NULL) {
        if (av1_s7as_00369838_ext(a1) != 0) {
            av1_s7as_00368e50_ext(av1_s7as_str_00369a88, a0, a2, a3, t0);
            av1_s7as_00369a00_ext();
        }
        av1_s7as_00369798_ext(0x80000000U);
        av1_s7as_0038b8f0_ext();
    }
}

/* 0x0034af38 (200 B) */
u8 *av1_s7as_0034af38(u8 *self, u32 a1, s32 a2) {
    void *sub;
    u8 *node;
    u8 *list;
    if (AV1_S7AS_RD_PTR(self, 0x17c) == NULL) {
        return NULL;
    }
    sub = av1_s7as_0034b530_ext(self, a2);
    if (sub == NULL) {
        return NULL;
    }
    node = (u8 *)av1_s7as_0034fee0_ext(av1_s7as_0021d158_ext(0x40), a1, AV1_S7AS_RD_PTR(self, 0x17c), sub);
    if (node == NULL) {
        return NULL;
    }
    list = self + 0x1c4;
    if (AV1_S7AS_RD_PTR(self, 0x1c4) == NULL) {
        AV1_S7AS_WR_PTR32(list, 4, node);
        AV1_S7AS_WR_PTR32(self, 0x1c4, node);
        AV1_S7AS_WR_PTR32(node, 0x38, NULL);
        AV1_S7AS_WR_PTR32(node, 0x34, NULL);
    } else {
        AV1_S7AS_WR_PTR32(node, 0x38, NULL);
        AV1_S7AS_WR_PTR32(node, 0x34, AV1_S7AS_RD_PTR(list, 4));
        AV1_S7AS_WR_PTR32(AV1_S7AS_RD_PTR(list, 4), 0x38, node);
        AV1_S7AS_WR_PTR32(list, 4, node);
    }
    *(s32 *)(list + 0xc) += 1;
    return node;
}

/* 0x0034b000 (200 B) */
u8 *av1_s7as_0034b000(u8 *self, u32 a1, s32 a2) {
    void *sub;
    u8 *node;
    u8 *list;
    if (AV1_S7AS_RD_PTR(self, 0x17c) == NULL) {
        return NULL;
    }
    sub = av1_s7as_0034b530_ext(self, a2);
    if (sub == NULL) {
        return NULL;
    }
    node = (u8 *)av1_s7as_0034ffa0_ext(av1_s7as_0021d158_ext(0xd0), a1, AV1_S7AS_RD_PTR(self, 0x17c), sub);
    if (node == NULL) {
        return NULL;
    }
    list = self + 0x1c4;
    if (AV1_S7AS_RD_PTR(self, 0x1c4) == NULL) {
        AV1_S7AS_WR_PTR32(list, 4, node);
        AV1_S7AS_WR_PTR32(self, 0x1c4, node);
        AV1_S7AS_WR_PTR32(node, 0x38, NULL);
        AV1_S7AS_WR_PTR32(node, 0x34, NULL);
    } else {
        AV1_S7AS_WR_PTR32(node, 0x38, NULL);
        AV1_S7AS_WR_PTR32(node, 0x34, AV1_S7AS_RD_PTR(list, 4));
        AV1_S7AS_WR_PTR32(AV1_S7AS_RD_PTR(list, 4), 0x38, node);
        AV1_S7AS_WR_PTR32(list, 4, node);
    }
    *(s32 *)(list + 0xc) += 1;
    return node;
}

/* 0x0034b0c8 (200 B) */
u8 *av1_s7as_0034b0c8(u8 *self, u32 a1, s32 a2) {
    void *sub;
    u8 *node;
    u8 *list;
    if (AV1_S7AS_RD_PTR(self, 0x17c) == NULL) {
        return NULL;
    }
    sub = av1_s7as_0034b530_ext(self, a2);
    if (sub == NULL) {
        return NULL;
    }
    node = (u8 *)av1_s7as_00350370_ext(av1_s7as_0021d158_ext(0xd0), a1, AV1_S7AS_RD_PTR(self, 0x17c), sub);
    if (node == NULL) {
        return NULL;
    }
    list = self + 0x1c4;
    if (AV1_S7AS_RD_PTR(self, 0x1c4) == NULL) {
        AV1_S7AS_WR_PTR32(list, 4, node);
        AV1_S7AS_WR_PTR32(self, 0x1c4, node);
        AV1_S7AS_WR_PTR32(node, 0x38, NULL);
        AV1_S7AS_WR_PTR32(node, 0x34, NULL);
    } else {
        AV1_S7AS_WR_PTR32(node, 0x38, NULL);
        AV1_S7AS_WR_PTR32(node, 0x34, AV1_S7AS_RD_PTR(list, 4));
        AV1_S7AS_WR_PTR32(AV1_S7AS_RD_PTR(list, 4), 0x38, node);
        AV1_S7AS_WR_PTR32(list, 4, node);
    }
    *(s32 *)(list + 0xc) += 1;
    return node;
}

/* 0x0034b190 (200 B) */
u8 *av1_s7as_0034b190(u8 *self, void *a1, s32 a2) {
    void *sub;
    u8 *node;
    u8 *list;
    if (AV1_S7AS_RD_PTR(self, 0x17c) == NULL) {
        return NULL;
    }
    sub = av1_s7as_0034b530_ext(self, a2);
    if (sub == NULL) {
        return NULL;
    }
    node = av1_s7as_00351348_ext((u8 *)av1_s7as_0021d158_ext(0x230), (u32)(av1_s7as_uptr)a1, AV1_S7AS_RD_PTR(self, 0x17c), sub);
    if (node == NULL) {
        return NULL;
    }
    list = self + 0x1c4;
    if (AV1_S7AS_RD_PTR(self, 0x1c4) == NULL) {
        AV1_S7AS_WR_PTR32(list, 4, node);
        AV1_S7AS_WR_PTR32(self, 0x1c4, node);
        AV1_S7AS_WR_PTR32(node, 0x38, NULL);
        AV1_S7AS_WR_PTR32(node, 0x34, NULL);
    } else {
        AV1_S7AS_WR_PTR32(node, 0x38, NULL);
        AV1_S7AS_WR_PTR32(node, 0x34, AV1_S7AS_RD_PTR(list, 4));
        AV1_S7AS_WR_PTR32(AV1_S7AS_RD_PTR(list, 4), 0x38, node);
        AV1_S7AS_WR_PTR32(list, 4, node);
    }
    *(s32 *)(list + 0xc) += 1;
    return node;
}

/* 0x0034c6d8 (196 B) */
s32 av1_s7as_0034c6d8(u8 *self, const char *s) {
    s32 lo = 0;
    s32 hi = *(s32 *)((u8 *)AV1_S7AS_RD_PTR(self, 8) + 0x10) - 1;
    while (lo <= hi) {
        s32 mid = (lo + hi) / 2;
        u8 *tbl = (u8 *)AV1_S7AS_RD_PTR(AV1_S7AS_RD_PTR(self, 8), 0x1c);
        s32 cmp = av1_s7as_00385298_ext(s, (const char *)AV1_S7AS_RD_PTR(tbl, mid * 0x14));
        if (cmp < 0) {
            hi = mid - 1;
        } else if (cmp > 0) {
            lo = mid + 1;
        } else {
            return mid;
        }
    }
    return -1;
}

/* 0x0034c7a0 (196 B) */
s32 av1_s7as_0034c7a0(u8 *self, const char *s) {
    s32 lo = 0;
    s32 hi = *(s32 *)((u8 *)AV1_S7AS_RD_PTR(self, 8) + 0x0c) - 1;
    while (lo <= hi) {
        s32 mid = (lo + hi) / 2;
        u8 *tbl = (u8 *)AV1_S7AS_RD_PTR(AV1_S7AS_RD_PTR(self, 8), 0x18);
        s32 cmp = av1_s7as_00385298_ext(s, (const char *)AV1_S7AS_RD_PTR(tbl, mid * 0x14));
        if (cmp < 0) {
            hi = mid - 1;
        } else if (cmp > 0) {
            lo = mid + 1;
        } else {
            return mid;
        }
    }
    return -1;
}

/* 0x0034ca70 (184 B) */
void av1_s7as_0034ca70(const char *a0, const char *a1, char *dst) {
    s32 len;
    if (a1 == NULL) {
        av1_s7as_0038131c_ext(dst, a0);
    } else {
        av1_s7as_0038131c_ext(dst, a1);
        len = av1_s7as_00381438_ext(dst);
        if (len > 0 && dst[len - 1] != '\\') {
            av1_s7as_00380ef8_ext(dst, av1_s7as_str_0042b9d8);
        }
        av1_s7as_00380ef8_ext(dst, a0);
    }
    len = av1_s7as_00381438_ext(dst) - 4;
    if (len < 0 || av1_s7as_00385298_ext(dst + len, av1_s7as_str_0042b9e0) != 0) {
        av1_s7as_00380ef8_ext(dst, av1_s7as_str_0042b9e0);
    }
}

/* 0x0034f168 (168 B) */
s32 av1_s7as_0034f168(void *a0, const char *path, u32 mode, void *out) {
    u8 buf[0x80];
    void *f;
    s32 n;
    s32 ok;
    (void)a0;
#if !defined(__mips__)
    memset(buf, 0, sizeof(buf));
#endif
    f = av1_s7as_00287280_ext(path, mode, 1, 0);
    if (f == NULL) {
        return 0;
    }
    n = av1_s7as_002872b8_ext(f);
    if (n <= 0) {
        av1_s7as_00287308_ext(f);
        return 0;
    }
    ok = (av1_s7as_002872d8_ext(buf, n, f) != 0);
    av1_s7as_00287308_ext(f);
    if (!ok) {
        return 0;
    }
    av1_s7as_0035e8e8_ext(buf, out, 0);
    return 1;
}

/* 0x0034f300 (192 B) */
s32 av1_s7as_0034f300(u8 *self, void *a1) {
    u8 *node = (u8 *)av1_s7as_0034eda8_ext(av1_s7as_0021d158_ext(0x14));
    if (node == NULL) {
        return 0;
    }
    if (av1_s7as_0034edc0_ext(node, a1) == 0) {
        av1_s7as_0034eef8_ext(node);
        av1_s7as_0021d2b8_ext(node);
        return 0;
    }
    if (AV1_S7AS_RD_PTR(self, 0) == NULL) {
        AV1_S7AS_WR_PTR32(self, 4, node);
        AV1_S7AS_WR_PTR32(self, 0, node);
        AV1_S7AS_WR_PTR32(node, 0x10, NULL);
        AV1_S7AS_WR_PTR32(node, 0x0c, NULL);
    } else {
        AV1_S7AS_WR_PTR32(node, 0x10, NULL);
        AV1_S7AS_WR_PTR32(node, 0x0c, AV1_S7AS_RD_PTR(self, 4));
        AV1_S7AS_WR_PTR32(AV1_S7AS_RD_PTR(self, 4), 0x10, node);
        AV1_S7AS_WR_PTR32(self, 4, node);
    }
    *(s32 *)(self + 0x0c) += 1;
    return 1;
}

/* 0x0034f3c0 (172 B) */
void av1_s7as_0034f3c0(u8 *self) {
    u8 *node;
#if !defined(__mips__)
    s32 av1_guard = 0;
    if (self == NULL) {
        return;
    }
    while ((node = (u8 *)AV1_S7AS_RD_PTR(self, 0)) != NULL && av1_guard++ < 4096) {
#else
    while ((node = (u8 *)AV1_S7AS_RD_PTR(self, 0)) != NULL) {
#endif
        if (AV1_S7AS_RD_PTR(self, 0) == node) {
            AV1_S7AS_WR_PTR32(self, 0, AV1_S7AS_RD_PTR(node, 0x10));
        } else {
            AV1_S7AS_WR_PTR32(AV1_S7AS_RD_PTR(node, 0x0c), 0x10, AV1_S7AS_RD_PTR(node, 0x10));
        }
        if (AV1_S7AS_RD_PTR(self, 4) == node) {
            AV1_S7AS_WR_PTR32(self, 4, AV1_S7AS_RD_PTR(node, 0x0c));
        } else {
            AV1_S7AS_WR_PTR32(AV1_S7AS_RD_PTR(node, 0x10), 0x0c, AV1_S7AS_RD_PTR(node, 0x0c));
        }
        AV1_S7AS_WR_PTR32(node, 0x0c, NULL);
        AV1_S7AS_WR_PTR32(node, 0x10, NULL);
        *(s32 *)(self + 0x0c) -= 1;
        av1_s7as_0034eef8_ext(node);
        if (node != NULL) {
            av1_s7as_0034eef8_ext(node);
            av1_s7as_0021d2b8_ext(node);
        }
    }
}

/* 0x003503a8 (172 B) */
void av1_s7as_003503a8(u8 *self, void *a1) {
    void *it;
#if !defined(__mips__)
    s32 av1_guard = 0;
#endif
    AV1_S7AS_WR_PTR32(self, 0x3c, av1_s7as_ro_00419ff0);
    it = av1_s7as_003543e0_ext(AV1_S7AS_RD_PTR(self, 0x24), self);
#if !defined(__mips__)
    while (it != NULL && av1_guard++ < 4096) {
#else
    while (it != NULL) {
#endif
        void *sub = av1_s7as_003538e8_ext(it);
        av1_s7as_003536f0_ext(it);
        if (sub != NULL) {
            av1_s7as_00355698_ext(sub, 3);
        }
        it = av1_s7as_00354400_ext(AV1_S7AS_RD_PTR(self, 0x24), self, it);
    }
    av1_s7as_0034fff0_ext(self, a1);
}

/* 0x003505f8 (156 B) */
void *av1_s7as_003505f8(u8 *self, const char *name) {
    void *it = av1_s7as_003543e0_ext(AV1_S7AS_RD_PTR(self, 0x24), self);
#if !defined(__mips__)
    s32 av1_guard = 0;
    while (it != NULL && av1_guard++ < 4096) {
#else
    while (it != NULL) {
#endif
        if (av1_s7as_003536e0_ext(it) == 0 && av1_s7as_00385298_ext(av1_s7as_003535d0_ext(it), name) == 0) {
            return it;
        }
        it = av1_s7as_00354400_ext(AV1_S7AS_RD_PTR(self, 0x24), self, it);
    }
    return NULL;
}

/* --- Batch 6B (ee-gcc-2.95.3-136 -G0) --- */

/* 0x003538f0 (180 B) */
s32 av1_s7as_003538f0(u8 *self, u32 a1) {
    u8 *vt;
    typedef void (*Fn)(void *);
    u32 val;
    if (*(s32 *)(self + 0x1c) == 3 || AV1_S7AS_RD_PTR(self, 8) == NULL) {
        *(u32 *)(self + 0x20) = 0U;
        return 0;
    }
    if (*(s32 *)(self + 0x1c) == 1) {
        av1_s7as_003539a8_ext(self);
    }
    vt = AV1_S7AS_RD_PTR(self, 0x50);
    *(s32 *)(self + 0x1c) = 1;
    ((Fn)(av1_s7as_uptr)(*(u32 *)(vt + 0x64)))(self + *(s16 *)(vt + 0x60));
    val = a1 + (u32)av1_s7as_0034f9b8_ext(AV1_S7AS_RD_PTR(self, 8));
    *(u32 *)(self + 0x24) = val;
    if (*(u8 *)(self + 0x0c) != 0U) {
        *(u32 *)(self + 0x20) = val;
    }
    av1_s7as_0034f550_ext(AV1_S7AS_RD_PTR(self, 8), av1_s7as_003535e0_ext(self));
    return 1;
}
