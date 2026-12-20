#include "ps2_types.h"

#ifndef OPENTAK_I2P
#if defined(__mips__)
#define OPENTAK_I2P(T, x) ((T)(x))
#define OPENTAK_P2I(T, x) ((T)(x))
#define OPENTAK_ADDR(x) (x)
#else
#define OPENTAK_I2P(T, x) ((T)(uintptr_t)(x))
#define OPENTAK_P2I(T, x) ((T)(uintptr_t)(x))
static inline u8 *opentak_addr_ptr(const void *p) { volatile uintptr_t v = (uintptr_t)p; return (u8 *)v; }
#define OPENTAK_ADDR(x) opentak_addr_ptr((const void *)(x))
#endif
#endif

extern s32 av1_c1k_fn_0021bd18(s32 a0, s32 a1);
extern s32 av1_c1k_fn_0021c630(void *arg0, s32 arg1, s32 *arg2, s32 *arg3, s32 *arg4);
extern s32 av1_c1k_fn_00221378(s32 a0, s32 a1);
extern s32 av1_c1k_fn_0036b7d8(s32 a0, s32 a1, u32 a2, u8 *a3);
extern s32 av1_c1k_fn_0036b9b8(void);
extern s32 av1_c1k_gp_00427e0c;
extern u8 av1_c1k_g_0042cb20[];
extern u8 av1_c1k_g_00435d40[];
extern void av1_c1k_fn_0036b1b0(s32 a0);
extern void av1_c1k_fn_00380c84(u32 dst, u8 *src, s32 len);

struct S21B828 {
    u32 f00;
    s32 f04;
    s32 f08;
    u32 f0c;
    s32 f10;
    u8 f14;
    u8 pad15[3];
    s32 f18;
    s32 f1c;
    u8 pad20[8];
    s32 f28;
    u8 pad2c[0x20];
    s32 f4c;
    s32 f50;
    u32 f54;
};

s32 av1_c1k_0021b828(u32 a0, s32 a1, struct S21B828 *a2) {
    struct S21B828 *p = a2;
    s32 sector;
    s32 rem;
    s32 head;
    s32 mid;
    s32 tail;

    if (p->f14 != 0) {
        p->f1c = (av1_c1k_gp_00427e0c = 0xC);
        return 0;
    }
    av1_c1k_gp_00427e0c = 0;
    p->f14 = 1;
    p->f18 = 2;
    p->f1c = 0;
    p->f0c = a0;
    p->f10 = a1;
    sector = p->f04 / 0x800;
    rem = p->f04 - (sector * 0x800);
    head = 0x800 - rem;
    if (head == 0x800) {
        head = 0;
    }
    head = av1_c1k_fn_00221378(head, a1);
    mid = (a1 - head) / 0x800;
    tail = (a1 - head) - (mid * 0x800);
    sector += p->f28;
    p->f50 = 0;
    if (mid == 0 && head == 0) {
        head = tail;
        tail = 0;
        rem = 0;
    }
    if (head > 0) {
        if (av1_c1k_fn_0036b7d8(sector, 1, OPENTAK_P2I(u32, av1_c1k_g_00435d40), av1_c1k_g_0042cb20) == 0) {
            p->f14 = 0;
            p->f1c = (av1_c1k_gp_00427e0c = av1_c1k_fn_0021bd18(av1_c1k_fn_0036b9b8(), 3));
            return 0;
        }
        av1_c1k_fn_0036b1b0(0);
        av1_c1k_fn_00380c84(a0, av1_c1k_g_00435d40 + rem, head);
        a0 += (u32)head;
        sector += 1;
    }
    if (mid != 0 && av1_c1k_fn_0036b7d8(sector, mid, a0, av1_c1k_g_0042cb20) == 0) {
        p->f14 = 0;
        p->f1c = (av1_c1k_gp_00427e0c = av1_c1k_fn_0021bd18(av1_c1k_fn_0036b9b8(), 3));
        return 0;
    }
    p->f50 = tail;
    p->f4c = sector + mid;
    p->f54 = a0 + (u32)(mid * 0x800);
    if (1) {
        if (p->f00 & 2) {
            return 1;
        } else {
            return av1_c1k_fn_0021c630(a2, -1, NULL, NULL, NULL);
        }
    } else if (1) {
    } else {
    }
}
