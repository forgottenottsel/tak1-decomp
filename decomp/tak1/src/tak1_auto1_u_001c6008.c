#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct {
    s32 total;
    u8 pad[0x10];
    u32 a;
    u32 b;
    s32 na;
    s32 nb;
} G_001C6008;

s32 func_001C6008(G_001C6008 *g, s32 *a, s32 *b) {
    if (g->a != 0 || a == 0 || g->b != 0 || b == 0) {
        return 0;
    }
    g->a = PS2_ADDR(a);
    g->b = PS2_ADDR(b);
    g->na = *a;
    g->nb = *b;
    g->total = g->na * g->nb;
    return 1;
}
