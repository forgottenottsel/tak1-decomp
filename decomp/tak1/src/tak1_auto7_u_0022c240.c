#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern u8 av1_g_0040e2d0[];
extern void av1_fn_0022a780(void *a0, const char *fmt, ...);

typedef struct {
    void **data;
    s32 count;
} Hand6Vec;

static __inline__ void **hand6_vec_at(Hand6Vec *v, s32 idx)
{
    if (idx < 0) {
        idx = v->count - 1;
    } else if (idx >= v->count) {
        return NULL;
    }
    return v->data + idx;
}

s32 func_0022C240(u8 *a0)
{
#if defined(__mips__)
    *(void **)(a0 + 0x10) = *hand6_vec_at(*(Hand6Vec **)(a0 + 8), 0);
#else
    {
        Hand6Vec *v = *(Hand6Vec **)(a0 + 8);
        *(void **)(a0 + 0x10) = (v->count > 0) ? v->data[0] : NULL;
    }
#endif
    av1_fn_0022a780(a0, (const char *)av1_g_0040e2d0);
    return 1;
}
