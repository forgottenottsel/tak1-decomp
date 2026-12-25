#include "ps2_types.h"


extern s32 av1_g_00440fac[]; /* current mode */

/* Tells whether the item of the given kind is available in the current mode. */
s32 func_002AF1C8(s32 kind) {
    switch (av1_g_00440fac[0]) {
    case 0:
    default: return 1;
    case 1: return kind == 1;
    case 2: return kind == 2;
    case 3: return kind == 0;
    case 4: return kind == 3;
    }
}
