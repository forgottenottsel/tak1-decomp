#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

enum { LOWER_CASE = 2 };

extern "C" {
extern const char av1_g_0041e8a9[]; /* the kind of each character, as in ctype.h */
extern s32 av1_fn_00381438(const char *text);
}

/* toupper as newlib defines it. */
#define TO_UPPER(character) __extension__ ({ s32 c_ = (character); (*(c_ + av1_g_0041e8a9) & LOWER_CASE) ? c_ - 'a' + 'A' : c_; })

/* Writes a path the way the disc wants it: no leading "./" or "/", backslashes, capitals. */
extern "C" void func_00219590(const char *path, char *out) {
    s32 i;
    s32 length;
    if (path[0] == '.' && (path[1] == '\\' || path[1] == '/')) {
        path += 2;
    } else if (path[0] == '\\' || path[0] == '/') {
        path++;
    }
    length = av1_fn_00381438(path);
    for (i = 0; i < length; i++) {
        if (path[i] == '/') {
            out[i] = '\\';
        } else {
            out[i] = TO_UPPER(path[i]);
        }
    }
    out[i] = 0;
}
