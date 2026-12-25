#include "ps2_types.h"
#include "ps2_vu0_mmi.h"
extern s32 av1_fn_00380c84(s32 dst, s32 src, s32 n);
typedef struct { s32 id; s32 src[4]; s32 len[4]; } Ent;
typedef struct { s32 ents; s32 count; } Tab;

static __inline__ Ent *get(Tab *t, s32 i) {
    if (i < 0) i = t->count - 1;
    else if (i >= t->count) return 0;
    return (Ent *)PS2_PTR(t->ents) + i;
}

s32 func_00153430(u8 *a0, s32 a1, s32 a2) {
    Ent *e;
    s32 i;
    s32 total;
    if (a0[4] == 0) return 0;
    e = get((Tab *)PS2_PTR(*(s32 *)a0), a1);
    total = 0; for (i = 0; i < 4; i++) { if (e->len[i] != 0) { av1_fn_00380c84(a2, e->src[i], e->len[i]); a2 += e->len[i]; } total += e->len[i]; }
    return total;
}
