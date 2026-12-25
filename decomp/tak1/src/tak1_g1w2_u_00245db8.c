#include "ps2_types.h"

#include "ps2_vu0_mmi.h"

extern void av1_fn_00245fc8(s32 a0, s32 a1, ps2_u128 a2, ps2_u128 a3);

struct Entry_245db8 {
    u32 mask;
    s32 handler;
};

struct Obj_245db8 {
    s32 flags_ptr; /* u32 * */
    struct Entry_245db8 entries[0x20];
    s32 count;
};

void func_00245DB8(struct Obj_245db8 *a0, s32 a1, ps2_u128 a2, ps2_u128 a3) {
    s32 i;
    for (i = 0; i < a0->count; i++) {
        if (*((u32 *)PS2_PTR(a0->flags_ptr)) & a0->entries[i].mask) {
            av1_fn_00245fc8(a0->entries[i].handler, a1, a2, a3);
        }
    }
}
