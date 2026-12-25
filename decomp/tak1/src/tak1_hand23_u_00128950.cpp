#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern "C" {
extern void av1_fn_0010f600(s32 on);
extern void av1_fn_0010f640(s32 on); /* lets the buttons through or not */
extern s32 av1_fn_0010f650(s32 port); /* was a button pressed: up */
extern s32 av1_fn_0010f6c0(s32 port); /* down */
extern s32 av1_fn_0010f730(s32 port); /* left */
extern s32 av1_fn_0010f7a0(s32 port); /* right */
extern s32 av1_fn_0010f810(s32 port); /* accept */
extern s32 av1_fn_0010f880(s32 port); /* back */
extern s32 av1_fn_0010f928(s32 port);
extern s32 av1_fn_0010f988(s32 port); /* pause */
extern s32 av1_fn_0010fa48(s32 port); /* status */
extern void av1_fn_001232b0(void *saved, s32 level, const void *place, s32 wait);
extern void av1_fn_001237a0(void *saved, const void *name, const void *where, s32 level, s32 count); /* notes things found in a level */
extern s32 av1_fn_001238f8(void *saved, const void *name); /* a number in the saved game */
extern void av1_fn_00123920(void *saved, const void *name, s32 value); /* sets a number in the saved game */
extern s32 av1_fn_00123dd0(void *saved, const void *name); /* how many things of a kind were found */
extern void av1_fn_0012c7c0(void *self, s32 a1);
extern void av1_fn_0012d270(void *self);
extern ps2_bool8 av1_fn_00130c70(const void *status); /* is the status screen open */
extern void av1_fn_00134140(void *status); /* moves in the status screen: up */
extern void av1_fn_00134230(void *status); /* down */
extern void av1_fn_00134320(void *status); /* left */
extern void av1_fn_001346a0(void *status); /* right */
extern void av1_fn_00134ab0(void *status);
extern void av1_fn_00134b28(void *status);
extern void av1_fn_00134ba8(void *status);
extern void av1_fn_00138a88(s32 session, s32 a1, s32 a2, s32 a3); /* stops the game or lets it run */
extern void av1_fn_00138f78(s32 session, s32 open); /* opens or closes the status screen */
extern void av1_fn_001c3b80(void * items, s32 power);
extern void av1_fn_001c3d30(void * items, s32 power);
extern s32 av1_fn_001c44f0(void * items, s32 kind, s32 a2, s32 count); /* gives the player things */
extern void av1_fn_00287fb8(const void *name, s32 a1); /* plays a sound */
extern s32 av1_fn_00287fe0(const void *name, s32 a1, f32 volume, f32 pitch);
extern void av1_fn_0033a9f0(void *dialog, s32 a1);
extern void av1_fn_0033aaa8(void *dialog, s32 a1, f32 a2);
extern void av1_fn_0033b0f8(void *dialog, s32 a1, f32 a2);
extern void av1_fn_0033b310(void *dialog, const void *title);
extern void av1_fn_0033b338(void *dialog, f32 r, f32 g, f32 b, f32 a);
extern void av1_fn_0033b358(void *dialog, f32 a1, f32 a2, f32 a3);
extern void av1_fn_0033b3b0(void *dialog, s32 a1, s32 a2, s32 a3, s32 a4);
extern ps2_bool8 av1_fn_0033b3e0(const void *dialog); /* is a dialog open */
extern void av1_fn_0033bfb8(void *dialog, const void *text);
extern void av1_fn_0033bfd8(void *dialog, f32 r, f32 g, f32 b, f32 a);
extern void av1_fn_0033bff8(void *dialog, f32 a1, f32 a2, f32 a3);
extern void av1_fn_0033c050(void *dialog, s32 a1, s32 a2, s32 a3, s32 a4);
extern s32 av1_fn_0033c3e0(void *dialog);
extern void av1_fn_0033c440(void *dialog, s32 a1);
extern f32 av1_fn_0033f728(void); /* the width of the screen */
extern f32 av1_fn_0033f760(void); /* the height of the screen */
extern void av1_fn_0033f838(void *part, s32 texture, s32 frame, s32 a3, s32 a4, s32 a5);
extern void av1_fn_0033f8b8(void *part);
extern void av1_fn_0033fcd8(void *part);
extern void av1_fn_00340258(void *part, f32 *x, f32 *y); /* where a part is */
extern void av1_fn_00340270(void *part, f32 x, f32 y);
extern void av1_fn_00340348(void *part, f32 width, f32 height);
extern void av1_fn_003403f0(void *part, s32 layer);
extern void av1_fn_003404c8(void *part, f32 r, f32 g, f32 b, f32 a); /* colours a part */
extern f32 av1_fn_00341120(const void *part); /* a part's width */
extern const void *av1_fn_00343040(const void *format, ...); /* builds a text */
extern void av1_fn_00343d20(void *label, const void *text);
extern void av1_fn_00345800(void *label, f32 width);
extern void av1_fn_003492e8(s32 sounds, s32 a1);
extern void av1_fn_003493a0(s32 sounds, s32 a1);
extern void av1_fn_0034e1d8(s32 a0);
extern s32 av1_fn_003811d0(const void *a, const void *b); /* compares two texts */
extern s32 av1_gp_00421628; /* the program */
extern s32 av1_gp_00421d84; /* how many buttons were noted */
extern s32 av1_g_00421f38; /* the game being played */
extern s32 av1_g_0042a8fc; /* the controllers */
extern s32 av1_g_0042b988;
extern s32 av1_g_0043f9dc[];
extern s32 av1_g_003df3f8[]; /* the cheats: eight buttons each */
extern s32 av1_g_003df418[]; /* the last eight buttons */
extern s32 av1_g_003df438[];
extern s32 av1_g_003df458[];
extern s32 av1_g_003df478[];
extern s32 av1_g_003df498[];
extern s32 av1_g_003df4b8[];
extern s32 av1_g_003df4d8[];
extern u8 av1_g_003ef920[]; /* why the game stopped */
extern u8 av1_g_003f1b20[]; /* "Problem Detected" */
extern u8 av1_g_00420c68[]; /* "Dualshock 2" */
extern u8 av1_g_00421b50[]; /* "phase" */
extern u8 av1_g_00421050[]; /* "%d" */
extern u8 av1_g_00421058[]; /* "%d%%" */
extern u8 av1_g_00420ce0[]; /* "plant" */
extern u8 av1_g_00420cf8[]; /* "yorbel" */
extern u8 av1_g_00421dd0[]; /* "moonstone" */
extern u8 av1_g_00420c88[]; /* "menu_up" */
extern u8 av1_g_00420c78[]; /* "menu_down" */
extern u8 av1_g_00420b48[]; /* where the things came from */
extern u8 av1_g_00421b20[]; /* "introFMV" */
extern u8 av1_g_00420d28[]; /* "GetRattleFMV" */
extern u8 av1_g_00420d38[]; /* "LokDeadFMV" */
extern u8 av1_g_00420d58[]; /* "LokResFMV" */
extern u8 av1_g_00420d68[]; /* "TakHeroFMV" */
extern u8 av1_g_00420b70[]; /* "mumking" */
extern u8 av1_g_00420b78[]; /* "srbf_beg" */
extern u8 av1_g_00420b88[]; /* "hubdink" */
extern u8 av1_g_00420b90[]; /* "UndDoor" */
extern u8 av1_g_00420b98[]; /* "pulfingr" */
extern u8 av1_g_00420ba8[]; /* "chknboth" */
extern u8 av1_g_00420bb8[]; /* "deadburi" */
extern u8 av1_g_00420bc8[]; /* "sprtwrld" */
extern u8 av1_g_00420bd8[]; /* "coconut" */
extern u8 av1_g_00420be0[]; /* "gtsnwbrd" */
extern u8 av1_g_00420bf0[]; /* "tlocapr" */
extern u8 av1_g_00420bf8[]; /* "Final" */
extern u8 av1_g_00421de0[]; /* "yorb_pu" */
extern u8 av1_g_00421de8[]; /* "g_tiki_pu" */
extern u8 av1_g_00421df8[]; /* "g_featherpu2" */
}

typedef struct {
    s16 delta;
    s16 index;
    s32 fn;
} Method;

typedef struct {
    u8 pad_0000[0x368];
    Method on_stop;
    u8 pad_0370[0x28];
    Method on_up;
    Method on_down;
    Method on_left;
    Method on_right;
    Method on_accept;
    Method on_back;
    Method on_pause;
    Method on_status;
} ScreenVtbl;

typedef struct {
    u8 pad_0000[0x10];
    Method name;
    u8 pad_0018[0x8];
    Method is_connected;
} PadVtbl;

typedef struct {
    u8 pad_0000[0x28];
    Method pad;
} PadsVtbl;

/* A button: whether it is down now and was down before. */
typedef struct {
    u8 down;
    u8 before;
} Button;

typedef struct {
    Button button[16];
    u8 pad_0020[0x50];
    s32 vtbl;
} Pad;

/* What every screen and dialog starts with. */
typedef struct {
    u8 pad_0000[0x110];
    s32 layer;
    u8 pad_0114[0x8c];
    s32 vtbl;
    u8 pad_01a4[0xc];
    s32 texture;
} Screen;

typedef struct {
    Screen screen;
    u8 pad_01b4[0x5f4c];
    u8 text[4];
    u8 pad_6104[0x5238];
    s32 id;
} Dialog;

typedef struct {
    u8 pad_0000[0x14];
    s32 texture;
} Shade;

typedef struct {
    u8 pad_0000[0x18];
    u8 place[0x20];
    s32 level;
} Warp;

/* The menus and what is drawn over the game. */
typedef struct {
    Screen screen;
    u8 pad_01b4[0x72fc];
    u8 is_title;
    u8 pad_74b1[0xb18f];
    Dialog pause_menu;
    u8 pad_1d980[0x1b0];
    Dialog options;
    u8 pad_28e70[0x370];
    u8 found_label[4];
    u8 pad_291e4[0x20c];
    u8 counters[4];
    u8 pad_293f4[0x36c];
    u8 health_label[4];
    u8 pad_29764[0x57c];
    u8 lives_label[4];
    u8 pad_29ce4[0x20c];
    u8 status[4];
    u8 pad_29ef4[0x4238c];
    Dialog message;
    u8 pad_775c0[0x360];
    Shade shade;
    u8 pad_77938[0x198];
    s32 focus;
    u8 pad_77ad4[0x5];
    u8 counters_shown;
    u8 pad_77ada[0x2];
    u8 is_leaving;
    u8 is_stopped;
    u8 no_status;
    u8 pad_77adf[0x7b1];
    u8 is_warping;
    u8 pad_78291[0x854f];
    s32 warps;
    s32 warp_count;
    s32 warp;
    s32 word_807ec;
} FrontEnd;

typedef struct {
    u8 pad_0000[0x54];
    s32 plants;
    u8 pad_0058[0x8];
    s32 lives;
    u8 pad_0064[0x20];
    s32 moonstones;
    u8 pad_0088[0x68];
    s32 yorbels;
} Items;

typedef struct {
    u8 pad_0000[0x298];
    f32 health;
    f32 full_health;
    u8 pad_02a0[0x3ba8];
    s32 items;
} Player;

typedef struct {
    u8 pad_0000[0x20];
    s32 mode;
} GameState;

typedef struct {
    u8 pad_0000[0x21c];
    s32 state;
    u8 pad_0220[0x2c];
    s32 player;
    u8 pad_0250[0x4];
    s32 player_count;
} Session;

typedef struct {
    u32 pad_00;
    u32 bits : 15;
    u32 is_busy : 1;
    u32 pad_30 : 16;
} LoaderFlags;

typedef struct {
    u8 pad_0000[0x28];
    LoaderFlags flags;
} Loader;

typedef struct {
    u8 pad_0000[0xc0];
    u8 all_open;
    u8 pad_00c1[0x43];
    u8 saved[4];
    u8 pad_0108[0x50d4];
    s32 loader;
} App;

static __inline__ u8 is_busy(const Loader *loader) { return loader->flags.is_busy; }
static __inline__ App *app(void) { return (App *)PS2_PTR(av1_gp_00421628); }
static __inline__ Session *session(void) { return (Session *)PS2_PTR(av1_g_00421f38); }
static __inline__ s32 game_mode(void) { return ((const GameState *)PS2_PTR(session()->state))->mode; }
static __inline__ Player *player(void) { return session()->player_count ? (Player *)PS2_PTR(session()->player) : (Player *)0; }
static __inline__ Items *items(const Player *owner) { return (Items *)PS2_PTR(owner->items); }

/* The first controller. */
static __inline__ Pad *pad(s32 port) {
    u8 *pads = (u8 *)PS2_PTR(av1_g_0042a8fc);
    const Method *method = &((const PadsVtbl *)PS2_PTR(*(s32 *)pads))->pad;
    return (Pad *)PS2_PTR(PS2_CALLFN(s32, (void *, s32), method->fn)(pads + method->delta, port));
}

static __inline__ s32 is_connected(Pad *self) {
    const Method *method = &((const PadVtbl *)PS2_PTR(self->vtbl))->is_connected;
    return PS2_CALLFN(s32, (void *), method->fn)((u8 *)self + method->delta);
}

static __inline__ const void *pad_name(Pad *self) {
    const Method *method = &((const PadVtbl *)PS2_PTR(self->vtbl))->name;
    return PS2_PTR(PS2_CALLFN(s32, (void *), method->fn)((u8 *)self + method->delta));
}

/* Was the button let go in this frame? */
static __inline__ bool let_go(const Pad *self, s32 which) { return !self->button[which].down && self->button[which].before == 1; }

static __inline__ void on_stop(Screen *self) {
    const Method *method = &((const ScreenVtbl *)PS2_PTR(self->vtbl))->on_stop;
    PS2_CALLFN(void, (void *), method->fn)((u8 *)self + method->delta);
}

static __inline__ void on_up(Screen *self) {
    const Method *method = &((const ScreenVtbl *)PS2_PTR(self->vtbl))->on_up;
    PS2_CALLFN(void, (void *), method->fn)((u8 *)self + method->delta);
}

static __inline__ void on_down(Screen *self) {
    const Method *method = &((const ScreenVtbl *)PS2_PTR(self->vtbl))->on_down;
    PS2_CALLFN(void, (void *), method->fn)((u8 *)self + method->delta);
}

static __inline__ void on_left(Screen *self) {
    const Method *method = &((const ScreenVtbl *)PS2_PTR(self->vtbl))->on_left;
    PS2_CALLFN(void, (void *), method->fn)((u8 *)self + method->delta);
}

static __inline__ void on_right(Screen *self) {
    const Method *method = &((const ScreenVtbl *)PS2_PTR(self->vtbl))->on_right;
    PS2_CALLFN(void, (void *), method->fn)((u8 *)self + method->delta);
}

static __inline__ void on_accept(Screen *self) {
    const Method *method = &((const ScreenVtbl *)PS2_PTR(self->vtbl))->on_accept;
    PS2_CALLFN(void, (void *), method->fn)((u8 *)self + method->delta);
}

static __inline__ void on_back(Screen *self) {
    const Method *method = &((const ScreenVtbl *)PS2_PTR(self->vtbl))->on_back;
    PS2_CALLFN(void, (void *), method->fn)((u8 *)self + method->delta);
}

static __inline__ void on_pause(Screen *self) {
    const Method *method = &((const ScreenVtbl *)PS2_PTR(self->vtbl))->on_pause;
    PS2_CALLFN(void, (void *), method->fn)((u8 *)self + method->delta);
}

static __inline__ void on_status(Screen *self) {
    const Method *method = &((const ScreenVtbl *)PS2_PTR(self->vtbl))->on_status;
    PS2_CALLFN(void, (void *), method->fn)((u8 *)self + method->delta);
}

static __inline__ s32 message_id(const Dialog *dialog) { return dialog->id; }
static __inline__ void set_message_id(Dialog *dialog, s32 id) { dialog->id = id; }
static __inline__ u8 is_stopped(const FrontEnd *self) { return self->is_stopped; }

/* Gives the player all the plants, and notes them as found. */
static __inline__ void give_plants(Player *owner) {
    av1_fn_001c44f0(items(owner), 5, 0, 12 - items(owner)->plants);
    av1_fn_001237a0(app()->saved, av1_g_00420ce0, av1_g_00420b48, 3, 3);
    av1_fn_001237a0(app()->saved, av1_g_00420ce0, av1_g_00420b48, 12, 3);
    av1_fn_001237a0(app()->saved, av1_g_00420ce0, av1_g_00420b48, 9, 3);
    av1_fn_001237a0(app()->saved, av1_g_00420ce0, av1_g_00420b48, 6, 3);
}

/* Gives the player all the yorbels, and notes them as found. */
static __inline__ void give_yorbels(Player *owner) {
    av1_fn_001c44f0(items(owner), 18, 0, 200 - items(owner)->yorbels);
    av1_fn_001237a0(app()->saved, av1_g_00420cf8, av1_g_00420b48, 3, 3);
    av1_fn_001237a0(app()->saved, av1_g_00420cf8, av1_g_00420b48, 7, 29);
    av1_fn_001237a0(app()->saved, av1_g_00420cf8, av1_g_00420b48, 10, 24);
    av1_fn_001237a0(app()->saved, av1_g_00420cf8, av1_g_00420b48, 9, 15);
    av1_fn_001237a0(app()->saved, av1_g_00420cf8, av1_g_00420b48, 6, 7);
    av1_fn_001237a0(app()->saved, av1_g_00420cf8, av1_g_00420b48, 8, 6);
    av1_fn_001237a0(app()->saved, av1_g_00420cf8, av1_g_00420b48, 0, 5);
    av1_fn_001237a0(app()->saved, av1_g_00420cf8, av1_g_00420b48, 5, 11);
    av1_fn_001237a0(app()->saved, av1_g_00420cf8, av1_g_00420b48, 11, 6);
    av1_fn_001237a0(app()->saved, av1_g_00420cf8, av1_g_00420b48, 13, 14);
    av1_fn_001237a0(app()->saved, av1_g_00420cf8, av1_g_00420b48, 17, 17);
    av1_fn_001237a0(app()->saved, av1_g_00420cf8, av1_g_00420b48, 18, 9);
    av1_fn_001237a0(app()->saved, av1_g_00420cf8, av1_g_00420b48, 15, 9);
    av1_fn_001237a0(app()->saved, av1_g_00420cf8, av1_g_00420b48, 16, 23);
    av1_fn_001237a0(app()->saved, av1_g_00420cf8, av1_g_00420b48, 4, 10);
    av1_fn_001237a0(app()->saved, av1_g_00420cf8, av1_g_00420b48, 12, 12);
}

static __inline__ s32 is_step(const s32 *cheat, s32 i) { return cheat[i] & av1_g_003df418[(i + av1_gp_00421d84) % 8]; }

/* Runs the menus for one frame: the missing controller message, the counters, the buttons and the cheats. */
extern "C" void func_00128950(FrontEnd *self) {
    Pad *held;
    Player *owner;
    s32 pause, status;
    s32 i;
    f32 height;
    f32 x, y;
    if (game_mode() == 5 && (!is_connected(pad(0)) || av1_fn_003811d0(pad_name(pad(0)), av1_g_00420c68))) {
        if (!av1_fn_0033b3e0(&self->message) && av1_g_0043f9dc[0]) {
            f32 width;
            av1_fn_0033f838(&self->message, self->screen.texture, 9, 0, 1, 1);
            width = av1_fn_0033f728() * 0.7f;
            av1_fn_00340348(&self->message, width, av1_fn_0033f760() * 0.62f);
            av1_fn_00340270(&self->message, 0.5f, 0.5f);
            av1_fn_0033bfb8(&self->message, av1_fn_00343040(av1_g_003ef920, 1));
            av1_fn_0033bfd8(&self->message, 1.0f, 0.75f, 0.3f, 1.0f);
            av1_fn_0033bff8(&self->message, 32.0f, -2.0f, 0.5f);
            av1_fn_0033c050(&self->message, 1, 255, 2, 2);
            av1_fn_00345800(self->message.text, av1_fn_00341120(&self->message) * 0.7f);
            av1_fn_0033b310(&self->message, av1_g_003f1b20);
            av1_fn_0033b358(&self->message, 48.0f, -4.0f, 0.5f);
            av1_fn_0033b3b0(&self->message, 1, 255, 2, 2);
            av1_fn_0033b338(&self->message, 0.82f, 0.48f, 0.14f, 1.0f);
            av1_fn_003404c8(&self->message, 0.0f, 0.0f, 0.0f, 0.0f);
            av1_fn_0033aaa8(&self->message, 0, 0.75f);
            av1_fn_0033a9f0(&self->message, 1);
            av1_fn_003403f0(&self->message, 0x6000);
            set_message_id(&self->message, -5678);
            av1_fn_003492e8(av1_g_0042b988, 1);
            av1_fn_00138a88(av1_g_00421f38, 1, 0, 1);
            av1_fn_0010f600(0);
        } else if (av1_fn_0033b3e0(&self->message) && message_id(&self->message) == -5678) {
            av1_fn_0010f600(0);
            av1_fn_0033bfb8(&self->message, av1_fn_00343040(av1_g_003ef920, 1));
            av1_fn_00345800(self->message.text, av1_fn_00341120(&self->message) * 0.7f);
            av1_fn_003404c8(&self->message, 0.0f, 0.0f, 0.0f, 0.0f);
        }
    } else if (is_connected(pad(0)) && !av1_fn_003811d0(pad_name(pad(0)), av1_g_00420c68) && av1_fn_0033b3e0(&self->message) && message_id(&self->message) == -5678) {
        av1_fn_0033b0f8(&self->message, 0, 0.2f);
        av1_fn_003493a0(av1_g_0042b988, 1);
        on_stop(&self->screen);
        av1_fn_00138a88(av1_g_00421f38, 1, 1, 1);
    }
    if (av1_fn_0033b3e0(&self->message) && message_id(&self->message) == -5678) av1_fn_0010f640(0);
    else av1_fn_0010f640(1);
    if (av1_fn_0033b3e0(&self->message) && message_id(&self->message) == -1234) {
        if (!self->shade.texture) {
            f32 width;
            av1_fn_0033f838(&self->shade, self->screen.texture, 0x12345678, 0, 1, 1);
            width = av1_fn_0033f728();
            av1_fn_00340348(&self->shade, width, av1_fn_0033f760());
            av1_fn_003404c8(&self->shade, 0.0f, 0.0f, 0.0f, 1.0f);
            av1_fn_003403f0(&self->shade, self->message.screen.layer - 1);
            av1_fn_0033fcd8(&self->shade);
        }
    } else if (self->shade.texture) {
        av1_fn_0033f8b8(&self->shade);
    }
    held = pad(0);
    height = av1_fn_0033f760() * -0.2f;
    av1_fn_00340258(self->counters, &x, &y);
    if (y != height && self->counters_shown) {
        Player *who = player();
        s32 phase = av1_fn_001238f8(app()->saved, av1_g_00421b50);
        s32 percent = (s32)(who->health / who->full_health * 100.0f);
        av1_fn_00343d20(self->lives_label, av1_fn_00343040(av1_g_00421050, items(who)->lives));
        av1_fn_00343d20(self->health_label, av1_fn_00343040(av1_g_00421058, percent));
        switch (phase) {
        case 0:
            av1_fn_00343d20(self->found_label, av1_fn_00343040(av1_g_00421050, av1_fn_00123dd0(app()->saved, av1_g_00420ce0)));
            break;
        case 1:
            av1_fn_00343d20(self->found_label, av1_fn_00343040(av1_g_00421050, av1_fn_00123dd0(app()->saved, av1_g_00420cf8)));
            break;
        case 2:
            av1_fn_00343d20(self->found_label, av1_fn_00343040(av1_g_00421050, av1_fn_00123dd0(app()->saved, av1_g_00421dd0)));
            break;
        }
    } else {
        self->counters_shown = 0;
    }
    if (!held) return;
    pause = av1_fn_0010f988(0);
    status = av1_fn_0010fa48(0);
    if (let_go(pad(0), 15) && game_mode() == 5 && !self->is_stopped) on_accept(&self->screen);
    if (status && game_mode() == 5 && !is_stopped(self) && !self->no_status) {
        av1_fn_0010f600(0);
        if (!av1_fn_00130c70(self->status)) av1_fn_00138f78(av1_g_00421f38, 1);
        else av1_fn_00138f78(av1_g_00421f38, 0);
    } else if (av1_fn_00130c70(self->status)) {
        if (status) {
            av1_fn_00138f78(av1_g_00421f38, 0);
        } else {
            if (av1_fn_0010f650(-1)) av1_fn_00134140(self->status);
            if (av1_fn_0010f6c0(-1)) av1_fn_00134230(self->status);
            if (av1_fn_0010f730(-1)) av1_fn_00134320(self->status);
            if (av1_fn_0010f7a0(-1)) av1_fn_001346a0(self->status);
            if (let_go(pad(0), 6)) av1_fn_00134ab0(self->status);
            if (let_go(pad(0), 5)) av1_fn_00134b28(self->status);
            if (let_go(pad(0), 9)) av1_fn_00134ba8(self->status);
        }
    }
    if (pause && game_mode() == 5 && !self->is_stopped) {
        av1_fn_0010f600(0);
        if (av1_fn_0033b3e0(&self->pause_menu)) {
            self->is_stopped = 0;
            av1_fn_00138a88(av1_g_00421f38, 0, 0, 1);
        } else if (!self->is_stopped) {
            if (!is_busy((const Loader *)PS2_PTR(app()->loader))) {
                on_stop(&self->screen);
                av1_fn_00138a88(av1_g_00421f38, 1, 1, 1);
            }
        } else if (av1_fn_0033b3e0(&self->options)) {
            av1_fn_0033c440(&self->options, av1_fn_0033c3e0(&self->options));
        }
    } else if (av1_fn_0033b3e0(&self->pause_menu) || av1_fn_0033b3e0(&self->options)) {
        Dialog *open = &self->pause_menu;
        if (av1_fn_0033b3e0(&self->options)) open = &self->options;
        if (pause && av1_fn_0033b3e0(&self->pause_menu)) {
            self->is_stopped = 0;
            av1_fn_00138a88(av1_g_00421f38, 0, 0, 1);
        } else if (av1_fn_0010f880(-1)) {
            on_back(&open->screen);
        }
        if (av1_fn_0010f650(-1)) {
            (void)av1_fn_00287fe0(av1_g_00420c88, 0, 1.0f, 2.0f);
            on_up(&open->screen);
        }
        if (av1_fn_0010f6c0(-1)) {
            (void)av1_fn_00287fe0(av1_g_00420c78, 0, 1.0f, 0.0f);
            on_down(&open->screen);
        }
        if (av1_fn_0010f730(-1)) on_left(&open->screen);
        if (av1_fn_0010f7a0(-1)) on_right(&open->screen);
        if (av1_fn_0033b3e0(&self->pause_menu) && game_mode() == 5 && !av1_g_0043f9dc[0]) {
            s32 buttons;
            buttons = 0;
            if (let_go(held, 4)) buttons |= 1;
            if (let_go(held, 2)) buttons |= 2;
            if (let_go(held, 1)) buttons |= 4;
            if (let_go(held, 3)) buttons |= 8;
            if (let_go(held, 8)) buttons |= 16;
            if (let_go(held, 6)) buttons |= 32;
            if (let_go(held, 5)) buttons |= 64;
            if (let_go(held, 7)) buttons |= 128;
            if (let_go(held, 14)) buttons |= 256;
            if (let_go(held, 13)) buttons |= 512;
            if (buttons) {
                av1_g_003df418[av1_gp_00421d84 % 8] = buttons;
                av1_gp_00421d84++;
                for (i = 0; i < 8 && is_step(av1_g_003df3f8, i); i++) {
                    if (i == 7) {
                        app()->all_open = 1;
                    }
                }
                owner = player();
                for (i = 0; i < 8 && is_step(av1_g_003df438, i); i++) {
                    if (i == 7) {
                        if (items(owner)->plants < 12) give_plants(owner);
                        if (items(owner)->yorbels < 200) give_yorbels(owner);
                        av1_fn_00123920(app()->saved, av1_g_00421b20, 1);
                        av1_fn_00123920(app()->saved, av1_g_00420d28, 1);
                        av1_fn_00123920(app()->saved, av1_g_00420d38, 1);
                        av1_fn_00123920(app()->saved, av1_g_00420d58, 1);
                        av1_fn_00123920(app()->saved, av1_g_00420d68, 1);
                        av1_fn_00123920(app()->saved, av1_g_00420b70, 1);
                        av1_fn_00123920(app()->saved, av1_g_00420b78, 1);
                        av1_fn_00123920(app()->saved, av1_g_00420b88, 1);
                        av1_fn_00123920(app()->saved, av1_g_00420b90, 1);
                        av1_fn_00123920(app()->saved, av1_g_00420b98, 1);
                        av1_fn_00123920(app()->saved, av1_g_00421b20, 1);
                        av1_fn_00123920(app()->saved, av1_g_00420ba8, 1);
                        av1_fn_00123920(app()->saved, av1_g_00420bb8, 1);
                        av1_fn_00123920(app()->saved, av1_g_00420bc8, 1);
                        av1_fn_00123920(app()->saved, av1_g_00420bd8, 1);
                        av1_fn_00123920(app()->saved, av1_g_00420be0, 1);
                        av1_fn_00123920(app()->saved, av1_g_00420bf0, 1);
                        av1_fn_00123920(app()->saved, av1_g_00420bf8, 1);
                        av1_fn_00287fb8(av1_g_00421de0, 0);
                        av1_fn_0034e1d8(av1_g_0042b988 + 200);
                    }
                }
                for (i = 0; i < 8 && is_step(av1_g_003df458, i); i++) {
                    if (i == 7) {
                        if (items(owner)->plants < 12) {
                            give_plants(owner);
                            av1_fn_00287fb8(av1_g_00421de0, 0);
                            av1_fn_0034e1d8(av1_g_0042b988 + 200);
                        }
                    }
                }
                for (i = 0; i < 8 && is_step(av1_g_003df478, i); i++) {
                    if (i == 7) {
                        if (items(owner)->yorbels < 200) {
                            give_yorbels(owner);
                            av1_fn_00287fb8(av1_g_00421de0, 0);
                            av1_fn_0034e1d8(av1_g_0042b988 + 200);
                        }
                    }
                }
                for (i = 0; i < 8 && is_step(av1_g_003df498, i); i++) {
                    if (i == 7) {
                        if (items(owner)->moonstones < 3) {
                            av1_fn_001c44f0(items(owner), 9, 0, 3 - items(owner)->moonstones);
                            av1_fn_001237a0(app()->saved, av1_g_00421dd0, av1_g_00420b48, 8, 1);
                            av1_fn_001237a0(app()->saved, av1_g_00421dd0, av1_g_00420b48, 15, 1);
                            av1_fn_001237a0(app()->saved, av1_g_00421dd0, av1_g_00420b48, 11, 1);
                            av1_fn_00287fb8(av1_g_00421de8, 0);
                            av1_fn_0034e1d8(av1_g_0042b988 + 200);
                        }
                    }
                }
                for (i = 0; i < 8 && is_step(av1_g_003df4b8, i); i++) {
                    if (i == 7) {
                        av1_fn_001c44f0(items(owner), 6, 0, 100);
                        av1_fn_00287fb8(av1_g_00421df8, 0);
                        av1_fn_0034e1d8(av1_g_0042b988 + 200);
                    }
                }
                for (i = 0; i < 8 && is_step(av1_g_003df4d8, i); i++) {
                    if (i == 7) {
                        av1_fn_001c3d30(items(owner), 1);
                        av1_fn_001c3d30(items(owner), 2);
                        av1_fn_001c3d30(items(owner), 3);
                        av1_fn_001c3d30(items(owner), 4);
                        av1_fn_001c3d30(items(owner), 5);
                        av1_fn_001c3b80(items(owner), 1);
                        av1_fn_001c3b80(items(owner), 2);
                        av1_fn_001c3b80(items(owner), 4);
                        av1_fn_001c3b80(items(owner), 5);
                        av1_fn_001c3b80(items(owner), 11);
                        av1_fn_001c3b80(items(owner), 8);
                        av1_fn_001c3b80(items(owner), 9);
                        av1_fn_001c3b80(items(owner), 10);
                        av1_fn_001c3b80(items(owner), 12);
                        av1_fn_001c3b80(items(owner), 13);
                        av1_fn_001c3b80(items(owner), 7);
                        av1_fn_0034e1d8(av1_g_0042b988 + 200);
                    }
                }
            }
        }
        if (av1_fn_0010f810(-1)) on_accept(&open->screen);
    } else if (self->is_title) {
        if (av1_fn_0010f810(-1)) {
            on_up(&self->screen);
            av1_fn_00138a88(av1_g_00421f38, 0, 0, 1);
        }
    } else if (self->focus) {
        if (av1_fn_0010f650(-1)) on_up((Screen *)PS2_PTR(self->focus));
        if (av1_fn_0010f6c0(-1)) on_down((Screen *)PS2_PTR(self->focus));
        if (av1_fn_0010f730(-1)) on_left((Screen *)PS2_PTR(self->focus));
        if (av1_fn_0010f7a0(-1)) on_right((Screen *)PS2_PTR(self->focus));
        if (av1_fn_0010f810(-1)) on_accept((Screen *)PS2_PTR(self->focus));
        if (av1_fn_0010f880(-1)) on_back((Screen *)PS2_PTR(self->focus));
        if (av1_fn_0010f988(0)) on_pause((Screen *)PS2_PTR(self->focus));
        if (av1_fn_0010fa48(0)) on_status((Screen *)PS2_PTR(self->focus));
    } else if (av1_fn_0033b3e0(&self->message) && message_id(&self->message) == -5677) {
        if (av1_fn_0010f810(-1)) on_accept(&self->message.screen);
    } else if (self->is_warping) {
        if (av1_fn_0010f810(-1)) {
            if (self->warps) {
                const Warp *warp = (const Warp *)PS2_PTR(((const s32 *)PS2_PTR(self->warps))[self->warp]);
                av1_fn_001232b0(app()->saved, warp->level, warp->place, 2);
            }
            av1_fn_0012d270(self);
        } else if (av1_fn_0010f650(-1) || av1_fn_0010f730(-1)) {
            if (--self->warp < 0) self->warp = self->warp_count - 1;
            av1_fn_0012c7c0(self, self->word_807ec);
        } else if (av1_fn_0010f6c0(-1) || av1_fn_0010f7a0(-1)) {
            if (++self->warp >= self->warp_count) self->warp = 0;
            av1_fn_0012c7c0(self, self->word_807ec);
        } else if (av1_fn_0010f880(-1)) {
            self->is_leaving = 1;
        } else if (self->is_leaving && !av1_fn_0010f928(-1)) {
            av1_fn_0012d270(self);
        }
    }
}
