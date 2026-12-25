#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { u8 pad0[0x3c]; s32 value; } Record;
typedef struct { u8 pad0[0x148]; s32 queued; u8 pad14c[0x28]; s32 playing; } Sound;
typedef struct { u8 pad0[0x3910]; u8 held; } Speaker;

extern void *av1_fn_00123970(s32 store, void *group, s32 name, s32 a3, s32 t0, s32 t1);
extern void av1_fn_001237a0(s32 store, void *group, s32 name, s32 a3, s32 value);
extern void av1_fn_0013e068(void *self, f32 f12, s32 a1, f32 f13, s32 a2);
extern void av1_fn_0034df28(s32 stream, f32 fade);
extern void av1_fn_0034ed48(s32 stream, s32 name, s32 a2, f32 f12, f32 f13);
extern s32 av1_gp_00421628;
extern s32 av1_g_0042b988;
extern u8 av1_g_00422388[];

static __inline__ s32 sound_count(const Sound *s) { return s->playing + (s->queued != 0); }

/* Plays a voice line. The low byte of its record counts how often it was heard, the next byte is how the count is
 * scoped; the flags choose scope and limit (1 or 3 times), and whether a running line is stopped or respected. */
s32 func_0013DD08(Speaker *self, s32 name, s32 flags) {
    s32 play = 1;
    s32 stop = 0;
    s32 scope;
    s32 value;
    s32 old_scope;
    s32 count;
    Record *record = av1_fn_00123970(av1_gp_00421628 + 0x104, av1_g_00422388, name, -1, 0, 3);
    value = 0;
    if (record != 0) value = record->value;
    count = value & 0xff;
    old_scope = value & 0xff00;
    scope = 0;
    if (flags == 0) flags = 1;
    if (self->held && !(flags & 0x200)) {
        stop = 1;
    } else if (flags & 8) {
        if (old_scope == 0x100 && count >= 1) play = 0;
        scope = 0x100;
    } else if (flags & 0x10) {
        if (old_scope <= 0x200 && count >= 1) play = 0;
        scope = 0x200;
    } else if (flags & 0x20) {
        if (old_scope == 0x300 && count >= 1) play = 0;
        scope = 0x300;
    } else if (flags & 0x40) {
        if (old_scope == 0x100 && count >= 3) play = 0;
        scope = 0x100;
    } else if (flags & 0x80) {
        if (old_scope <= 0x200 && count >= 3) play = 0;
        scope = 0x200;
    } else if (flags & 0x100) {
        if (old_scope == 0x300 && count >= 3) play = 0;
        scope = 0x300;
    }
    if (flags & 4) {
        Sound *sound = PS2_PTR(av1_g_0042b988);
        if (sound_count(sound) != 0) play = 0;
    } else if (flags & 1) {
        stop = 1;
    }
    if (stop) av1_fn_0034df28(av1_g_0042b988 + 0xc8, 0.0f);
    if (play) {
        f32 volume = 0.0f;
        if (flags & 0x400) volume = 1.0f;
        av1_fn_0034ed48(av1_g_0042b988 + 0xc8, name, 0, 0.0f, volume);
        if (record != 0 || (flags & 0x1f8)) {
            count++;
            if (count >= 0x100) count = 0xff;
            value = scope | count;
            if (record != 0) record->value = value;
            else av1_fn_001237a0(av1_gp_00421628 + 0x104, av1_g_00422388, name, -1, value);
        }
        if (flags & 0x200) self->held = 1;
        else self->held = 0;
        if (!(flags & 0x800)) av1_fn_0013e068(self, 0.5f, 1, 0.6f, 0);
        return 1;
    }
    return 0;
}
