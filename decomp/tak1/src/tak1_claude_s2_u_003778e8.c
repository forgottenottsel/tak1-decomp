#include "ps2_types.h"
#include "ps2_vu0_mmi.h"
extern void *av1_fn_0021d158(s32 a0);
extern s32 av1_gp_0042c2c0;
extern struct Node_3778e8 *av1_gp_0042c2c4;

struct Node_3778e8 {
    s32 next; /* struct Node_3778e8 * */
    s32 owner;
};

struct Vt_3778e8 {
    u8 pad0[8];
    s16 d8;
    s16 p0a;
    s32 fc;
};

struct Obj_3778e8 {
    u8 pad0[0x20];
    s32 vt; /* struct Vt_3778e8 * */
};

void func_003778E8(struct Obj_3778e8 *self) {
    struct Node_3778e8 *n = (struct Node_3778e8 *)av1_fn_0021d158(8);
    struct Vt_3778e8 *vt = (struct Vt_3778e8 *)PS2_PTR(self->vt);
    struct Node_3778e8 *old;
    s32 g;

    n->owner = PS2_ADDR(self);
    n->next = 0;
    g = av1_gp_0042c2c0;
    PS2_CALLFN(s32, (void *, s32), vt->fc)((u8 *)self + vt->d8, g);
    old = av1_gp_0042c2c4;
    av1_gp_0042c2c4 = n;
    n->next = PS2_ADDR(old);
}
