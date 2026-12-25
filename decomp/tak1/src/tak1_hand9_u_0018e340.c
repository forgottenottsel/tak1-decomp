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
} Pickup_18e340;

typedef struct {
    s32 name;
    s32 key;
    u8 pad08[0x48];
} PickupType_18e340;

extern u8 av1_g_003f9db0[];
extern s32 av1_fn_0018ed78(s32 key);
extern u8 av1_g_00403798[];
extern u8 av1_g_00403860[];
extern u8 av1_g_00403880[];
extern u8 av1_g_00403928[];
extern s32 av1_g_0042c980[2];
extern void av1_fn_0018e4b8(s32 self);
extern s32 av1_fn_0030d7f8(s32 self, s32 classId);
extern void av1_fn_00324dc0(s32 self, s32 name);

#define PICKUP_TYPES_18e340 ((const PickupType_18e340 *)(const void *)av1_g_003f9db0)

/* Pickup constructor: takes its look from the type table entry for `key`; a negative owner keeps the default. */
s32 func_0018E340(s32 object, s32 key, ps2_u128 position, s32 owner) {
    Pickup_18e340 *self = (Pickup_18e340 *)PS2_PTR(object);

    av1_fn_0030d7f8(object, PS2_ADDR(av1_g_0042c980));
    self->position = position;
    self->key = key;
    self->bodyVtable = PS2_ADDR(av1_g_00403880);
    self->nameVtable = PS2_ADDR(av1_g_00403860);
    self->listenerVtable = PS2_ADDR(av1_g_00403798);
    self->vtable = PS2_ADDR(av1_g_00403928);
    self->type = av1_fn_0018ed78(key);
    if (self->type >= 0) av1_fn_00324dc0(object, PICKUP_TYPES_18e340[self->type].name);
    if (owner >= 0) self->owner = owner;
    av1_fn_0018e4b8(object);
    return object;
}
