#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern u8 av1_g_00414088[];
extern void av1_fn_002ded78(s32 self, s32 flags);

#define S32_AT(p, o) (*(s32 *)PS2_PTR((p) + (o)))
#define VCALL(o, vt, off, arg) \
    PS2_CALLFN(void, (s32, s32), S32_AT(S32_AT(o, vt), (off) + 4))((o) + *(s16 *)PS2_PTR(S32_AT(o, vt) + (off)), arg)

static __inline__ s32 is_unused(s32 item) {
    s32 ok = 0;
    if (*(u8 *)PS2_PTR(item + 0xac) != 0) {
        ok = S32_AT(item, 0xa8) == 0;
    }
    return ok;
}

/* Destructor: removes every entry from the list, deletes the items nobody uses any more, then runs the base destructor. */
void func_002E1AD8(s32 self, s32 flags) {
    S32_AT(self, 8) = PS2_ADDR(av1_g_00414088);
    while (S32_AT(self, 0) != 0) {
        s32 pool = S32_AT(self, 4);
        s32 node = S32_AT(self, 0);
        s32 item = S32_AT(node, 0);

        VCALL(pool, 0, 0x10, node);
        if ((u8)is_unused(item) && item != 0) {
            VCALL(item, 0x30, 0x38, 3);
        }
    }
    av1_fn_002ded78(self, flags);
}
