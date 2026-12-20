#include "ps2_types.h"

/* Tak 1 (SLUS-20519) Sprint 8 World / HUD tak1_s8_world_g8 (-G8 -fno-common). */

#if defined(__mips__)
typedef unsigned int av1_s8wh_u128 __attribute__((mode(TI)));
typedef u32 av1_s8wh_uptr;
#define AV1_RD_PTR(b, o)      (*(u8 *const *)((const u8 *)(b) + (o)))
#define AV1_RD_CPTR(b, o)     (*(const u8 *const *)((const u8 *)(b) + (o)))
#define AV1_RD_U8(b, o)       (*(const u8 *)((const u8 *)(b) + (o)))
#define AV1_RD_S8(b, o)       (*(const s8 *)((const u8 *)(b) + (o)))
#define AV1_RD_S16(b, o)      (*(const s16 *)((const u8 *)(b) + (o)))
#define AV1_RD_U16(b, o)      (*(const u16 *)((const u8 *)(b) + (o)))
#define AV1_RD_S32(b, o)      (*(const s32 *)((const u8 *)(b) + (o)))
#define AV1_RD_U32(b, o)      (*(const u32 *)((const u8 *)(b) + (o)))
#define AV1_RD_U64(b, o)      (*(const u64 *)((const u8 *)(b) + (o)))
#define AV1_RD_F32(b, o)      (*(const f32 *)((const u8 *)(b) + (o)))
#define AV1_RD_U128(b, o)     (*(const av1_s8wh_u128 *)((const u8 *)(b) + (o)))
#define AV1_WR_U8(b, o, v)    (*(u8 *)((u8 *)(b) + (o)) = (v))
#define AV1_WR_S16(b, o, v)   (*(s16 *)((u8 *)(b) + (o)) = (v))
#define AV1_WR_U16(b, o, v)   (*(u16 *)((u8 *)(b) + (o)) = (v))
#define AV1_WR_S32(b, o, v)   (*(s32 *)((u8 *)(b) + (o)) = (v))
#define AV1_WR_U32(b, o, v)   (*(u32 *)((u8 *)(b) + (o)) = (v))
#define AV1_WR_U64(b, o, v)   (*(u64 *)((u8 *)(b) + (o)) = (v))
#define AV1_WR_F32(b, o, v)   (*(f32 *)((u8 *)(b) + (o)) = (v))
#define AV1_WR_U128(b, o, v)  (*(av1_s8wh_u128 *)((u8 *)(b) + (o)) = (v))
#define AV1_WR_PTR32(b, o, v) (*(const void **)((u8 *)(b) + (o)) = (v))
#define AV1_OFF(b, o)         ((u8 *)(b) + (o))
#define AV1_COFF(b, o)        ((const u8 *)(b) + (o))
#define AV1_VCALL(vt, o, T)   (*(const T *)((const u8 *)(vt) + (o)))
#define AV1_G_PTR(x)          ((void *)&(x))
#else
#include <stdint.h>
#include <string.h>
typedef struct OPENTAK_ALIGNED(16) { u64 lo; u64 hi; } av1_s8wh_u128;
typedef uintptr_t av1_s8wh_uptr;
extern void av1_s8wh_ptr32_write(void *base, s32 off, const void *val);
extern u8 *av1_s8wh_ptr32_read(const void *base, s32 off);
extern const u8 *av1_s8wh_cptr_read(const void *base, s32 off);
static __attribute__((unused)) inline u8 *av1_s8wh_off(void *b, s32 o) { return (b != NULL) ? ((u8 *)b + o) : NULL; }
static __attribute__((unused)) inline const u8 *av1_s8wh_coff(const void *b, s32 o) { return (b != NULL) ? ((const u8 *)b + o) : NULL; }
static __attribute__((unused)) inline u8 av1_s8wh_rd_u8(const void *b, s32 o) { u8 v; if (b == NULL) { return 0U; } memcpy(&v, (const u8 *)b + o, sizeof(v)); return v; }
static __attribute__((unused)) inline s8 av1_s8wh_rd_s8(const void *b, s32 o) { s8 v; if (b == NULL) { return 0; } memcpy(&v, (const u8 *)b + o, sizeof(v)); return v; }
static __attribute__((unused)) inline s16 av1_s8wh_rd_s16(const void *b, s32 o) { s16 v; if (b == NULL) { return 0; } memcpy(&v, (const u8 *)b + o, sizeof(v)); return v; }
static __attribute__((unused)) inline u16 av1_s8wh_rd_u16(const void *b, s32 o) { u16 v; if (b == NULL) { return 0U; } memcpy(&v, (const u8 *)b + o, sizeof(v)); return v; }
static __attribute__((unused)) inline s32 av1_s8wh_rd_s32(const void *b, s32 o) { s32 v; if (b == NULL) { return 0; } memcpy(&v, (const u8 *)b + o, sizeof(v)); return v; }
static __attribute__((unused)) inline u32 av1_s8wh_rd_u32(const void *b, s32 o) { u32 v; if (b == NULL) { return 0U; } memcpy(&v, (const u8 *)b + o, sizeof(v)); return v; }
static __attribute__((unused)) inline u64 av1_s8wh_rd_u64(const void *b, s32 o) { u64 v; if (b == NULL) { return 0ULL; } memcpy(&v, (const u8 *)b + o, sizeof(v)); return v; }
static __attribute__((unused)) inline f32 av1_s8wh_rd_f32(const void *b, s32 o) { f32 v; if (b == NULL) { return 0.0f; } memcpy(&v, (const u8 *)b + o, sizeof(v)); return v; }
static __attribute__((unused)) inline av1_s8wh_u128 av1_s8wh_rd_u128(const void *b, s32 o) { av1_s8wh_u128 v; if (b == NULL) { v.lo = 0ULL; v.hi = 0ULL; return v; } memcpy(&v, (const u8 *)b + o, sizeof(v)); return v; }
static __attribute__((unused)) inline void av1_s8wh_wr_u8(void *b, s32 o, u8 v) { if (b == NULL) { return; } memcpy((u8 *)b + o, &v, sizeof(v)); }
static __attribute__((unused)) inline void av1_s8wh_wr_s16(void *b, s32 o, s16 v) { if (b == NULL) { return; } memcpy((u8 *)b + o, &v, sizeof(v)); }
static __attribute__((unused)) inline void av1_s8wh_wr_u16(void *b, s32 o, u16 v) { if (b == NULL) { return; } memcpy((u8 *)b + o, &v, sizeof(v)); }
static __attribute__((unused)) inline void av1_s8wh_wr_s32(void *b, s32 o, s32 v) { if (b == NULL) { return; } memcpy((u8 *)b + o, &v, sizeof(v)); }
static __attribute__((unused)) inline void av1_s8wh_wr_u32(void *b, s32 o, u32 v) { if (b == NULL) { return; } memcpy((u8 *)b + o, &v, sizeof(v)); }
static __attribute__((unused)) inline void av1_s8wh_wr_u64(void *b, s32 o, u64 v) { if (b == NULL) { return; } memcpy((u8 *)b + o, &v, sizeof(v)); }
static __attribute__((unused)) inline void av1_s8wh_wr_f32(void *b, s32 o, f32 v) { if (b == NULL) { return; } memcpy((u8 *)b + o, &v, sizeof(v)); }
static __attribute__((unused)) inline void av1_s8wh_wr_u128(void *b, s32 o, av1_s8wh_u128 v) { if (b == NULL) { return; } memcpy((u8 *)b + o, &v, sizeof(v)); }
#define AV1_RD_PTR(b, o)      av1_s8wh_ptr32_read((b), (o))
#define AV1_RD_CPTR(b, o)     av1_s8wh_cptr_read((b), (o))
#define AV1_RD_U8(b, o)       av1_s8wh_rd_u8((b), (o))
#define AV1_RD_S8(b, o)       av1_s8wh_rd_s8((b), (o))
#define AV1_RD_S16(b, o)      av1_s8wh_rd_s16((b), (o))
#define AV1_RD_U16(b, o)      av1_s8wh_rd_u16((b), (o))
#define AV1_RD_S32(b, o)      av1_s8wh_rd_s32((b), (o))
#define AV1_RD_U32(b, o)      av1_s8wh_rd_u32((b), (o))
#define AV1_RD_U64(b, o)      av1_s8wh_rd_u64((b), (o))
#define AV1_RD_F32(b, o)      av1_s8wh_rd_f32((b), (o))
#define AV1_RD_U128(b, o)     av1_s8wh_rd_u128((b), (o))
#define AV1_WR_U8(b, o, v)    av1_s8wh_wr_u8((b), (o), (v))
#define AV1_WR_S16(b, o, v)   av1_s8wh_wr_s16((b), (o), (v))
#define AV1_WR_U16(b, o, v)   av1_s8wh_wr_u16((b), (o), (v))
#define AV1_WR_S32(b, o, v)   av1_s8wh_wr_s32((b), (o), (v))
#define AV1_WR_U32(b, o, v)   av1_s8wh_wr_u32((b), (o), (v))
#define AV1_WR_U64(b, o, v)   av1_s8wh_wr_u64((b), (o), (v))
#define AV1_WR_F32(b, o, v)   av1_s8wh_wr_f32((b), (o), (v))
#define AV1_WR_U128(b, o, v)  av1_s8wh_wr_u128((b), (o), (v))
#define AV1_WR_PTR32(b, o, v) av1_s8wh_ptr32_write((b), (o), (v))
#define AV1_OFF(b, o)         av1_s8wh_off((b), (o))
#define AV1_COFF(b, o)        av1_s8wh_coff((b), (o))
#define AV1_G_PTR(x)          ((void *)&(x))
#endif

extern void av1_s8wh_c_00220980(void *p);
extern void av1_s8wh_c_00220ae0(void *p);
extern void av1_s8wh_c_00267cf8(void *g, void *p);
extern void *av1_s8wh_c_0028c110(void *p, s32 a1, s32 a2);
extern void *av1_s8wh_c_0028d708(void *g, void *p, s32 a2);
extern void av1_s8wh_c_0028d940(void *p, s32 a1);
extern void *av1_s8wh_c_002c4a70(void *buf, void *a0, void *a1, const char *s);
extern f32 av1_s8wh_c_002d4e88(void *self, f32 f);
extern s32 av1_s8wh_c_002d5018(void *self, f32 f);
extern void av1_s8wh_c_002d8590(void *p, const char *s);
extern void av1_s8wh_c_0036dc70(void);
extern void *av1_s8wh_g_00429030;
extern s32 av1_s8wh_g_0042a1ec;
extern s32 av1_s8wh_g_0042a900;
extern u8 av1_s8wh_g_0042cde0;
extern const char av1_s8wh_str_00429f68[];
extern const char av1_s8wh_str_0042a948[];
extern const char av1_s8wh_str_0042a958[];
extern const char av1_s8wh_str_0042a968[];
extern const char av1_s8wh_str_0042a978[];
extern const char av1_s8wh_str_0042a988[];
extern const char av1_s8wh_str_0042a998[];

void *av1_s8wh_002c4808(void *a0, void *a1, s32 unused, s32 flag) {
    u8 buf[256];
    void *obj;
    (void)unused;
    obj = av1_s8wh_c_0028c110(av1_s8wh_c_002c4a70(buf, a0, a1, av1_s8wh_str_00429f68), 0, 0);
    if (obj == NULL) {
        return NULL;
    }
    if (flag != 0) {
        av1_s8wh_c_0028d940(obj, 1);
    }
    av1_s8wh_c_0028d708(AV1_G_PTR(av1_s8wh_g_0042cde0), obj, 0);
    return AV1_G_PTR(av1_s8wh_g_0042cde0);
}

av1_s8wh_u128 av1_s8wh_002d4248(u8 *self, f32 f) {
    f32 t;
    s32 idx;
    av1_s8wh_c_00220980((void *)(av1_s8wh_uptr)av1_s8wh_g_0042a1ec);
    t = av1_s8wh_c_002d4e88(self, f);
    if (AV1_RD_F32(self, 0x44) != t) {
        s32 r = av1_s8wh_c_002d5018(self, t);
        AV1_WR_F32(self, 0x44, t);
        AV1_WR_S32(self, 0x54, r);
    }
    av1_s8wh_c_00220ae0((void *)(av1_s8wh_uptr)av1_s8wh_g_0042a1ec);
    idx = AV1_RD_S32(self, 0x54);
    return AV1_RD_U128(AV1_RD_PTR(self, 0x24) + idx * 48, 0x10);
}

void av1_s8wh_0032f0d0(u8 *self) {
    if (AV1_RD_PTR(self, 0x48c) != NULL && av1_s8wh_g_00429030 != NULL) {
        av1_s8wh_c_00267cf8(av1_s8wh_g_00429030, self + 0x48c);
        AV1_WR_S32(self, 0x48c, 0);
    }
}

void av1_s8wh_002d8500(void *self)
{
    if (av1_s8wh_g_0042a900 == 0) {
        av1_s8wh_c_002d8590(self, av1_s8wh_str_0042a948);
        av1_s8wh_c_002d8590(self, av1_s8wh_str_0042a958);
        av1_s8wh_c_002d8590(self, av1_s8wh_str_0042a968);
        av1_s8wh_c_002d8590(self, av1_s8wh_str_0042a978);
    }
    av1_s8wh_c_002d8590(self, av1_s8wh_str_0042a988);
    av1_s8wh_c_002d8590(self, av1_s8wh_str_0042a998);
    av1_s8wh_c_0036dc70();
}
