#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct {
    u8 pad000[0x30];
    s32 vtable;        /* 0x030 */
    u8 pad034[0x1bc];
    s32 part_vtable;   /* 0x1f0 */
    u8 pad1f4[0x24];
    s32 timer_vtable;  /* 0x218 */
    u8 pad21c[0x294];
    u8 path[4];        /* 0x4b0 */
} Walker;

extern s32 av1_g_0042c900;   /* type record of the actor */
extern u8 av1_g_003fead8[];
extern u8 av1_g_003feb80[];
extern u8 av1_g_003feba0[];
extern s32 av1_fn_00324b80(s32 self, void *type);
extern s32 av1_fn_001a4240(void *path);

/* Constructor of an actor that follows a path. */
s32 func_001A30B0(s32 memory) {
    Walker *self = (Walker *)PS2_PTR(memory);

    av1_fn_00324b80(memory, &av1_g_0042c900);
    self->part_vtable = PS2_ADDR(av1_g_003fead8);
    self->timer_vtable = PS2_ADDR(av1_g_003feb80);
    self->vtable = PS2_ADDR(av1_g_003feba0);
    av1_fn_001a4240(self->path);
    return memory;
}
