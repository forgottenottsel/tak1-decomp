#include "ps2_types.h"
#include "ps2_vu0_mmi.h"
extern s32 av1_gp_00420af8;
extern u8 av1_g_00409140[];
struct Entry { s32 ptr; s32 key; s32 pad; };
void *func_0010CB50(s32 a0, s32 a1) {
    s32 i;
    (void)a0;
    for (i = 0; i < av1_gp_00420af8; i++) {
        if (a1 == ((struct Entry *)av1_g_00409140)[i].key) {
            break;
        }
    }
    if (i == av1_gp_00420af8) {
        return 0;
    }
    return PS2_PTR(((struct Entry *)av1_g_00409140)[i].ptr);
}
