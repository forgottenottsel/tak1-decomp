#include "ps2_types.h"

extern s32 av1_g_003e5570[];

s32 *av1_g50_00220e30(s32 a0) {
    return &av1_g_003e5570[a0 % 6];
}
