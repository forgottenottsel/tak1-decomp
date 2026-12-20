#include "ps2_types.h"

/*
 * Tak 1 (SLUS-20519) Sprint 8 GameCore functions in 0x00100000..0x0015ffff
 * compiled with ee-gcc 2.95.3-136 (-O2 -G8 -fno-common).
 */

#if defined(__mips__)
#define AV1_S8G8B_RD_PTR(base, off) (*(u8 *const *)((const u8 *)(base) + (off)))
#else
#include <stddef.h>

u8 *av1_s8gc_ptr32_read(const void *base, s32 off);

#define AV1_S8G8B_RD_PTR(base, off) av1_s8gc_ptr32_read((base), (off))
#endif

typedef struct {
    s16 delta;
    u16 pad;
    void (*fn)(void);
} Av1S8GcG8BVtSlot;

typedef struct {
    u32 f0;
    s32 f4;
    s32 f8;
    u8 padc[4];
    s16 f10;
    u8 pad12[2];
    u8 f14;
    u8 f15;
    u8 pad16[2];
} Av1S8GcG8B434930;

extern s32 av1_s8gc_g_00420b00;
extern u8 *av1_s8gc_g_00421508;
extern u8 *av1_s8gc_g_0042151c;
extern u8 *av1_s8gc_g_00421520;
#if defined(__mips__)
extern void *av1_s8gc_g_00421548[2];
extern void *av1_s8gc_g_00421598[2];
#else
extern void *av1_s8gc_g_00421548[4];
extern void *av1_s8gc_g_00421598[4];
#endif
extern u8 *av1_s8gc_g_00421628;
extern u8 av1_s8gc_g_00421634;
extern Av1S8GcG8B434930 av1_s8gc_g_00434930;
extern void *av1_s8gc_g_00434b50[];
extern void *av1_s8gc_g_0045ec88[];

extern void av1_s8gc_c_00138808_vpii(void *, s32, s32);
extern void *av1_s8gc_c_0028ba78_pi(s32);
extern void *av1_s8gc_c_0028baa0_p(void);
extern void *av1_s8gc_c_0028bc20_ppiiiiiii(void *, s32, s32, s32, s32, s32, s32, s32);
extern void *av1_s8gc_c_0028bca0_p(void);
extern void av1_s8gc_c_002b2da0_vp(void *);

void av1_s8gc_0010cc50(void) {
    void *cur;
    av1_s8gc_g_00420b00 = 0;
    cur = av1_s8gc_c_0028ba78_pi(0xc);
    while (cur != NULL) {
        void *el = av1_s8gc_c_0028bc20_ppiiiiiii(cur, 0x92, 0, 0, 0, 0, 0, 0);
        while (el != NULL) {
            av1_s8gc_g_0045ec88[av1_s8gc_g_00420b00++] = el;
            el = av1_s8gc_c_0028bca0_p();
        }
        cur = av1_s8gc_c_0028baa0_p();
    }
}

void av1_s8gc_0011f118(void) {
    typedef void (*FnVpi)(void *, s32);
    s32 i;
    if (av1_s8gc_g_0042151c != NULL) {
        const u8 *vt = AV1_S8G8B_RD_PTR(av1_s8gc_g_0042151c, 0x1a0);
        const Av1S8GcG8BVtSlot *slot = (const Av1S8GcG8BVtSlot *)(vt + 8);
        ((FnVpi)slot->fn)(av1_s8gc_g_0042151c + (s32)slot->delta, 3);
    }
    for (i = 0; i < 7; i++) {
        u8 *obj = (u8 *)av1_s8gc_g_00434b50[i];
        if (obj != NULL) {
            const u8 *vt = AV1_S8G8B_RD_PTR(obj, 0x1a0);
            const Av1S8GcG8BVtSlot *slot = (const Av1S8GcG8BVtSlot *)(vt + 8);
            ((FnVpi)slot->fn)(obj + (s32)slot->delta, 3);
            av1_s8gc_g_00434b50[i] = NULL;
        }
    }
    av1_s8gc_g_0042151c = NULL;
    if (av1_s8gc_g_00421520 != NULL) {
        av1_s8gc_c_002b2da0_vp(av1_s8gc_g_00421520);
        av1_s8gc_g_00421520 = NULL;
    }
}

void av1_s8gc_0011db60(void) {
    typedef void (*FnVpi)(void *, s32);
    s32 i;
    u8 *p = av1_s8gc_g_00421508;
    if (p != NULL) {
        const u8 *vt = AV1_S8G8B_RD_PTR(p, 0x1a0);
        const Av1S8GcG8BVtSlot *slot = (const Av1S8GcG8BVtSlot *)(vt + 8);
        ((FnVpi)slot->fn)(p + (s32)slot->delta, 3);
        av1_s8gc_g_00421508 = NULL;
    }
    for (i = 0; i < 4; i++) {
        u8 *q1 = (u8 *)av1_s8gc_g_00421548[i];
        u8 *q2;
        if (q1 != NULL) {
            const u8 *vt = AV1_S8G8B_RD_PTR(q1, 0x1a0);
            const Av1S8GcG8BVtSlot *slot = (const Av1S8GcG8BVtSlot *)(vt + 8);
            ((FnVpi)slot->fn)(q1 + (s32)slot->delta, 3);
            av1_s8gc_g_00421548[i] = NULL;
        }
        q2 = (u8 *)av1_s8gc_g_00421598[i];
        if (q2 != NULL) {
            const u8 *vt = AV1_S8G8B_RD_PTR(q2, 0x1a0);
            const Av1S8GcG8BVtSlot *slot = (const Av1S8GcG8BVtSlot *)(vt + 8);
            ((FnVpi)slot->fn)(q2 + (s32)slot->delta, 3);
            av1_s8gc_g_00421598[i] = NULL;
        }
    }
}

void av1_s8gc_001400e0(u8 *a0) {
    u8 *g = av1_s8gc_g_00421628;
    if (g[0xc0] == 0U) {
        u8 *sub;
        av1_s8gc_g_00434930.f8 = 0;
        sub = AV1_S8G8B_RD_PTR(a0, 0x21c);
        *(s32 *)(sub + 0x20) = 5;
        av1_s8gc_g_00434930.f4 = 0;
    } else {
        u8 *sub;
        av1_s8gc_g_00434930.f8 = av1_s8gc_g_00434930.f4;
        sub = AV1_S8G8B_RD_PTR(a0, 0x21c);
        *(s32 *)(sub + 0x20) = 3;
        av1_s8gc_g_00434930.f4 = 0x21;
        *(u32 *)(g + 0xb4) = 0U;
        g[0xb8] = 0U;
    }
    av1_s8gc_g_00421634 = 0U;
    av1_s8gc_c_00138808_vpii(a0, av1_s8gc_g_00434930.f4, 0);
}
