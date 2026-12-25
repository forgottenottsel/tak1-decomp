#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern void *av1_g_0042cca4;
extern void av1_fn_00282450(void *a0, s32 a1, s32 a2, s32 a3);

typedef struct {
    s32 data;
    s32 count;
} Hand6VecB368;

static __inline__ void **hand6_vec_at_b368(Hand6VecB368 *v, s32 idx)
{
    if (idx < 0) {
        idx = v->count - 1;
    } else if (idx >= v->count) {
        return NULL;
    }
    return ((void **)PS2_PTR(v->data)) + idx;
}

void func_0027B368(u8 *a0, s32 a1, s32 a2, s32 a3, s32 t0)
{
    if (a2 >= 0 && a2 < (*(Hand6VecB368 **)av1_g_0042cca4)->count) {
        Hand6VecB368 *v;
        if (a1 < 0) {
            return;
        }
        v = *(Hand6VecB368 **)(a0 + 8);
        if (a1 >= v->count) {
            return;
        }
#if defined(__mips__)
        av1_fn_00282450(*hand6_vec_at_b368(v, a1), a2, a3, t0);
#else
        {
            void **e = hand6_vec_at_b368(v, a1);
            if (e != NULL) {
                av1_fn_00282450(*e, a2, a3, t0);
            }
        }
#endif
    }
}
