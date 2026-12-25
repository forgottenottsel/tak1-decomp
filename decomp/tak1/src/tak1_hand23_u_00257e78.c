#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

enum { PORT_MODE = 6 };

extern s32 av1_gp_004289e0;
extern s32 av1_gp_00428afc;
extern s32 av1_g_0042cbe8[];
extern void av1_fn_00398068(s32 index, s32 on, s32 mode);
#define LISTENERS av1_g_0042cbe8

/* Removes a listener and closes the gap it leaves. */
void func_00257E78(const s32 *listener) {
    s32 from, to = 0;
    for (from = 0; from < av1_gp_004289e0; from++) {
        if (LISTENERS[from] != PS2_ADDR(listener)) {
            if (from != to) LISTENERS[to] = LISTENERS[from];
            to++;
        }
    }
    if (to != av1_gp_004289e0) {
        s32 mode = *listener;
        av1_gp_00428afc = 1;
        av1_gp_004289e0 = to;
        av1_fn_00398068(to, 0, mode & PORT_MODE);
    }
}
