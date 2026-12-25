#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { s32 w[2]; } FileInfo;       /* where a loaded file is and how long it is */
typedef struct { f32 x, y, z, w; } Vec4;
typedef struct { s32 address; } Ref;           /* pointer to an object */
typedef struct { Ref items[2]; s32 count; } RefList;
typedef struct { u8 pad00[4]; s32 level; } Settings;
typedef struct { u8 bytes[0xf0]; } PlayerBuffer;
typedef struct { u8 pad00[0xac]; u8 active; } Player;
typedef struct {
    u8 pad000[0x20];
    u8 shared[0x20];       /* 0x020 */
    Vec4 position[2];      /* 0x040 */
    f32 heading[2];        /* 0x060 */
    u8 pad068[0x1b4];
    s32 settings;          /* 0x21c */
    u8 pad220[0x2c];
    RefList players;    /* 0x24c */
    u8 pad258[8];
    RefList files;      /* 0x260 */
} Game;

extern s32 av1_gp_00421ac8[2];     /* model names */
extern s32 av1_g_003ded38[][7]; /* the levels: 0x1c bytes each, the sixth word is a prefix for model names or 0 */
extern char av1_g_00422308[] __attribute__((aligned(8))); /* "players\" */
extern s32 av1_g_0042820c;         /* per-player buffers of 0xf0 bytes */
extern s32 av1_g_0042ad84;         /* the world */
extern u8 av1_g_00444350[];        /* file system */
extern void *av1_fn_0021d158(s32 size);
extern char *av1_fn_0038131c(char *to, const char *from); /* strcpy */
extern char *av1_fn_00380ef8(char *to, const char *from); /* strcat */
extern s32 av1_fn_002c4438(void *files, const char *folder);
extern s32 av1_fn_002c4528(void *files);
extern void *av1_fn_002c4608(void *files, const char *name, s32 a2, s32 a3);
extern void *av1_fn_001c2710(void *self);
extern void av1_fn_001c2730(void *self, s32 a1, s32 a2, s32 a3);
extern s32 av1_fn_001227f0(s32 index);
extern void *av1_fn_001b5118(void *self);
extern s32 av1_fn_001b5758(void *self, const char *name, const char *folder, void *info, s32 a4, void *a5, s32 index, void *shared, void *buffer);
extern void av1_fn_001bad48(void *self, ps2_u128 position, f32 heading);
extern void av1_fn_001c1928(void *self, ps2_u128 position, f32 heading);
extern void av1_fn_002f1938(s32 world, s32 player);

static __inline__ Ref *item_at(RefList *list, s32 index) {
    return &list->items[index];
}

static __inline__ ps2_u128 load(const Vec4 *v) {
    return *(const ps2_u128 *)v;
}

/* Loads the model of the next player and puts the player in the world. */
s32 func_0013B060(Game *self, s32 model, s32 a2) {
    char folder[256];
    char name[128];
    const char *model_name = (const char *)PS2_PTR(av1_gp_00421ac8[model]);
    void *file;
    void *pad;

    __builtin_memcpy(folder, av1_g_00422308, sizeof("players\\"));
    av1_fn_00380ef8(folder, model_name);
    av1_fn_002c4438(av1_g_00444350, folder);

    name[0] = 0;
    {
        s32 prefix = av1_g_003ded38[((Settings *)PS2_PTR(self->settings))->level][5];
        if (prefix != 0) av1_fn_0038131c(name, (const char *)PS2_PTR(prefix));
    }
    av1_fn_00380ef8(name, model_name);
    file = av1_fn_002c4608(av1_g_00444350, name, 0, 0);

    item_at(&self->files, self->files.count)->address = PS2_ADDR(av1_fn_0021d158(8));
    *(FileInfo *)PS2_PTR(item_at(&self->files, self->files.count)->address) = *(FileInfo *)file;

    pad = av1_fn_001c2710(av1_fn_0021d158(0xc));
    av1_fn_001c2730(pad, av1_fn_001227f0(self->players.count), 1, 1);

    item_at(&self->players, self->players.count)->address = PS2_ADDR(av1_fn_001b5118(av1_fn_0021d158(0x4710)));
    av1_fn_001b5758(PS2_PTR(item_at(&self->players, self->players.count)->address), name, folder, file, a2, pad, self->players.count, self->shared,
                    &((PlayerBuffer *)PS2_PTR(av1_g_0042820c))[self->players.count]);
    av1_fn_001bad48(PS2_PTR(item_at(&self->players, self->players.count)->address), load(&self->position[self->players.count]), self->heading[self->players.count]);
    av1_fn_001c1928(PS2_PTR(item_at(&self->players, self->players.count)->address), load(&self->position[self->players.count]), self->heading[self->players.count]);
    av1_fn_002c4528(av1_g_00444350);
    ((Player *)PS2_PTR(item_at(&self->players, self->players.count)->address))->active = 1;
    av1_fn_002f1938(av1_g_0042ad84, item_at(&self->players, self->players.count)->address);
    self->files.count++;
    self->players.count++;
    return 1;
}
