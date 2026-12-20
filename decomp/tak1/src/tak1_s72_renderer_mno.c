#include "ps2_types.h"

/* Tak 1 (SLUS-20519) Sprint 7.2 Renderer / Scene / Scripts (-O2 -G0 -mno-split-addresses -fno-common). */

#if !defined(__mips__)
#include <string.h>
extern void av1_s72rn_ptr32_write(void *base, s32 off, const void *val);
extern void *av1_s72rn_ptr32_read(const void *base, s32 off);
static inline s32 av1_s72rn_mno_rd_s32(const void *base, s32 off) {
    s32 v = 0;
    if (base != NULL) { memcpy(&v, (const u8 *)base + (s64)off, sizeof(v)); }
    return v;
}
static inline f32 av1_s72rn_mno_rd_f32(const void *base, s32 off) {
    f32 v = 0.0f;
    if (base != NULL) { memcpy(&v, (const u8 *)base + (s64)off, sizeof(v)); }
    return v;
}
static inline u8 av1_s72rn_mno_rd_u8(const void *base, s32 off) {
    u8 v = 0U;
    if (base != NULL) { memcpy(&v, (const u8 *)base + (s64)off, sizeof(v)); }
    return v;
}
static inline void av1_s72rn_mno_wr_s32(void *base, s32 off, s32 v) {
    if (base != NULL) { memcpy((u8 *)base + (s64)off, &v, sizeof(v)); }
}
static inline void av1_s72rn_mno_wr_u8(void *base, s32 off, u8 v) {
    if (base != NULL) { memcpy((u8 *)base + (s64)off, &v, sizeof(v)); }
}
static inline void *av1_s72rn_mno_rd_ptr(const void *base, s32 off) {
    void *v = NULL;
    if (base != NULL) { memcpy(&v, (const u8 *)base + (s64)off, sizeof(v)); }
    return v;
}
static inline void av1_s72rn_mno_wr_ptr(void *base, s32 off, const void *v) {
    if (base != NULL) { memcpy((u8 *)base + (s64)off, &v, sizeof(v)); }
}
#else
typedef struct {
    u8 pad0[0x38];
    s32 f38;
} Av1S72RnMnoSub;

typedef struct {
    u8 pad0[8];
    s8 sp0;
    s8 sp1;
    u16 f0a;
    u32 f0c;
    u32 f10;
    s32 f14;
    u8 pad18[4];
    Av1S72RnMnoSub *sub;
    u32 *f20;
    u32 *f24;
    u32 *arr28;
    u8 *arr2c;
    u32 *arr30;
    u8 *arr34;
    u32 *arr38;
} Av1S72RnMnoObj;

typedef struct {
    u8 pad0[0xf0];
    Av1S72RnMnoObj *objs[4];
    u32 pad100;
    u32 flags;
    u8 f108[20];
} Av1S72RnMnoCtx;
#endif

extern f32 av1_s72rn_c_002c5fe8_fp(void *p);
extern u8 av1_s72rn_g_0042cdf0[];

s32 av1_s72rn_002baf80(u8 *ctx_p, s32 idx, u8 **pc_p) {
#if !defined(__mips__)
    u8 *obj = (ctx_p != NULL) ? (u8 *)av1_s72rn_ptr32_read(ctx_p, 0xf0 + idx * 4) : NULL;
    if (obj != NULL) {
        u8 *sub = (u8 *)av1_s72rn_ptr32_read(obj, 0x1c);
        if (sub != NULL && av1_s72rn_mno_rd_s32(sub, 0x38) != 0 && pc_p != NULL) {
            u8 *pc = (u8 *)av1_s72rn_mno_rd_ptr(pc_p, 0);
            if (pc != NULL) { av1_s72rn_mno_wr_ptr(pc_p, 0, pc + 4); }
        }
        {
            s8 sp = (s8)av1_s72rn_mno_rd_u8(obj, 8);
            u8 *a30 = (u8 *)av1_s72rn_ptr32_read(obj, 0x30);
            f32 v = av1_s72rn_mno_rd_f32(a30, sp * 4);
            av1_s72rn_mno_wr_u8(obj, 8, (u8)(sp - 1));
            av1_s72rn_mno_wr_s32(obj, 0x14, (av1_s72rn_c_002c5fe8_fp(av1_s72rn_g_0042cdf0) < v) ? 1 : 0);
        }
    }
    return 0;
#else
    Av1S72RnMnoCtx *ctx = (Av1S72RnMnoCtx *)ctx_p;
    u32 **pc = (u32 **)pc_p;
    Av1S72RnMnoObj *obj = ctx->objs[idx];
    f32 v;
    if (obj != NULL && obj->sub->f38 != 0) { (*pc)++; }
    v = *(f32 *)&obj->arr30[obj->sp0--];
    obj->f14 = (av1_s72rn_c_002c5fe8_fp(av1_s72rn_g_0042cdf0) < v) ? 1 : 0;
    return 0;
#endif
}

extern f32 av1_s72rn_c_00349948_fp(void *p);
extern u8 av1_s72rn_g_0042b988[];

f32 av1_s72rn_002c3378(f32 x) {
#if !defined(__mips__)
    return x * av1_s72rn_c_00349948_fp((u8 *)av1_s72rn_ptr32_read(av1_s72rn_g_0042b988, 0));
#else
    return x * av1_s72rn_c_00349948_fp(*(void **)av1_s72rn_g_0042b988);
#endif
}
