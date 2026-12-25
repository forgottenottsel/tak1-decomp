#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { s32 items, count, size, step; u8 unk10, unk11; } List;
typedef struct {
    u8 pad0[0x30]; s32 vtable; /* const u8 * */ u8 pad34[0x14c]; s32 unk180; u8 pad184[0x6c]; s32 vtable1f0; /* const u8 * */
    u8 pad1f4[0x24]; s32 vtable218; /* const u8 * */ u8 pad21c[0x300]; s32 vtable51c; /* const u8 * */ u8 pad520[0x40];
    f32 gravity; u8 pad564[0x10]; u8 unk574, unk575; u8 pad576[0x1a]; u8 unk590; u8 pad591[0x4f];
    s32 unk5e0, unk5e4, unk5e8, pad5ec, unk5f0, unk5f4; u8 pad5f8[0x28]; List list; u8 pad634[0xc]; ps2_u128 unk640;
} Object;

extern s32 av1_fn_0021d208(s32 size);
extern void av1_fn_0030bc98(void *self, const void *table);
extern const u8 av1_g_0042c850[8];
extern const u8 av1_g_00415560[];
extern const u8 av1_g_00415498[];
extern const u8 av1_g_00415628[];
extern const u8 av1_g_00415580[];

static __inline__ ps2_u128 vector(f32 x, f32 y, f32 z) {
    ps2_u128 t;
    PS2_MMI_PEXTLW_NV(t, z, x);
    PS2_MMI_PEXTLW_NV(t, y, t);
    return t;
}
/* Makes an empty list with room for `size` items. */
static __inline__ void list_init(List *list, s32 size) {
    list->items = av1_fn_0021d208(size * 4);
    list->size = size;
    list->step = size;
    list->count = 0;
    list->unk10 = 0;
    list->unk11 = 0;
}

/* Constructor: sets up the base class, the vtables and an empty object. */
s32 func_0030D718(Object *self) {
    av1_fn_0030bc98(self, av1_g_0042c850);
    self->vtable1f0 = PS2_ADDR(av1_g_00415580);
    self->vtable218 = PS2_ADDR(av1_g_00415560);
    self->vtable51c = PS2_ADDR(av1_g_00415498);
    self->vtable = PS2_ADDR(av1_g_00415628);
    self->gravity = -9.8f;
    self->unk590 = 0;
    list_init(&self->list, 8);
    self->unk5e0 = 0;
    self->unk5e4 = 0;
    self->unk5e8 = 0;
    self->unk640 = vector(0.0f, 0.0f, 0.0f);
    self->unk574 = self->unk590;
    self->unk5f4 = 0;
    self->unk5f0 = 0;
    self->unk180 = 0;
    self->unk575 = 0;
    return PS2_ADDR(self);
}
