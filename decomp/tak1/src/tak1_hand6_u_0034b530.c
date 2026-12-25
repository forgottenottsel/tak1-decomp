#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_fn_00353ce0(s32 e);
extern s32 av1_fn_00353ce8(s32 e);
extern s32 av1_fn_00353e68(s32 e);
extern s32 av1_fn_00385298(s32 a, s32 b);

/* Array: +0 data, +4 count. A negative index means the last element, past the end means none. */
static __inline__ s32 *arr_at_34b530(s32 arr, s32 i) {
    if (i < 0) {
        i = *(s32 *)PS2_PTR(arr + 4) - 1;
    } else if (i >= *(s32 *)PS2_PTR(arr + 4)) {
        return 0;
    }
    return (s32 *)PS2_PTR(*(s32 *)PS2_PTR(arr + 0) + i * 4);
}

static __inline__ s32 cnt_34b530(s32 arr) {
    return *(s32 *)PS2_PTR(arr + 4);
}

#define LIST_A(self) (*(s32 *)PS2_PTR((self) + 0x184))
#define LIST_B(self) (*(s32 *)PS2_PTR((self) + 0x18c))

/* Looks an entry up by name: first in list A (returned as is), then in list B (returned resolved). */
s32 func_0034B530(s32 self, s32 name) {
    s32 i;

    for (i = 0; i < cnt_34b530(LIST_A(self)); i++) {
        if (av1_fn_00385298(av1_fn_00353e68(*arr_at_34b530(LIST_A(self), i)), name) == 0) {
            return *arr_at_34b530(LIST_A(self), i);
        }
    }
    for (i = 0; i < cnt_34b530(LIST_B(self)); i++) {
        if (av1_fn_00385298(av1_fn_00353ce0(*arr_at_34b530(LIST_B(self), i)), name) == 0) {
            return av1_fn_00353ce8(*arr_at_34b530(LIST_B(self), i));
        }
    }
    return 0;
}
