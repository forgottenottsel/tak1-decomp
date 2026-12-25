#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern void *av1_fn_0021d208(s32 size);
extern void av1_fn_0021d348(void *p);
extern void av1_fn_0022ceb0(void *s);
extern void av1_fn_00380ef8(void *dst, const char *src);
extern void *av1_fn_0038131c(void *dst, const char *src);
extern s32 av1_fn_00381438(const char *s);
extern const char av1_g_00428568[];

s32 func_0022CFE8(void *self, const char *path, char **out) {
    (void)self;
    if (*out != 0) av1_fn_0021d348(*out);
    *out = 0;
    if (path != 0) {
        while (*path == ' ') path++;
        if (*path == 0) return 0;
        *out = av1_fn_0021d208(av1_fn_00381438(path) + 2);
        if (*out == 0) return 0;
        av1_fn_0038131c(*out, path);
        av1_fn_0022ceb0(*out);
        if ((*out)[av1_fn_00381438(*out) - 1] != '\\') av1_fn_00380ef8(*out, av1_g_00428568);
    }
    return 1;
}
