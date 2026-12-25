#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern u16 av1_fn_00253cd0(s32 table, s32 id);
extern s32 av1_fn_00253cc0(void);
extern u8 av1_g_004374b0[];
extern void av1_fn_0024d578(s32 ctx, u32 which, s32 val);
extern void av1_fn_0024d7e0(s32 row, s32 col);

typedef struct {
    s16 id;
    u8 pad2[2];
    u8 a, b, c;
    u8 flags;
    u8 pad8[0x20];
} H2Ent;

typedef struct {
    u8 col[4];
    u8 count;
    u8 pad5;
    H2Ent ent[1];
} H2Tab;

void func_00254528(s32 tab) {
    H2Tab *t = (H2Tab *)PS2_PTR(tab);
    H2Ent *e = t->ent;
    s32 i;
    for (i = 0; i < t->count; i++, e++) {
        if (e->flags & 0x10) {
            s32 g = PS2_ADDR(av1_g_004374b0);
            e->id = *(u16 *)PS2_PTR(g + 4);
        } else
            e->id = av1_fn_00253cd0(av1_fn_00253cc0(), e->id);
        av1_fn_0024d578(0, 1, e->id);
        av1_fn_0024d7e0(0, 3);
        av1_fn_0024d578(0, 3, e->a);
        av1_fn_0024d7e0(0, 4);
        av1_fn_0024d578(0, 4, e->b);
        av1_fn_0024d7e0(0, 5);
        av1_fn_0024d578(0, 5, e->c);
    }
    if (t->count) {
        t->col[0] = (t->col[0] + 1) >> 1;
        t->col[1] = (t->col[1] + 1) >> 1;
        t->col[2] = (t->col[2] + 1) >> 1;
    }
    t->col[3] = (t->col[3] + 1) >> 1;
}
