#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern u8 av1_g_00419e78[];
extern u8 av1_g_00419ef0[];
extern u8 av1_g_0041c6b0[];
extern u8 av1_g_0041c6d8[];

#define W_34dc60(p, o) (*(s32 *)PS2_PTR((p) + (o)))
#define F_34dc60(p, o) (*(f32 *)PS2_PTR((p) + (o)))
#define B_34dc60(p, o) (*(u8 *)PS2_PTR((p) + (o)))

/* Fader base: value 1, no step, base vtable. */
static __inline__ void fader_init_34dc60(s32 f) {
    W_34dc60(f, 8) = PS2_ADDR(av1_g_00419ef0);
    F_34dc60(f, 0) = 1.0f;
    W_34dc60(f, 4) = 0;
}

static __inline__ void volume_init_34dc60(s32 f) {
    fader_init_34dc60(f);
    F_34dc60(f, 0x10) = 1.0f;
    W_34dc60(f, 8) = PS2_ADDR(av1_g_0041c6b0);
}

static __inline__ void pitch_init_34dc60(s32 f) {
    fader_init_34dc60(f);
    F_34dc60(f, 0x10) = 1.0f;
    W_34dc60(f, 8) = PS2_ADDR(av1_g_0041c6d8);
}

static __inline__ void timer_init_34dc60(s32 t) {
    W_34dc60(t, 4) = 0;
    W_34dc60(t, 0) = 0;
    B_34dc60(t, 8) = 1;
    W_34dc60(t, 0xc) = 0;
}

/* Constructor of a sound voice. */
s32 func_0034DC60(s32 self) {
    W_34dc60(self, 0xb0) = PS2_ADDR(av1_g_00419e78);
    volume_init_34dc60(self + 0x54);
    pitch_init_34dc60(self + 0x68);
    timer_init_34dc60(self + 0xa0);
    W_34dc60(self, 0) = 0;
    B_34dc60(self, 4) = 0;
    B_34dc60(self, 5) = 0;
    F_34dc60(self, 0x48) = 1.0f;
    F_34dc60(self, 0x4c) = 1.0f;
    W_34dc60(self, 0x50) = 2;
    W_34dc60(self, 0x80) = 0;
    W_34dc60(self, 0x90) = 0;
    W_34dc60(self, 0x94) = 0;
    W_34dc60(self, 0x98) = 0;
    B_34dc60(self, 0x9c) = 0;
    B_34dc60(self, 0x7c) = 0;
    B_34dc60(self, 0x84) = 0;
    W_34dc60(self, 0x88) = 0;
    W_34dc60(self, 0x8c) = 0;
    return self;
}
