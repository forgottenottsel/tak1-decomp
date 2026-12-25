#include "ps2_types.h"

extern const char av1_g_00412c98[];
extern const char av1_g_00412cb8[];
extern const char av1_g_00412cd8[];
extern const char av1_g_00412d00[];
extern const char av1_g_00412d28[];
extern s32 av1_gp_0042a9a8;
extern s32 av1_gp_0042a9ac;
extern void av1_fn_002d8620(const char *text);
extern void av1_fn_0038b380(void);
extern void av1_fn_0038f2a8(s32 file);
extern void av1_fn_00390530(const char *program, s32 argc, void *argv);

/* Thread that waits for the power button, closes the debug files and starts the monitor program. */
void func_002D86A0(void) {
    av1_fn_002d8620(av1_g_00412c98);
    av1_fn_0038b380();
    av1_fn_002d8620(av1_g_00412cb8);
    av1_fn_002d8620(av1_g_00412cd8);
    if (av1_gp_0042a9ac >= 0) {
        av1_fn_0038f2a8(av1_gp_0042a9ac);
    }
    av1_fn_002d8620(av1_g_00412d00);
    if (av1_gp_0042a9a8 >= 0) {
        av1_fn_0038f2a8(av1_gp_0042a9a8);
    }
    av1_fn_00390530(av1_g_00412d28, 0, (void *)0);
}
