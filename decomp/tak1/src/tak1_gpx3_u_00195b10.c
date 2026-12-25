#include "ps2_types.h"
#include "ps2_vu0_mmi.h"
extern void av1_fn_001950d8(void *self);
extern f32 av1_g_0043f9bc;
extern void av1_fn_002dc8b8(void *self, f32 dt);
extern s32 av1_fn_002aa0b8(u32 handle);
extern void av1_fn_002f9480(void *arg0);

struct Vt_195b10 {
    u8 pad0[0x60];
    s16 d60;
    s16 p62;
    s32 f64;
};

struct Anim_195b10 {
    u8 pad0[0x8c];
    f32 t;
};

struct Obj_195b10 {
    u8 pad0[0x30];
    s32 vt; /* struct Vt_195b10 * */
    u8 pad34[0xa4 - 0x34];
    s32 anim; /* struct Anim_195b10 * */
    u8 pada8[0x428 - 0xa8];
    f32 duration;
    f32 timer;
    u8 done;
    u8 pad431[3];
    u32 sound;
};

void func_00195B10(struct Obj_195b10 *self) {
    av1_fn_001950d8(self);
    if (0.0f <= self->timer) {
        self->timer = self->timer - av1_g_0043f9bc;
    }
    if (self->done) {
        if (self->timer < 0.0f) {
            self->timer = 0.0f;
            PS2_CALLFN(void, (void *, s32), ((struct Vt_195b10 *)PS2_PTR(self->vt))->f64)((u8 *)self + ((struct Vt_195b10 *)PS2_PTR(self->vt))->d60, 1);
            av1_fn_002dc8b8(self, 0.0f);
        } else {
            ((struct Anim_195b10 *)PS2_PTR(self->anim))->t = self->timer / self->duration;
        }
    } else {
        if (self->timer < 0.0f) {
            self->done = 1;
            self->timer = self->duration;
            if (self->sound) {
                av1_fn_002aa0b8(self->sound);
                self->sound = 0;
            }
        }
    }
    av1_fn_002f9480(self);
}
