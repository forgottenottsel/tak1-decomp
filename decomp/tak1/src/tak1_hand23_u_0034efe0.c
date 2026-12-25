#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_fn_00287208(s32 archive);
extern const char *av1_fn_00287228(s32 archive, s32 index);
extern s32 av1_fn_0021d208(s32 size);
extern void av1_fn_0034f210(s32 self, const char *path, s32 entry);
extern s32 av1_fn_0034f168(s32 self, s32 archive, const char *path, s32 out);
extern s32 av1_fn_0038131c(char *dst, const char *src);
extern s32 av1_fn_00381438(const char *s);
extern s32 av1_fn_00287250(s32 archive, const char *path, s32 data, s32 size);
extern s32 av1_fn_00381fe8(const char *fmt, ...);
extern const char av1_g_00419b10[];
extern const char av1_g_00419b40[];

typedef struct {
    u8 name[0x20];
    u8 header[0x20]; /* 0x20 */
    s32 handle;      /* 0x40 */
    s32 data;        /* 0x44 */
    s32 size;        /* 0x48 */
} Entry;             /* 0x4c bytes */

typedef struct {
    s32 pad0;
    s32 entries;
    s32 count;
} Bank;

#define ENTRY(bank, i) ((Entry *)PS2_PTR((bank)->entries) + (i))

/* Fills a bank with one entry per file of an archive, and looks up each file's companion whose name ends in 'B'. */
s32 func_0034EFE0(Bank *bank, s32 archive, s32 companions) {
    char path[256];
    s32 i;

    if ((bank->count = av1_fn_00287208(archive)) == 0 ||
        (bank->entries = av1_fn_0021d208(bank->count * (s32)sizeof(Entry))) == 0) {
        return 0;
    }
    for (i = 0; i < bank->count; i++) {
        const char *name = av1_fn_00287228(archive, i);
        av1_fn_0034f210(PS2_ADDR(bank), name, PS2_ADDR(ENTRY(bank, i)));
        ENTRY(bank, i)->handle = -1;
        ENTRY(bank, i)->data = -1;
        if (!av1_fn_0034f168(PS2_ADDR(bank), archive, name, PS2_ADDR(ENTRY(bank, i)->header))) {
            av1_fn_00381fe8(av1_g_00419b10, name);
        } else {
            av1_fn_0038131c(path, name);
            path[av1_fn_00381438(path) - 1] = 'B';
            if (!av1_fn_00287250(companions, path, PS2_ADDR(&ENTRY(bank, i)->data), PS2_ADDR(&ENTRY(bank, i)->size))) {
                av1_fn_00381fe8(av1_g_00419b40, path);
            }
        }
    }
    return 1;
}
