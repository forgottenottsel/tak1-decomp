#include "ps2_types.h"
#include "ps2_vu0_mmi.h"
extern s32 av1_fn_002dccf0(void *a0, u32 a1, s32 a2, s32 a3, s32 t0);

struct Obj_1c19a0 {
    u8 pad0[0x234];
    s32 filter;
    u8 pad238[0x294 - 0x238];
    s32 state;
};

static inline s32 busy_1c19a0(struct Obj_1c19a0 *o) {
    return o->state >= 3;
}

s32 func_001C19A0(struct Obj_1c19a0 *self, u16 ch, s32 a2, s32 a3, s32 t0, s32 useFilter) {
    s32 r;

    if (busy_1c19a0(self)) {
        return 0;
    }
    if (useFilter != 0 && self->filter != 0) {
        r = PS2_CALLFN(s32, (u32 ch), self->filter)(ch);
        if (r == -1) {
            return 0;
        }
        ch = r;
    }
    return av1_fn_002dccf0(self, ch, a2, a3, t0);
}
