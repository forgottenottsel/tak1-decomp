#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern void av1_fn_0038131c(char *dst, const char *src);
extern void av1_fn_00380ef8(char *dst, const char *src);
extern s32 av1_fn_00286e70(const char *name, s32 a1, s32 a2);
extern s32 av1_fn_002b2448(s32 a0);
extern void av1_fn_0026c598(s32 *out, s32 flags);
extern const char av1_g_00429038[]; /* ".ALO" */

/* One 0x30-byte entry of a loaded .ALO file. */
typedef struct {
    u8 pad00[0x20];
    u8 colour[4]; /* 0x20 */
    u8 pad24[0x0c];
} AloEntry;

typedef struct {
    u8 pad00[0x0c];
    s32 thread;     /* 0x0c */
    s32 file;       /* 0x10 */
    s32 entries;    /* 0x14: AloEntry * */
    u32 count;      /* 0x18 */
    s32 quads[10];  /* 0x1c */
} AloSet;

#define ENTRY(self, i) (((AloEntry *)PS2_PTR((self)->entries))[i])

/* Loads "<name>.ALO", halves the colours of its entries and creates ten quads. Returns 0 when the file is missing. */
s32 func_0026AEB0(AloSet *self, const char *name, s32 flags) {
    char path[256];
    u32 i;
    u32 quad;

    av1_fn_0038131c(path, name);
    av1_fn_00380ef8(path, av1_g_00429038);
    self->file = av1_fn_00286e70(path, 0, 0);
    if (self->file == 0) return 0;
    self->count = *(u32 *)PS2_PTR(self->file + 4);
    self->entries = self->file + 8;
    for (i = 0; i < self->count; i++) {
        ENTRY(self, i).colour[0] >>= 1;
        ENTRY(self, i).colour[1] >>= 1;
        ENTRY(self, i).colour[2] >>= 1;
        ENTRY(self, i).colour[3] >>= 1;
    }
    av1_fn_002b2448(self->thread);
    for (quad = 0; quad < 10; quad++) av1_fn_0026c598(&self->quads[quad], flags);
    return 1;
}
