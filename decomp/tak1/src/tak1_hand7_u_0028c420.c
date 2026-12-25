#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_fn_00381908(void *dst, const void *src, u32 n); /* strncpy */
extern s32 av1_fn_00381438(const char *s);                      /* strlen */
extern s32 av1_fn_00385390(const void *a, const void *b, u32 n); /* strncmp */

#define PATH_MAX_LEN 0x100

/* Returns 1 if `path` ends with `name`, after turning the '/' in `name` into '\'. */
s32 func_0028C420(const s8 *name, const s8 *path) {
    s8 want[PATH_MAX_LEN];
    s8 *p;
    s32 i;
    u32 want_len;
    u32 path_len;

    av1_fn_00381908(want, name, PATH_MAX_LEN);
    for (p = want, i = 0; *p != 0 && i < PATH_MAX_LEN; p++, i++) {
        if (*p == '/') {
            *p = '\\';
        }
    }
    want_len = av1_fn_00381438((const char *)want);
    path_len = PATH_MAX_LEN;
    if (path[PATH_MAX_LEN - 1] == 0) {
        path_len = av1_fn_00381438((const char *)path);
    }
    if (path_len < want_len) {
        return 0;
    }
    return av1_fn_00385390(want, path + (path_len - want_len), want_len) == 0;
}
