#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { u8 pad0[8]; f32 time; f32 value; } Key;
typedef struct {
    f32 value; f32 time; u8 pad8[8]; u8 flags; u8 pad11[3]; s32 from; /* Key * */ s32 to; /* Key * */ u8 pad1c[8];
    s32 out_float; /* f32 * */ s32 out_int; /* s32 * */
} Track;

#define TRACK_BLEND 0x04
#define TRACK_SMOOTH 0x10
#define TRACK_EASE_IN 0x20
#define TRACK_EASE_OUT 0x40

/* Evaluates a key-frame track at its current time and writes the value to its outputs. */
void func_00334EB8(Track *self) {
    Key *to = (Key *)PS2_PTR(self->to);
    Key *from = (Key *)PS2_PTR(self->from);

    self->value = to->value;
    if (to->time != from->time) {
        f32 t = (self->time - from->time) / (to->time - from->time);
        f32 range = to->value - from->value;
        f32 start = from->value;
        u8 flags = self->flags;

        if (flags & TRACK_EASE_IN) t = t * t;
        if (flags & TRACK_EASE_OUT) t = 1.0f - (1.0f - t) * (1.0f - t);
        if (flags & TRACK_SMOOTH) t = t * t * (3.0f - (t + t));
        if (flags & TRACK_BLEND) {
            self->value = start + range * t;
        } else {
            self->value = start;
        }
    }
    if (self->out_float != 0) *((f32 *)PS2_PTR(self->out_float)) = self->value;
    if (self->out_int != 0) *((s32 *)PS2_PTR(self->out_int)) = (s32)self->value;
}
