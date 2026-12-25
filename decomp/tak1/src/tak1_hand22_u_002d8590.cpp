#include "ps2_types.h"

enum { TRIES = 10 };

extern "C" {
extern s32 av1_fn_0021a658(s32 name);                 /* the path of a file */
extern void av1_fn_002174f0(const char *format, ...); /* reports a problem */
extern s32 av1_fn_0038ff48(s32 path, s32 flags, s32 mode); /* opens a file; negative when that fails */
extern const char av1_g_00412c50[];
}

/* Opens a file, trying again up to ten times; returns whether it worked. */
extern "C" bool func_002D8590(s32 self, s32 name) {
    s32 tries = 0;
    s32 file;
    (void)self;
    while ((file = av1_fn_0038ff48(av1_fn_0021a658(name), 0, 0)) < 0 && tries++ < TRIES) {
        av1_fn_002174f0(av1_g_00412c50, av1_fn_0021a658(name));
    }
    return file >= 0;
}
