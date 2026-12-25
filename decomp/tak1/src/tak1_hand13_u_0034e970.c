#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { s16 this_offset; s16 pad; s32 function; } Method;

/* offsets of methods */
enum { SOUND_TIME = 0x48, SOUND_PLAY = 0x60, CURVE_VALUE = 0x10 };

typedef struct { u8 pad0000[0x20]; s32 methods; } SoundSystem;

enum { PLAY = 0, CONTINUE = 1, PAUSE = 2, STREAM = 3 };

typedef struct {
    s32 kind;          /* 0x00 */
    u8 name[0x4c];     /* 0x04 */
    s32 pause;         /* 0x50 */
    f32 fade_time;     /* 0x54 */
    u8 repeat;         /* 0x58 */
    u8 pad0059[3];
    f32 volume;        /* 0x5c */
    s32 settings[3];   /* 0x60 */
    s32 previous;      /* 0x6c */
    s32 next;          /* 0x70 */
} Track;

typedef struct {
    s32 head;          /* 0x00 */
    s32 tail;          /* 0x04 */
    u8 owns;           /* 0x08 */
    u8 pad0009[3];
    s32 count;         /* 0x0c */
} TrackList;

typedef struct {
    u8 pad0000[8];
    s32 methods;       /* 0x08 */
    u8 pad000c[4];
    f32 duration;      /* 0x10 */
} Curve;

typedef struct {
    s32 system;        /* 0x00 */
    u8 pad0004[0x48];
    f32 volume;        /* 0x4c */
    s32 fade;          /* 0x50 */
    Curve curve;       /* 0x54 */
    u8 pad0068[0x14];
    u8 loop;           /* 0x7c */
    u8 pad007d[3];
    s32 sound;         /* 0x80 */
    u8 pad0084[0xc];
    s32 settings[3];   /* 0x90 */
    u8 changed;        /* 0x9c */
    u8 pad009d[3];
    TrackList tracks;  /* 0xa0 */
} Player;

typedef struct { s32 group; s32 rate; } SoundOptions;

extern s32 av1_gp_0042b9c4;
extern void av1_fn_0021d2b8(void *memory);
extern void av1_fn_0034e840(void *self);
extern void av1_fn_0035a2a0(void *sound);
extern void av1_fn_0035a6e0(void *sound, f32 left, f32 right);

#define METHOD(object, offset) ((const Method *)PS2_PTR((object)->methods + (offset)))

static __inline__ u32 system_time(SoundSystem *system) {
    return PS2_CALLFN(u32, (void *), METHOD(system, SOUND_TIME)->function)((u8 *)system + METHOD(system, SOUND_TIME)->this_offset);
}

static __inline__ s32 start_sound(SoundSystem *system, const u8 *name, const SoundOptions *options, u8 repeat, s32 streamed) {
    return PS2_CALLFN(s32, (void *, const u8 *, const SoundOptions *, u8, s32), METHOD(system, SOUND_PLAY)->function)(
        (u8 *)system + METHOD(system, SOUND_PLAY)->this_offset, name, options, repeat, streamed);
}

static __inline__ f32 seconds(u32 milliseconds) { return (f32)milliseconds * 0.001f; }

static __inline__ void curve_start(Curve *curve, u32 now) {
    const Method *method = METHOD(curve, CURVE_VALUE);
    PS2_CALLFN(void, (void *, f32), method->function)((u8 *)curve + method->this_offset, seconds(now));
}

static __inline__ s32 is_tiny(f32 x) {
    f32 r;
    PS2_FPU_ABS_S(r, x);
    return r < 1e-7f;
}

static __inline__ void list_remove(TrackList *list, Track *track, u8 may_free) {
    if (list->head == PS2_ADDR(track)) {
        list->head = track->next;
    } else {
        ((Track *)PS2_PTR(track->previous))->next = track->next;
    }
    if (list->tail == PS2_ADDR(track)) {
        list->tail = track->previous;
    } else {
        ((Track *)PS2_PTR(track->next))->previous = track->previous;
    }
    if (may_free && list->owns) {
        av1_fn_0021d2b8(track);
    } else {
        track->previous = 0;
        track->next = 0;
    }
    list->count--;
}

static __inline__ void list_append(TrackList *list, Track *track) {
    if (list->head == 0) {
        list->tail = PS2_ADDR(track);
        list->head = PS2_ADDR(track);
        track->next = 0;
        track->previous = 0;
    } else {
        track->next = 0;
        track->previous = list->tail;
        ((Track *)PS2_PTR(list->tail))->next = PS2_ADDR(track);
        list->tail = PS2_ADDR(track);
    }
    list->count++;
}

/* Starts the next track of the play list, or its pause, and moves it to the end of the list, or drops it if the list does not loop.
 * Returns the time in milliseconds at which to look again. */
u32 func_0034E970(Player *self) {
    Track *track = (Track *)PS2_PTR(self->tracks.head);
    s32 delay;

    if (track == 0) return system_time((SoundSystem *)PS2_PTR(self->system)) + 30000;
    if (track->kind == PAUSE) {
        delay = track->pause;
    } else {
        SoundOptions options;

        self->volume = 1.0f;
        self->settings[0] = track->settings[0];
        self->settings[1] = track->settings[1];
        self->settings[2] = track->settings[2];
        self->changed = 0;
        options.group = av1_gp_0042b9c4;
        options.rate = 22050;
        self->sound = 0;
        if (track->kind == PLAY) {
            self->sound = start_sound((SoundSystem *)PS2_PTR(self->system), track->name, &options, track->repeat, 0);
        } else if (track->kind == CONTINUE) {
            /* keeps silent */
        } else if (track->kind == STREAM) {
            self->sound = start_sound((SoundSystem *)PS2_PTR(self->system), track->name, &options, track->repeat, 1);
        }
        if (self->sound == 0) {
            delay = 5000;
        } else {
            u8 at_once = is_tiny(track->fade_time);
            if (at_once) {
                delay = 100;
                self->fade = 2;
            } else {
                Curve *curve = &self->curve;
                self->fade = 0;
                curve->duration = track->fade_time;
                curve_start(curve, system_time((SoundSystem *)PS2_PTR(self->system)));
                delay = 30;
            }
            av1_fn_0034e840(self);
            av1_fn_0035a6e0(PS2_PTR(self->sound), track->volume, 1.0f);
            av1_fn_0035a2a0(PS2_PTR(self->sound));
        }
    }
    if (!track->repeat) {
        if (!self->loop) {
            list_remove(&self->tracks, track, 1);
        } else {
            list_remove(&self->tracks, track, 0);
            list_append(&self->tracks, track);
        }
    }
    return system_time((SoundSystem *)PS2_PTR(self->system)) + delay;
}
