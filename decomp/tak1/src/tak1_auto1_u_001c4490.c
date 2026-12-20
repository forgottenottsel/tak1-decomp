#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern void av1_fn_001c48a8(void *a0, s32 a1);

struct Ent_001C4490 {
    s32 count;
    u32 flags;
    s32 pad;
};

struct Obj_001C4490 {
    u8 pad000[0x18];
    struct Ent_001C4490 arr[64];
    s32 cur;
    u32 mask;
};

void func_001C4490(struct Obj_001C4490 *self) {
    self->arr[self->cur].count++;
    self->arr[self->cur].flags |= self->mask;
    av1_fn_001c48a8(self, 0);
}
