#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern volatile s32 av1_g_003e7b94[]; /* whether the callback's thread runs */
extern volatile s32 av1_g_003e7bd4[]; /* the call it is to make; -1 to end */
extern volatile s32 av1_g_003e7ba0[]; /* the semaphore it waits for */
extern volatile s32 av1_g_003e7ba8[];
extern volatile s32 av1_g_003e7bac[];
extern s32 av1_fn_0038b470(s32 sema);     /* deletes a semaphore */
extern s32 av1_fn_0038b480(s32 sema);     /* wakes who waits for it */
extern s32 av1_fn_00390218(void);         /* interrupts off */
extern s32 av1_fn_00390260(void);         /* and on */
extern void av1_fn_0038d5f8(u32 command); /* no longer listens to it */

/* Ends the use of the disc drive. */
void func_0036AB78(void) {
    if (av1_g_003e7b94[0]) {
        av1_g_003e7bd4[0] = -1;
        av1_fn_0038b480(av1_g_003e7ba0[0]);
    }
    av1_fn_0038b470(av1_g_003e7ba8[0]);
    av1_fn_0038b470(av1_g_003e7bac[0]);
    av1_fn_0038b470(av1_g_003e7ba0[0]);
    av1_fn_00390218();
    av1_fn_0038d5f8(0x80000012U);
    av1_fn_00390260();
}
