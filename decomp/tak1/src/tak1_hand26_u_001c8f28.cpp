#include "ps2_types.h"
#include "ps2_new.h"
#include "ps2_vu0_mmi.h"

extern "C" {

/* A callback, as the game stores it: a pointer to a member function. */
struct Callback {
    s32 delta_and_index;
    s32 fn;
};

extern s32 av1_gp_00421628; /* the saved game */
extern s32 av1_gp_00421f38; /* the game */
extern u8 av1_g_0020e2f0[]; /* the script's handler */
extern u8 av1_g_003fc740[]; /* "SnowPathCameraStarted" */
extern u8 av1_g_003fc758[]; /* "SandPathCameraStarted" */
extern u8 av1_g_003fc770[]; /* "BoardWallSplatFreeze" */
extern u8 av1_g_003fc788[]; /* "BoardWallSplatRepel" */
extern u8 av1_g_003fc7a0[]; /* "GetBoardProneOrientation" */
extern u8 av1_g_003fc7c0[]; /* "GetBoardWallOrientation" */
extern u8 av1_g_00401858[];
extern u8 av1_g_00401960[];
extern u8 av1_g_00401978[];
extern u8 av1_g_00401990[]; /* the classes' methods */
extern u8 av1_g_004260b0[];
extern u8 av1_g_004260b8[];
extern u8 av1_g_004260c0[];
extern u8 av1_g_004260c8[];
extern u8 av1_g_004260d0[]; /* callbacks */
extern u8 av1_g_004260d8[]; /* "BoardJumpLaunch" */
extern u8 av1_g_004260e8[];
extern u8 av1_g_004260f0[];
extern u8 av1_g_004260f8[];
extern u8 av1_g_00426100[]; /* callbacks */
extern void av1_fn_00100108(void *sound);
extern s32 av1_fn_001238f8(void *counters, const void *name);
extern s32 av1_fn_001be110(s32 script, const void *handler, const void *event, void *object, s32 a4);
extern s32 av1_fn_001be138(s32 script, void *listener, const void *event, s32 a3);
extern void av1_fn_001c2b60(void *states);
extern void av1_fn_00343a58(void *animation);

#define CALLBACK(global) (*(const Callback *)(const void *)(global))

struct States {
    u8 bytes[0x94];
    States() { av1_fn_001c2b60(this); }
};

/* A callback with the object it is for. */
struct Listener {
    s32 methods;
    s32 object;
    Callback callback;

    Listener(const u8 *table, void *owner, Callback handler) {
        methods = PS2_ADDR(table);
        object = PS2_ADDR(owner);
        callback = handler;
    }
};

/* The same, for the event that ends the ride. */
struct EndListener {
    s32 methods;
    s32 object;
    Callback callback;

    EndListener(void *owner, const u8 *function) {
        methods = PS2_ADDR(av1_g_00401978);
        Callback handler = CALLBACK(function);
        object = PS2_ADDR(owner);
        callback = handler;
    }
};

struct EventListener {
    s32 methods;
    s32 object;
    Callback callback;

    EventListener() {
        methods = PS2_ADDR(av1_g_00401960);
        Callback none = {0, 0};
        object = 0;
        callback = none;
    }
};

struct Animation {
    u8 bytes[0x200];
    Animation() { av1_fn_00343a58(this); }
};

struct Sound {
    u8 bytes[0x170];
    Sound() { av1_fn_00100108(this); }
};

struct Point {
    f32 x, y, z, w;
    Point() {}
};

/* The camera that follows the board on the snow and sand paths. */
struct BoardCamera {
    s32 script;              /* 0x000 */
    s32 vtable;              /* 0x004 */
    States states;           /* 0x008 */
    Listener enter;          /* 0x09c */
    Listener on_0, on_1, on_2, on_3; /* 0x0ac */
    EndListener on_4;        /* 0x0ec */
    s32 board;               /* 0x0fc */
    EventListener freeze;    /* 0x100 */
    EventListener repel;     /* 0x110 */
    EventListener prone;     /* 0x120 */
    EventListener wall;      /* 0x130 */
    Animation animation_0, animation_1, animation_2, animation_3, animation_4, animation_5, animation_6; /* 0x140 */
    u8 padf40[4];
    u8 started;              /* 0xf44 */
    u8 padf45[0x17];
    u8 blending;             /* 0xf5c */
    u8 padf5d[3];
    s32 blend[8];            /* 0xf60 */
    u8 padf80[0xa8];
    u8 launched;             /* 0x1028 */
    u8 pad1029[0x27];
    Sound sound;             /* 0x1050 */
    Point path[7];           /* 0x11c0 */
    Point aims[7];

    BoardCamera(s32 script, s32 board);
};

typedef struct { u8 pad0[0x21c]; s32 screen; } Game;
typedef struct { s32 pad0; s32 id; } GameScreen;
typedef struct { u8 pad0[0x104]; u8 counters[4]; } Save;

#define SCREEN ((const GameScreen *)PS2_PTR(((const Game *)PS2_PTR(av1_gp_00421f38))->screen))
#define SAVE ((Save *)PS2_PTR(av1_gp_00421628))
#define SCREEN_SAND 0xd
#define SCREEN_SNOW 0x11

/* Has the listener call the camera when the event happens. */
static __inline__ void listen(BoardCamera *self, EventListener *listener, const u8 *callback, const u8 *event) {
    Callback handler = CALLBACK(callback);
    listener->object = PS2_ADDR(self);
    listener->callback = handler;
    av1_fn_001be138(self->script, listener, event, 0);
}

/* Builds the camera and starts to listen for the board's events. */
BoardCamera::BoardCamera(s32 new_script, s32 new_board)
    : script(new_script), vtable(PS2_ADDR(av1_g_00401858)), states(),
      enter(av1_g_00401990, this, CALLBACK(av1_g_004260b0)), on_0(av1_g_00401978, this, CALLBACK(av1_g_004260b8)),
      on_1(av1_g_00401978, this, CALLBACK(av1_g_004260b8)), on_2(av1_g_00401978, this, CALLBACK(av1_g_004260c0)),
      on_3(av1_g_00401978, this, CALLBACK(av1_g_004260c8)), on_4(this, av1_g_004260d0),
      board(new_board) {
    launched = 0;
    blending = 0;
    started = 0;
    blend[0] = 0;
    blend[1] = 0;
    blend[3] = 0;
    blend[2] = 0;
    blend[4] = 0;
    blend[5] = 0;
    blend[6] = 0;
    blend[7] = 0;
    if (SCREEN->id == SCREEN_SNOW && av1_fn_001238f8(SAVE->counters, av1_g_003fc740)) started = 1;
    if (SCREEN->id == SCREEN_SAND && av1_fn_001238f8(SAVE->counters, av1_g_003fc758)) started = 1;
    av1_fn_001be110(script, av1_g_0020e2f0, av1_g_004260d8, this, 0);
    listen(this, &freeze, av1_g_004260e8, av1_g_003fc770);
    listen(this, &repel, av1_g_004260f0, av1_g_003fc788);
    listen(this, &prone, av1_g_004260f8, av1_g_003fc7a0);
    listen(this, &wall, av1_g_00426100, av1_g_003fc7c0);
}

}
