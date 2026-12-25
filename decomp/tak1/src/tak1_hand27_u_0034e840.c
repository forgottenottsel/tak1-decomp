#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { s16 this_offset; s16 pad; s32 function; } Method;

/* offsets of methods */
enum { SOUND_TIME = 0x48, CURVE_VALUE = 0x18 };

typedef struct { u8 pad0000[0x20]; s32 methods; } SoundSystem;

typedef struct {
    f32 scale;         /* 0x00 */
    f32 start;         /* 0x04 */
    s32 methods;       /* 0x08 */
    u8 pad000c[4];
    f32 duration;      /* 0x10 */
} Curve;

enum { FADE_IN = 0, FADE_OUT = 1 };

typedef struct {
    s32 system;        /* 0x00 */
    u8 pad0004[0x44];
    f32 master_volume; /* 0x48 */
    f32 volume;        /* 0x4c */
    s32 fade;          /* 0x50 */
    Curve in;          /* 0x54 */
    Curve out;         /* 0x68 */
    u8 pad007c[4];
    s32 sound;         /* 0x80 */
} Player;

extern void av1_fn_0035a5c0(void *sound, f32 volume);

#define METHOD(object, offset) ((const Method *)PS2_PTR((object)->methods + (offset)))

static __inline__ u32 system_time(SoundSystem *system) {
    return PS2_CALLFN(u32, (void *), METHOD(system, SOUND_TIME)->function)((u8 *)system + METHOD(system, SOUND_TIME)->this_offset);
}

static __inline__ f32 seconds(u32 milliseconds) { return (f32)milliseconds * 0.001f; }

static __inline__ f32 curve_value(Curve *curve, u32 now) {
    const Method *method = METHOD(curve, CURVE_VALUE);
    return curve->scale * PS2_CALLFN(f32, (void *, f32), method->function)((u8 *)curve + method->this_offset, seconds(now) - curve->start);
}

/* Sets the volume of the sound that is playing, with its fade. */
void func_0034E840(Player *self) {
    f32 volume = self->master_volume * self->volume;
    if (self->fade == FADE_IN) {
        volume *= curve_value(&self->in, system_time((SoundSystem *)PS2_PTR(self->system)));
    } else if (self->fade == FADE_OUT) {
        volume *= curve_value(&self->out, system_time((SoundSystem *)PS2_PTR(self->system)));
    }
    if (self->sound) av1_fn_0035a5c0(PS2_PTR(self->sound), volume);
}
