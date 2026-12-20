#include "ps2_types.h"
#include "ps2_vu0_mmi.h"
extern s32 av1_fn_00353ce0(s32);
extern s32 av1_fn_00385298(s32, const char *);

struct A_34b6e0 {
s32 data;
s32 count;
};

static __inline__ s32 *at_34b6e0(struct A_34b6e0 *a, s32 i) {
if (i < 0) {
i = a->count - 1;
} else if (i >= a->count) {
return 0;
}
return (s32 *)PS2_PTR(a->data) + i;
}

#define ARR ((struct A_34b6e0 *)PS2_PTR(*(s32 *)PS2_PTR(p + 396)))
s32 func_0034B6E0(s32 p, const char *name) {
s32 i = 0;
if (ARR->count > 0) {
do {
if (av1_fn_00385298(av1_fn_00353ce0(*at_34b6e0(ARR, i)), name) == 0) {
return *at_34b6e0(ARR, i);
}
i++;
} while (i < ARR->count);
}
return 0;
}
