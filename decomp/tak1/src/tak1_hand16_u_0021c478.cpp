#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern "C" {
extern char *av1_fn_0038102c(const char *text, s32 character);
extern s32 av1_fn_00381438(const char *text);
}

/* Takes every space out of a text. */
extern "C" void func_0021C478(char *text) {
    char *space;
    while ((space = av1_fn_0038102c(text, ' ')) != 0) {
        s32 length = av1_fn_00381438(space);
        for (s32 i = 0; i < length; i++) space[i] = space[i + 1];
    }
}
