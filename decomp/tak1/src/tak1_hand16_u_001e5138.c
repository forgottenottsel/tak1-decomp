#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { u8 pad0000[0xfec]; u8 is_active; u8 pad0fed[0xd6]; u8 is_pressed; } Controls;
typedef struct { u8 pad000[0x294]; s32 mode; } Body;
typedef struct {
    s32 body;       /* 0x000 */
    u8 pad004[0x98];
    s32 controls;   /* 0x09c */
    u8 pad0a0[0x118];
    f32 wait;       /* 0x1b8 */
    f32 delay;      /* 0x1bc */
    u8 pad1c0[0x22];
    u8 is_waiting;  /* 0x1e2 */
    u8 is_ready;    /* 0x1e3 */
} State;

extern void av1_fn_001eb498(s32 controls);
extern void av1_fn_001e1c60(void *state);
extern f32 av1_g_0043f9bc[]; /* time step */
extern f32 av1_g_0043f9c4[];

#define CONTROLS(self) ((const Controls *)PS2_PTR((self)->controls))

static __inline__ s32 is_busy(const Body *body) { return body->mode >= 3; }

/* Follows the button of a charged move: a press ends the wait, and so do three seconds without one. */
void func_001E5138(State *self) {
    if (is_busy((const Body *)PS2_PTR(self->body))) {
        av1_fn_001eb498(self->controls);
        return;
    }
    if (CONTROLS(self)->is_pressed) {
        self->is_waiting = 0;
        if (!CONTROLS(self)->is_active) self->is_ready = 1;
    } else if (self->is_waiting) {
        self->wait += av1_g_0043f9bc[0];
        if (self->wait > 3.0f) self->is_waiting = 0;
    }
    av1_fn_001eb498(self->controls);
    av1_fn_001e1c60(self);
    if (CONTROLS(self)->is_active) self->delay = av1_g_0043f9c4[0];
}
