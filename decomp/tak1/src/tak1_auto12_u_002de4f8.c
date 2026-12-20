#include "ps2_types.h"

typedef struct {
    s32 a;
    s32 b;
} Pair_002de4f8;

typedef struct {
    u8 pad0[2];
    u16 flags;
    u8 pad4[0x74];
    s32 cur;
    s32 cur2;
    u8 pad80[0x128];
    Pair_002de4f8 pr[3];
    s32 tab[4];
} Obj_002de4f8;

void func_002DE4F8(u8 *a0, Obj_002de4f8 *a1, s32 i) {
    if (a1->pr[i].b != 0) {
        a1->cur = a1->pr[i].b;
        a1->flags |= 4;
    } else {
        a1->cur = a1->pr[i].a;
        a1->flags &= ~4;
    }
    a1->cur2 = a1->tab[i];
    *(s32 *)(a0 + 0x174) = i;
}
