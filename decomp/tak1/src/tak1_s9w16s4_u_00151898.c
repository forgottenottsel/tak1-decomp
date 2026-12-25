#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern void *av1_s9w16s4_fn_0021d158(s32 a0);
extern void *av1_s9w16s4_fn_0021d208(s32 a0);

typedef struct {
    s32 f00;
    s32 f04;
    s32 f08;
    s32 f0c;
    u8 f10;
    u8 f11;
} av1_obj_t;

static __inline__ void *make_both(void *r, s32 one, s32 eight) {
    av1_obj_t *p = (av1_obj_t *)av1_s9w16s4_fn_0021d158(0x14);
    p->f00 = PS2_ADDR(av1_s9w16s4_fn_0021d208(eight * 4));
    p->f0c = eight;
    *(av1_obj_t **)r = p;
    *(s32 *)((u8 *)r + 4) = one;
    p->f08 = eight;
    p->f04 = 0;
    p->f10 = 0;
    p->f11 = 0;
    return r;
}

void *av1_s9w16s4_00151898(void *arg0) {
    return make_both(arg0, 1, 8);
}
