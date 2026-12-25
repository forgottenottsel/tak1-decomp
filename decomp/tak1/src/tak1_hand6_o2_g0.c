#include "ps2_types.h"

extern const s8 av1_g_00424b50[];
extern const s8 av1_g_00424b58[];
extern s32 av1_fn_00385390(const s8 *a, const s8 *b, u32 n);

/* Prefixes: av1_g_00424b50 is "env", av1_g_00424b58 is "abt". */
/* Copies up to 8 characters of a name, after skipping blanks, underscores and "env"/"abt" prefixes;
   the copy stops at a blank or an opening parenthesis. */
void func_00193CE8(const s8 *src, s8 *out) {
    s32 i;

    while (1) {
        if (*src == ' ') {
            src++;
        } else if (*src == '_') {
            src++;
        } else if (av1_fn_00385390(av1_g_00424b50, src, 3) == 0 || av1_fn_00385390(av1_g_00424b58, src, 3) == 0) {
            src += 3;
        } else {
            break;
        }
    }
    for (i = 0; i < 8 && *src != 0 && *src != ' ' && *src != '('; i++) {
        out[i] = *src++;
    }
    out[i] = 0;
}
