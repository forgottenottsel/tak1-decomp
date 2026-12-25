#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

enum { WANTS_PORT = 1, PORT_MODE = 6, PORTS = 4 };

extern s32 av1_gp_004289e0;
extern s32 av1_gp_00428afc;
extern s32 av1_g_0042cbe8[4];
extern void av1_fn_00398068(s32 index, s32 on, s32 mode);
#define LISTENERS av1_g_0042cbe8

/* Adds a listener that wants a port, if there is room. */
void func_00257E10(const s32 *listener) {
    if (av1_gp_004289e0 < PORTS && (*listener & WANTS_PORT)) {
        LISTENERS[av1_gp_004289e0] = PS2_ADDR(listener);
        av1_gp_00428afc = 1;
        av1_fn_00398068(av1_gp_004289e0, 1, *listener & PORT_MODE);
        av1_gp_004289e0++;
    }
}
