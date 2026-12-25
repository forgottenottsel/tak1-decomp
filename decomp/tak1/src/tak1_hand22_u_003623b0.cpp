#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { s16 this_offset; s16 pad; s32 function; } Method;

enum { CURVE_VALUE = 0x18 }; /* offset of the method that evaluates the curve */

typedef struct {
    f32 scale;       /* 0x00 */
    f32 start;       /* 0x04 */
    s32 methods;     /* 0x08 */
    u8 pad000c[4];
    f32 duration;    /* 0x10 */
} Curve;

enum { WAITING = 0, FADING_IN = 1, PLAYING = 2, FADING_OUT = 3 };

typedef struct {
    s32 mixer;       /* 0x00 */
    s32 channels[2]; /* 0x04 */
    s32 state;       /* 0x0c */
    Curve fade_in;   /* 0x10 */
    Curve fade_out;  /* 0x24 */
    u8 queue[0x38];  /* 0x38 */
    u8 stream[0x38]; /* 0x70 */
    u32 next_change; /* 0xa8 */
} Music;

extern "C" {
extern void av1_fn_003507d0(void *mixer, s32 channel, f32 volume);
extern ps2_bool8 av1_fn_00362bf8(const void *stream);
extern s32 av1_fn_00362d08(const void *queue);
extern u32 av1_fn_00362b08(void *self, u32 now);
extern void av1_fn_003626e8(void *self);
extern void av1_fn_00362738(void *self, f32 volume);
extern void av1_fn_003629c8(void *self, u32 now);
extern void av1_fn_00362a60(void *self, u32 now);
}

static __inline__ f32 seconds(u32 milliseconds) { return (f32)milliseconds * 0.001f; }

static __inline__ f32 curve_value(Curve *curve, u32 now) {
    const Method *method = (const Method *)PS2_PTR(curve->methods + CURVE_VALUE);
    f32 value = PS2_CALLFN(f32, (void *, f32), method->function)((u8 *)curve + method->this_offset, seconds(now) - curve->start);
    return curve->scale * value;
}

static __inline__ bool curve_done(const Curve *curve, u32 now) { return seconds(now) - curve->start - curve->duration > 0.0f; }

static __inline__ bool is_silent(const Music *self) { return !av1_fn_00362bf8(self->stream); }

static __inline__ void set_volume(Music *self, f32 volume) {
    if (self->mixer) {
        av1_fn_003507d0(PS2_PTR(self->mixer), self->channels[0], volume);
        av1_fn_003507d0(PS2_PTR(self->mixer), self->channels[1], volume);
    }
}

/* Advances the music to time now, in milliseconds: starts it, fades it in and out, and moves on when a piece has ended. */
extern "C" void func_003623B0(Music *self, u32 now) {
    if (self->state == WAITING) {
        if (is_silent(self)) av1_fn_00362a60(self, now);
    } else if (self->state == FADING_IN) {
        set_volume(self, curve_value(&self->fade_in, now));
        if (curve_done(&self->fade_in, now)) self->state = PLAYING;
    } else if (self->state == FADING_OUT) {
        set_volume(self, curve_value(&self->fade_out, now));
        if (curve_done(&self->fade_out, now)) av1_fn_003626e8(self);
    } else if (self->state == PLAYING) {
        if (self->next_change && self->next_change < now) {
            av1_fn_00362738(self, 1.0f);
            self->next_change = av1_fn_00362b08(self, now);
        }
        if (is_silent(self)) {
            if (av1_fn_00362d08(self->queue)) {
                av1_fn_003626e8(self);
            } else {
                av1_fn_003629c8(self, now);
            }
        }
    }
}
