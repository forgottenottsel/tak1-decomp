#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_fn_00136bf0(void); /* the current session */
extern void av1_fn_0013ffa8(s32 session);
extern void av1_fn_00140518(void *self); /* lets go of the device */
extern s32 av1_fn_00140670(void *self, s32 level); /* which entry holds a level */
extern void av1_fn_00140840(void *self, s32 size);
extern void av1_fn_00142618(void *self, s32 from, s32 names);
extern void av1_fn_00142a48(void *self, s32 which);
extern void av1_fn_001a5fe8(s32 state);
extern void av1_fn_001ae080(s32 state);
extern s32 av1_fn_00226b30(s32 states, s32 number); /* starts a state; gives whether it did */
extern s32 av1_fn_00226b80(s32 states, s32 number); /* finds a state */
extern void av1_fn_00226cd8(s32 hero);
extern void av1_fn_002271f8(s32 hero, f32 seconds);
extern s32 av1_fn_0028e120(s32 data, s32 a1);
extern void av1_fn_002b80c8(void *random, s32 seed);
extern s32 av1_fn_002c72c8(s32 packed, s32 to); /* unpacks */
extern void av1_fn_002df280(s32 things);
extern s32 av1_fn_00349910(s32 sound, f32 volume);
extern f32 av1_fn_00349948(s32 sound);
extern void av1_fn_00349968(s32 sound, f32 volume);
extern s32 av1_fn_003499a8(s32 sound, f32 volume);
extern s32 av1_fn_00349a88(s32 sound, u8 is_stereo);
extern s32 av1_g_0042a8fc; /* the controllers */
extern s32 av1_g_0042ad84; /* the list of all things */
extern s32 av1_g_0042b988; /* the sound player */
extern u8 av1_g_0042cdb0[8]; /* the random numbers */
extern u8 av1_g_0043f9a0[]; /* the clock */
extern s32 av1_g_00434934[]; /* the current level */
extern s32 av1_gp_00421628; /* the program */
extern s32 av1_gp_00421f38; /* the game being played */

typedef struct {
    s16 delta;
    s16 index;
    s32 fn;
} Method;

typedef struct {
    ps2_u128 xyzw;
} Vector;

typedef struct {
    s32 word[7];
    f32 number[8];
    s32 word_3c;
    s32 word_40;
    u8 is_stopped;
} Clock;

/* The clock as it is saved. */
typedef struct {
    s32 word[7];
    f32 number[8];
    s32 word_40;
    u8 is_stopped;
} SavedClock;

typedef struct {
    u8 pad_0000[0x4];
    s32 size;
    u8 pad_0008[0x18];
    s32 session;
    s32 things;
    s32 names;
    u8 pad_002c[0x8];
    s32 data_34;
    s32 clock;
    u8 pad_003c[0x4];
    s32 seed;
    u8 pad_0044[0xc];
    Vector hero_position;
    u8 pad_0060[0x8];
    s32 packed;
    u8 pad_006c[0x8];
    f32 sound_volume;
    f32 music_volume;
    u8 pad_007c[0x25];
    u8 is_stereo;
    u8 rumbles;
} LevelState;

typedef struct {
    u8 pad_0000[0x18];
    s32 data;
    s32 file;
    s32 level_state;
    u8 pad_0024[0x8];
    s32 levels;
    u8 pad_0030[0x18];
    u8 is_first;
    u8 is_plain;
} Loader;

typedef struct {
    u8 pad_0000[0x38];
    Method load;
} SessionVtbl;

typedef struct {
    s32 vtbl;
    u8 pad_0004[0x218];
    s32 state;
    u8 pad_0220[0x2c];
    s32 player;
    u8 pad_0250[0x4];
    s32 player_count;
} Session;

typedef struct {
    u8 pad_0000[0x4];
    s32 level;
} GameState;

typedef struct {
    u8 pad_0000[0x3e3c];
    s32 hero;
} Player;

typedef struct {
    u8 pad_0000[0x40];
    Vector position;
    f32 rotation[9];
    u8 states[0x18];
    f32 height;
    f32 old_height;
    u8 pad_0094[0xc];
    Vector old_position;
    f32 old_rotation[9];
} Hero;

typedef struct {
    u8 pad_0000[0x28];
    f32 music_volume;
    f32 sound_volume;
    u8 is_stereo;
    u8 rumbles;
} Options;

typedef struct {
    u8 pad_0000[0xc8];
    Options options;
} App;

typedef struct {
    u8 pad_0000[0x28];
    Method controller;
} ControllersVtbl;

typedef struct {
    s32 vtbl;
} Controllers;

typedef struct {
    u8 pad_0000[0x6e];
    u8 rumbles;
} Controller;

static __inline__ LevelState *level_state(const Loader *self) { return (LevelState *)PS2_PTR(self->level_state); }
static __inline__ u8 is_plain(const Loader *self) { return self->is_plain; }
static __inline__ Session *session(void) { return (Session *)PS2_PTR(av1_gp_00421f38); }
static __inline__ App *app(void) { return (App *)PS2_PTR(av1_gp_00421628); }

static __inline__ const Player *player(void) {
    if (session()->player_count) return (const Player *)PS2_PTR(session()->player);
    return (const Player *)0;
}

static __inline__ void load_session(Session *self, s32 data, s32 a2) {
    const Method *method = &((const SessionVtbl *)PS2_PTR(self->vtbl))->load;
    PS2_CALLFN(void, (void *, s32, s32), method->fn)((u8 *)self + method->delta, data, a2);
}

static __inline__ Controller *controller(s32 number) {
    Controllers *self = (Controllers *)PS2_PTR(av1_g_0042a8fc);
    const Method *method = &((const ControllersVtbl *)PS2_PTR(self->vtbl))->controller;
    return (Controller *)PS2_PTR(PS2_CALLFN(s32, (void *, s32), method->fn)((u8 *)self + method->delta, number));
}

static __inline__ void copy_rotation(f32 *to, const f32 *from) {
    to[0] = from[0];
    to[1] = from[1];
    to[2] = from[2];
    to[3] = from[3];
    to[4] = from[4];
    to[5] = from[5];
    to[6] = from[6];
    to[7] = from[7];
    to[8] = from[8];
}

/* Makes the hero's old place the same as the present one. */
static __inline__ void keep_place(Hero *self) {
    self->old_height = self->height;
    self->old_position = self->position;
    copy_rotation(self->old_rotation, self->rotation);
}

static __inline__ void load_clock(Clock *clock, const SavedClock *saved) {
    clock->word[0] = saved->word[0];
    clock->word[1] = saved->word[1];
    clock->word[2] = saved->word[2];
    clock->word[3] = saved->word[3];
    clock->word[4] = saved->word[4];
    clock->word[5] = saved->word[5];
    clock->word[6] = saved->word[6];
    clock->number[0] = saved->number[0];
    clock->number[1] = saved->number[1];
    clock->number[2] = saved->number[2];
    clock->number[3] = saved->number[3];
    clock->number[4] = saved->number[4];
    clock->number[5] = saved->number[5];
    clock->number[6] = saved->number[6];
    clock->number[7] = saved->number[7];
    clock->word_40 = saved->word_40;
    clock->is_stopped = saved->is_stopped & 1;
}

static __inline__ s32 current_level(void) {
    return ((const GameState *)PS2_PTR(((const Session *)PS2_PTR(av1_fn_00136bf0()))->state))->level;
}

/* Brings back everything that was saved for the current level. */
void func_00141998(Loader *self) {
    s32 levels = self->levels;
    s32 hero;
    s32 states;
    av1_fn_00140518(self);
    self->level_state = levels + av1_fn_00140670(self, av1_g_00434934[0]) * 0xb0;
    av1_fn_00140840(self, level_state(self)->size);
    self->data = av1_fn_002c72c8(self->file + level_state(self)->packed, self->data);
    if (is_plain(self)) av1_fn_00142a48(self, 0x10000000);
    else av1_fn_00142a48(self, 0x20000000);
    av1_fn_00142618(self, self->data + level_state(self)->things, self->data + level_state(self)->names);
    load_session(session(), self->data + level_state(self)->session, 0);
    (void)av1_fn_0028e120(self->data + level_state(self)->data_34, 0);
    load_clock((Clock *)(void *)av1_g_0043f9a0, (const SavedClock *)PS2_PTR(self->data + level_state(self)->clock));
    hero = player()->hero;
    av1_fn_002271f8(hero, 0.001f);
    states = hero + 0x74;
    av1_fn_001a5fe8(av1_fn_00226b80(states, 11));
    ((Hero *)PS2_PTR(av1_fn_00226b80(states, 10)))->position = level_state(self)->hero_position;
    av1_fn_001ae080(av1_fn_00226b80(states, 10));
    if (current_level() == 17 || current_level() == 13) {
        if (av1_fn_00226b30(states, 11)) keep_place((Hero *)PS2_PTR(hero));
        av1_fn_001a5fe8(av1_fn_00226b80(states, 10));
    } else {
        if (av1_fn_00226b30(states, 10)) keep_place((Hero *)PS2_PTR(hero));
        av1_fn_001ae080(av1_fn_00226b80(states, 10));
    }
    av1_fn_00226cd8(hero);
    av1_fn_002271f8(hero, 0.5f);
    if (!self->is_first) av1_fn_0013ffa8(av1_gp_00421f38);
    av1_fn_002b80c8(av1_g_0042cdb0, level_state(self)->seed);
    if (!self->is_first && !is_plain(self)) {
        Options *options;
        s32 sound;
        app()->options.is_stereo = level_state(self)->is_stereo;
        app()->options.rumbles = level_state(self)->rumbles;
        options = &app()->options;
        options->music_volume = level_state(self)->music_volume;
        options->sound_volume = level_state(self)->sound_volume;
        controller(0)->rumbles = level_state(self)->rumbles;
        (void)av1_fn_00349910(av1_g_0042b988, level_state(self)->music_volume);
        av1_fn_00349968(av1_g_0042b988, level_state(self)->sound_volume);
        sound = av1_g_0042b988;
        (void)av1_fn_003499a8(sound, av1_fn_00349948(sound) * 0.75f);
        (void)av1_fn_00349a88(av1_g_0042b988, level_state(self)->is_stereo);
    }
    self->is_first = 0;
    av1_fn_00140518(self);
    av1_fn_002df280(av1_g_0042ad84 + 0x14);
}
