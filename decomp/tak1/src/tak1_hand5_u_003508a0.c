#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_fn_00350b38(void);
extern s32 av1_fn_00353fc8(s32, s32);

/* Create a node, add it to the list at +36 and give it the value of the source at +32; 0 on failure. */
s32 func_003508A0(s32 self) {
    s32 node = av1_fn_00350b38();

    if (node == 0) return 0;
    if (av1_fn_00353fc8(*(s32 *)PS2_PTR(self + 36), node) != 0) {
        s32 src = *(s32 *)PS2_PTR(self + 32);
        s32 setter = *(s32 *)PS2_PTR(node + 80) + 40;
        s32 vt = *(s32 *)PS2_PTR(src + 32);

        PS2_CALLFN(s32, (s32, s32), *(s32 *)PS2_PTR(setter + 4))(
            node + *(s16 *)PS2_PTR(setter),
            PS2_CALLFN(s32, (s32), *(s32 *)PS2_PTR(vt + 76))(src + *(s16 *)PS2_PTR(vt + 72)));
        return 1;
    } else {
        return 0;
    }
}
