#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern u8 av1_g_003fe768[];
extern u8 av1_g_003fe830[];
extern u8 av1_g_003fe850[];
extern u8 av1_g_003fe8f8[];
extern u8 av1_g_00444350[];
extern void av1_fn_0021d2b8(s32 memory);
extern void av1_fn_002c4d70(void *effects, s32 effect);
extern void av1_fn_0030bd08(s32 self, s32 flags);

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

static __inline__ s32 array_count(const Array *array) { return array->count; }
static __inline__ s32 *array_slot(const Array *array, s32 i) { return (s32 *)PS2_PTR(array->data) + i; }
static __inline__ void array_free(Array *array) {
    if (array->data != 0) av1_fn_0021d2b8(array->data);
}

/* Destructor: stops every effect, frees the five arrays, then destroys the base. */
void func_00158C30(Emitter *self, s32 flags) {
    s32 i;

    self->methods1 = PS2_ADDR(av1_g_003fe850);
    self->methods2 = PS2_ADDR(av1_g_003fe830);
    self->methods3 = PS2_ADDR(av1_g_003fe768);
    self->methods = PS2_ADDR(av1_g_003fe8f8);
    for (i = 0; i < array_count(&self->effects); i++) {
        av1_fn_002c4d70(av1_g_00444350, *array_slot(&self->effects, i));
    }
    array_free(&self->links);
    array_free(&self->ends);
    array_free(&self->starts);
    array_free(&self->effects);
    array_free(&self->paths);
    av1_fn_0030bd08(PS2_ADDR(self), flags);
}
