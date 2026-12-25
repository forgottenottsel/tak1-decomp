#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern void *av1_g_0042cca4;
extern void av1_fn_0027edf0(void *a0, ps2_u128 a1);

typedef struct {
    s32 data;
    s32 count;
} Hand6VecB2e8;

static __inline__ void **hand6_vec_at_b2e8(Hand6VecB2e8 *v, s32 idx)
{
    if (idx < 0) {
        idx = v->count - 1;
    } else if (idx >= v->count) {
        return NULL;
    }
    return ((void **)PS2_PTR(v->data)) + idx;
}

void func_0027B2E8(Hand6VecB2e8 **a0, s32 a1, ps2_u128 a2)
{
    if (a1 >= 0 && a1 < (*(Hand6VecB2e8 **)av1_g_0042cca4)->count) {
#if defined(__mips__)
        av1_fn_0027edf0(*hand6_vec_at_b2e8(*a0, a1), a2);
#else
        void **e = hand6_vec_at_b2e8(*a0, a1);
        if (e != NULL) {
            av1_fn_0027edf0(*e, a2);
        }
#endif
    }
}
