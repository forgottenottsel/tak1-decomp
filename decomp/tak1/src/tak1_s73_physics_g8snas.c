#include "ps2_types.h"

/* Tak 1 (SLUS-20519) Sprint 7.3 Engine & Physics (-O2 -G8 -fno-common -snas). */

#if defined(__mips__)
#define AV1_RD_PTR32(b, o)      (*(u8 *const *)((const u8 *)(b) + (o)))
#define AV1_RD_U32(b, o)        (*(const u32 *)((const u8 *)(b) + (o)))
#define AV1_RD_S32(b, o)        (*(const s32 *)((const u8 *)(b) + (o)))
#define AV1_RD_F32(b, o)        (*(const f32 *)((const u8 *)(b) + (o)))
#define AV1_RD_U8(b, o)         (*(const u8 *)((const u8 *)(b) + (o)))
#define AV1_RD_U16(b, o)        (*(const u16 *)((const u8 *)(b) + (o)))
#define AV1_WR_U16(b, o, v)     (*(u16 *)((u8 *)(b) + (o)) = (v))
#define AV1_WR_U32(b, o, v)     (*(u32 *)((u8 *)(b) + (o)) = (v))
#define AV1_WR_U64(b, o, v)     (*(u64 *)((u8 *)(b) + (o)) = (v))
#define AV1_WR_F32(b, o, v)     (*(f32 *)((u8 *)(b) + (o)) = (v))
#define AV1_WR_PTR32(b, o, v)   (*(const void **)((u8 *)(b) + (o)) = (v))
#define AV1_OFF(b, o)           ((u8 *)(b) + (o))
typedef struct {
    u8 pad[0x74];
    u16 f74;
    u8 pad2[0xa];
} Av1S73PhG8sSlot80;
#else
#include <stdint.h>
#include <string.h>
#if defined(__GNUC__) || defined(__clang__)
#define AV1_S73PH_G8S_UNUSED __attribute__((unused))
#else
#define AV1_S73PH_G8S_UNUSED
#endif
extern void av1_s73ph_ptr32_write(void *base, s32 off, const void *val);
extern void *av1_s73ph_ptr32_read(const void *base, s32 off);
static inline AV1_S73PH_G8S_UNUSED u8 *av1_s73ph_g8s_off(void *b, s32 o) {
    return (b != NULL) ? ((u8 *)b + (s64)o) : NULL;
}
static inline AV1_S73PH_G8S_UNUSED u8 av1_s73ph_g8s_rd_u8(const void *b, s32 o) {
    u8 v = 0U;
    if (b == NULL) { return 0U; }
    memcpy(&v, (const u8 *)b + (s64)o, sizeof(v));
    return v;
}
static inline AV1_S73PH_G8S_UNUSED s32 av1_s73ph_g8s_rd_s32(const void *b, s32 o) {
    s32 v = 0;
    if (b == NULL) { return 0; }
    memcpy(&v, (const u8 *)b + (s64)o, sizeof(v));
    return v;
}
static inline AV1_S73PH_G8S_UNUSED u32 av1_s73ph_g8s_rd_u32(const void *b, s32 o) {
    u32 v = 0U;
    if (b == NULL) { return 0U; }
    memcpy(&v, (const u8 *)b + (s64)o, sizeof(v));
    return v;
}
static inline AV1_S73PH_G8S_UNUSED f32 av1_s73ph_g8s_rd_f32(const void *b, s32 o) {
    f32 v = 0.0f;
    if (b == NULL) { return 0.0f; }
    memcpy(&v, (const u8 *)b + (s64)o, sizeof(v));
    return v;
}
static inline AV1_S73PH_G8S_UNUSED u16 av1_s73ph_g8s_rd_u16(const void *b, s32 o) {
    u16 v = 0U;
    if (b == NULL) { return 0U; }
    memcpy(&v, (const u8 *)b + (s64)o, sizeof(v));
    return v;
}
static inline AV1_S73PH_G8S_UNUSED void av1_s73ph_g8s_wr_u16(void *b, s32 o, u16 v) {
    if (b == NULL) { return; }
    memcpy((u8 *)b + (s64)o, &v, sizeof(v));
}
static inline AV1_S73PH_G8S_UNUSED void av1_s73ph_g8s_wr_u64(void *b, s32 o, u64 v) {
    if (b == NULL) { return; }
    memcpy((u8 *)b + (s64)o, &v, sizeof(v));
}
static inline AV1_S73PH_G8S_UNUSED void av1_s73ph_g8s_wr_u32(void *b, s32 o, u32 v) {
    if (b == NULL) { return; }
    memcpy((u8 *)b + (s64)o, &v, sizeof(v));
}
static inline AV1_S73PH_G8S_UNUSED void av1_s73ph_g8s_wr_f32(void *b, s32 o, f32 v) {
    if (b == NULL) { return; }
    memcpy((u8 *)b + (s64)o, &v, sizeof(v));
}
#define AV1_OFF(b, o)           av1_s73ph_g8s_off((b), (o))
#define AV1_RD_PTR32(b, o)      ((u8 *)av1_s73ph_ptr32_read((b), (o)))
#define AV1_RD_U8(b, o)         av1_s73ph_g8s_rd_u8((b), (o))
#define AV1_RD_U16(b, o)        av1_s73ph_g8s_rd_u16((b), (o))
#define AV1_RD_S32(b, o)        av1_s73ph_g8s_rd_s32((b), (o))
#define AV1_RD_U32(b, o)        av1_s73ph_g8s_rd_u32((b), (o))
#define AV1_RD_F32(b, o)        av1_s73ph_g8s_rd_f32((b), (o))
#define AV1_WR_U16(b, o, v)     av1_s73ph_g8s_wr_u16((b), (o), (v))
#define AV1_WR_U32(b, o, v)     av1_s73ph_g8s_wr_u32((b), (o), (v))
#define AV1_WR_U64(b, o, v)     av1_s73ph_g8s_wr_u64((b), (o), (v))
#define AV1_WR_F32(b, o, v)     av1_s73ph_g8s_wr_f32((b), (o), (v))
#define AV1_WR_PTR32(b, o, v)   av1_s73ph_ptr32_write((b), (o), (v))
#endif

extern u32   av1_s73ph_gp_00428064;
extern u32   av1_s73ph_gp_00428668;
extern u32   av1_s73ph_gp_00428a6c;
extern u32   av1_s73ph_gp_00428a70;
extern u32   av1_s73ph_gp_00428a74;
extern u32   av1_s73ph_gp_00428a78;
extern u32   av1_s73ph_gp_00428a7c;
extern s32   av1_s73ph_gp_00428a80;
extern u32   av1_s73ph_gp_00428a84;
extern u32   av1_s73ph_gp_00428a88;
extern f32   av1_s73ph_gp_00428aa8;
extern f32   av1_s73ph_g_00428aac[3];
extern s32   av1_s73ph_gp_00428abc;
extern s32   av1_s73ph_gp_0042cb8c;
extern void *av1_s73ph_g_0042cc08[4];
extern u32   av1_s73ph_gp_0042cc40;
extern u32   av1_s73ph_gp_0042cc48[32];
extern s32   av1_s73ph_gp_0042cc54;
extern u32   av1_s73ph_gp_0042cca8;
extern void *av1_s73ph_g_0042ccb0;
extern s32   av1_s73ph_g_0042ccb4;
extern s32   av1_s73ph_g_0042ccb8;
extern u32   av1_s73ph_g_0042ccc8;
extern f32   av1_s73ph_gp_0042d2a0;
extern f32   av1_s73ph_gp_0042d2a4;
extern f32   av1_s73ph_gp_0042d2a8;
extern f32   av1_s73ph_gp_0042d2ac;
extern f32   av1_s73ph_gp_0042d2b0;
extern f32   av1_s73ph_gp_0042d2b4;
extern f32   av1_s73ph_gp_0042d2b8;
extern u8    av1_s73ph_g_00436930[1536];
extern u8    av1_s73ph_g_0044f870[64];
extern const u8 av1_s73ph_ro_00223130[];
extern const u8 av1_s73ph_ro_00408e68[];
extern const u8 av1_s73ph_ro_0040f010[];
extern const u8 av1_s73ph_ro_0040f028[];
extern const u8 av1_s73ph_ro_0040f040[];

extern void  av1_s73ph_c_0021d2b8_vp(void *);
extern void  av1_s73ph_c_0021d348_vp(void *);
extern s32   av1_s73ph_c_002235a0_ip(const void *);
extern void  av1_s73ph_c_00223680_v0(void);
extern void  av1_s73ph_c_002507c0_vf3(f32, f32, f32);
extern void  av1_s73ph_c_00272998_vp(void *);
extern void  av1_s73ph_c_0027fda0_vpp(void *, void *);

/* 0x00249a70 (196B) */
void av1_s73ph_00249a70(void *self, u32 flags) {
    AV1_WR_PTR32(self, 0x10, av1_s73ph_ro_0040f040);
    if (AV1_RD_U8(self, 0x90) != 0U) {
        u8 *parent = AV1_RD_PTR32(self, 0x30);
        void *next = AV1_RD_PTR32(self, 0x94);
        if (AV1_RD_U8(parent, 0x44) != 0U) {
            f32 val = AV1_RD_F32(self, 0x98);
            if (self == AV1_RD_PTR32(parent, 0x40)) {
                u32 mask = AV1_RD_U32(parent, 0x30) & av1_s73ph_gp_00428668;
                AV1_WR_PTR32(parent, 0x40, next);
                switch (mask) {
                    case 0x20U: AV1_WR_F32(parent, 0x34, val); break;
                    case 0x10U: AV1_WR_F32(parent, 0x38, val); break;
                    case 0x30U: AV1_WR_F32(parent, 0x3c, val); break;
                    default: break;
                }
            }
        }
    }
    AV1_WR_PTR32(self, 0x10, av1_s73ph_ro_00408e68);
    if ((flags & 1U) != 0U) {
        av1_s73ph_c_0021d2b8_vp(self);
    }
}

/* 0x00249b38 (196B) */
void av1_s73ph_00249b38(void *self, u32 flags) {
    AV1_WR_PTR32(self, 0x10, av1_s73ph_ro_0040f028);
    if (AV1_RD_U8(self, 0x70) != 0U) {
        u8 *parent = AV1_RD_PTR32(self, 0x30);
        void *next = AV1_RD_PTR32(self, 0x74);
        if (AV1_RD_U8(parent, 0x44) != 0U) {
            f32 val = AV1_RD_F32(self, 0x78);
            if (self == AV1_RD_PTR32(parent, 0x40)) {
                u32 mask = AV1_RD_U32(parent, 0x30) & av1_s73ph_gp_00428668;
                AV1_WR_PTR32(parent, 0x40, next);
                switch (mask) {
                    case 0x20U: AV1_WR_F32(parent, 0x34, val); break;
                    case 0x10U: AV1_WR_F32(parent, 0x38, val); break;
                    case 0x30U: AV1_WR_F32(parent, 0x3c, val); break;
                    default: break;
                }
            }
        }
    }
    AV1_WR_PTR32(self, 0x10, av1_s73ph_ro_00408e68);
    if ((flags & 1U) != 0U) {
        av1_s73ph_c_0021d2b8_vp(self);
    }
}

/* 0x00249c00 (196B) */
void av1_s73ph_00249c00(void *self, u32 flags) {
    AV1_WR_PTR32(self, 0x10, av1_s73ph_ro_0040f010);
    if (AV1_RD_U8(self, 0x90) != 0U) {
        u8 *parent = AV1_RD_PTR32(self, 0x30);
        void *next = AV1_RD_PTR32(self, 0x94);
        if (AV1_RD_U8(parent, 0x44) != 0U) {
            f32 val = AV1_RD_F32(self, 0x98);
            if (self == AV1_RD_PTR32(parent, 0x40)) {
                u32 mask = AV1_RD_U32(parent, 0x30) & av1_s73ph_gp_00428668;
                AV1_WR_PTR32(parent, 0x40, next);
                switch (mask) {
                    case 0x20U: AV1_WR_F32(parent, 0x34, val); break;
                    case 0x10U: AV1_WR_F32(parent, 0x38, val); break;
                    case 0x30U: AV1_WR_F32(parent, 0x3c, val); break;
                    default: break;
                }
            }
        }
    }
    AV1_WR_PTR32(self, 0x10, av1_s73ph_ro_00408e68);
    if ((flags & 1U) != 0U) {
        av1_s73ph_c_0021d2b8_vp(self);
    }
}

/* 0x002509a8 (44B) */
void av1_s73ph_002509a8(f32 a, f32 b, f32 c, f32 d) {
    av1_s73ph_gp_00428a78 = 1U;
    av1_s73ph_gp_00428aa8 = a;
    av1_s73ph_g_00428aac[0] = b;
    av1_s73ph_g_00428aac[1] = c;
    av1_s73ph_g_00428aac[2] = d;
}

/* 0x00255b08 (48B) */
void av1_s73ph_00255b08(void) {
    s32 n = av1_s73ph_gp_0042cc54;
    av1_s73ph_gp_0042cc48[n] = av1_s73ph_gp_0042cc40;
    av1_s73ph_gp_0042cc54 = n + 1;
}

/* 0x00255b38 (48B) */
void av1_s73ph_00255b38(void) {
    s32 n = av1_s73ph_gp_0042cc54 - 1;
    av1_s73ph_gp_0042cc54 = n;
    av1_s73ph_gp_0042cc40 = av1_s73ph_gp_0042cc48[n];
}

/* 0x00272930 (100B) */
s32 av1_s73ph_00272930(f32 unused, f32 a, f32 b, f32 c) {
    f32 inv = 1.0f / (c - b);
    (void)unused;
    av1_s73ph_gp_0042d2ac = a;
    av1_s73ph_gp_0042d2a4 = b;
    av1_s73ph_gp_0042d2a0 = c;
    av1_s73ph_gp_0042d2a8 = inv;
    av1_s73ph_c_00272998_vp(av1_s73ph_g_0044f870);
    return 1;
}

/* 0x00272c80 (44B) */
void av1_s73ph_00272c80(f32 a, f32 b, f32 c) {
    av1_s73ph_gp_0042d2b0 = c;
    av1_s73ph_gp_0042d2b4 = b * b;
    av1_s73ph_gp_0042d2b8 = a * 0.06666667f;
}

/* 0x0027fd70 (32B) */
void av1_s73ph_0027fd70(void *a0, void *a1, u32 val) {
    av1_s73ph_gp_0042cca8 = val;
    av1_s73ph_c_0027fda0_vpp(a0, a1);
}

/* 0x002231d8 (76B) */
void av1_s73ph_002231d8(void) {
    if (av1_s73ph_gp_00428064 == 0U) {
        s32 inc = av1_s73ph_c_002235a0_ip(av1_s73ph_ro_00223130);
        av1_s73ph_gp_0042cb8c += inc;
        av1_s73ph_c_00223680_v0();
        av1_s73ph_c_00223680_v0();
        av1_s73ph_c_00223680_v0();
    }
}

/* 0x002506f0 (208B) */
void av1_s73ph_002506f0(void) {
    void *p0;
    if (av1_s73ph_gp_00428a80 == 2) {
        void *p = av1_s73ph_g_0042cc08[0];
        av1_s73ph_c_002507c0_vf3(AV1_RD_F32(p, 0), AV1_RD_F32(p, 4), AV1_RD_F32(p, 8));
    }
    p0 = av1_s73ph_g_0042cc08[0];
    av1_s73ph_gp_00428a6c = 0U;
    av1_s73ph_gp_00428a70 = 0U;
    av1_s73ph_gp_00428a74 = 0U;
    av1_s73ph_gp_00428a78 = 0U;
    av1_s73ph_gp_00428a7c = 0U;
    if (p0 != NULL) {
        av1_s73ph_c_0021d348_vp(p0);
    }
    if (av1_s73ph_g_0042cc08[1] != NULL) {
        av1_s73ph_c_0021d348_vp(av1_s73ph_g_0042cc08[1]);
    }
    if (av1_s73ph_g_0042cc08[3] != NULL) {
        av1_s73ph_c_0021d348_vp(av1_s73ph_g_0042cc08[3]);
    }
    if (av1_s73ph_g_0042cc08[2] != NULL) {
        av1_s73ph_c_0021d348_vp(av1_s73ph_g_0042cc08[2]);
    }
    av1_s73ph_g_0042cc08[0] = NULL;
    av1_s73ph_g_0042cc08[1] = NULL;
    av1_s73ph_g_0042cc08[3] = NULL;
    av1_s73ph_g_0042cc08[2] = NULL;
    av1_s73ph_gp_00428a84 = 0U;
    av1_s73ph_gp_00428a88 = 0U;
}
