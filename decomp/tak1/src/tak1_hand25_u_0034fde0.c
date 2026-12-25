#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern const char av1_g_00419b88[];
extern const char av1_g_00419bb0[];
extern const char av1_g_00419bd0[];
extern const char av1_g_00419be8[];
extern const char av1_g_00419c00[];
extern const char av1_g_00419c20[];
/* The text for a result of the sound system. */
const char *func_0034FDE0(s32 result) {
    switch (result) {
    case 0: return av1_g_00419b88;
    case 1: return av1_g_00419bb0;
    case 2: return av1_g_00419bd0;
    case 3: return av1_g_00419be8;
    case 4: return av1_g_00419c00;
    }
    return av1_g_00419c20;
}
