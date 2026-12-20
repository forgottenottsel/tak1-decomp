#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern void av1_fn_001c43d8(void *a0, s32 a1);
extern void av1_fn_001c4438(void *a0, s32 a1, s32 a2);

struct Ent1C4338 {
    s32 count;
    s32 flags;
    s32 pad;
};

struct Obj1C4338 {
    u8 pad0[0x18];
    struct Ent1C4338 arr[64];
};

static __inline__ s32 avail(struct Obj1C4338 *o, s32 i, s32 mask)
{
    return o->arr[i].count != 0 && (mask == 0 || (o->arr[i].flags & mask) != 0);
}

s32 func_001C4338(struct Obj1C4338 *o, s32 i, s32 mask)
{
    if ((u8)avail(o, i, mask)) {
        av1_fn_001c43d8(o, 0);
        av1_fn_001c4438(o, i, mask);
        return 1;
    }
    return 0;
}
