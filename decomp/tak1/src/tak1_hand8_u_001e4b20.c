#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { u8 p0[0xc]; s32 id; } Qu;
typedef struct { u8 p0[0x11c]; Qu q; } Ch;
static __inline__ s32 qid(Qu *q) { return q->id; }
typedef struct { u8 p0[0x104]; u32 fl; u8 p1[0x20]; s32 cur; u8 p2[0x30]; s32 fd; u8 p3[8]; s32 an; } Sc;
typedef struct { s32 s; s32 t; u32 lim; s32 cin; s32 done; } Ar;
typedef struct { s32 a; } Wk;
extern s32 av1_g_0042cb10;
extern s32 av1_fn_00289430(void *a0);
extern s32 av1_fn_00298c70(s32 a0, s32 a1);
extern void av1_fn_001be308(void *a0, s32 a1);
extern s32 av1_fn_002be8c8(s32 a0, s32 a1);
extern void av1_fn_001c0c48(void *a0, s32 a1);
extern void av1_fn_0021f948(void);
extern void av1_fn_0021f800(s32 a0);
extern s32 av1_fn_002c2848(s32 a0);
extern u32 av1_fn_002c1660(void *a0);
extern void av1_fn_001be468(void *a0, s32 a1);

void func_001E4B20(void) {
    Wk *c = (Wk *)PS2_PTR(av1_g_0042cb10);
    Ar *a = (Ar *)PS2_PTR(c->a);
    Sc *s = (Sc *)PS2_PTR(a->s);
    u8 *t = (u8 *)PS2_PTR(a->t);
    u32 lim = a->lim;
    s8 *done = (s8 *)PS2_PTR(a->done);
    s32 fl;
    if (av1_fn_00289430(s) == 0) {
        s32 id;
        if (((Ar *)PS2_PTR(c->a))->cin != 0) {
            id = av1_fn_00298c70(s->an, 0x3e8002c);
            fl = 1;
        } else {
            id = av1_fn_00298c70(s->an, 0x3e8002d);
            fl = 0;
        }
        av1_fn_001be308(t, fl ^ 1);
        while (av1_fn_002c2848(s->fd) == 0 && qid(&((Ch *)PS2_PTR(*(s32 *)(t + 0xa4)))->q) == id && av1_fn_002c1660(&((Ch *)PS2_PTR(*(s32 *)(t + 0xa4)))->q) < lim) {
            s16 k = av1_fn_002be8c8(*(s32 *)(t + 0xa4), 0);
            k &= ~0xff;
            if (k != 0x100 && k != 0x700) {
                if (((Ch *)PS2_PTR(*(s32 *)(t + 0xa4)))->q.id == id) av1_fn_001c0c48(t, -1);
                *done = 0;
                av1_fn_0021f948();
            }
            av1_fn_0021f800(1);
        }
        if (s->cur == id && *(s32 *)PS2_PTR(*(s32 *)(t + 0x3e48) + 0x318) == 0) {
            av1_fn_001be468(t, fl);
            s->fl |= 0x2000;
        }
    }
    *done = 0;
    av1_fn_0021f948();
}
