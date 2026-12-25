#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { s16 delta; s16 index; s32 fn; } Method;

typedef struct {
    Method unused_00[7];
    Method can_enter;  /* 0x38 */
    Method enter;      /* 0x40: also used for the state that is running */
    Method leave;      /* 0x48 */
    Method run;        /* 0x50 */
    Method tick;       /* 0x58 */
} StateMethods;

typedef struct { s32 word_0; s32 vtbl; } State;

typedef struct { Method unused_00[2]; Method get_height; /* 0x10 */ } WaterMethods;
typedef struct { s32 word_0; s32 vtbl; } Water;

typedef struct { Method unused_00[5]; Method kind; /* 0x28 */ } ViewMethods;
typedef struct { s32 pad0000[3]; s32 vtbl; } View;

typedef struct { u8 pad0000[4]; s32 mode; } Rules;
typedef struct { u8 pad0000[0x21c]; s32 rules; } Game;
typedef struct { u8 pad0000[0x1c]; f32 frame_time; } Clock;


typedef struct {
    u8 pad0000[0x40];
    ps2_u128 position; /* 0x40 */
    f32 turn[9];       /* 0x50 */
    s32 views;         /* 0x74: first word of the list of views */
    u8 pad0078[0xc];
    s32 view;          /* 0x84 */
    u8 pad0088[4];
    f32 zoom;          /* 0x8c */
    f32 old_zoom;      /* 0x90 */
    u8 pad0094[0xc];
    ps2_u128 old_position; /* 0xa0 */
    f32 old_turn[9];   /* 0xb0 */
} Camera;

typedef struct { u8 pad0000[0x14]; s32 target; } CameraView;
typedef struct { ps2_u128 position; s32 word_10; s32 target; u8 pad0018[8]; } FindTarget;
typedef struct { u8 pad0000[0xd8]; s32 on_fire; } Powers;
typedef struct { u8 pad0000[0x294]; s32 held; u8 pad0298[8]; s32 carried; } Hands;

typedef struct {
    u8 pad0000[0x40];
    ps2_u128 position;   /* 0x0040 */
    u8 pad0050[0x30];
    u8 turn[0x24];       /* 0x0080 */
    s32 script;          /* 0x00a4 */
    u8 pad00a8[5];
    u8 on_ground;        /* 0x00ad */
    u8 pad00ae[2];
    s32 air_frames;      /* 0x00b0 */
    u8 pad00b4[0xb4];
    f32 fall_time;       /* 0x0168 */
    u8 pad016c[0xec];
    u8 riding;           /* 0x0258 */
    u8 pad0259[0x3f];
    f32 health;          /* 0x0298 */
    f32 full_health;     /* 0x029c */
    f32 safe_time;       /* 0x02a0 */
    s32 flames;          /* 0x02a4 */
    u8 pad02a8[0x84];
    s32 state_index;     /* 0x032c */
    s32 marker;          /* 0x0330 */
    u8 pad0334[0xbc];
    s32 flags[14];       /* 0x03f0: water is entry 5 */
    s32 state;           /* 0x0428 */
    s32 states[10];      /* 0x042c */
    u8 pad0454[0x39e8];
    s32 camera;          /* 0x3e3c */
    s32 camera_state;    /* 0x3e40 */
    s32 camera_view;     /* 0x3e44 */
    s32 hands;           /* 0x3e48 */
    u8 pad3e4c[4];
    u8 effects[0x610];   /* 0x3e50 */
    s32 aiming;          /* 0x4460 */
    u8 change_view;      /* 0x4464 */
    u8 pad4465[0x29b];
    f32 elapsed;         /* 0x4700 */
    f32 time_limit;      /* 0x4704 */
    s32 seconds_left;    /* 0x4708 */
    u8 timed;            /* 0x470c */
} Player;

enum { MODE_WATER = 4, MODE_DEEP = 10, MODE_TIMED = 11, MODE_CAVE = 13, MODE_CLIFF = 17 };
enum { VIEW_AIM = 9, VIEW_FOLLOW = 10 };

extern s32 av1_gp_00421f38;    /* the game */
extern s32 av1_g_0042820c[1];  /* the camera */
extern u8 av1_g_0043f9a0[];    /* the clock */
extern u8 av1_g_004442a8[];    /* the event queue */
extern u8 av1_g_003fbf28[];    /* "Flaming_Parts_Trail" */

extern void av1_fn_002c3920(void *events, s32 event, void *data, void *from, void *to);
extern void av1_fn_001bea38(void *player, f32 amount);
extern void av1_fn_002dc8b8(void *player, f32 time);
extern s32 av1_fn_002be8c8(s32 script, s32 a1);
extern void av1_fn_001ba7e8(void *player);
extern void av1_fn_001bf680(void *player);
extern void av1_fn_001c3e78(void *hands);
extern void *av1_fn_0020e540(const void *player);
extern s32 av1_fn_002a8610(const void *name, void *position, void *turn, s32 a3, s32 a4, s32 a5, s32 a6, s32 a7, s32 a8);
extern void av1_fn_002aa0b8(s32 effect);
extern void av1_fn_001c2750(void *marker);
extern void av1_fn_002271f8(void *camera, f32 amount);
extern void *av1_fn_00226b80(void *views, s32 view);
extern s32 av1_fn_00226b30(void *views, s32 view);
extern void av1_fn_001ae080(void *view);
extern void av1_fn_00228f70(void *view, void *player, s32 target, s32 a3);
extern void av1_fn_001c1a40(void *player);
extern void av1_fn_001c1ae0(void *player);
extern void av1_fn_001c1bb8(void *player);
extern void av1_fn_001bafb8(void *player);
extern void av1_fn_001c6820(void *effects);

#define CLOCK ((const Clock *)(const void *)av1_g_0043f9a0)
#define THE_CAMERA ((Camera *)PS2_PTR(av1_g_0042820c[0]))

typedef struct { u8 yes; } Answer;

static __inline__ s32 game_mode(void) {
    return ((const Rules *)PS2_PTR(((const Game *)PS2_PTR(av1_gp_00421f38))->rules))->mode;
}

static __inline__ void send(s32 event, void *data, void *from) {
    av1_fn_002c3920(av1_g_004442a8, event, data, from, 0);
}

static __inline__ f32 lane_y(ps2_u128 v) { f32 f; PS2_MMI_PROT3W_W1_NV(f, v); return f; }

static __inline__ f32 water_height(void *water) {
    f32 height;
    const Method *method = &((const WaterMethods *)PS2_PTR(((const Water *)water)->vtbl))->get_height;
    PS2_CALLFN(void, (void *, f32 *), method->fn)((u8 *)water + method->delta, &height);
    return height;
}

static __inline__ Answer is_under(const Player *self, f32 height) {
    Answer under;
    under.yes = lane_y(self->position) < height;
    return under;
}
static __inline__ Answer is_standing(const Player *self) {
    Answer standing;
    standing.yes = 0;
    if (self->on_ground) standing.yes = self->air_frames <= 0;
    return standing;
}

static __inline__ Answer has_fallen(const Player *self, s32 height) {
    Answer fallen;
    fallen.yes = 0;
    if (lane_y(self->position) < height) {
        if (!is_standing(self).yes) fallen.yes = 1;
    }
    return fallen;
}

static __inline__ Answer is_safe(const Player *self) {
    Answer safe;
    safe.yes = self->safe_time != 0.0f;
    return safe;
}

static __inline__ void die(Player *self) {
    self->fall_time = 0.0f;
    av1_fn_002dc8b8(self, self->fall_time);
}

static __inline__ s32 is_near(f32 a, f32 b) {
    f32 d = a - b;
    PS2_FPU_ABS_S(d, d);
    return d < 1e-7f;
}

static __inline__ Answer is_flaming(const Player *self) {
    Answer flaming;
    flaming.yes = 0;
    if (((const Powers *)av1_fn_0020e540(self))->on_fire && is_near(self->health, self->full_health)) flaming.yes = 1;
    return flaming;
}

static __inline__ s32 state_can_enter(State *state) {
    const Method *method = &((const StateMethods *)PS2_PTR(state->vtbl))->can_enter;
    return PS2_CALLFN(s32, (void *), method->fn)((u8 *)state + method->delta);
}
static __inline__ s32 state_enter(State *state) {
    const Method *method = &((const StateMethods *)PS2_PTR(state->vtbl))->enter;
    return PS2_CALLFN(s32, (void *), method->fn)((u8 *)state + method->delta);
}
static __inline__ void state_update(State *state) {
    const Method *method = &((const StateMethods *)PS2_PTR(state->vtbl))->enter;
    PS2_CALLFN(void, (void *), method->fn)((u8 *)state + method->delta);
}
static __inline__ void state_leave(State *state) {
    const Method *method = &((const StateMethods *)PS2_PTR(state->vtbl))->leave;
    PS2_CALLFN(void, (void *), method->fn)((u8 *)state + method->delta);
}
static __inline__ s32 state_run(State *state) {
    const Method *method = &((const StateMethods *)PS2_PTR(state->vtbl))->run;
    return PS2_CALLFN(s32, (void *), method->fn)((u8 *)state + method->delta);
}
static __inline__ void state_tick(State *state, f32 time) {
    const Method *method = &((const StateMethods *)PS2_PTR(state->vtbl))->tick;
    PS2_CALLFN(void, (void *, f32), method->fn)((u8 *)state + method->delta, time);
}
static __inline__ s32 view_kind(View *view) {
    const Method *method = &((const ViewMethods *)PS2_PTR(view->vtbl))->kind;
    return PS2_CALLFN(s32, (void *), method->fn)((u8 *)view + method->delta);
}

static __inline__ void copy_turn(f32 *to, const f32 *from) {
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

/* Changes to another view and remembers where the camera was. */
static __inline__ void camera_change(Camera *camera, s32 view) {
    if (av1_fn_00226b30(&camera->views, view)) {
        camera->old_zoom = camera->zoom;
        camera->old_position = camera->position;
        copy_turn(camera->old_turn, camera->turn);
    }
}

/* Aiming and following take turns: the one that is not `view`. */
static __inline__ s32 other_view(s32 view) { return view == VIEW_AIM ? VIEW_FOLLOW : VIEW_AIM; }

/* Everything the player does in a frame. */
void func_001BAFF0(Player *self) {
    s32 i, n, mode, kind, view;

    if (game_mode() == MODE_TIMED && self->timed) {
        self->elapsed += CLOCK->frame_time;
        self->seconds_left = (s32)self->time_limit - (s32)(self->elapsed - (f32)((s32)(self->elapsed * (1.0f / 60.0f)) * 60));
        if (self->seconds_left <= 0) send(0x200eb, 0, 0);
    }
    if (game_mode() == MODE_WATER) {
        f32 height = water_height(PS2_PTR(self->flags[5]));
        if (is_under(self, height).yes) {
            av1_fn_001bea38(self, CLOCK->frame_time * -2.0f);
            if (self->health <= 0.0f) av1_fn_002dc8b8(self, 0.0f);
        }
    }
    mode = game_mode();
    if (mode != MODE_CLIFF && mode != MODE_CAVE && mode != MODE_DEEP) {
        if (has_fallen(self, -100).yes) die(self);
    } else if (game_mode() == MODE_DEEP) {
        if (has_fallen(self, -1700).yes) {
            send(0x2004a, 0, 0);
            die(self);
        }
    } else {
        if (has_fallen(self, -1200).yes) die(self);
    }

    if ((s16)av1_fn_002be8c8(self->script, 0) == 1) av1_fn_001ba7e8(self);
    av1_fn_001bf680(self);
    av1_fn_001c3e78(PS2_PTR(self->hands));

    if (is_flaming(self).yes) {
        if (!self->flames) {
            self->flames = av1_fn_002a8610(av1_g_003fbf28, &self->position, self->turn, 0, 0, 0, 0, 0, -1);
        }
    } else if (self->flames) {
        av1_fn_002aa0b8(self->flames);
        self->flames = 0;
    }
    if (self->marker) av1_fn_001c2750(PS2_PTR(self->marker));

    for (i = 0; i < 10; i++) state_tick((State *)PS2_PTR(self->states[i]), CLOCK->frame_time);
    for (i = 0; i < 10; i++) {
        if (state_can_enter((State *)PS2_PTR(self->states[i]))) {
            if (i != self->state_index) {
                if (self->state_index < 10) state_leave((State *)PS2_PTR(self->states[self->state_index]));
                self->state = state_enter((State *)PS2_PTR(self->states[i]));
                self->state_index = i;
                if (self->marker) av1_fn_001c2750(PS2_PTR(self->marker));
            } else {
                self->state = state_run((State *)PS2_PTR(self->states[i]));
            }
            break;
        }
    }
    for (n = 0; n < 14; n++) {
        if (self->flags[n]) *(u8 *)PS2_PTR(self->flags[n]) = 0;
    }

    if (self->camera_view && self->camera_state != self->state) {
        av1_fn_002271f8(PS2_PTR(self->camera), 1.0f);
        if (self->camera_view == VIEW_FOLLOW) {
            av1_fn_001ae080(av1_fn_00226b80(&((Camera *)PS2_PTR(self->camera))->views, VIEW_FOLLOW));
        }
        camera_change((Camera *)PS2_PTR(self->camera), self->camera_view);
        self->camera_view = 0;
    }
    kind = view_kind((View *)PS2_PTR(THE_CAMERA->view));
    if (self->change_view) {
        view = -1;
        switch (kind) {
        case VIEW_AIM:
            if (!self->aiming) {
                view = other_view(kind);
            } else {
                s32 target = ((const CameraView *)av1_fn_00226b80(&THE_CAMERA->views, VIEW_AIM))->target;
                send(0x20003, &target, self);
                view = target ? kind : -1;
            }
            break;
        case VIEW_FOLLOW:
            if (self->aiming) view = other_view(kind);
            break;
        }
        if (view == VIEW_AIM) {
            FindTarget find;
            find.position = self->position;
            find.target = 0;
            send(0x20004, &find, self);
            av1_fn_00228f70(av1_fn_00226b80(&THE_CAMERA->views, VIEW_AIM), self, find.target, 0);
        }
        if (view != -1) camera_change(THE_CAMERA, view);
        self->change_view = 0;
    }

    if (((const Hands *)PS2_PTR(self->hands))->held) av1_fn_001c1a40(self);
    if (((const Hands *)PS2_PTR(self->hands))->carried) av1_fn_001c1ae0(self);
    if (self->riding) av1_fn_001c1bb8(self);
    av1_fn_001bafb8(self);

    if (is_safe(self).yes) {
        f32 time = CLOCK->frame_time;
        if (self->safe_time > 0.0f) {
            self->safe_time -= time;
            if (self->safe_time < 0.0f) self->safe_time = 0.0f;
        } else if (self->safe_time < 0.0f) {
            self->safe_time += time;
            if (self->safe_time > 0.0f) self->safe_time = 0.0f;
        }
    }
    av1_fn_001c6820(self->effects);
    state_update((State *)PS2_PTR(self->state));
}
