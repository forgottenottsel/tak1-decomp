#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern u8 av1_g_003fe768[];
extern u8 av1_g_003fe830[];
extern u8 av1_g_003fe850[];
extern u8 av1_g_003fe8f8[];
extern u8 av1_g_0042c920[8];
extern void av1_fn_00158aa8(s32 self);
extern s32 av1_fn_0021d208(s32 size);
extern void av1_fn_0030bc98(s32 self, void *type);

typedef struct {
    s32 data;     /* 0x00 */
    s32 count;    /* 0x04 */
    s32 capacity; /* 0x08 */
    s32 grow_by;  /* 0x0c */
    u8 flag10;    /* 0x10 */
    u8 flag11;    /* 0x11 */
} Array;
typedef struct {
    u8 pad000[0x30];
    s32 methods;    /* 0x030 */
    u8 pad034[0x1bc];
    s32 methods1;   /* 0x1f0 */
    u8 pad1f4[0x24];
    s32 methods2;   /* 0x218 */
    u8 pad21c[0x300];
    s32 methods3;   /* 0x51c */
    u8 pad520[0x44];
    Array paths;    /* 0x564 */
    Array effects;  /* 0x578 */
    Array starts;   /* 0x58c */
    Array ends;     /* 0x5a0 */
    Array links;    /* 0x5b4 */
} Emitter;

/* Empty array with room for `capacity` items of `size` bytes. */
static __inline__ void array_init(Array *array, s32 size, s32 capacity, s32 grow_by) {
    array->data = av1_fn_0021d208(size * capacity);
    array->count = 0;
    array->capacity = capacity;
    array->grow_by = grow_by;
    array->flag10 = 0;
    array->flag11 = 0;
}

/* Constructor. */
s32 func_00158958(Emitter *self) {
    av1_fn_0030bc98(PS2_ADDR(self), av1_g_0042c920);
    self->methods1 = PS2_ADDR(av1_g_003fe850);
    self->methods2 = PS2_ADDR(av1_g_003fe830);
    self->methods3 = PS2_ADDR(av1_g_003fe768);
    self->methods = PS2_ADDR(av1_g_003fe8f8);
    array_init(&self->paths, 16, 8, 8);
    array_init(&self->effects, 4, 8, 8);
    array_init(&self->starts, 16, 8, 8);
    array_init(&self->ends, 16, 8, 8);
    array_init(&self->links, 4, 8, 8);
    av1_fn_00158aa8(PS2_ADDR(self));
    return PS2_ADDR(self);
}
