#include "ps2_types.h"

extern s32 av1_fn_00381438(const char *s);

s32 av1_g50_00287628(const char *s) {
    s32 i = av1_fn_00381438(s) - 1;
    while (i > 0 && s[i] != '\\') {
        if (s[i] == '.') {
            return 1;
        }
        i--;
    }
    return 0;
}
