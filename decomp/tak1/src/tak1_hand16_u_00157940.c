#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct {
    u8 pad000[0x30];
    s32 vtable;        /* 0x030 */
    u8 pad034[0x1bc];
    s32 part_vtable;   /* 0x1f0 */
    u8 pad1f4[0x24];
    s32 timer_vtable;  /* 0x218 */
    u8 pad21c[0x300];
    s32 path_vtable;   /* 0x51c */
    u8 pad520[0x130];
    u8 effect[0x134];  /* 0x650 */
    s32 target;        /* 0x784 */
} Actor;

extern s32 av1_g_0042c970;
extern u8 av1_g_00400a50[];
extern u8 av1_g_00400b18[];
extern u8 av1_g_00400b38[];
extern u8 av1_g_00400be0[];
extern void *av1_fn_0030d7f8(void *self, void *type); /* constructor of the base: returns self */
extern s32 av1_fn_001514f0(void *effect, s32 owner); /* constructor: returns the effect */

/* Constructor of an actor that has its own effect. */
void *func_00157940(void *memory) {
    Actor *self = (Actor *)memory;

    av1_fn_0030d7f8(memory, &av1_g_0042c970);
    self->part_vtable = PS2_ADDR(av1_g_00400b38);
    self->timer_vtable = PS2_ADDR(av1_g_00400b18);
    self->path_vtable = PS2_ADDR(av1_g_00400a50);
    self->vtable = PS2_ADDR(av1_g_00400be0);
    av1_fn_001514f0(self->effect, 0);
    self->target = 0;
    return memory;
}
