#include "ps2_types.h"
#include "ps2_vu0_mmi.h"
extern f32 av1_g_0043f9bc;
extern void av1_fn_002dc8b8(u8 *self, f32 dt);

struct Vt_2dd250 {
    u8 pad0[0xa8];
    s16 da8;
    s16 pa;
    s32 fac;
};

struct Obj_2dd250 {
    u8 pad0[0x30];
    s32 vt; /* struct Vt_2dd250 * */
    u8 pad34[0x168 - 0x34];
    f32 t;
};

void func_002DD250(struct Obj_2dd250 *self) {
    f32 t;
    f32 n;

    PS2_CALLFN(void, (void *), ((struct Vt_2dd250 *)PS2_PTR(self->vt))->fac)((u8 *)self + ((struct Vt_2dd250 *)PS2_PTR(self->vt))->da8);
    t = self->t;
    if (t > 0.0f) {
        n = t - av1_g_0043f9bc;
        self->t = n;
        if (n <= 0.0f) {
            self->t = 0.0f;
            av1_fn_002dc8b8((u8 *)self, 0.0f);
        }
    }
}
