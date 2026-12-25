#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct {
    u8 pad000[0x30];
    s32 vtable;           /* 0x030 */
    u8 pad034[0xc];
    ps2_u128 position;    /* 0x040 */
    u8 pad050[0x1a0];
    s32 bodyVtable;       /* 0x1f0 */
    u8 pad1f4[0x24];
    s32 nameVtable;       /* 0x218 */
    u8 pad21c[0x27c];
    s32 owner;            /* 0x498 */
    u8 pad49c[0x80];
    s32 listenerVtable;   /* 0x51c */
    u8 pad520[0x134];
    s32 key;              /* 0x654 */
    s32 type;             /* 0x658 */
} Pickup_18e410;

extern void av1_fn_0018ee28(s32 self, s32 name);
extern u8 av1_g_00403798[];
extern u8 av1_g_00403860[];
extern u8 av1_g_00403880[];
extern u8 av1_g_00403928[];
extern s32 av1_g_0042c980[2];
extern void av1_fn_0018e4b8(s32 self);
extern s32 av1_fn_0030d7f8(s32 self, s32 classId);
extern void av1_fn_00324dc0(s32 self, s32 name);

/* Pickup constructor: finds its type from the model name. */
s32 func_0018E410(s32 object, s32 name, ps2_u128 position) {
    Pickup_18e410 *self = (Pickup_18e410 *)PS2_PTR(object);

    av1_fn_0030d7f8(object, PS2_ADDR(av1_g_0042c980));
    self->bodyVtable = PS2_ADDR(av1_g_00403880);
    self->nameVtable = PS2_ADDR(av1_g_00403860);
    self->listenerVtable = PS2_ADDR(av1_g_00403798);
    self->vtable = PS2_ADDR(av1_g_00403928);
    self->type = -1;
    av1_fn_0018ee28(object, name);
    self->position = position;
    av1_fn_00324dc0(object, name);
    av1_fn_0018e4b8(object);
    return object;
}
