#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

/* 0x1380e8: loads a level: its archive, its materials, and the names by which its paths are sorted into kinds. */

typedef struct {
    s16 delta;
    s16 pad;
    s32 fn;
} VtEntry;

typedef struct {
    u8 pad_00[0x28];
    VtEntry show;       /* 0x28 */
} ScreenVtable;

typedef struct {
    s32 vtable;         /* 0x00 */
} Screen;

typedef struct {
    u8 pad_00[0x10];
    s32 archive;        /* 0x10 */
} Loader;

typedef struct {
    s32 unk_00;
    s32 number;         /* 0x04 */
} Level;

typedef struct {
    u8 pad_00[0x21c];
    s32 level;          /* 0x21c */
} Session;

typedef struct {
    u8 pad_00[0x34];
    u8 changed;         /* 0x34 */
} Lights;

extern s32 av1_g_0042861c;  /* the game */
extern s32 av1_g_0042a1f0;  /* names of the paths of the level */
extern s32 av1_g_0042a8fc;  /* Screen */
extern s32 av1_g_0042ac60;
extern s32 av1_g_0042ae88;
extern s32 av1_g_0042ae8c;
extern u8 av1_g_00444350[]; /* Loader */
extern u8 av1_g_00440c20[]; /* Lights */
extern const char av1_g_003f1d28[] __attribute__((aligned(8)));
extern const u8 av1_g_00420c40[]; /* "1000" */
extern const u8 av1_g_00422050[]; /* "asphalt" */
extern const u8 av1_g_00422058[];
extern const u8 av1_g_00422060[];
extern const u8 av1_g_00422070[];
extern const u8 av1_g_00422078[];
extern const u8 av1_g_00422080[];
extern const u8 av1_g_00422088[];
extern const u8 av1_g_00422090[];
extern const u8 av1_g_004220a0[];
extern const u8 av1_g_004220a8[];
extern const u8 av1_g_004220b8[];
extern const u8 av1_g_004220c0[];
extern const u8 av1_g_004220c8[];
extern const u8 av1_g_004220d8[];
extern const u8 av1_g_004220e0[];
extern const u8 av1_g_004220e8[];
extern const u8 av1_g_004220f0[];
extern const u8 av1_g_004220f8[];
extern const u8 av1_g_00422108[];
extern const u8 av1_g_00422118[];
extern const u8 av1_g_00422128[];
extern const u8 av1_g_00422138[];
extern const u8 av1_g_00422148[];
extern const u8 av1_g_00422150[];
extern const u8 av1_g_00422158[];
extern void av1_fn_001386d0(void *self, char *path); /* the folder of the level */
extern const char *av1_fn_00139320(void *self); /* the name of the level */
extern void *av1_fn_00380ef8(char *text, const char *more);
extern s32 av1_fn_002c45d8(void *loader, const char *path, s32 a2);
extern s32 av1_fn_00232e90(s32 game, s32 archive);
extern void av1_fn_002f4b50(s32 self, s32 archive, const char *name);
extern s32 av1_fn_002f4558(s32 self, s32 table);
extern void av1_fn_002e7740(s32 self, const void *name);
extern s32 av1_fn_0028d5c0(s32 type, const void *version, s32 archive, s32 a3);
extern void av1_fn_002d2bb0(void);
extern s32 av1_fn_002d2be0(void); /* the list of all paths */
extern s32 av1_fn_002d2c28(s32 paths, const void *prefix, s32 kinds, s32 on); /* paths whose name starts so are of these kinds */
extern s32 av1_fn_002d2dc0(s32 paths, s32 names);
extern void av1_fn_0028f898(void *lights);

static __inline__ s32 screen_show(Screen *screen, s32 what) {
    const VtEntry *v = &((const ScreenVtable *)PS2_PTR(screen->vtable))->show;
    return PS2_CALLFN(s32, (s32, s32), v->fn)(PS2_ADDR(screen) + v->delta, what);
}

s32 func_001380E8(Session *self) {
    char path[0x100];
    char name[0x100];
    Loader *loader;
    Lights *lights;

    av1_fn_001386d0(self, path);
    av1_fn_00380ef8(path, av1_fn_00139320(self));
    screen_show((Screen *)PS2_PTR(av1_g_0042a8fc), 0);
    loader = (Loader *)(void *)av1_g_00444350;
    if (!av1_fn_002c45d8(loader, path, 0) || !av1_fn_00232e90(av1_g_0042861c, loader->archive)) return 0;
    __builtin_memcpy(name, av1_g_003f1d28, 20);
    av1_fn_002f4b50(av1_g_0042ae8c, loader->archive, name);
    av1_fn_002f4558(av1_g_0042ae88, av1_g_0042ae8c);
    av1_fn_002e7740(av1_g_0042ac60, av1_g_00422050);
    av1_g_0042a1f0 = av1_fn_0028d5c0(0x203, av1_g_00420c40, loader->archive, 0);
    av1_fn_002d2bb0();
    switch (((Level *)PS2_PTR(self->level))->number) {
    case 13:
    case 17:
        av1_fn_002d2c28(av1_fn_002d2be0(), av1_g_00422058, 0x10, 1); /* "rail" */
        av1_fn_002d2c28(av1_fn_002d2be0(), av1_g_00422060, 0x20, 1); /* "TheRightWay" */
        break;
    case 4:
        av1_fn_002d2c28(av1_fn_002d2be0(), av1_g_00422070, 0x200, 1); /* "ppath" */
        break;
    case 5:
        av1_fn_002d2c28(av1_fn_002d2be0(), av1_g_00422078, 0x10, 1); /* "fish" */
        av1_fn_002d2c28(av1_fn_002d2be0(), av1_g_00422080, 0x20, 1); /* "camera" */
        break;
    case 21:
        av1_fn_002d2c28(av1_fn_002d2be0(), av1_g_00422088, 0x10, 1); /* "BatTomb" */
        av1_fn_002d2c28(av1_fn_002d2be0(), av1_g_00422078, 0x20, 1); /* "fish" */
        av1_fn_002d2c28(av1_fn_002d2be0(), av1_g_00422090, 0x40, 1); /* "SnakeTomb" */
        break;
    case 15:
    case 24:
        av1_fn_002d2c28(av1_fn_002d2be0(), av1_g_004220a0, 0x10, 1); /* "SB_" */
        break;
    case 26:
        av1_fn_002d2c28(av1_fn_002d2be0(), av1_g_00422078, 0x10, 1); /* "fish" */
        break;
    case 25:
        av1_fn_002d2c28(av1_fn_002d2be0(), av1_g_004220a8, 0x10, 1); /* "fishpath" */
        break;
    case 9:
        av1_fn_002d2c28(av1_fn_002d2be0(), av1_g_004220b8, 0x10, 1); /* "canyon" */
        break;
    case 39:
        av1_fn_002d2c28(av1_fn_002d2be0(), av1_g_004220c0, 0x10, 1); /* "holojon" */
        break;
    case 10:
        av1_fn_002d2c28(av1_fn_002d2be0(), av1_g_004220b8, 0x10, 1); /* "canyon" */
        av1_fn_002d2c28(av1_fn_002d2be0(), av1_g_004220c0, 0x20, 1); /* "holojon" */
        break;
    case 6:
        av1_fn_002d2c28(av1_fn_002d2be0(), av1_g_004220c8, 0x10, 1); /* "gm_guardpath" */
        av1_fn_002d2c28(av1_fn_002d2be0(), av1_g_004220b8, 0x20, 1); /* "canyon" */
        av1_fn_002d2c28(av1_fn_002d2be0(), av1_g_004220d8, 0x40, 1); /* "trigger" */
        av1_fn_002d2c28(av1_fn_002d2be0(), av1_g_00422078, 0x80, 1); /* "fish" */
        av1_fn_002d2c28(av1_fn_002d2be0(), av1_g_004220e0, 0x100, 1); /* "Camera" */
        break;
    case 7:
        av1_fn_002d2c28(av1_fn_002d2be0(), av1_g_004220c8, 0x10, 1); /* "gm_guardpath" */
        av1_fn_002d2c28(av1_fn_002d2be0(), av1_g_004220b8, 0x20, 1); /* "canyon" */
        av1_fn_002d2c28(av1_fn_002d2be0(), av1_g_004220d8, 0x40, 1); /* "trigger" */
        av1_fn_002d2c28(av1_fn_002d2be0(), av1_g_00422078, 0x80, 1); /* "fish" */
        av1_fn_002d2c28(av1_fn_002d2be0(), av1_g_004220e0, 0x100, 1); /* "Camera" */
        break;
    case 8:
    case 40:
        av1_fn_002d2c28(av1_fn_002d2be0(), av1_g_004220c8, 0x10, 1); /* "gm_guardpath" */
        break;
    case 14:
        av1_fn_002d2c28(av1_fn_002d2be0(), av1_g_004220e8, 0x10, 1); /* "path" */
        break;
    case 38:
        av1_fn_002d2c28(av1_fn_002d2be0(), av1_g_004220e8, 0x10, 1); /* "path" */
        av1_fn_002d2c28(av1_fn_002d2be0(), av1_g_00422070, 0x20, 1); /* "ppath" */
        break;
    case 18:
        av1_fn_002d2c28(av1_fn_002d2be0(), av1_g_004220f0, 0x10, 1); /* "SV_" */
        break;
    case 12:
    case 16:
    case 20:
    case 45:
        av1_fn_002d2c28(av1_fn_002d2be0(), av1_g_004220e8, 0x10, 1); /* "path" */
        break;
    case 11:
        av1_fn_002d2c28(av1_fn_002d2be0(), av1_g_004220f8, 0x10, 1); /* "dancepath" */
        break;
    case 19:
        av1_fn_002d2c28(av1_fn_002d2be0(), av1_g_00422108, 0x10, 1); /* "jujupath" */
        av1_fn_002d2c28(av1_fn_002d2be0(), av1_g_00422118, 0x20, 1); /* "tlaloc_path" */
        av1_fn_002d2c28(av1_fn_002d2be0(), av1_g_00422128, 0x40, 1); /* "tlaCamera" */
        break;
    case 3:
    case 46: /* no paths of their own */
        break;
    }
    av1_fn_002d2c28(av1_fn_002d2be0(), av1_g_00422138, 0x1, 1); /* "platform" */
    av1_fn_002d2c28(av1_fn_002d2be0(), av1_g_00422148, 0x2, 1); /* "water" */
    av1_fn_002d2c28(av1_fn_002d2be0(), av1_g_00422150, 0x4, 1); /* "GM-" */
    av1_fn_002d2c28(av1_fn_002d2be0(), av1_g_00422158, 0x8, 1); /* "GM_" */
    av1_fn_002d2dc0(av1_fn_002d2be0(), av1_g_0042a1f0);
    lights = (Lights *)(void *)av1_g_00440c20;
    av1_fn_0028f898(lights);
    lights->changed = 0;
    return 1;
}
