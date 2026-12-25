#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct E {
    u8 pad[0x14];
    u32 f;
} E;

typedef struct G440F30 {
    u8 pad[0x24];
    s32 arr; /* E * */
    s32 count;
} G440F30;

extern u8 av1_g_00440f30[];
#define G ((G440F30 *)av1_g_00440f30)
extern void av1_fn_00298cc0(void *a0);

void *func_002AEE68(void) {
    s32 i;
    for (i = 0; i < G->count; i++) {
        if ((s32)((E *)PS2_PTR(G->arr))[i].f >= 0) {
            av1_fn_00298cc0(&((E *)PS2_PTR(G->arr))[i]);
            ((E *)PS2_PTR(G->arr))[i].f |= 0x80000000U;
            return &((E *)PS2_PTR(G->arr))[i];
        }
    }
    return 0;
}
