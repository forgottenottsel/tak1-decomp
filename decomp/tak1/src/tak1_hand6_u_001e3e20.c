#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern f32 av1_g_0043f9bc[];
extern s32 av1_fn_00287fe0(s32 name, s32 out, f32 f12, f32 f13);
extern s32 av1_fn_002883d0(s32 h, f32 v);
extern u8 av1_g_004266b0[];
extern u8 av1_g_004266c0[];
extern void av1_fn_001e3fd0(s32 self);
extern void av1_fn_001f4060(s32 a0, s32 a1);
extern void av1_fn_00288480(s32 p);
extern s32 av1_fn_0029c5e0(s32 name, s32 obj, s32 id, f32 f12);
extern void av1_fn_0029cf08(s32 handle);
extern s32 av1_fn_002dcdb8(s32 obj, s32 idx);

typedef struct {
    s32 obj;
    u8 pad4[0x98];
    s32 ctx;
    u8 pada0[0xf8];
    u8 on;
    u8 pad199[7];
    s32 snd;
    f32 vol;
    s32 fx1;
    s32 fx2;
} H2Feet;

/* Crazy-feet effect: start the sound and both particle effects while on, fade the sound, tear down when off. */
void func_001E3E20(H2Feet *self) {
    if (self->on) {
        av1_fn_001f4060(self->ctx + 0xe8, self->ctx + 0x1c8);
        av1_fn_001e3fd0(PS2_ADDR(self));
        if (self->snd == 0) {
            self->vol = -4.0f;
            av1_fn_00287fe0(PS2_ADDR(av1_g_004266b0), PS2_ADDR(&self->snd), 1.0f, -4.0f);
        }
        if (self->fx1 == 0)
            self->fx1 = av1_fn_0029c5e0(PS2_ADDR(av1_g_004266c0), self->obj,
                                        av1_fn_002dcdb8(self->obj, *(u8 *)PS2_PTR(self->obj + 0x42bb)), 0.0f);
        if (self->fx2 == 0)
            self->fx2 = av1_fn_0029c5e0(PS2_ADDR(av1_g_004266c0), self->obj,
                                        av1_fn_002dcdb8(self->obj, *(u8 *)PS2_PTR(self->obj + 0x42bc)), 0.0f);
        if (self->snd) {
            f32 lim = 10.0f;
            f32 step = av1_g_0043f9bc[0] * 4.0f;
            if (lim < self->vol) {
                self->vol = self->vol - step;
                if (self->vol < lim) self->vol = lim;
            } else if (self->vol < lim) {
                self->vol = self->vol + step;
                if (lim < self->vol) self->vol = lim;
            }
            av1_fn_002883d0(self->snd, self->vol);
        }
    } else {
        if (self->snd) {
            av1_fn_00288480(PS2_ADDR(&self->snd));
            self->snd = 0;
        }
        if (self->fx1) {
            av1_fn_0029cf08(self->fx1);
            self->fx1 = 0;
        }
        if (self->fx2) {
            av1_fn_0029cf08(self->fx2);
            self->fx2 = 0;
        }
    }
}
