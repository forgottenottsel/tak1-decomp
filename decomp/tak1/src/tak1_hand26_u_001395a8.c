#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern u32 av1_fn_0012e1d8(void); /* the open dialog, or 0 */
extern void av1_fn_001ae080(void *orbit);
extern void av1_fn_001b0fb8(void *state, s32 player);
extern void av1_fn_001b1e90(void *chase, s32 player, f32 distance, f32 height, f32 angle);
extern void av1_fn_001b28e0(void *state, s32 player);
extern void av1_fn_001b3588(void *attached, s32 mode);
extern void av1_fn_001b38d0(void *attached, ps2_u128 position);
extern void av1_fn_001b93c0(s32 player, s32 on);
extern s32 av1_fn_00226b30(void *states, s32 id); /* changes the state; whether that worked */
extern s32 av1_fn_0022a950(s32 settings, const void *section); /* starts a section */
extern s32 av1_fn_0022adc8(s32 settings, const void *section);
extern s32 av1_fn_0022b5c0(s32 settings, const void *section, const void *name, void *value, f32 scale, s32 inverse, s32 a5, s32 a6, s32 a7);
extern void av1_fn_00250340(f32 view_angle);
extern void av1_fn_00297cf0(void *lod, s32 views, const void *name);
extern void av1_fn_00297dd8(void *lod, s32 view, s32 camera);
extern void av1_fn_002c5520(void *lod, s32 camera, const void *name);
extern void av1_fn_002c5568(void *lod, s32 view, s32 camera);
extern u8 av1_g_003e5700[];
extern u8 av1_g_00422180[]; /* "Display" */
extern u8 av1_g_00422188[]; /* "FieldOfView" */
extern u8 av1_g_00422198[]; /* "ActorLOD" */
extern u8 av1_g_004221a8[]; /* "MeshLOD" */
extern s32 av1_g_0042820c;  /* the cameras, one per player */
extern s32 av1_g_004283ac;  /* the settings reader */
extern u8 av1_g_00440c58[]; /* the detail levels of meshes */

typedef struct { s16 delta; s16 index; s32 fn; } Method;
typedef struct {
    u8 pad00[0x18];
    Method set_default;    /* 0x18: it is the first state */
    Method added;          /* 0x20 */
} StateTable;
/* What every camera state starts with; the states of a camera form a ring. */
typedef struct {
    s32 next;              /* 0x00 */
    s32 previous;          /* 0x04 */
    s32 id;                /* 0x08 */
    s32 table;             /* 0x0c */
} State;
#define STATE(address) ((State *)PS2_PTR(address))
typedef struct { u8 pad00[0x10]; s32 state; } States;

typedef struct { State state; ps2_u128 quads_10[0x45]; } SplineState;
typedef struct {
    State state;
    u8 pad10[0x30];
    s32 player;            /* 0x40 */
    f32 real_44;
    f32 real_48;
    f32 real_4c;
    f32 real_50;
    f32 real_54;
    f32 real_58;
    u8 pad5c[4];
    ps2_u128 quad_60;
} BossState;
typedef struct {
    State state;
    f32 real_10;
    u8 pad14[8];
    s32 player;            /* 0x1c */
    ps2_u128 offset;       /* 0x20 */
    u8 pad30[0x10];
} ShoulderState;
typedef struct { State state; u8 pad010[0x60]; s32 word_70; u8 pad074[0xc]; ps2_u128 quads_80[0x18]; } ChaseState;
typedef struct { State state; ps2_u128 quads_10[3]; s32 player; u8 pad44[0xc]; } FirstPersonState;
typedef struct { State state; ps2_u128 quads_10[2]; } FixedState;
typedef struct { State state; ps2_u128 quads_10[5]; } FollowState;
typedef struct { State state; ps2_u128 quads_10[7]; } FlyState;
typedef struct { State state; s32 player; u8 pad14[0xc]; ps2_u128 quads_20[0x28]; } OrbitState;
typedef struct { State state; s32 player; u8 pad14[0xc]; ps2_u128 quads_20[6]; } SideState;
typedef struct { State state; ps2_u128 quads_10[4]; } PathState;
typedef struct { State state; s32 player; u8 pad14[0xc]; ps2_u128 quads_20[0xc]; u8 pade0[8]; s32 other_player; u8 pad0ec[0x74]; } AttachedState;

enum {
    STATE_CHASE = 1, STATE_FIRST_PERSON = 2, STATE_BOSS = 3, STATE_FOLLOW = 4, STATE_FIXED = 6, STATE_FLY = 9,
    STATE_ORBIT = 10, STATE_SIDE = 11, STATE_PATH = 12, STATE_ATTACHED = 13, STATE_SPLINE = 14, STATE_SHOULDER = 15,
    STATE_STILL = 17
};

typedef struct { f32 m[3][3]; } Axes;
typedef struct {
    u8 pad00[0x40];
    ps2_u128 position;     /* 0x40 */
    Axes axes;             /* 0x50 */
    States states;         /* 0x74 */
    u8 has_blend;          /* 0x88 */
    f32 blend_time;        /* 0x8c */
    f32 blend_left;        /* 0x90 */
    u8 pad94[0xc];
    ps2_u128 from_position; /* 0xa0 */
    Axes from_axes;        /* 0xb0 */
    u8 padd4[0x1c];
} Camera;
static __inline__ Camera *cameras(void) { return (Camera *)PS2_PTR(av1_g_0042820c); }

typedef struct { u8 pad00[0x40]; ps2_u128 position; } Player;
typedef struct { u8 pad000[0x1a0]; s32 table; } Dialog;
typedef struct { u8 pad000[0x3e8]; Method refresh; } DialogTable;
typedef struct { u8 pad00[0x18]; f32 view_angle; } Display;
typedef struct {
    u8 pad00[4];
    u32 level;             /* 0x04 */
    u8 pad08[8];
    u32 player_count;      /* 0x10 */
    u8 pad14[4];
    u32 view_count;        /* 0x18 */
    u8 pad1c[4];
    s32 mode;              /* 0x20 */
} Setup;
#define SETUP(self) ((const Setup *)PS2_PTR((self)->setup))

typedef struct {
    u8 pad0000[0x40];
    ps2_u128 start_position[2]; /* 0x0040 */
    u8 pad0060[0x1bc];
    s32 setup;             /* 0x021c */
    u8 pad0220[0x2c];
    s32 players[2];        /* 0x024c */
    u8 pad0254[0x1888];
    f32 view_angle;        /* 0x1adc */
    f32 full_view_angle;   /* 0x1ae0 */
    u8 pad1ae4[0x1ec];
    SplineState spline[2]; /* 0x1cd0 */
    BossState boss[2];     /* 0x2590 */
    ShoulderState shoulder[2]; /* 0x2670 */
    ChaseState chase[2];   /* 0x26f0 */
    FirstPersonState first_person[2]; /* 0x2af0 */
    FixedState still[2];   /* 0x2b90 */
    FollowState follow[2]; /* 0x2bf0 */
    FlyState fly[2];       /* 0x2cb0 */
    FollowState look[2];   /* 0x2db0 */
    FixedState fixed[2];   /* 0x2e70 */
    OrbitState orbit[2];   /* 0x2ed0 */
    SideState side[2];     /* 0x3410 */
    PathState path[2];     /* 0x3510 */
    AttachedState attached[2]; /* 0x35b0 */
    u8 actor_lod[0x4c];    /* 0x3870 */
    s32 first_state;       /* 0x38bc */
    u8 flag_38c0;
    u8 flag_38c1;
} Session;

static __inline__ ps2_u128 vec_make(f32 x, f32 y, f32 z) {
    ps2_u128 v;
    PS2_MMI_PEXTLW_NV(v, z, x);
    PS2_MMI_PEXTLW_NV(v, y, v);
    return v;
}
static __inline__ void axes_copy(Axes *to, const Axes *from) {
    to->m[0][0] = from->m[0][0];
    to->m[0][1] = from->m[0][1];
    to->m[0][2] = from->m[0][2];
    to->m[1][0] = from->m[1][0];
    to->m[1][1] = from->m[1][1];
    to->m[1][2] = from->m[1][2];
    to->m[2][0] = from->m[2][0];
    to->m[2][1] = from->m[2][1];
    to->m[2][2] = from->m[2][2];
}

static __inline__ void state_set_id(State *state, s32 id) { state->id = id; }
static __inline__ void state_call(State *state, const Method *method) {
    PS2_CALLFN(void, (s32), method->fn)(PS2_ADDR(state) + method->delta);
}
static __inline__ State *states_current(const States *states) { return STATE(states->state); }
static __inline__ State *state_next(const State *state) { return STATE(state->next); }
static __inline__ s32 state_exists(const State *state) { return state != 0; }
/* Puts a state into the ring; the first one becomes the current one. */
static __inline__ void states_insert(States *states, State *state) {
    State *first = states_current(states);
    if (state_exists(first)) {
        State *next = state_next(first);
        first->next = PS2_ADDR(state);
        state->previous = PS2_ADDR(first);
        state->next = PS2_ADDR(next);
        if (state_exists(next)) {
            next->previous = PS2_ADDR(state);
        } else {
            state->next = PS2_ADDR(first);
            first->previous = PS2_ADDR(state);
        }
    } else {
        states->state = PS2_ADDR(state);
        state_call(state, &((const StateTable *)PS2_PTR(state->table))->set_default);
    }
}
static __inline__ void states_add(States *states, State *state) {
    states_insert(states, state);
    state_call(state, &((const StateTable *)PS2_PTR(state->table))->added);
}
static __inline__ States *camera_states(Camera *camera) { return &camera->states; }
/* Changes the state; when that worked, the camera blends over from where it is. */
static __inline__ void camera_change(Camera *camera, s32 id) {
    if (av1_fn_00226b30(camera_states(camera), id)) {
        camera->blend_left = 0.0f;
        if (camera->has_blend) {
            camera->blend_left = camera->blend_time;
            camera->from_position = camera->position;
            axes_copy(&camera->from_axes, &camera->axes);
        }
    }
}

static __inline__ void camera_add(Camera *camera, State *state) { states_add(camera_states(camera), state); }

static __inline__ void chase_set_70(ChaseState *chase, s32 to) { chase->word_70 = to; }
static __inline__ void vec_set(ps2_u128 *to, f32 x, f32 y, f32 z) { *to = vec_make(x, y, z); }

/* Makes the camera states of every player, and picks the one that each level starts with. */
s32 func_001395A8(Session *self) {
    u32 i;

    self->view_angle = ((const Display *)(const void *)av1_g_003e5700)->view_angle;
    self->full_view_angle = ((const Display *)(const void *)av1_g_003e5700)->view_angle;
    (void)av1_fn_0022a950(av1_g_004283ac, av1_g_00422180);
    (void)av1_fn_0022b5c0(av1_g_004283ac, av1_g_00422180, av1_g_00422188, &self->view_angle, 1.0f, 0, 0, -1, 0);
    (void)av1_fn_0022adc8(av1_g_004283ac, av1_g_00422180);
    if (SETUP(self)->player_count == 2) self->view_angle *= 0.8f;
    av1_fn_00250340(self->view_angle);
    (void)av1_fn_0022a950(av1_g_004283ac, av1_g_00422180);

    for (i = 0; i < SETUP(self)->player_count; i++) {
        camera_add(&cameras()[i], &self->chase[i].state);
        camera_add(&cameras()[i], &self->first_person[i].state);
        camera_add(&cameras()[i], &self->boss[i].state);
        camera_add(&cameras()[i], &self->spline[i].state);
        camera_add(&cameras()[i], &self->shoulder[i].state);
        camera_add(&cameras()[i], &self->still[i].state);
        camera_add(&cameras()[i], &self->follow[i].state);
        camera_add(&cameras()[i], &self->look[i].state);
        camera_add(&cameras()[i], &self->fixed[i].state);
        camera_add(&cameras()[i], &self->fly[i].state);
        camera_add(&cameras()[i], &self->orbit[i].state);
        camera_add(&cameras()[i], &self->side[i].state);
        camera_add(&cameras()[i], &self->path[i].state);
        camera_add(&cameras()[i], &self->attached[i].state);

        state_set_id(&self->follow[i].state, STATE_FOLLOW);
        av1_fn_001b0fb8(&self->look[i], self->players[i]);
        av1_fn_001b28e0(&self->fixed[i], self->players[i]);
        state_set_id(&self->spline[i].state, STATE_SPLINE);
        state_set_id(&self->shoulder[i].state, STATE_SHOULDER);
        self->shoulder[i].player = self->players[i];
        vec_set(&self->shoulder[i].offset, 0.0f, 0.5f, 0.0f);
        self->shoulder[i].real_10 = -0.5f;
        state_set_id(&self->chase[i].state, STATE_CHASE);
        av1_fn_001b1e90(&self->chase[i], self->players[i], 3.0f, 1.0f, 0.0f);
        chase_set_70(&self->chase[i], 1);
        state_set_id(&self->boss[i].state, STATE_BOSS);
        self->boss[i].player = self->players[i];
        self->boss[i].real_44 = 3.0f;
        self->boss[i].real_48 = 3.0f;
        self->boss[i].real_4c = 4.0f;
        self->boss[i].real_50 = 7.0f;
        self->boss[i].real_54 = 1.0f;
        self->boss[i].real_58 = 0.5f;
        state_set_id(&self->orbit[i].state, STATE_ORBIT);
        self->orbit[i].player = self->players[i];
        av1_fn_001ae080(&self->orbit[i]);
        state_set_id(&self->side[i].state, STATE_SIDE);
        self->side[i].player = self->players[i];
        state_set_id(&self->path[i].state, STATE_PATH);
        state_set_id(&self->attached[i].state, STATE_ATTACHED);
        self->attached[i].player = self->players[i];
        state_set_id(&self->fixed[i].state, STATE_FIXED);
        av1_fn_001b28e0(&self->fixed[i], self->players[i]);
        self->first_person[i].player = self->players[i];
        state_set_id(&self->first_person[i].state, STATE_FIRST_PERSON);
        state_set_id(&self->still[i].state, STATE_STILL);
        state_set_id(&self->fly[i].state, STATE_FLY);

        self->flag_38c0 = 0;
        switch (SETUP(self)->level) {
        case 0xd:
        case 0x11:
            self->first_state = STATE_SIDE;
            break;
        case 0x0:
        case 0x21:
            switch (SETUP(self)->mode) {
            case 1:
                self->first_state = STATE_ORBIT;
                break;
            case 3:
                self->first_state = STATE_ORBIT;
                if (av1_fn_0012e1d8()) {
                    Dialog *dialog = (Dialog *)PS2_PTR(av1_fn_0012e1d8());
                    const Method *refresh = &((const DialogTable *)PS2_PTR(dialog->table))->refresh;
                    PS2_CALLFN(void, (s32), refresh->fn)(PS2_ADDR(dialog) + refresh->delta);
                }
                break;
            case 5:
                self->first_state = STATE_ORBIT;
                break;
            }
            break;
        case 11:
        default:
            self->first_state = STATE_ORBIT;
            break;
        }
        self->flag_38c1 = self->flag_38c0;
        camera_change(&cameras()[i], self->first_state);
        av1_fn_001b93c0(self->players[i], 1);
    }

    if (SETUP(self)->level == 11 && SETUP(self)->view_count >= 2) {
        camera_add(&cameras()[1], &self->orbit[1].state);
        camera_add(&cameras()[1], &self->attached[1].state);
        camera_add(&cameras()[1], &self->follow[1].state);
        state_set_id(&self->orbit[1].state, STATE_ORBIT);
        self->orbit[1].player = self->players[0];
        av1_fn_001ae080(&self->orbit[1]);
        state_set_id(&self->attached[1].state, STATE_ATTACHED);
        self->attached[1].player = self->players[0];
        av1_fn_001b3588(&self->attached[1], 10);
        av1_fn_001b38d0(&self->attached[1], ((const Player *)PS2_PTR(self->attached[1].player))->position);
        self->attached[1].other_player = self->players[0];
        state_set_id(&self->follow[1].state, STATE_FOLLOW);
        camera_change(&cameras()[1], STATE_ATTACHED);
    }

    av1_fn_002c5520(self->actor_lod, PS2_ADDR(&cameras()[0]), av1_g_00422198);
    if (SETUP(self)->view_count == 2) av1_fn_002c5568(self->actor_lod, 1, PS2_ADDR(&cameras()[1]));
    av1_fn_00297cf0(av1_g_00440c58, SETUP(self)->view_count, av1_g_004221a8);
    av1_fn_00297dd8(av1_g_00440c58, 0, PS2_ADDR(&cameras()[0]));
    if (SETUP(self)->view_count == 2) av1_fn_00297dd8(av1_g_00440c58, 1, PS2_ADDR(&cameras()[1]));
    return 1;
}
