#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { s32 id; s32 value; } Entry;

typedef struct {
    s32 surface;      /* 0x00 */
    u8 pad0004[0x44];
    s32 methods;      /* 0x48 */
    s32 count;        /* 0x4c */
    Entry entry;      /* 0x50 */
    s32 word_58;
} AvatarSurface;

extern u8 av1_g_003fc448[]; /* "tables\\AvaType.tbl" */
extern u8 av1_g_003fc460[]; /* "tables\\AvaSurf.tbd" */
extern u8 av1_g_004040f0[];
extern s32 av1_gp_00425f28; /* how many there are */
extern s32 av1_gp_00425f2c; /* table of avatar types */
extern s32 av1_g_0042ae8c;
extern s32 av1_g_0042d284[1]; /* surface table */
extern s32 av1_g_0042d288[1]; /* its reader */
extern s32 av1_gp_00426fb8;

extern void *av1_fn_00380e38(void *dst, s32 value, u32 size);
extern void *av1_fn_0021d158(u32 size);
extern void *av1_fn_002c6028(void *table);
extern void av1_fn_002c6130(void *table, const void *path);
extern void *av1_fn_001c5f80(void *surfaces);
extern void av1_fn_001c6008(void *surfaces, void *types, s32 a2);
extern void *av1_fn_001fe0b0(void *reader);
extern void av1_fn_002c6af8(void *surfaces, void *reader);
extern void av1_fn_002c67e8(void *surfaces, const void *path);
extern void av1_fn_001fea10(void *reader);

typedef struct { s32 methods; s32 count; Entry entry; } Slot;

static __inline__ void entry_clear(void *entry, u32 size) { av1_fn_00380e38(entry, 0, size); }

static __inline__ void slot_init(Slot *self) {
    Entry empty;
    self->methods = PS2_ADDR(av1_g_004040f0);
    entry_clear(&empty, sizeof(empty));
    self->count = 0;
    self->entry = empty;
}

/* Constructor. The first one also loads the shared tables. */
s32 func_001C56A0(AvatarSurface *self) {
    slot_init((Slot *)(void *)&self->methods);
    self->surface = 0;
    self->word_58 = 0;
    if (av1_gp_00425f28 == 0) {
        av1_gp_00425f2c = PS2_ADDR(av1_fn_002c6028(av1_fn_0021d158(0xc)));
        av1_fn_002c6130(PS2_PTR(av1_gp_00425f2c), av1_g_003fc448);
        av1_g_0042d284[0] = PS2_ADDR(av1_fn_001c5f80(av1_fn_0021d158(0x24)));
        av1_fn_001c6008(PS2_PTR(av1_g_0042d284[0]), PS2_PTR(av1_gp_00425f2c), av1_g_0042ae8c);
        av1_g_0042d288[0] = PS2_ADDR(av1_fn_001fe0b0(av1_fn_0021d158(0x30)));
        av1_gp_00426fb8 = av1_g_0042d288[0];
        av1_fn_002c6af8(PS2_PTR(av1_g_0042d284[0]), PS2_PTR(av1_g_0042d288[0]));
        av1_fn_002c67e8(PS2_PTR(av1_g_0042d284[0]), av1_g_003fc460);
        av1_fn_001fea10(PS2_PTR(av1_g_0042d288[0]));
    }
    av1_gp_00425f28++;
    return PS2_ADDR(self);
}
