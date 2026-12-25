#include "ps2_types.h"
#include "ps2_vu0_mmi.h"
#if !defined(__mips__)
#include <stdint.h>
#include <string.h>
#endif

/* Tak 1 (SLUS-20519) Sprint 7.1 Audio / SoundDriver (-G8 -fno-common, ee-gcc 2.95.3-136). */

#if defined(__mips__)
typedef u32 av1_s7as_uptr;
#define AV1_S7AS_WR_PTR32(base, off, ptr) (*(const void **)((u8 *)(base) + (off)) = (ptr))
#define AV1_S7AS_RD_PTR(base, off) (*(u8 **)((u8 *)(base) + (off)))
#define AV1_S7AS_SCRATCH32_G8(off) (*(u32 *)(0x70000000U + (off)))
#else
typedef uintptr_t av1_s7as_uptr;
extern volatile u32 av1_s7as_scratch_dummy[16];
#define AV1_S7AS_SCRATCH32_G8(off) (av1_s7as_scratch_dummy[(off) / 4U])
extern void av1_s7as_ptr32_write(void *base, s32 off, const void *p);
extern void *av1_s7as_ptr32_read(const void *base, s32 off);
#define AV1_S7AS_WR_PTR32(base, off, ptr) av1_s7as_ptr32_write((base), (off), (ptr))
#define AV1_S7AS_RD_PTR(base, off) ((u8 *)av1_s7as_ptr32_read((base), (off)))
#endif

typedef struct Av1S7AsPair64 {
    u32 a;
    u32 b;
} Av1S7AsPair64;

typedef struct Av1S7AsG8Strm {
    u8 pad0[0x40];
    s32 inner; /* u8 * */
} Av1S7AsG8Strm;

typedef struct Av1S7AsG8Pair64 {
    s32 a;
    s32 b;
} Av1S7AsG8Pair64;

typedef struct Av1S7AsG8CmdPair {
    u32 fn;
    u32 arg;
} Av1S7AsG8CmdPair;

/* --- External symbols --- */
extern f32 av1_s7as_gp_0042bb2c;
extern f32 av1_s7as_gp_0042bb34;
extern u32 av1_s7as_gp_0042b9c4;
extern u32 av1_s7as_gp_0042b9b4;
extern u32 av1_s7as_gp_0042b9b8;
extern u32 av1_s7as_gp_0042b9bc;
extern u8 **av1_s7as_gp_0042bb54;
extern const char av1_s7as_0042b9d0[16];
extern u32 av1_s7as_gp_0042c2c8;
extern u8 *av1_s7as_gp_0042c2bc;
extern u32 av1_s7as_gp_004289fc;
extern u8 av1_s7as_00458900[0x800];
extern Av1S7AsG8Pair64 av1_s7as_00440c20[2];
extern const u8 av1_s7as_ro_0041e178[16];
extern const u8 av1_s7as_ro_0041e1a8[16];
extern const u8 av1_s7as_0042c2f0[16];
extern const u8 av1_s7as_0042c2f8[16];
extern u32 av1_s7as_003e9a10[16];
extern u32 av1_s7as_003e9c38[4];
extern u32 av1_s7as_003e9b18[4];
extern const char av1_s7as_0042d8f8[16];
extern u32 av1_s7as_gp_0042b988;
extern u8 av1_s7as_gp_0042c1f4;
extern const u8 av1_s7as_ro_0041e1c0[16];
extern const u8 av1_s7as_ro_0041e1d8[16];

extern void av1_s7as_00355f58_ext(void *self, u32 flag, s32 val);
extern void av1_s7as_00356130_ext(s32 *out0, s32 *out1, f32 v0, f32 v1);
extern s32 av1_s7as_003589d8_ext(u32 a0, u32 a1, s32 a2, s32 a3, s32 t0);
extern void *av1_s7as_003556e8_ext(void *node);
extern s32 av1_s7as_003535e0_ext(void *node);
extern void av1_s7as_00355698_ext(void *node, s32 mode);
extern s32 av1_s7as_00381740_ext(const void *s1, const void *s2, s32 n);
extern void av1_s7as_0036eab0_ext(s32 a0, s32 a1, s32 a2, s32 a3, s32 t0);
extern void av1_s7as_0036fb78_ext(void *p);
extern void av1_s7as_0036fce8_ext(void *p);
extern void av1_s7as_0036fe48_ext(void *p);
extern void av1_s7as_00373ad8_ext(void *p, s32 mode);
extern void av1_s7as_0037c260_ext(void *p);
extern void av1_s7as_00223640_ext(void *p);
extern void *av1_s7as_0037c680_ext(void *a, u32 n);
extern void av1_s7as_00377c70_ext(void *a0, void *a1, s32 a2);
extern void av1_s7as_00377ae0_ext(void *a0);
extern void av1_s7as_00398690_ext(u32 mask, void *tbl, s32 zero);
extern void av1_s7as_0038fab0_ext(void);
extern void av1_s7as_0025cfc8_ext(void);
extern void av1_s7as_00398068_ext(u32 i, s32 a1, s32 a2);
extern void av1_s7as_00396f98_ext(u32 i);
extern s32 av1_s7as_00399cd0_ext(void *a0, void *a1);
extern s32 av1_s7as_00399d28_ext(void *a0, void *a1);
extern s32 av1_s7as_00399c80_ext(void *a0, void *a1);
extern void av1_s7as_00377ce8_ext(void *a0, void *a1, s32 a2, s32 a3, s32 t0);
extern void av1_s7as_003782c8_ext(s32 a0, s32 a1);
extern void av1_s7as_0037a768_ext(s32 a0, s32 a1);
extern void av1_s7as_0037aee8_ext(s32 a0, s32 a1);
extern void av1_s7as_00257de8_ext(void *p);
extern void av1_s7as_0039abb0_ext(void *p, void *q);
extern void av1_s7as_0021d2b8_ext(void *p);
extern void av1_s7as_0037c510_ext(void *p, void *q, u32 f0, void *r, u32 f1);
extern s32 av1_s7as_00389d08_ext(s32 fd, s32 f, void *buf, s32 n);
extern s32 av1_s7as_00389ca8_ext(s32 fd, s32 f, void *buf, s32 n);
extern void av1_s7as_00392868_ext(void *p, const u8 *a, const char *b, u32 c, u32 *d);
extern void av1_s7as_00393b78_ext(void *p, u32 a);
extern void av1_s7as_0034b4c0_ext(u32 a0);
extern void *av1_s7as_0021d158_ext(s32 sz);
extern void av1_s7as_0021d348_ext(void *p);
extern s32 av1_s7as_003e7b90[4];
extern u32 av1_s7as_003e7ba0[4];
extern u32 av1_s7as_003e7ba4[4];
extern s32 av1_s7as_003e7ba8[4];
extern s32 av1_s7as_003e7bac[4];
extern u32 av1_s7as_003e7bb0[4];
extern u32 av1_s7as_003e7bbc[4];
extern u32 av1_s7as_003e7c00[4];
extern u32 av1_s7as_003e8d50[16];
extern u32 av1_s7as_003e8d80[4];
extern u32 av1_s7as_003e95c8[16];
extern const char av1_s7as_str_0041d1e8[16];
extern const char av1_s7as_str_0041d1f8[16];
extern void av1_s7as_0036ac00_ext(void);
extern void av1_s7as_0036a8f8_ext(void);
extern s32 av1_s7as_00390218_ext(void);
extern void av1_s7as_00390260_ext(void);
extern void av1_s7as_0038d5c8_ext(u32 a0, void (*fn)(void), s32 a2);
extern void av1_s7as_0038b1e0_fn_ext(u32 a0, void (*fn)(void), u32 a2);
extern u8 *av1_s7as_gp_0042c2c4;
extern u32 av1_s7as_gp_0042c2c0;
extern s32 av1_s7as_0038b460_ext(void *p);
extern void av1_s7as_0038b4a0_ext(s32 s);
extern void av1_s7as_0038b470_ext(s32 sid);
extern void av1_s7as_0038b480_ext(s32 s);
extern void av1_s7as_0038b1e0_ext(u32 a0, const char *s, u32 a2);
extern void av1_s7as_0038d258_ext(const char *s);
extern s32 av1_s7as_0038e288_ext(void *p);
extern s32 av1_s7as_0036afa8_ext(s32 ch);
extern s32 av1_s7as_0036b2c0_ext(s32 ch);
extern s32 av1_s7as_0038e098_ext(void *a0, s32 a1, s32 a2, void *a3, s32 t0, void *t1, s32 t2, s32 t3, s32 s0_arg);
extern void *av1_s7as_00368800_ext(void *p);
extern f32 av1_s7as_00349948_ext(u32 a0);
extern s32 av1_s7as_003688d0_ext(void *p, u32 a1, f32 f);
extern void av1_s7as_00368818_ext(void *p, s32 m);
extern void av1_s7as_0037c040_ext(u32 p);
extern void av1_s7as_00377db8_ext(void *self, void *node);
extern void av1_s7as_00377e00_ext(void *self, s32 a1);
extern void *av1_s7as_00378210_ext(void *self, u32 key);
extern void av1_s7as_00378160_ext(void *self, void *sub);
extern void *av1_s7as_0037c4b8_ext(void *self, void *item);
extern void *av1_s7as_0037c640_ext(void *p, void *a1, u32 a2);
extern void *av1_s7as_0021d158_ext(s32 sz);
extern void av1_s7as_0021d348_ext(void *p);
extern s32 av1_s7as_003e7b90[4];
extern u32 av1_s7as_003e7ba0[4];
extern u32 av1_s7as_003e7ba4[4];
extern s32 av1_s7as_003e7ba8[4];
extern s32 av1_s7as_003e7bac[4];
extern u32 av1_s7as_003e7bb0[4];
extern u32 av1_s7as_003e7bbc[4];
extern u32 av1_s7as_003e7c00[4];
extern u32 av1_s7as_003e8d50[16];
extern u32 av1_s7as_003e8d80[4];
extern u32 av1_s7as_003e95c8[16];
extern const char av1_s7as_str_0041d1e8[16];
extern const char av1_s7as_str_0041d1f8[16];
extern void av1_s7as_0036ac00_ext(void);
extern void av1_s7as_0036a8f8_ext(void);
extern s32 av1_s7as_00390218_ext(void);
extern void av1_s7as_00390260_ext(void);
extern void av1_s7as_0038d5c8_ext(u32 a0, void (*fn)(void), s32 a2);
extern void av1_s7as_0038b1e0_fn_ext(u32 a0, void (*fn)(void), u32 a2);
extern u8 *av1_s7as_gp_0042c2c4;
extern u32 av1_s7as_gp_0042c2c0;
extern s32 av1_s7as_0038b460_ext(void *p);
extern void av1_s7as_0038b4a0_ext(s32 s);
extern void av1_s7as_0038b470_ext(s32 sid);
extern void av1_s7as_0038b480_ext(s32 s);
extern void av1_s7as_0038b1e0_ext(u32 a0, const char *s, u32 a2);
extern void av1_s7as_0038d258_ext(const char *s);
extern s32 av1_s7as_0038e288_ext(void *p);
extern s32 av1_s7as_0036afa8_ext(s32 ch);
extern s32 av1_s7as_0036b2c0_ext(s32 ch);
extern s32 av1_s7as_0038e098_ext(void *a0, s32 a1, s32 a2, void *a3, s32 t0, void *t1, s32 t2, s32 t3, s32 s0_arg);
extern const u32 av1_s7as_0041ced0[8];
extern void av1_s7as_0036a390_ext(void *a0, void *a1, s32 a2, u32 a3, u32 t0, u32 t1, u32 t2);
extern f32 av1_s7as_0034f4c8_ext(f32 x);
extern s32 av1_s7as_0034e260_ext(void *self, f32 v);
extern void av1_s7as_00396578_ext(void *a0, s32 n);

#if defined(__mips__)
typedef struct {
    u64 lo;
    u32 hi;
} __attribute__((packed)) Av1S7AsPack12G8;
#endif

/* 0x0034f750 (120 B) */
s32 av1_s7as_0034f750(u8 *self, f32 val) {
#if defined(__mips__)
    s32 s0;
    s32 s1;
#else
    s32 s0 = 0;
    s32 s1 = 0;
#endif
    *(f32 *)(self + 4) = val;
    if (self[0] != 0U) {
        return 1;
    }
    av1_s7as_00356130_ext(&s0, &s1, val * av1_s7as_gp_0042bb2c,
                          *(f32 *)(self + 8) * av1_s7as_gp_0042bb34);
    return av1_s7as_003589d8_ext(*(u32 *)AV1_S7AS_RD_PTR(self, 0x18),
                                 *(u32 *)(self + 0x20), s0, s1, 1);
}

/* 0x0034f830 (120 B) */
s32 av1_s7as_0034f830(u8 *self, f32 val) {
#if defined(__mips__)
    s32 s0;
    s32 s1;
#else
    s32 s0 = 0;
    s32 s1 = 0;
#endif
    *(f32 *)(self + 8) = val;
    if (self[0] != 0U) {
        return 1;
    }
    av1_s7as_00356130_ext(&s0, &s1, *(f32 *)(self + 4) * av1_s7as_gp_0042bb2c,
                          val * av1_s7as_gp_0042bb34);
    return av1_s7as_003589d8_ext(*(u32 *)AV1_S7AS_RD_PTR(self, 0x18),
                                 *(u32 *)(self + 0x20), s0, s1, 1);
}

/* 0x0034fca8 (80 B) */
typedef struct Av1S7AsSub1 {
    u32 f0;
    u32 f4;
} Av1S7AsSub1;

typedef struct Av1S7AsSub2 {
    u32 f0;
    u32 f4;
    u8 f8;
    u8 pad[3];
    u32 fc;
} Av1S7AsSub2;

/* 0x00355a90 (104 B) */
void av1_s7as_00355a90(u8 *node) {
    if (node != NULL) {
        u8 **head;
        if (av1_s7as_003556e8_ext(node) != NULL) {
            av1_s7as_003535e0_ext(av1_s7as_003556e8_ext(node));
        }
        head = av1_s7as_gp_0042bb54;
        av1_s7as_00355698_ext(node, 2);
        AV1_S7AS_WR_PTR32(node, 0, *head);
        *head = node;
    }
}

/* 0x0036eda8 (32 B) */
void av1_s7as_0036eda8(s32 a0, s32 a1, s32 a2) {
    av1_s7as_0036eab0_ext(a0, a1, a2, 0, -1);
}

/* 0x0036f8e8 (72 B) */
void av1_s7as_0036f8e8(Av1S7AsG8Strm *s, u32 addr, u32 val) {
    u8 *p = (u8 *)PS2_PTR(s->inner);
    *(u32 *)(p + 0xb0) = 1U;
    *(u32 *)(p + 0xd8) = (addr & 0x0fffffffU) | 0x20000000U;
    *(u32 *)(p + 0xe4) = val;
    *(u32 *)(p + 0xe0) = 0U;
    *(u32 *)(p + 0xdc) = 0U;
    av1_s7as_0036fb78_ext(s);
}

/* 0x00372990 (28 B) */
void av1_s7as_00372990(void *p) {
    av1_s7as_00373ad8_ext(p, 3);
}

/* 0x003772b0 (28 B) */
void av1_s7as_003772b0(void *p) {
    av1_s7as_0037c260_ext(p);
}

/* 0x00377490..0x00377610 */
static __inline__ u8 *av1_s7as_get_tbl_slot_g8(u32 mask, s32 off) {
    u32 hit = av1_s7as_gp_0042c2c8 & mask;
    u8 *tbl = av1_s7as_00458900;
    if (hit != 0U) {
        av1_s7as_00398690_ext(hit, tbl, 0);
    }
    return tbl + off;
}

u8 *av1_s7as_00377490(void) { return av1_s7as_get_tbl_slot_g8(0x2U, 0x40); }
u8 *av1_s7as_003774d0(void) { return av1_s7as_get_tbl_slot_g8(0x4U, 0x80); }
u8 *av1_s7as_00377510(void) { return av1_s7as_get_tbl_slot_g8(0x10U, 0x100); }
u8 *av1_s7as_00377550(void) { return av1_s7as_get_tbl_slot_g8(0x80U, 0x1c0); }
u8 *av1_s7as_00377590(void) { return av1_s7as_get_tbl_slot_g8(0x800U, 0x2c0); }
u8 *av1_s7as_003775d0(void) { return av1_s7as_get_tbl_slot_g8(0x1000U, 0x300); }
u8 *av1_s7as_00377610(void) { return av1_s7as_get_tbl_slot_g8(0x20U, 0x140); }

/* 0x00377868 (28 B) */
void av1_s7as_00377868(void *p) {
    av1_s7as_00223640_ext(p);
}

/* 0x003778c0 (40 B) */
void av1_s7as_003778c0(void *a0, s32 a1) {
    av1_s7as_00377c70_ext(av1_s7as_gp_0042c2bc, a0, a1);
}

/* 0x00377ab0 (40 B) */
void *av1_s7as_00377ab0(void *p) {
    av1_s7as_00377ae0_ext(p);
    return p;
}

/* 0x0037c020 (28 B) */
void av1_s7as_0037c020(void *p) {
    av1_s7as_0037c260_ext(p);
}

/* 0x0037c660 (32 B) */
void *av1_s7as_0037c660(u8 *a, u8 *b) {
    return av1_s7as_0037c680_ext(a, (u32)(b - a) >> 3);
}

/* 0x0038fb28 (28 B) */
void av1_s7as_0038fb28(void) {
    av1_s7as_0038fab0_ext();
}

/* 0x003941a0 (36 B) */
void av1_s7as_003941a0(u32 val) {
    if (val != av1_s7as_gp_004289fc) {
        av1_s7as_0025cfc8_ext();
    }
}

/* 0x00396f98 (76 B) */
void av1_s7as_00396f98(u32 i) {
    while (i < 6U) {
        av1_s7as_00398068_ext(i, 0, 0);
        i++;
    }
}

/* 0x00397be8 (60 B) */
void av1_s7as_00397be8(u32 a0, u32 a1) {
    (void)a0;
    if ((av1_s7as_00440c20[0].a + av1_s7as_00440c20[0].b) != 0) {
        av1_s7as_00396f98_ext(a1);
    }
}

/* 0x00399c28 (88 B) */
s32 av1_s7as_00399c28(void *a0, void *a1) {
    s32 r = av1_s7as_00399cd0_ext(a0, a1);
    if (r != 0) {
        return r;
    }
    r = av1_s7as_00399d28_ext(a0, a1);
    if (r != 0) {
        return r;
    }
    return av1_s7as_00399c80_ext(a0, a1);
}

/* --- Batch 3B (ee-gcc 2.95.3-136 -G8) --- */

/* 0x00377b58 (28 B) */
void av1_s7as_00377b58(void *a0, void *a1, s32 a2, s32 a3) {
    av1_s7as_00377ce8_ext(a0, a1, a2, a3, 1);
}

/* 0x0037a748 (32 B) */
void av1_s7as_0037a748(void) {
    av1_s7as_003782c8_ext(1, 0xffff);
}

/* 0x0037a7e8 (32 B) */
void av1_s7as_0037a7e8(void) {
    av1_s7as_0037a768_ext(1, 0xffff);
}

/* 0x0037b238 (32 B) */
void av1_s7as_0037b238(void) {
    av1_s7as_0037aee8_ext(1, 0xffff);
}

/* 0x0037c260 (112 B) */
void av1_s7as_0037c260(u8 *self, u32 flags) {
    AV1_S7AS_WR_PTR32(self, 0x24, av1_s7as_ro_0041e1a8);
    if (AV1_S7AS_RD_PTR(self, 0x14) != NULL && (*(u32 *)(self + 0x1c) & 0x200000U) != 0U) {
        av1_s7as_00257de8_ext(AV1_S7AS_RD_PTR(self, 0x14));
    }
    if ((flags & 1U) != 0U) {
        av1_s7as_0021d2b8_ext(self);
    }
}

/* 0x0037c188 (100 B) */
void *av1_s7as_0037c188(u8 *self, u32 a1, u32 a2, u32 a3, u32 t0, u32 t1, u32 t2, u32 t3, u32 s0, u32 s1) {
    *(u32 *)(self + 0x10) = a1;
    AV1_S7AS_WR_PTR32(self, 0x24, av1_s7as_ro_0041e1a8);
    *(u32 *)(self + 0x00) = s1;
    *(u32 *)(self + 0x04) = s0;
    *(u32 *)(self + 0x08) = t1;
    *(u32 *)(self + 0x0c) = t3;
    *(u32 *)(self + 0x14) = t0;
    *(u32 *)(self + 0x18) = t2;
    *(u32 *)(self + 0x1c) = a2;
    av1_s7as_0039abb0_ext(self + 0x20, (void *)(av1_s7as_uptr)a3);
    return self;
}

/* 0x0037c1f0 (112 B) */
void *av1_s7as_0037c1f0(u8 *self, const u8 *a1, u32 a2, u32 a3, u32 t0, u32 t1, u32 t2, u32 t3) {
    const u8 *p18 = a1 + 0x18;
    AV1_S7AS_WR_PTR32(self, 0x24, av1_s7as_ro_0041e1a8);
    *(u32 *)(self + 0x00) = t3;
    *(u32 *)(self + 0x04) = t2;
    *(u32 *)(self + 0x08) = t0;
    *(u32 *)(self + 0x0c) = *(const u32 *)(a1 + 4);
    *(u32 *)(self + 0x10) = *(const u16 *)(a1 + 2);
    *(u32 *)(self + 0x14) = a3;
    *(u32 *)(self + 0x18) = t1;
    *(u32 *)(self + 0x1c) = *(const u32 *)(a1 + 8) | a2;
    av1_s7as_0039abb0_ext(self + 0x20, (void *)(av1_s7as_uptr)p18);
    return self;
}

/* 0x00378250 (120 B) */
void *av1_s7as_00378250(u8 *self, void *a1, u32 a2, u32 a3, u32 t0, u32 t1, u32 t2, u32 t3) {
#if !defined(__mips__)
    if (self == NULL) {
        return NULL;
    }
#endif
    av1_s7as_0037c510_ext(self, a1, a2, (void *)(av1_s7as_uptr)t2, a3 != 0U);
    *(u32 *)(self + 0x10) = a3;
    *(u32 *)(self + 0x14) = t0;
    *(u32 *)(self + 0x18) = t1;
    *(u32 *)(self + 0x1c) = t3;
    *(u32 *)(self + 0x20) = 0U;
    *(u32 *)(self + 0x28) = 0U;
    return self;
}

/* 0x00393bf0 (112 B) */
void av1_s7as_00393bf0(void *p, u32 val, u32 sz) {
    av1_s7as_00392868_ext(p, (const u8 *)av1_s7as_003e9c38, (const char *)av1_s7as_0042c2f8, sz, av1_s7as_003e9a10);
    av1_s7as_003e9a10[0] = val;
    av1_s7as_00393b78_ext(p, sz);
}

/* 0x00393c80 (112 B) */
void av1_s7as_00393c80(void *p, u32 val, u32 sz) {
    av1_s7as_00392868_ext(p, (const u8 *)av1_s7as_003e9b18, (const char *)av1_s7as_0042c2f0, sz, av1_s7as_003e9a10);
    av1_s7as_003e9a10[0] = val;
    av1_s7as_00393b78_ext(p, sz);
}

/* --- Batch 5A (ee-gcc-2.95.3-136 -G8) --- */

/* 0x00377b00 (88 B) */
void av1_s7as_00377b00(u8 *self, s32 flags) {
    av1_s7as_00377db8_ext(self, AV1_S7AS_RD_PTR(self, 0x10));
    AV1_S7AS_WR_PTR32(self, 0x10, NULL);
    av1_s7as_00377db8_ext(self, AV1_S7AS_RD_PTR(self, 0x14));
    AV1_S7AS_WR_PTR32(self, 0x14, NULL);
    if ((flags & 1) != 0) {
        av1_s7as_0021d2b8_ext(self);
    }
}

/* 0x00377ce8 (196 B) */
void *av1_s7as_00377ce8(u8 *self, u32 a1, u32 a2, u32 a3, s32 flag) {
    u8 *node;
#if !defined(__mips__)
    if (self == NULL) {
        return NULL;
    }
#endif
    if (*(u32 *)(self + 0xc) < a1) {
        return NULL;
    }
    node = (u8 *)av1_s7as_00378250((u8 *)av1_s7as_0021d158_ext(0x2c),
                                    AV1_S7AS_RD_PTR(self, 8), a1, a2, a3, 0U, (u32)flag, 0U);
#if !defined(__mips__)
    if (node == NULL) {
        return NULL;
    }
#endif
    av1_s7as_00377e00_ext(self, (s32)a1);
    if (flag != 0) {
        AV1_S7AS_WR_PTR32(node, 0x28, AV1_S7AS_RD_PTR(self, 0x14));
        AV1_S7AS_WR_PTR32(self, 0x14, node);
    } else {
        AV1_S7AS_WR_PTR32(node, 0x28, AV1_S7AS_RD_PTR(self, 0x10));
        AV1_S7AS_WR_PTR32(self, 0x10, node);
    }
    return node;
}

/* 0x00377fb8 (80 B) */
void av1_s7as_00377fb8(u8 *self, u32 val, s32 which) {
    u8 *slot = (which != 0) ? (self + 0xc) : (self + 8);
    u8 *node = (u8 *)av1_s7as_0021d158_ext(8);
    void *old = AV1_S7AS_RD_PTR(slot, 0);
    *(u32 *)(node + 4) = val;
    AV1_S7AS_WR_PTR32(node, 0, old);
    AV1_S7AS_WR_PTR32(slot, 0, node);
}

/* 0x003780c0 (156 B) */
void av1_s7as_003780c0(u8 *self, s32 flags) {
    u8 *p;
#if !defined(__mips__)
    s32 av1_guard = 0;
    if (self == NULL) {
        return;
    }
#endif
    av1_s7as_00378160_ext(self, AV1_S7AS_RD_PTR(self, 8));
    av1_s7as_00378160_ext(self, AV1_S7AS_RD_PTR(self, 0xc));
    p = AV1_S7AS_RD_PTR(self, 4);
    while (p != NULL) {
        u8 *cur = p;
#if !defined(__mips__)
        if (++av1_guard > 4096) {
            break;
        }
#endif
        p = AV1_S7AS_RD_PTR(p, 0);
        av1_s7as_00378160_ext(self, AV1_S7AS_RD_PTR(AV1_S7AS_RD_PTR(cur, 4), 8));
        av1_s7as_0021d2b8_ext(cur);
    }
    if ((flags & 1) != 0) {
        av1_s7as_0021d2b8_ext(self);
    }
}

/* 0x0037c388 (68 B) */
void av1_s7as_0037c388(u8 *self, u32 val) {
    u8 *node = (u8 *)av1_s7as_0021d158_ext(8);
    void *old = AV1_S7AS_RD_PTR(self, 0);
    AV1_S7AS_WR_PTR32(self, 0, node);
    *(u32 *)(node + 4) = val;
    AV1_S7AS_WR_PTR32(node, 0, old);
}

/* --- Batch 6A (ee-gcc-2.95.3-136 -G8) --- */

/* 0x003781d8 (52 B) */
void av1_s7as_003781d8(void *a0, u8 *p, u32 a2, u32 a3) {
#if !defined(__mips__)
    s32 av1_guard = 0;
#endif
    (void)a0;
    for (; p != NULL; p = AV1_S7AS_RD_PTR(p, 0)) {
        u8 *sub;
#if !defined(__mips__)
        if (++av1_guard > 4096) {
            break;
        }
#endif
        sub = AV1_S7AS_RD_PTR(p, 4);
#if !defined(__mips__)
        if (sub == NULL) {
            continue;
        }
#endif
        *(u32 *)(sub + 0x0c) = a3;
        *(u32 *)(sub + 0x14) = a2;
    }
}

/* 0x0036b1b0 removed (ee-gcc 2.9 SDK range) */

/* 0x0036a320 (52 B) */
void av1_s7as_0036a320(void *a0, void *a1, u32 a2, u32 a3, u32 t0, u32 t1) {
    av1_s7as_0036a390_ext(a0, a1, 0x400, a2, a3, t0, t1);
}

/* 0x0036a358 (52 B) */
void av1_s7as_0036a358(void *a0, void *a1, u32 a2, u32 a3, u32 t0, u32 t1) {
    av1_s7as_0036a390_ext(a0, a1, 0, a2, a3, t0, t1);
}
