#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern u8 av1_g_004374b0[];

typedef struct { u8 pad[0x14]; u8 flag; u8 pad2[3]; } H6Ent;
typedef struct { u8 pad[0x98]; s32 ent[3]; s32 cnt[3]; } H6Tab;

s32 func_00254E58(s32 a0)
{
    H6Tab *t = (H6Tab *)av1_g_004374b0;
    H6Ent *p = (H6Ent *)PS2_PTR(t->ent[a0]);
    H6Ent *q;
    s32 i;
    if (p == 0) {
        return 0;
    }
    q = p;
    for (i = 0; i < t->cnt[a0]; i++) {
        if (q->flag != 0) {
            q->flag = 0;
            return i | 0x8000;
        }
        q++;
    }
    return 0;
}
