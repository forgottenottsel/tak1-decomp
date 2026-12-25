#include "ps2_types.h"

extern s32 av1_g_0042cc40;
extern s32 av1_g_0042cc48[3];
extern s32 av1_g_0042cc54;

/* Adds the current request to the pending ones. */
void func_00255B08(void) {
    av1_g_0042cc48[av1_g_0042cc54++] = av1_g_0042cc40;
}
