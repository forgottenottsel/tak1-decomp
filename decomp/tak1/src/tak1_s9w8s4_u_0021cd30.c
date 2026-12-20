#include "ps2_types.h"

extern s32 av1_s9w8s4_fn_0021d910(void *, void *, s32, u32);
extern s32 av1_s9w8s4_fn_0021e540(void *, void *);
extern s32 av1_s9w8s4_fn_0021e820(void *);
extern s32 av1_s9w8s4_g_0042cb2c;
extern u32 av1_s9w8s4_fn_0021dce8(s32, u32);
extern void *av1_s9w8s4_fn_0021d6e0(void *, s32, s32, s32);
extern void *av1_s9w8s4_fn_0021e0e8(s32, s32);
extern void *av1_s9w8s4_fn_0021e198(s32, s32);
extern void *av1_s9w8s4_fn_0021e288(s32, s32);

struct Av1Heap {
    u8 pad0[4];
    s32 f4;
    s32 f8;
    s32 fC;
};

struct Av1Block {
    u8 pad0[4];
    s32 addr;
    u16 align;
    u16 padA;
    u32 size;
};

s32 av1_s9w8s4_0021cd30(s32 arg0, s32 arg1, u32 arg2) {
    u32 spC;
    struct Av1Heap *sp10;
    struct Av1Block *sp14;
    struct Av1Block *sp18;

    sp10 = (struct Av1Heap *)av1_s9w8s4_fn_0021e0e8(av1_s9w8s4_g_0042cb2c, arg0);
    if (sp10 == NULL) {
        return 0;
    }
    sp14 = (struct Av1Block *)av1_s9w8s4_fn_0021e198(sp10->fC, arg0);
    if (sp14 == NULL) {
        return 0;
    }
    if (arg2 < sp14->align) {
        arg2 = sp14->align;
    }
    if ((arg2 - 1) & arg0) {
        return av1_s9w8s4_fn_0021d910(sp10, sp14, arg1, arg2);
    }
    spC = av1_s9w8s4_fn_0021dce8(arg1, arg2);
    if (spC < sp14->size) {
        if (sp10->f4 == 0) {
            return arg0;
        }
        sp18 = (struct Av1Block *)av1_s9w8s4_fn_0021d6e0(sp10, sp14->addr + spC, sp14->size - spC, 0x10);
        av1_s9w8s4_fn_0021e540(sp10, sp18);
        sp14->size = spC;
    } else if (spC > sp14->size) {
        sp18 = (struct Av1Block *)av1_s9w8s4_fn_0021e288(sp10->f8, sp14->addr + sp14->size);
        if ((sp18 == NULL) || (sp18->size < (spC - sp14->size))) {
            return av1_s9w8s4_fn_0021d910(sp10, sp14, arg1, arg2);
        }
        sp18->addr += (spC - sp14->size);
        sp18->size -= (spC - sp14->size);
        sp14->size = spC;
    }
    return av1_s9w8s4_fn_0021e820(sp14);
}
