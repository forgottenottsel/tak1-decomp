#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { u8 pad000[0x384]; f32 angle; f32 rest_angle; } Body;
typedef struct { s32 body; u8 pad04[0xbc]; f32 turn_rate; f32 speed; u8 padC8[8]; s8 turned; } Actor;

extern void av1_fn_001f6588(void *actor, f32 step);
extern void av1_fn_001f66d0(void *actor, f32 step);
extern void av1_fn_001f76e0(void *actor);
extern f32 av1_g_0042b840; /* pi */
extern f32 av1_g_0042b844; /* 2 pi */

/* The angle between -pi and pi; 0 when it is far too large. */
static __inline__ f32 wrap_angle(f32 angle) {
    if (angle > 1000.0f || angle < -1000.0f) angle = 0.0f;
    while (angle < -av1_g_0042b840) angle += av1_g_0042b844;
    while (angle > av1_g_0042b840) angle -= av1_g_0042b844;
    return angle;
}

/* Turns an actor's body for one time step and moves it forwards or backwards. */
void func_001F62D8(Actor *self, f32 step) {
    ((Body *)PS2_PTR(self->body))->angle = wrap_angle(((Body *)PS2_PTR(self->body))->rest_angle + self->turn_rate * step);
    self->turned = 0;
    if (self->speed > 0.0f) av1_fn_001f66d0(self, step);
    else if (self->speed < 0.0f) av1_fn_001f6588(self, step);
    av1_fn_001f76e0(self);
}
