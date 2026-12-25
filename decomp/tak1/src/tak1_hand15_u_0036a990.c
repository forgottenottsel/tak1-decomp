#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern volatile s32 av1_g_003e7b94;
extern volatile s32 av1_g_003e7ba0;
extern volatile s32 av1_g_003e7ba8;
extern volatile s32 av1_g_003e7bb0;
extern volatile s32 av1_g_003e7bd4;
extern volatile s32 av1_g_003e7bd8;
extern s32 av1_g_00456880;
extern s32 av1_fn_0038b490(s32 semaphore);

/* Notes the state that the I/O processor reported and wakes the thread that waits for it. */
void func_0036A990(const volatile s32 *state) {
    av1_g_003e7bd4 = *state;
    av1_g_003e7bd8 = av1_g_003e7bd4;
    if (av1_g_003e7bd4 == 11) {
        av1_g_003e7bd4 = 0;
        av1_g_003e7bb0 = 0;
        return;
    }
    av1_fn_0038b490(av1_g_003e7ba8);
    if (av1_g_003e7b94 && av1_g_00456880) {
        av1_fn_0038b490(av1_g_003e7ba0);
    } else {
        av1_g_003e7bb0 = 0;
    }
    av1_g_003e7bd4 = 0;
}
