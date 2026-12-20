#include "ps2_types.h"

/* Tak 1 (SLUS-20519) Sprint 7.1 Camera Subsystem (-G0 -fno-common). */

#if defined(__mips__)
typedef unsigned int Av1S7U128 __attribute__((mode(TI)));
#define AV1_S7_WR_PTR32(base, off, val) (*(const void **)((u8 *)(base) + (off)) = (const void *)(val))
#define AV1_S7_WR_S32(base, off, val)   (*(s32 *)((u8 *)(base) + (off)) = (val))
#define AV1_S7_WR_F32(base, off, val)   (*(f32 *)((u8 *)(base) + (off)) = (val))
#define AV1_S7_RD_PTR(base, off)        (*(void **)((const u8 *)(base) + (off)))
#define AV1_S7_RD_PTR32(base, off)      (*(void **)((const u8 *)(base) + (off)))
#define AV1_S7_RD_U8P(base, off)        (*(u8 **)((const u8 *)(base) + (off)))
#define AV1_S7_RD_U8P32(base, off)      (*(u8 **)((const u8 *)(base) + (off)))
#define AV1_S7_RD_CPTR(base, off)       (*(const u8 **)((const u8 *)(base) + (off)))
#define AV1_S7_RD_S16(base, off)        (*(const s16 *)((const u8 *)(base) + (off)))
#define AV1_S7_RD_S32(base, off)        (*(s32 *)((const u8 *)(base) + (off)))
#define AV1_S7_RD_F32(base, off)        (*(f32 *)((const u8 *)(base) + (off)))
#define AV1_S7_VCALL_V0(vt, off, obj)   ((*(Av1S7CamV0 *)((vt) + (off)))((obj)))
#define AV1_S7_VCALL_V1P(vt, off, obj, a1) ((*(Av1S7CamV1P *)((vt) + (off)))((obj), (a1)))
#define AV1_S7_VCALL_I0(vt, off, obj)   ((*(Av1S7CamI0 *)((vt) + (off)))((obj)))
#define AV1_S7_HOST_ZERO(x)
#define AV1_S7_INT2PTR(x)               ((void *)(x))
#else
#include <string.h>
typedef struct OPENTAK_ALIGNED(16) {
    u64 lo;
    u64 hi;
} Av1S7U128;

extern void av1_s7ac_ptr32_write(void *base, s32 off, const void *val);
extern void *av1_s7ac_ptr32_read(const void *base, s32 off);
extern void *av1_s7ac_ptr_read(const void *base, s32 off);

static inline void av1_s7c_wr_ptr32(void *base, s32 off, const void *val) {
    av1_s7ac_ptr32_write(base, off, val);
}
static inline void av1_s7c_wr_s32(void *base, s32 off, s32 val) {
    memcpy((u8 *)base + off, &val, sizeof(val));
}
static inline void av1_s7c_wr_f32(void *base, s32 off, f32 val) {
    memcpy((u8 *)base + off, &val, sizeof(val));
}
static inline void *av1_s7c_rd_ptr(const void *base, s32 off) {
    return av1_s7ac_ptr_read(base, off);
}
static inline void *av1_s7c_rd_ptr32(const void *base, s32 off) {
    return av1_s7ac_ptr32_read(base, off);
}
static inline u8 *av1_s7c_rd_u8p(const void *base, s32 off) {
    return (u8 *)av1_s7ac_ptr_read(base, off);
}
static inline u8 *av1_s7c_rd_u8p32(const void *base, s32 off) {
    return (u8 *)av1_s7ac_ptr32_read(base, off);
}
static inline const u8 *av1_s7c_rd_cptr(const void *base, s32 off) {
    return (const u8 *)av1_s7ac_ptr_read(base, off);
}
static inline s16 av1_s7c_rd_s16(const void *base, s32 off) {
    s16 v;
    memcpy(&v, (const u8 *)base + off, sizeof(v));
    return v;
}
static inline s32 av1_s7c_rd_s32(const void *base, s32 off) {
    s32 v;
    memcpy(&v, (const u8 *)base + off, sizeof(v));
    return v;
}
static inline f32 av1_s7c_rd_f32(const void *base, s32 off) {
    f32 v;
    memcpy(&v, (const u8 *)base + off, sizeof(v));
    return v;
}
#define AV1_S7_WR_PTR32(base, off, val) av1_s7c_wr_ptr32((base), (off), (val))
#define AV1_S7_WR_S32(base, off, val)   av1_s7c_wr_s32((base), (off), (val))
#define AV1_S7_WR_F32(base, off, val)   av1_s7c_wr_f32((base), (off), (val))
#define AV1_S7_RD_PTR(base, off)        av1_s7c_rd_ptr((base), (off))
#define AV1_S7_RD_PTR32(base, off)      av1_s7c_rd_ptr32((base), (off))
#define AV1_S7_RD_U8P(base, off)        av1_s7c_rd_u8p((base), (off))
#define AV1_S7_RD_U8P32(base, off)      av1_s7c_rd_u8p32((base), (off))
#define AV1_S7_RD_CPTR(base, off)       av1_s7c_rd_cptr((base), (off))
#define AV1_S7_RD_S16(base, off)        av1_s7c_rd_s16((base), (off))
#define AV1_S7_RD_S32(base, off)        av1_s7c_rd_s32((base), (off))
#define AV1_S7_RD_F32(base, off)        av1_s7c_rd_f32((base), (off))
#define AV1_S7_HOST_ZERO(x)             memset(&(x), 0, sizeof(x))
#define AV1_S7_INT2PTR(x)               ((void *)(uintptr_t)(x))
#endif

typedef void (*Av1S7CamV0)(void *self);
typedef void (*Av1S7CamV1P)(void *self, void *a1);
typedef s32 (*Av1S7CamI0)(void *self);

#if !defined(__mips__)
static inline void av1_s7c_vcall_v0(const u8 *vt, s32 off, void *obj) {
    Av1S7CamV0 fn;
    memcpy(&fn, vt + off, sizeof(fn));
    fn(obj);
}
static inline void av1_s7c_vcall_v1p(const u8 *vt, s32 off, void *obj, void *a1) {
    Av1S7CamV1P fn;
    memcpy(&fn, vt + off, sizeof(fn));
    fn(obj, a1);
}
static inline s32 av1_s7c_vcall_i0(const u8 *vt, s32 off, void *obj) {
    Av1S7CamI0 fn;
    memcpy(&fn, vt + off, sizeof(fn));
    return fn(obj);
}
#define AV1_S7_VCALL_V0(vt, off, obj)      av1_s7c_vcall_v0((vt), (off), (obj))
#define AV1_S7_VCALL_V1P(vt, off, obj, a1) av1_s7c_vcall_v1p((vt), (off), (obj), (a1))
#define AV1_S7_VCALL_I0(vt, off, obj)      av1_s7c_vcall_i0((vt), (off), (obj))
#endif

typedef struct OPENTAK_ALIGNED(16) {
    Av1S7U128 q;
    s32 tag;
    f32 val;
} Av1S7CamMsg1;

typedef struct OPENTAK_ALIGNED(16) {
    f32 x;
    f32 y;
    f32 z;
    f32 pad;
    Av1S7U128 q;
} Av1S7CamMsg2;

typedef struct {
    u32 a;
    u32 b;
} Av1S7CamS8;

extern u8 av1_s7ac_str_003fb770[];
extern u8 av1_s7ac_str_003fb8a0[];
extern u8 av1_s7ac_str_003fbf58[];
extern u8 av1_s7ac_str_003fbf80[];
extern u8 av1_s7ac_str_003fbf98[];
extern u8 av1_s7ac_str_003fbfb0[];
extern u8 av1_s7ac_str_00421d50[];
extern u8 av1_s7ac_str_004226f0[];
extern u8 av1_s7ac_str_00425808[];
extern u8 av1_s7ac_str_00425970[];
extern u8 av1_s7ac_str_00425a30[];
extern u8 av1_s7ac_str_00425a40[];
extern u8 av1_s7ac_str_00425a50[];
extern u8 av1_s7ac_str_00425a60[];
extern u8 av1_s7ac_str_00425a70[];
extern u8 av1_s7ac_str_00425a80[];
extern u8 av1_s7ac_g_004240d8[];
extern void *av1_s7ac_g_0042ad84;
extern s32 av1_s7ac_g_0042c820;
extern s32 av1_s7ac_g_0042c824;
extern u8 av1_s7ac_vt_00401380[];
extern u8 av1_s7ac_vt_004013a8[];
extern u8 av1_s7ac_vt_004013c8[];
extern u8 av1_s7ac_vt_00401470[];
extern u8 av1_s7ac_vt_004017d8[];
extern u8 av1_s7ac_vt_00402fe0[];
extern u8 av1_s7ac_vt_004030d0[];
extern u8 av1_s7ac_vt_004030f0[];
extern u8 av1_s7ac_vt_00404108[];
extern u8 av1_s7ac_vt_00408da8[];
extern void *av1_s7ac_g_004338cc;

extern void av1_s7ac_0011db60(void);
extern void *av1_s7ac_0018dfb0(void *a0, void *a1, void *a2, void *a3, s32 a4, f32 f0);
extern void av1_s7ac_001b28d0(void *a0, void *a1);
extern void av1_s7ac_001b28e0(void *a0, void *a1);
extern void av1_s7ac_001b3fc0(void *a0);
extern void av1_s7ac_001b50a0(void *a0);
extern void av1_s7ac_001b9458(void *a0, void *a1);
extern void av1_s7ac_001b97d0(void *a0);
extern void av1_s7ac_001ba828(u8 *a0, s32 a1);
extern void av1_s7ac_001be1d8(void *a0, void *a1, s32 a2, s32 a3);
extern void av1_s7ac_001c19a0(void *a0, s32 a1, s32 a2, s32 a3, s32 a4, s32 a5);
extern void av1_s7ac_001c21a8(void *a0, s32 a1);
extern s32 av1_s7ac_001c2978(void *a0);
extern void av1_s7ac_001c2a50(void *a0, s32 *a1, s32 *a2);
extern void av1_s7ac_001c2bf8(void *a0, s32 a1);
extern void av1_s7ac_001c4750(void *a0, s32 a1, s32 a2, s32 a3);
extern void av1_s7ac_001c57b0(void *a0, s32 a1);
extern void av1_s7ac_001c5ec0(void *a0);
extern void av1_s7ac_001c93f0(void *a0, s32 a1);
extern void av1_s7ac_001d30b8(void *a0);
extern void av1_s7ac_001e5b30(void *a0, s32 a1);
extern void av1_s7ac_001e5fb0(void *a0);
extern void av1_s7ac_001e62a8(void *a0);
extern void av1_s7ac_001eb498(void *a0);
extern void av1_s7ac_001f2098(void *a0);
extern void av1_s7ac_001f5b88(u8 *a0, u32 a1);
extern void av1_s7ac_00200138(void *a0, s32 a1);
extern void av1_s7ac_00207af8(void *a0, s32 a1);
extern void av1_s7ac_0020e380(void *a0, s32 a1);
extern void av1_s7ac_002174f0(void *a0, void *a1);
extern void av1_s7ac_0021d2b8(void *a0);
extern void av1_s7ac_0021fd58(s32 a0, s32 a1);
extern void *av1_s7ac_00226b30(void *a0, s32 a1);
extern void *av1_s7ac_00226b80(void *a0, s32 a1);
extern void av1_s7ac_002271f8(void *a0, f32 a1);
extern void av1_s7ac_002880b0(void *a0, void *a1, s32 a2, s32 a3);
extern void av1_s7ac_00288230(void *a0, Av1S7U128 a1, s32 a2);
extern void av1_s7ac_c_00288480_v(void *a0);
extern void av1_s7ac_002a2f48(void *a0, void *a1, s32 a2, s32 a3, s32 a4, s32 a5, s32 a6, s32 a7, f32 f0, f32 f1, f32 f2, f32 f3, s32 s8);
extern void av1_s7ac_002b7bf8(void *a0);
extern void av1_s7ac_002b7c70(void *a0, s32 a1);
extern void *av1_s7ac_002be098(void *a0, void *a1);
extern f32 av1_s7ac_c_002be0f8_pi(void *a0, s32 a1);
extern s32 av1_s7ac_c_002be150_pi(void *a0, s32 a1, u8 *a2);
extern void av1_s7ac_002be390(void *a0, s32 a1, void *a2, void *a3);
extern void av1_s7ac_002be3e0(void *a0, s32 a1, void *a2, f32 f0);
extern void av1_s7ac_002c03d0(void *a0);
extern void av1_s7ac_002c2fd8(void *a0, s32 a1);
extern void av1_s7ac_002c3028(void *a0, s32 a1, f32 a2, s32 a3);
extern void av1_s7ac_002c3688(void *a0, s32 a1);
extern void *av1_s7ac_002d2be0(void);
extern void *av1_s7ac_c_002d2fc8_ppi(void *a0, void *a1, s32 a2);
extern void av1_s7ac_002dcd88(void *a0, void *a1, u8 *a2);
extern u8 *av1_s7ac_002dcdb8(void *a0, u32 a1);
extern void av1_s7ac_002dd0b8(void *a0, u32 a1, s32 a2);
extern Av1S7U128 av1_s7ac_002dd198(void *a0, u32 a1);
extern Av1S7U128 av1_s7ac_002dd218(void *a0, u32 a1);
extern void av1_s7ac_002ee030(void *a0, void *a1);
extern void av1_s7ac_002fece0(void *a0);
extern void av1_s7ac_00343ab0(void *a0, s32 a1);
extern void av1_s7ac_c_00380e38_iu(void *a0, s32 a1, u32 a2);

#if defined(__GNUC__) && !defined(__clang__)
static __inline__ void av1_s7c_mat33_copy(f32 *dst, const f32 *src) {
    dst[0] = src[0];
    dst[1] = src[1];
    dst[2] = src[2];
    dst[3] = src[3];
    dst[4] = src[4];
    dst[5] = src[5];
    dst[6] = src[6];
    dst[7] = src[7];
    dst[8] = src[8];
}

static __inline__ u8 av1_s7c_inl_e2(u8 *p) {
    u32 v = *(u32 *)(p + 0x30);
    if (*(s32 *)(p + 0x318) == 2) {
        return (v + 1U) >= 2U;
    } else {
        return v >= 2U;
    }
}
#else
static inline void av1_s7c_mat33_copy(f32 *dst, const f32 *src) {
    s32 i;
    for (i = 0; i < 9; i++) {
        dst[i] = src[i];
    }
}

static inline u8 av1_s7c_inl_e2(u8 *p) {
    u32 v = (u32)AV1_S7_RD_S32(p, 0x30);
    if (AV1_S7_RD_S32(p, 0x318) == 2) {
        return (v + 1U) >= 2U;
    } else {
        return v >= 2U;
    }
}
#endif

/* 0x001b9470 (40 B) */
s32 av1_s7ac_001b9470(u8 *self) {
    u8 *p = AV1_S7_RD_U8P(self, 0x330);
    if (p != NULL) {
        return av1_s7ac_001c2978(p);
    }
    return 0;
}

/* 0x001be5d0 (48 B) */
b32 av1_s7ac_001be5d0(u8 *self) {
    u8 *p = av1_s7ac_002dcdb8(self, *(u8 *)(self + 0x42b3));
    if (p != NULL) {
        return *(u8 *)(p + 0xdc) != 0;
    }
    return 0;
}

/* 0x001b6440 (52 B) */
Av1S7U128 av1_s7ac_001b6440(u8 *self) {
#if defined(__mips__)
    return (*(u8 *)(self + 0x42b7) == 0xffU) ? *(Av1S7U128 *)(self + 0x40) : av1_s7ac_002dd218(self, *(u8 *)(self + 0x42b7));
#else
    u8 idx = *(u8 *)(self + 0x42b7);
    if (idx == 0xffU) {
        Av1S7U128 out;
        memcpy(&out, self + 0x40, sizeof(out));
        return out;
    }
    return av1_s7ac_002dd218(self, idx);
#endif
}

/* 0x001b6478 (52 B) */
Av1S7U128 av1_s7ac_001b6478(u8 *self) {
#if defined(__mips__)
    return (*(u8 *)(self + 0x42b9) == 0xffU) ? *(Av1S7U128 *)(self + 0x40) : av1_s7ac_002dd198(self, *(u8 *)(self + 0x42b9));
#else
    u8 idx = *(u8 *)(self + 0x42b9);
    if (idx == 0xffU) {
        Av1S7U128 out;
        memcpy(&out, self + 0x40, sizeof(out));
        return out;
    }
    return av1_s7ac_002dd198(self, idx);
#endif
}

/* 0x001b64b0 (52 B) */
Av1S7U128 av1_s7ac_001b64b0(u8 *self) {
#if defined(__mips__)
    return (*(u8 *)(self + 0x42ba) == 0xffU) ? *(Av1S7U128 *)(self + 0x40) : av1_s7ac_002dd198(self, *(u8 *)(self + 0x42ba));
#else
    u8 idx = *(u8 *)(self + 0x42ba);
    if (idx == 0xffU) {
        Av1S7U128 out;
        memcpy(&out, self + 0x40, sizeof(out));
        return out;
    }
    return av1_s7ac_002dd198(self, idx);
#endif
}

/* 0x001b9498 (52 B) */
void av1_s7ac_001b9498(u8 *self, s32 *a1, s32 *a2) {
    u8 *p = AV1_S7_RD_U8P(self, 0x330);
    if (p != NULL) {
        av1_s7ac_001c2a50(p, a1, a2);
    } else {
        *a1 = 0;
        *a2 = 0;
    }
}

/* 0x001be600 (56 B) */
void av1_s7ac_001be600(u8 *self, s32 idx) {
    u8 *arr = AV1_S7_RD_U8P(self, 0xa4) + idx * 4;
    u8 *entry = AV1_S7_RD_U8P(arr, 0xf0);
    AV1_S7_WR_S32(entry, 0x14, (av1_s7ac_001be5d0(self) != 0));
}

/* 0x001b9598 (64 B) */
void av1_s7ac_001b9598(u8 *self, Av1S7U128 q, f32 f) {
    Av1S7CamMsg1 msg;
    u8 *obj;
    const u8 *vt;
    AV1_S7_HOST_ZERO(msg);
    msg.q = q;
    msg.tag = 1;
    msg.val = f;
    obj = AV1_S7_RD_U8P(self, 0x418);
    vt = AV1_S7_RD_CPTR(obj, 4);
    AV1_S7_VCALL_V1P(vt, 0xc, obj + AV1_S7_RD_S16(vt, 8), &msg);
}

/* 0x001b95d8 (64 B) */
void av1_s7ac_001b95d8(u8 *self, Av1S7U128 q, f32 f) {
    Av1S7CamMsg1 msg;
    u8 *obj;
    const u8 *vt;
    AV1_S7_HOST_ZERO(msg);
    msg.q = q;
    msg.tag = 2;
    msg.val = f;
    obj = AV1_S7_RD_U8P(self, 0x418);
    vt = AV1_S7_RD_CPTR(obj, 4);
    AV1_S7_VCALL_V1P(vt, 0xc, obj + AV1_S7_RD_S16(vt, 8), &msg);
}

/* 0x001b9618 (64 B) */
void av1_s7ac_001b9618(u8 *self, Av1S7U128 q, f32 f) {
    Av1S7CamMsg1 msg;
    u8 *obj;
    const u8 *vt;
    AV1_S7_HOST_ZERO(msg);
    msg.q = q;
    msg.tag = 4;
    msg.val = f;
    obj = AV1_S7_RD_U8P(self, 0x418);
    vt = AV1_S7_RD_CPTR(obj, 4);
    AV1_S7_VCALL_V1P(vt, 0xc, obj + AV1_S7_RD_S16(vt, 8), &msg);
}

/* 0x001b9658 (64 B) */
void av1_s7ac_001b9658(u8 *self, u8 *a1) {
    void *p = NULL;
    u8 *obj;
    const u8 *vt;
    if (a1 != NULL) {
        p = AV1_S7_RD_PTR(a1, 0xb8);
    }
    obj = AV1_S7_RD_U8P(self, 0x41c);
    vt = AV1_S7_RD_CPTR(obj, 4);
    AV1_S7_VCALL_V1P(vt, 0xc, obj + AV1_S7_RD_S16(vt, 8), &p);
}

/* 0x001b9550 (68 B) */
void av1_s7ac_001b9550(u8 *self, Av1S7U128 *pq, f32 x, f32 y, f32 z) {
    Av1S7CamMsg2 msg;
    u8 *obj;
    const u8 *vt;
    AV1_S7_HOST_ZERO(msg);
    msg.x = x;
    msg.y = y;
    msg.z = z;
    msg.q = *pq;
    obj = AV1_S7_RD_U8P(self, 0x420);
    vt = AV1_S7_RD_CPTR(obj, 4);
    AV1_S7_VCALL_V1P(vt, 0xc, obj + AV1_S7_RD_S16(vt, 8), &msg);
}

/* 0x001b94f0 (96 B) */
void av1_s7ac_001b94f0(u8 *self) {
    s32 i;
    u8 *base;
    av1_s7ac_001c5ec0(self + 0x2a8);
    base = self + 0x42c;
    for (i = 9; i >= 0; i--) {
        u8 *obj = AV1_S7_RD_U8P(base, 0);
        const u8 *vt = AV1_S7_RD_CPTR(obj, 4);
        base += sizeof(u32);
        AV1_S7_VCALL_V0(vt, 0x14, obj + AV1_S7_RD_S16(vt, 0x10));
    }
}

/* 0x001be388 (96 B) */
void av1_s7ac_001be388(u8 *self, s32 a1) {
    av1_s7ac_002dd0b8(self, *(u8 *)(self + 0x42b3), a1);
    if (AV1_S7_RD_S32(AV1_S7_RD_U8P(self, 0x3e48), 0x320) == 0 && *(u8 *)(self + 0x42b3) != 0xffU) {
        av1_s7ac_002c03d0(av1_s7ac_002dcdb8(self, *(u8 *)(self + 0x42b3)));
    }
}

/* 0x001b50a8 (112 B) */
void av1_s7ac_001b50a8(u8 *self, u8 *a1, s32 a2) {
    if (a2 != 0) {
#if defined(__mips__)
        *(Av1S7U128 *)a1 = *(Av1S7U128 *)(self + 0x100);
        *(f32 *)(a1 + 0x10) = *(f32 *)(self + 0x110);
#else
        memcpy(a1, self + 0x100, 20);
#endif
    } else {
        const u8 *vt = AV1_S7_RD_CPTR(self, 4);
        AV1_S7_VCALL_V0(vt, 0x34, self + AV1_S7_RD_S16(vt, 0x30));
#if defined(__mips__)
        *(Av1S7U128 *)(self + 0x100) = *(Av1S7U128 *)a1;
        *(f32 *)(self + 0x110) = *(f32 *)(a1 + 0x10);
#else
        memcpy(self + 0x100, a1, 20);
#endif
    }
    av1_s7ac_001b50a0(self);
}

/* 0x001bedb0 (112 B) */
void av1_s7ac_001bedb0(u8 *self, s32 a1) {
    u8 flag = 1U;
    s32 x = av1_s7ac_c_002be150_pi(AV1_S7_RD_PTR(self, 0xa4), a1, &flag);
    f32 y = av1_s7ac_c_002be0f8_pi(AV1_S7_RD_PTR(self, 0xa4), a1);
    av1_s7ac_002c3028(self + 0x4338, x, y, 1);
    flag = 0U;
}

/* 0x001b0ad8 (120 B) */
s32 av1_s7ac_001b0ad8(u8 *self, void *a1) {
    void *old = AV1_S7_RD_PTR(self, 0x44);
    void *p = av1_s7ac_c_002d2fc8_ppi(av1_s7ac_002d2be0(), a1, -1);
    AV1_S7_WR_PTR32(self, 0x44, p);
    if (p != NULL) {
        AV1_S7_WR_S32(self, 0x18, 0);
        return 1;
    }
    AV1_S7_WR_PTR32(self, 0x44, old);
    av1_s7ac_002174f0(av1_s7ac_str_003fb770, a1);
    return 0;
}

/* 0x001b3e88 (120 B) */
void av1_s7ac_001b3e88(u8 *self) {
    av1_s7ac_001be1d8(AV1_S7_RD_PTR(self, 0), av1_s7ac_str_003fb8a0, 1, 0);
    av1_s7ac_001be1d8(AV1_S7_RD_PTR(self, 0), av1_s7ac_str_00425808, 1, 0);
    av1_s7ac_001b9458(AV1_S7_RD_PTR(self, 0), self + 8);
    av1_s7ac_001c19a0(AV1_S7_RD_PTR(self, 0), 0x200, 1, 0, 0, 1);
}

/* 0x001b3d98 (128 B) */
void *av1_s7ac_001b3d98(u8 *self) {
    u8 *sub;
    Av1S7CamS8 tmp;
    AV1_S7_HOST_ZERO(tmp);
    av1_s7ac_001f2098(self);
    sub = self + 0xc0;
    AV1_S7_WR_PTR32(self, 4, av1_s7ac_vt_00402fe0);
    AV1_S7_WR_PTR32(sub, 4, av1_s7ac_vt_004030f0);
    *sub = 0U;
    AV1_S7_WR_PTR32(sub, 4, av1_s7ac_vt_004030d0);
    av1_s7ac_c_00380e38_iu(&tmp, 0, 8U);
    AV1_S7_WR_PTR32(sub, 8, NULL);
#if defined(__mips__)
    *(Av1S7CamS8 *)(sub + 0xc) = tmp;
#else
    memcpy(sub + 0xc, &tmp, sizeof(tmp));
#endif
    return self;
}

/* 0x001bf388 (148 B) */
void av1_s7ac_001bf388(u8 *self, s32 a1) {
    if (av1_s7c_inl_e2(AV1_S7_RD_U8P(self, 0x3e48))) {
        if (a1 != 0) {
            av1_s7ac_002b7bf8(AV1_S7_RD_PTR32(self, 0x41c0));
        } else {
            av1_s7ac_002b7c70(AV1_S7_RD_PTR32(self, 0x41c0), 0);
        }
    } else {
        if (a1 != 0) {
            av1_s7ac_002b7bf8(AV1_S7_RD_PTR32(self, 0x41c4));
        } else {
            av1_s7ac_002b7c70(AV1_S7_RD_PTR32(self, 0x41c4), 0);
        }
    }
}

/* 0x001bb878 (172 B) */
void av1_s7ac_001bb878(u8 *self) {
    u8 *obj;
    const u8 *vt;
    av1_s7ac_001b97d0(self);
    AV1_S7_WR_F32(self, 0x388, AV1_S7_RD_F32(self, 0x384));
#if defined(__mips__)
    *(Av1S7U128 *)(self + 0x390) = *(Av1S7U128 *)(self + 0x40);
    av1_s7c_mat33_copy((f32 *)(self + 0x3a0), (const f32 *)(self + 0x50));
    *(Av1S7U128 *)(self + 0x3d0) = *(Av1S7U128 *)(self + 0x80);
    *(Av1S7U128 *)(self + 0x3e0) = *(Av1S7U128 *)(self + 0x90);
#else
    memcpy(self + 0x390, self + 0x40, 16);
    av1_s7c_mat33_copy((f32 *)(self + 0x3a0), (const f32 *)(self + 0x50));
    memcpy(self + 0x3d0, self + 0x80, 16);
    memcpy(self + 0x3e0, self + 0x90, 16);
#endif
    obj = AV1_S7_RD_U8P(self, 0x428);
    vt = AV1_S7_RD_CPTR(obj, 4);
    AV1_S7_VCALL_V0(vt, 0x4c, obj + AV1_S7_RD_S16(vt, 0x48));
}

/* 0x001b3750 (272 B) */
void av1_s7ac_001b3750(u8 *self) {
    u8 *p = AV1_S7_RD_U8P(AV1_S7_RD_U8P(self, 0x10), 0x3e3c);
    av1_s7ac_002271f8(p, 1.0f);
    *(u8 *)(p + 0x88) = 1U;
    if (av1_s7ac_00226b30(p + 0x74, AV1_S7_RD_S32(self, 0x18)) != NULL) {
        AV1_S7_WR_S32(p, 0x90, 0);
        if (*(u8 *)(p + 0x88) != 0U) {
            AV1_S7_WR_F32(p, 0x90, AV1_S7_RD_F32(p, 0x8c));
#if defined(__mips__)
            *(Av1S7U128 *)(p + 0xa0) = *(Av1S7U128 *)(p + 0x40);
#else
            memcpy(p + 0xa0, p + 0x40, 16);
#endif
            av1_s7c_mat33_copy((f32 *)(p + 0xb0), (const f32 *)(p + 0x50));
        }
    }
    if (AV1_S7_RD_S32(self, 0x18) == 10 && AV1_S7_RD_S32(self, 0x14) != 7) {
        u8 *q = (u8 *)av1_s7ac_00226b80(p + 0x74, 10);
#if defined(__mips__)
        *(Av1S7U128 *)(q + 0x40) = *(Av1S7U128 *)(self + 0x30);
        *(Av1S7U128 *)(q + 0x50) = *(Av1S7U128 *)(self + 0x20);
        *(Av1S7U128 *)(q + 0xb0) = *(Av1S7U128 *)(self + 0x20);
        *(Av1S7U128 *)(q + 0xa0) = *(Av1S7U128 *)(self + 0x20);
#else
        memcpy(q + 0x40, self + 0x30, 16);
        memcpy(q + 0x50, self + 0x20, 16);
        memcpy(q + 0xb0, self + 0x20, 16);
        memcpy(q + 0xa0, self + 0x20, 16);
#endif
    }
}

/* 0x001b9698 (308 B) */
void av1_s7ac_001b9698(u8 *self, Av1S7U128 a1) {
    u8 *obj = AV1_S7_RD_U8P(self, 0x428);
    const u8 *vt = AV1_S7_RD_CPTR(obj, 4);
    if (AV1_S7_VCALL_I0(vt, 0xbc, obj + AV1_S7_RD_S16(vt, 0xb8)) != 0) {
        u8 *p;
        u8 *sub = AV1_S7_RD_U8P(AV1_S7_RD_U8P32(self, 0x3e3c), 0x84);
        s32 x = 0;
        if (sub != NULL) {
            const u8 *svt = AV1_S7_RD_CPTR(sub, 0xc);
            x = AV1_S7_VCALL_I0(svt, 0x2c, sub + AV1_S7_RD_S16(svt, 0x28));
        }
        AV1_S7_WR_S32(self, 0x3e44, x);
        AV1_S7_WR_PTR32(self, 0x3e40, AV1_S7_RD_PTR(self, 0x428));
        av1_s7ac_002271f8(AV1_S7_RD_PTR32(self, 0x3e3c), 1.0f);
        p = AV1_S7_RD_U8P32(self, 0x3e3c);
        if (av1_s7ac_00226b30(p + 0x74, 6) != NULL) {
            AV1_S7_WR_S32(p, 0x90, 0);
            if (*(u8 *)(p + 0x88) != 0U) {
                AV1_S7_WR_F32(p, 0x90, AV1_S7_RD_F32(p, 0x8c));
#if defined(__mips__)
                *(Av1S7U128 *)(p + 0xa0) = *(Av1S7U128 *)(p + 0x40);
#else
                memcpy(p + 0xa0, p + 0x40, 16);
#endif
                av1_s7c_mat33_copy((f32 *)(p + 0xb0), (const f32 *)(p + 0x50));
            }
        }
        {
            void *cam = AV1_S7_RD_PTR(AV1_S7_RD_U8P(self, 0x3e3c), 0x84);
            av1_s7ac_001b28e0(cam, self);
            av1_s7ac_001b28d0(cam, &a1);
        }
    }
}

/* 0x001b5570 (484 B) */
void av1_s7ac_001b5570(u8 *self, void *a1) {
    u8 *obj;
    const u8 *vt;
    u8 *sub;
    AV1_S7_WR_PTR32(self, 0x1f0, av1_s7ac_vt_004013c8);
    AV1_S7_WR_PTR32(self, 0x218, av1_s7ac_vt_004013a8);
    AV1_S7_WR_PTR32(self, 0x230, av1_s7ac_vt_00401380);
    AV1_S7_WR_PTR32(self, 0x30, av1_s7ac_vt_00401470);
    av1_s7ac_001ba828(self, 0);
    av1_s7ac_0011db60();
    AV1_S7_WR_S32(self, 0x4328, 0);
    obj = AV1_S7_RD_U8P(self, 0x428);
    vt = AV1_S7_RD_CPTR(obj, 4);
    AV1_S7_VCALL_V0(vt, 0x3c, obj + AV1_S7_RD_S16(vt, 0x38));
    if (AV1_S7_RD_PTR(self, 0x330) != NULL) {
        if (*(u8 *)(AV1_S7_RD_U8P(self, 0x330) + 10) != 0U) {
            av1_s7ac_0021d2b8(AV1_S7_RD_PTR(self, 0x330));
        }
    }
    av1_s7ac_0021fd58(0x1b000000, -(s32)0x01000000);
    if (AV1_S7_RD_PTR(self, 0x4310) != NULL) {
        av1_s7ac_0021d2b8(AV1_S7_RD_PTR(self, 0x4310));
    }
    AV1_S7_WR_S32(AV1_S7_RD_U8P(self, 0x3e48), 0x380, 0);
    if (AV1_S7_RD_PTR(AV1_S7_RD_U8P(self, 0xa4), 0xc) == av1_s7ac_g_004338cc) {
        AV1_S7_WR_PTR32(AV1_S7_RD_U8P(self, 0xa4), 0xc, NULL);
    }
    if (AV1_S7_RD_PTR(self, 0x432c) != NULL) {
        av1_s7ac_c_00288480_v(self + 0x432c);
    }
    if (AV1_S7_RD_PTR(self, 0x260) != NULL) {
        av1_s7ac_c_00288480_v(self + 0x260);
    }
    av1_s7ac_00343ab0(self + 0x4500, 2);
    av1_s7ac_002c2fd8(self + 0x4338, 2);
    if (AV1_S7_RD_PTR(self, 0x4314) != NULL) {
        av1_s7ac_0021d2b8(AV1_S7_RD_PTR(self, 0x4314));
    }
    av1_s7ac_001c2bf8(self + 0x40d0, 2);
    av1_s7ac_0020e380(self + 0x3e50, 2);
    av1_s7ac_00200138(self + 0x3250, 2);
    av1_s7ac_001e5b30(self + 0x1cc0, 2);
    av1_s7ac_00207af8(self + 0x1b80, 2);
    av1_s7ac_001f5b88(self + 0x1950, 2U);
    sub = self + 0x460;
    AV1_S7_WR_PTR32(sub, 4, av1_s7ac_vt_004017d8);
    av1_s7ac_001d30b8(sub);
    av1_s7ac_001c93f0(self + 0x470, 2);
    av1_s7ac_001c57b0(self + 0x2a8, 2);
    AV1_S7_WR_PTR32(self, 0x230, av1_s7ac_vt_00404108);
    av1_s7ac_002c3688(self + 0x200, 0);
    AV1_S7_WR_PTR32(self, 0x1f0, av1_s7ac_vt_00408da8);
    av1_s7ac_002ee030(self, a1);
}

#if defined(__GNUC__) && !defined(__clang__)
static __inline__ u8 av1_s7c_inl_chk(u8 *self) {
    u8 *p = AV1_S7_RD_U8P(self, 0x1fd4);
    if (p == self + 0x1fe0) {
        return *(u8 *)(p + 0x1b0);
    }
    return 0U;
}
#else
static inline u8 av1_s7c_inl_chk(u8 *self) {
    u8 *p = AV1_S7_RD_U8P(self, 0x1fd4);
    if (p == self + 0x1fe0) {
        return *(u8 *)(p + 0x1b0);
    }
    return 0U;
}
#endif

/* 0x001b4120 (128 B) */
void av1_s7ac_001b4120(u8 *self) {
    if (*(u8 *)(AV1_S7_RD_U8P(self, 0x9c) + 0xfec) != 0U) {
        u8 flag;
        u8 *obj = AV1_S7_RD_U8P(AV1_S7_RD_U8P(self, 0), 0x414);
        const u8 *vt = AV1_S7_RD_CPTR(obj, 4);
        AV1_S7_HOST_ZERO(flag);
        AV1_S7_VCALL_V1P(vt, 0x14, obj + AV1_S7_RD_S16(vt, 0x10), &flag);
        if (flag != 0U) {
            av1_s7ac_001e5fb0(AV1_S7_RD_PTR(self, 0x9c));
        } else {
            av1_s7ac_001b3fc0(self);
            av1_s7ac_001e62a8(AV1_S7_RD_PTR(self, 0x9c));
        }
    }
    av1_s7ac_001eb498(AV1_S7_RD_PTR(self, 0x9c));
}

/* 0x001bf420 (128 B) */
void av1_s7ac_001bf420(u8 *self) {
    if (*(u8 *)(self + 0x445c) != 0U) {
        av1_s7ac_002880b0(av1_s7ac_str_003fbfb0, self + 0x40, 0, 0);
    } else if (av1_s7c_inl_chk(self) != 0U) {
        av1_s7ac_002880b0(av1_s7ac_str_00425a70, self + 0x40, 0, 0);
    } else {
        av1_s7ac_002880b0(av1_s7ac_str_00425a80, self + 0x40, 0, 0);
    }
}
