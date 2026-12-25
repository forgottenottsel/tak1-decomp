#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern const u8 av1_g_0041e8a9[]; /* character classes */
extern const char av1_g_0042b808[]; /* ".XML" */
extern const char av1_g_0042b810[]; /* ".dbx" */
extern const char av1_g_0042b818[]; /* "1000", the format version */
extern void *av1_fn_0038131c(void *to, const void *from);
extern u32 av1_fn_00381438(const void *text);
extern void *av1_fn_003854b0(const void *text, const void *part);
extern void *av1_fn_00380ef8(void *to, const void *from);
extern s32 av1_fn_0028c110(const void *name, s32 a1, s32 a2);
extern s32 av1_fn_0028d5c0(s32 kind, const void *version, s32 stream, s32 a3);
extern void av1_fn_0028d070(s32 stream, s32 tree);
extern s32 av1_fn_002867a0(const void *name, s32 mode, s32 a2);
extern s32 av1_fn_00330e98(s32 file, s32 keep);
extern void av1_fn_00286720(s32 file, s32 how);

#define CT_LOWER 2

static __inline__ s32 to_upper(s32 c) { return av1_g_0041e8a9[c] & CT_LOWER ? c - 0x20 : c; }

static __inline__ s32 load_text(const void *path) {
    s32 tree;
    s32 file = av1_fn_002867a0(path, 0, 0);
    if (!file) {
        return 0;
    }
    tree = av1_fn_00330e98(file, 1);
    av1_fn_00286720(file, 3);
    return tree;
}
static __inline__ s32 load_binary(s32 stream) {
    s32 tree = av1_fn_0028d5c0(0x400, av1_g_0042b818, stream, 0);
    if (tree) {
        av1_fn_0028d070(stream, tree);
    }
    return tree;
}

/* Loads an XML tree: from the binary file of the same name (.dbx) if there is one, else from the text. */
s32 func_00330F20(const void *path) {
    s8 name[200];
    s8 *extension;
    s32 stream;
    s32 tree;
    u32 i;

    av1_fn_0038131c(name, path);
    for (i = 0; i < av1_fn_00381438(name); i++) {
        name[i] = to_upper(name[i]);
    }
    extension = av1_fn_003854b0(name, av1_g_0042b808);
    if (extension) {
        *extension = 0;
    }
    av1_fn_00380ef8(name, av1_g_0042b810);
    stream = av1_fn_0028c110(name, 0, 0);
    if (stream) {
        tree = load_binary(stream);
    } else {
        tree = load_text(path);
    }
    return tree;
}
