#include "ps2_types.h"

extern s32 av1_c2_fn_00286d38(void *obj, void *dst, s32 len);
extern u8 av1_c2_g_00410240[];
extern void *av1_c2_fn_0021d208(s32 a0);
extern void *av1_c2_fn_002867a0(void *a0, s32 a1, s32 a2);
extern void av1_c2_fn_0021d2b8(void *a0);
extern void av1_c2_fn_0021d348(void *a0);
extern void av1_c2_fn_00282b58(void *a0, s32 a1);
extern void av1_c2_fn_00286720(void *a0, s32 a1);

struct Obj209D38 {
    void *vtbl;     /* 0x00 */
    void *f04;      /* 0x04 */
    s32 count1;     /* 0x08 */
    s32 count2;     /* 0x0c */
    void **arr1;    /* 0x10 */
    void **arr2;    /* 0x14 */
    void *f18;      /* 0x18 */
};

struct Vt282C50 {
    u8 pad00[0x58];
    s16 d58;
    s16 pad5a;
    void (*fn5c)(void *self);
    u8 pad60[0x10];
    s16 d70;
    s16 pad72;
    void (*fn74)(void *self, void *f, u8 *dst, s32 a3, s32 a4);
};

struct S282C50 {
    struct Vt282C50 *vt;
    u8 *f04;
    s32 f08;
    s32 f0c;
    void **f10;
    void **f14;
    void *f18;
};

s32 av1_c2_00282c50(void *a0_in, s32 a1) {
    struct S282C50 *s2 = (struct S282C50 *)a0_in;
    s32 i0;
    s32 i1;
    s32 j;
    s32 stack0;
    s32 stack4;
    void *s4;

    for (i0 = 0; i0 < s2->f08; i0++) {
        av1_c2_fn_0021d2b8(s2->f10[i0]);
    }
    if (s2->f10 != 0) {
        av1_c2_fn_0021d348(s2->f10);
    }
    s2->f10 = 0;
    s2->f08 = 0;

    for (i0 = 0; i0 < s2->f0c; i0++) {
        av1_c2_fn_0021d2b8(s2->f14[i0]);
    }
    if (s2->f14 != 0) {
        av1_c2_fn_0021d348(s2->f14);
    }
    s2->f14 = 0;
    s2->f0c = 0;

    if (s2->f04 != 0) {
        av1_c2_fn_0021d348(s2->f04);
        s2->f04 = 0;
    }

    av1_c2_fn_00282b58(s2, a1);
    s4 = av1_c2_fn_002867a0(s2->f18, 0, 0);
    if (s4 == 0) {
        s2->f0c = 0;
        s2->f08 = 0;
        s2->vt->fn5c((u8 *)s2 + s2->vt->d58);
        return 1;
    }
    av1_c2_fn_00286d38(s4, &stack0, 4);
    av1_c2_fn_00286d38(s4, &s2->f08, 4);
    av1_c2_fn_00286d38(s4, &s2->f0c, 4);
    s2->f10 = (void **)av1_c2_fn_0021d208(s2->f08 * 4);
    s2->f14 = (void **)av1_c2_fn_0021d208(s2->f0c * 4);
    for (i1 = 0; i1 < s2->f08; i1++) {
        void **slot;
        u32 off = (u32)i1 * 4U;
        av1_c2_fn_00286d38(s4, &stack4, 4);
#if defined(__mips__)
        slot = (void **)(off + (u32)s2->f10);
#else
        slot = (void **)((u8 *)s2->f10 + off);
#endif
        *slot = av1_c2_fn_0021d208(stack4);
        av1_c2_fn_00286d38(s4, s2->f10[i1], stack4);
    }
    for (i1 = 0; i1 < s2->f0c; i1++) {
        void **slot;
        u32 off = (u32)i1 * 4U;
        av1_c2_fn_00286d38(s4, &stack4, 4);
#if defined(__mips__)
        slot = (void **)(off + (u32)s2->f14);
#else
        slot = (void **)((u8 *)s2->f14 + off);
#endif
        *slot = av1_c2_fn_0021d208(stack4);
        av1_c2_fn_00286d38(s4, s2->f14[i1], stack4);
    }
    s2->f04 = (u8 *)av1_c2_fn_0021d208(s2->f08 * s2->f0c * 2);
    av1_c2_fn_00286d38(s4, &stack4, 4);
    for (i1 = 0; i1 < s2->f08; i1++) {
        for (j = 0; j < s2->f0c; j++) {
            s2->vt->fn74((u8 *)s2 + s2->vt->d70, s4,
                         s2->f04 + (i1 * s2->f0c + j) * 2, stack4, stack0);
        }
    }
    if (s4 != 0) {
        av1_c2_fn_00286720(s4, 3);
    }
    s2->vt->fn5c((u8 *)s2 + s2->vt->d58);
    return 1;
}
