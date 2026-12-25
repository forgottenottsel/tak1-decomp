#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern "C" {
extern void av1_fn_0011d570(void);
extern void av1_fn_00122870(void);
extern void av1_fn_001237a0(void *a0, const void *a1, const void *a2, s32 a3, s32 a4);
extern s32 av1_fn_001238f8(void *a0, const void *a1);
extern s32 av1_fn_00124418(void *a0, s32 a1);
extern void av1_fn_00124510(void *screen, f32 time);
extern void av1_fn_00125068(void *a0);
extern void av1_fn_00136d20(void *session);
extern void av1_fn_00136e80(void *session, s32 a1);
extern s32 av1_fn_001380e8(void *session, s32 a1);
extern void av1_fn_001386d0(void *session, void *a1);
extern void av1_fn_00138730(void *session, void *a1);
extern s32 av1_fn_00139320(void *session);
extern s32 av1_fn_00139348(void *session);
extern s32 av1_fn_001395a8(void *session);
extern s32 av1_fn_0013a4a8(void *session);
extern s32 av1_fn_0013a510(void *session);
extern s32 av1_fn_0013af70(void *session);
extern void av1_fn_0013b060(void *session, s32 a1, s32 a2);
extern s32 av1_fn_0013d430(void *session);
extern void av1_fn_0013d450(void);
extern void av1_fn_0013d528(void);
extern void av1_fn_0013d838(void *session);
extern void av1_fn_0013d8a0(void *session);
extern void av1_fn_0013d9f0(void *session);
extern void av1_fn_0013dc50(void *session, s32 a1);
extern void av1_fn_0013dfb0(void *session, s32 a1);
extern void av1_fn_0013e6f8(void *session);
extern void av1_fn_0013fe98(void);
extern void av1_fn_0013ffb0(void *session);
extern void av1_fn_00140258(void *session);
extern void av1_fn_00140d68(s32 a0, s32 a1);
extern s32 av1_fn_0014d9a8(void *a0);
extern s32 av1_fn_00152950(void *a0);
extern void av1_fn_001529d0(s32 a0, s32 a1);
extern void av1_fn_00153678(s32 a0);
extern s32 av1_fn_001537d8(void *a0);
extern s32 av1_fn_0018caf8(void *a0, void *a1);
extern void av1_fn_0021a328(void);
extern void *av1_fn_0021d158(s32 size); /* allocates memory */
extern void av1_fn_0021ff30(void);
extern s32 av1_fn_00220820(s32 a0, const void *a1, s32 a2);
extern void av1_fn_00220980(s32 a0);
extern void av1_fn_00220ae0(s32 a0);
extern void av1_fn_0022f560(s32 a0);
extern void av1_fn_0022f5c8(s32 a0);
extern void av1_fn_002503f0(s32 a0);
extern void av1_fn_002531c8(void);
extern void av1_fn_00253288(s32 a0);
extern void av1_fn_00254890(const void *a0);
extern void av1_fn_00254ef0(s32 a0);
extern void av1_fn_0025dd78(s32 a0, void *a1);
extern s32 av1_fn_0025de30(s32 a0, s32 player, f32 a2, f32 a3);
extern void av1_fn_00267550(void *a0);
extern void av1_fn_002712c0(void *a0);
extern void av1_fn_00274de8(void *a0, s32 a1);
extern void av1_fn_0027ad08(s32 a0, void *a1);
extern s32 av1_fn_0028d3f0(s32 a0, void *a1);
extern void av1_fn_0028d930(s32 a0);
extern s32 av1_fn_002a0980(void);
extern void av1_fn_002a1478(void *a0, s32 a1, s32 a2, s32 a3);
extern void av1_fn_002a15a0(void *a0, s32 a1, s32 a2);
extern s32 av1_fn_002a1e50(const void *a0);
extern void av1_fn_002ac778(s32 a0, void (*a1)(void), void *session);
extern void av1_fn_002ac920(s32 a0);
extern void av1_fn_002aceb0(void);
extern void av1_fn_002acf70(s32 a0, s32 a1);
extern void av1_fn_002adda0(s32 a0);
extern s32 av1_fn_002ae118(s32 a0);
extern void av1_fn_002af738(s32 a0, s32 a1);
extern s32 av1_fn_002b03c0(s32 a0, s32 a1, f32 a2);
extern void av1_fn_002b80d0(void *a0);
extern void av1_fn_002be8f8(f32 a0);
extern void av1_fn_002c3738(void *a0, u32 a1, void (*a2)(void));
extern void av1_fn_002c3768(void *a0, void *a1, s32 a2);
extern void av1_fn_002c40f0(void *a0);
extern void av1_fn_002c43c0(void *a0, const void *a1);
extern s32 av1_fn_002c5940(void *a0);
extern s32 av1_fn_002c6370(s32 a0, const void *a1, s32 a2);
extern void av1_fn_002c67e8(s32 a0, const void *a1);
extern s32 av1_fn_002f1568(void *a0);
extern void av1_fn_002f1778(s32 a0);
extern void av1_fn_002fda10(void *a0);
extern void av1_fn_00334750(void *fade, f32 time, f32 level);
extern void av1_fn_00334b58(void *fade, s32 a1);
extern void av1_fn_00334bb8(void *fade, s32 a1);
extern void av1_fn_00335120(const void *a0);
extern void av1_fn_0033f718(f32 width, f32 height);
extern f32 av1_fn_0033f728(void);
extern f32 av1_fn_0033f760(void);
extern void av1_fn_00340248(void *text, f32 x, f32 y);
extern void av1_fn_003402e0(void *text, f32 x, f32 y);
extern void av1_fn_00340f80(void *a0);
extern void av1_fn_00340fc8(void *a0, s32 a1);
extern void av1_fn_00343b40(void *a0);
extern void av1_fn_00343d20(void *a0, s32 a1);
extern void av1_fn_003456d0(void *text, f32 size, f32 spacing, f32 a3, f32 a4, f32 a5);
extern s32 av1_fn_00349910(s32 sound, f32 volume);
extern s32 av1_fn_00349968(s32 sound, f32 volume);
extern void av1_fn_003499a8(s32 sound, f32 volume);
extern void av1_fn_00380ef8(void *a0, s32 a1);
extern s32 av1_fn_003811d0(s32 a0, const void *a1);
extern s32 av1_fn_00385298(s32 a0, const void *a1);
extern s32 av1_fn_00250210(void);
extern void av1_fn_0024dd30(void);
extern void av1_fn_00250128(s32 a0);
extern s32 av1_fn_00250200(void);
extern void av1_fn_002501d0(s32 bits, s32 a1);
extern void av1_fn_0024fe10(void);
extern s32 av1_g_003ded38[][7]; /* the levels */
extern u8 av1_g_003efe70[]; /* "shell\\gadgets.dbl" */
extern u8 av1_g_003f12c0[]; /* "particles\\jujuParticles.dbl" */
extern u8 av1_g_003f12e0[]; /* "particles\\jujuWaterParticles.dbl" */
extern u8 av1_g_003f1cf8[]; /* "tables\\SurfSurf.tbd" */
extern u8 av1_g_003f1d10[]; /* "shell\\frontend.dbl" */
extern u8 av1_g_00420b48[];
extern u8 av1_g_00420c50[]; /* "fonts\\karavan" */
extern u8 av1_g_00420cf8[]; /* "yorbel" */
extern u8 av1_g_00421c10[]; /* "-1" */
extern u8 av1_g_00421ef8[]; /* "worldYorbel" */
extern u8 av1_g_00421f08[]; /* "visited" */
extern u8 av1_g_00421f90[]; /* "Game logic" */
extern u8 av1_g_00421fa0[]; /* "Engine advance" */
extern u8 av1_g_00421fb0[]; /* "Render manager" */
extern u8 av1_g_00421fc0[]; /* "Env. actor init" */
extern u8 av1_g_00421fd0[]; /* "Water init" */
extern u8 av1_g_00421fe0[]; /* "ryanwood.tga" */
extern u8 av1_g_00421ff0[];
extern u8 av1_g_00421ff8[]; /* "Hot" */
extern u8 av1_g_00422000[]; /* "Lava" */
extern u8 av1_g_00422008[];
extern u8 av1_g_00422018[]; /* "last_fade" */
extern s32 av1_g_004227f8[][2];
extern s32 av1_g_004283ac;
extern u8 av1_g_00428ac4;
extern s32 av1_g_00428c14;
extern u8 av1_g_0042966c;
extern s32 av1_g_0042a028;
extern s32 av1_g_0042ab6c;
extern s32 av1_g_0042ad84;
extern s32 av1_g_0042ae88;
extern s32 av1_g_0042ae8c;
extern s32 av1_g_0042b430;
extern s32 av1_g_0042b988;
extern s32 av1_g_0042cca4;
extern u8 av1_g_0042cdb0[8];
extern s32 av1_g_0042d780[][10];
extern u8 av1_g_00434930[];
extern u8 av1_g_00437708[];
extern u8 av1_g_00437778[];
extern u8 av1_g_0043f9a0[];
extern u8 av1_g_00440c20[];
extern u8 av1_g_00444290[];
extern u8 av1_g_004442a8[];
extern u8 av1_g_00444350[];
extern u8 av1_g_00446140[];
extern s32 av1_gp_00421628;
extern u8 av1_gp_00421634;
extern u8 av1_gp_00421635;
extern s32 av1_gp_00421f38;
}

typedef struct {
    s16 delta;
    s16 index;
    s32 fn;
} Method;

typedef struct {
    u8 pad_0000[0x4];
    s32 level;
    s32 character[2];
    u32 players;
    u32 others;
    u8 pad_0018[0x8];
    s32 mode;
    u8 pad_0024[0x4];
    f32 sound_volume;
    f32 music_volume;
} Setup;

typedef struct {
    u8 pad_0000[0x4];
    s32 level;
    u8 pad_0008[0x8];
    s16 character;
} Start;

typedef struct {
    u8 pad_0000[0x4];
    s32 name;
    u8 pad_0008[0x4];
    u8 video_mode;
    u8 deep_colour;
    u8 pad_000e[0xa];
    f32 load_time;
} LevelInfo;

typedef struct {
    LevelInfo level[1]; /* one per level, more follow */
} LevelTable;

typedef struct {
    u8 pad_0000[0x4];
    s32 busy;
} Loader;

typedef struct {
    u8 pad_0000[0x8];
    s32 word_08;
} LoadScreen;

typedef struct {
    u8 pad_0000[0xb4];
    s32 word_b4;
    u8 flag_b8;
    u8 pad_00b9[0x4b];
    u8 saved[0x50d4];
    LoadScreen load_screen;
} App;

typedef struct {
    u8 pad_0000[0x320];
    Method load;
    u8 pad_0328[0x20];
    Method open;
} DialogVtbl;

typedef struct {
    u8 pad_0000[0x1a0];
    s32 vtbl;
} Dialog;

typedef struct {
    u8 pad_0000[0x18];
    Method open;
} PauseVtbl;

typedef struct {
    u8 pad_0000[0x8];
    s32 vtbl;
} PauseMenu;

typedef struct {
    u8 pad_0000[0x8];
    Method destroy;
} ScriptVtbl;

typedef struct {
    u8 pad_0000[0x18];
    s32 vtbl;
    u8 pad_001c[0x100];
    s32 loaded;
} Script;

typedef struct {
    u8 pad_0000[0x170];
    s32 page;
} Label;

typedef struct {
    u8 pad_0000[0x77ae0];
    Label title;
} Fonts;

typedef struct {
    u8 pad_0000[0x304];
    u8 fade[4];
} Page;

typedef struct {
    u8 pad_0000[0x90c];
    s32 state;
} Channel;

typedef struct {
    u8 pad_0000[0xa4];
    s32 word_a4;
} Player;

typedef struct {
    u8 pad_0000[0x4];
    u8 playing;
    u8 pad_0005[3];
    s32 yorbels;
} Music;

typedef struct {
    s32 word_00;
    u8 pad_0004[0x4];
    s32 word_08;
    u8 pad_000c[0x4];
    s32 word_10;
    s32 word_14;
    s32 word_18;
    f32 rate_1c;
    s32 word_20;
    s32 word_24;
    f32 rate_28;
    s32 word_2c;
    s32 word_30;
    u8 pad_0034[0x8];
    s32 word_3c;
} Shake;

typedef struct {
    s32 word[3];
} LayerName;

typedef struct {
    u8 pad_0000[0x4];
    u8 events[0x28];
    s32 word_2c;
    u8 pad_0030[0x1e4];
    u8 flag_214[4];
    u8 pad_0218[0x4];
    s32 setup;
    u8 pad_0220[0x20];
    s32 channel[2];
    s32 channel_count;
    s32 player[2];
    u32 player_count;
    u8 pad_0258[0x24];
    s32 word_27c;
    u8 pad_0280[0x1270];
    u8 part_14f0[0x4e8];
    s32 word_19d8;
    u8 pad_19dc[0xe8];
    s32 word_1ac4;
    u8 pad_1ac8[0x1e00];
    s32 pause_menu;
    s32 save_menu;
    s32 load_menu;
    u8 pad_38d4[0x4];
    s32 fonts;
    u8 pad_38dc[0x38];
    s32 hot_surface;
    s32 lava_surface;
    s32 script;
    s32 music;
    s32 word_3924;
    s32 word_3928;
} Session;

static __inline__ const LevelTable *levels(void) { return (const LevelTable *)av1_g_003ded38; }
static __inline__ const Start *start(void) { return (const Start *)av1_g_00434930; }
static __inline__ App *app(void) { return (App *)PS2_PTR(av1_gp_00421628); }
static __inline__ Fonts *fonts(const Session *self) { return (Fonts *)PS2_PTR(self->fonts); }
static __inline__ u8 *fade(const Session *self) { return ((Page *)PS2_PTR(fonts(self)->title.page))->fade; }

static __inline__ bool screen_is_deep(void) { return av1_fn_00250210() == 32; }
static __inline__ bool is_shallow(bool is_deep) { return !is_deep; }

/* Changes the screen's colour depth if the level wants another one. */
static __inline__ void set_depth(u8 deep) {
    bool now_deep = screen_is_deep();
    bool want_deep = deep != 0;
    if (now_deep ? is_shallow(want_deep) : want_deep) {
        av1_fn_0024dd30();
        av1_fn_00250128(0);
        av1_fn_002501d0(deep ? 32 : 16, av1_fn_00250200());
        av1_fn_0024fe10();
        av1_fn_0024dd30();
    }
}

static __inline__ void clear_load(App *app) {
    app->word_b4 = 0;
    app->flag_b8 = 0;
}

static __inline__ void delete_script(Script *script) {
    if (script) {
        const Method *method = &((const ScriptVtbl *)PS2_PTR(script->vtbl))->destroy;
        PS2_CALLFN(void, (void *, s32), method->fn)((u8 *)script + method->delta, 3);
    }
}

/* Starts the level the player chose: loads its parts one after another and sets up the players, cameras and
   events. Gives back 0 if a part could not be loaded. */
extern "C" s32 func_00135EA0(Session *self) {
    u8 path[0x100];
    u8 name[0x100];
    LayerName layer;
    const Method *method;
    Shake *shake;
    s32 loading, j;
    u32 i;
    if (av1_gp_00421635 && av1_gp_00421634) ((Setup *)PS2_PTR(self->setup))->mode = 5;
    if (!((Setup *)PS2_PTR(self->setup))->mode) ((Setup *)PS2_PTR(self->setup))->mode = 1;
    ((Setup *)PS2_PTR(self->setup))->level = start()->level;
    ((Setup *)PS2_PTR(self->setup))->character[0] = start()->character;
    ((Setup *)PS2_PTR(self->setup))->players = 1;
    av1_fn_00253288(0);
    set_depth(levels()->level[((Setup *)PS2_PTR(self->setup))->level].deep_colour);
    av1_fn_002531c8();
    av1_g_00428ac4 = 0;
    av1_fn_00220820(0x22, av1_g_00421f90, 0);
    av1_fn_00220820(0x23, av1_g_00421fa0, 0);
    av1_fn_00220820(0x24, av1_g_00421fb0, 0);
    av1_fn_00220820(0x25, av1_g_00421fc0, 0);
    av1_fn_00220820(0x26, av1_g_00421fd0, 0);
    ((Loader *)PS2_PTR(av1_g_004283ac))->busy = 1;
    av1_fn_0028d930(1);
    av1_g_0042966c = 1;
    av1_fn_0021a328();
    av1_fn_002b80d0(av1_g_0042cdb0);
    av1_fn_002be8f8(0.015625f);
    av1_fn_00140258(self);
    if (!av1_fn_002a1e50(av1_g_003f12c0)) return 0;
    if (!av1_fn_002a1e50(av1_g_003f12e0)) return 0;
    av1_fn_00335120(av1_g_00420c50);
    av1_fn_00124510(&app()->load_screen, levels()->level[((Setup *)PS2_PTR(self->setup))->level].load_time);
    if (((Setup *)PS2_PTR(self->setup))->level == 11) av1_fn_00254890(av1_g_00421fe0);
    av1_fn_0013d8a0(self);
    av1_fn_0021ff30();
    av1_fn_002aceb0();
    av1_fn_0013dfb0(self, 0x200);
    av1_fn_002aceb0();
    loading = av1_fn_00124418(&app()->load_screen, av1_fn_00139320(self));
    av1_fn_0022f560(av1_fn_00139320(self));
    av1_fn_0033f718(640.0f, 480.0f);
    av1_fn_002aceb0();
    method = &((const DialogVtbl *)PS2_PTR(((const Dialog *)PS2_PTR(self->fonts))->vtbl))->load;
    PS2_CALLFN(void, (void *), method->fn)((u8 *)PS2_PTR(self->fonts) + method->delta);
    av1_fn_002aceb0();
    av1_g_0042ad84 = av1_fn_002f1568(av1_fn_0021d158(0xdc));
    av1_fn_002f1778(av1_g_0042ad84);
    av1_fn_002aceb0();
    self->music = av1_fn_00152950(av1_fn_0021d158(0xc));
    self->word_3924 = av1_fn_001537d8(av1_fn_0021d158(1));
    av1_g_0042a028 = av1_fn_002c5940(av1_fn_0021d158(4));
    av1_fn_002c40f0(av1_g_00444350);
    av1_fn_002c43c0(av1_g_00444350, av1_g_00421ff0);
    av1_fn_0011d570();
    av1_fn_002aceb0();
    av1_fn_002712c0(av1_g_00437778);
    av1_fn_002503f0(levels()->level[((Setup *)PS2_PTR(self->setup))->level].video_mode);
    av1_fn_00122870();
    av1_fn_002c3738(av1_g_004442a8, 0xffff0000U, av1_fn_0013fe98);
    av1_fn_002c3768(av1_g_004442a8, self->events, 0x40000);
    av1_fn_002a1478(av1_g_00444290, -0x101, -2, -1);
    for (j = 0; av1_g_004227f8[j][0]; j++) av1_fn_002a15a0(av1_g_00444290, av1_g_004227f8[j][0], av1_g_004227f8[j][1]);
    av1_fn_002aceb0();
    av1_g_0042ab6c = 0x24;
    av1_g_0042b430 = (s32)0xffff0064;
    if (!av1_fn_0013af70(self)) return 0;
    av1_fn_002aceb0();
    if (!av1_fn_001380e8(self, ((Setup *)PS2_PTR(self->setup))->level)) return 0;
    av1_fn_002aceb0();
    if (!av1_fn_00139348(self)) return 0;
    av1_fn_002aceb0();
    if (!av1_fn_0013a4a8(self)) return 0;
    av1_fn_002aceb0();
    if (!av1_fn_0013a510(self)) return 0;
    av1_fn_002aceb0();
    if (!av1_fn_0013d430(self)) return 0;
    av1_fn_002aceb0();
    av1_fn_0013d9f0(self);
    av1_fn_002aceb0();
    av1_fn_002c67e8(av1_g_0042ae88, av1_g_003f1cf8);
    self->hot_surface = av1_fn_002c6370(av1_g_0042ae8c, av1_g_00421ff8, -1);
    self->lava_surface = av1_fn_002c6370(av1_g_0042ae8c, av1_g_00422000, -1);
    av1_fn_002aceb0();
    av1_fn_002fda10(av1_g_00446140);
    av1_fn_00267550(av1_g_00437708);
    av1_fn_00220980(0x26);
    av1_fn_00138730(self, path);
    av1_fn_0025dd78(av1_g_00428c14, path);
    av1_fn_002aceb0();
    av1_fn_0027ad08(av1_g_0042cca4, path);
    av1_fn_002aceb0();
    av1_fn_00220ae0(0x26);
    if (((Setup *)PS2_PTR(self->setup))->level == 33) {
        method = &((const PauseVtbl *)PS2_PTR(((const PauseMenu *)PS2_PTR(self->pause_menu))->vtbl))->open;
        (void)PS2_CALLFN(s32, (void *, const void *), method->fn)((u8 *)PS2_PTR(self->pause_menu) + method->delta, av1_g_003f1d10);
        method = &((const DialogVtbl *)PS2_PTR(((const Dialog *)PS2_PTR(self->save_menu))->vtbl))->open;
        PS2_CALLFN(void, (void *, const void *), method->fn)((u8 *)PS2_PTR(self->save_menu) + method->delta, av1_g_003efe70);
        method = &((const DialogVtbl *)PS2_PTR(((const Dialog *)PS2_PTR(self->load_menu))->vtbl))->open;
        PS2_CALLFN(void, (void *, const void *), method->fn)((u8 *)PS2_PTR(self->load_menu) + method->delta, av1_g_003efe70);
    }
    av1_fn_00136d20(self);
    av1_fn_0013e6f8(self);
    clear_load(app());
    av1_fn_002aceb0();
    for (i = 0; i < ((Setup *)PS2_PTR(self->setup))->players; i++) av1_fn_0013b060(self, ((Setup *)PS2_PTR(self->setup))->character[i], 1);
    for (i = ((Setup *)PS2_PTR(self->setup))->players; i < ((Setup *)PS2_PTR(self->setup))->players + ((Setup *)PS2_PTR(self->setup))->others; i++) av1_fn_0013b060(self, ((Setup *)PS2_PTR(self->setup))->character[i], 0);
    av1_fn_002aceb0();
    av1_fn_00220980(0x25);
    self->word_3928 = 0;
    av1_fn_001529d0(self->music, av1_fn_00139320(self));
    av1_fn_00220ae0(0x25);
    av1_fn_002aceb0();
    av1_fn_001386d0(self, name);
    av1_fn_00380ef8(name, av1_fn_00139320(self));
    self->script = av1_fn_0018caf8(av1_fn_0021d158(0x1f0), name);
    if (!((const Script *)PS2_PTR(self->script))->loaded) {
        delete_script((Script *)PS2_PTR(self->script));
        self->script = 0;
    }
    av1_fn_002aceb0();
    if (((Setup *)PS2_PTR(self->setup))->level == 24 || ((Setup *)PS2_PTR(self->setup))->level == 15 || ((Setup *)PS2_PTR(self->setup))->level == 29 || ((Setup *)PS2_PTR(self->setup))->level == 46) self->word_2c = av1_fn_0014d9a8(av1_fn_0021d158(0x44));
    for (i = 0; i < self->player_count; i++) {
        if (self->player[i]) av1_fn_0025de30(av1_g_00428c14, self->player[i], 15.0f, 0.6f);
    }
    av1_fn_002aceb0();
    if (!av1_fn_001395a8(self)) return 0;
    av1_fn_002aceb0();
    av1_fn_002aceb0();
    av1_fn_00349910(av1_g_0042b988, ((Setup *)PS2_PTR(self->setup))->sound_volume);
    av1_fn_00349968(av1_g_0042b988, ((Setup *)PS2_PTR(self->setup))->music_volume);
    av1_fn_003499a8(av1_g_0042b988, ((Setup *)PS2_PTR(self->setup))->sound_volume * 0.75f);
    av1_fn_0013dc50(self, 1);
    shake = (Shake *)av1_g_0043f9a0;
    shake->word_00 = 0;
    shake->word_08 = 0;
    shake->word_10 = 17;
    shake->word_14 = 0;
    shake->word_18 = 0;
    shake->rate_1c = 0.017f;
    shake->word_20 = 0;
    shake->word_24 = 0;
    shake->rate_28 = 0.017f;
    shake->word_2c = 0;
    shake->word_30 = 0;
    shake->word_3c = 3;
    av1_fn_002aceb0();
    av1_fn_002ac920(2);
    self->word_1ac4 = 0;
    av1_fn_002aceb0();
    self->word_27c = 0;
    av1_fn_002aceb0();
    av1_fn_00140d68(app()->load_screen.word_08, self->music);
    av1_fn_002aceb0();
    layer = *(const LayerName *)av1_g_00422008;
    av1_fn_0028d3f0(loading, &layer);
    ((Music *)PS2_PTR(self->music))->playing = 0;
    av1_fn_0022f5c8(av1_fn_00139320(self));
    av1_fn_0028d930(0);
    av1_g_0042966c = 0;
    av1_fn_002aceb0();
    av1_fn_00153678(self->music);
    av1_fn_0013d838(self);
    if (start()->level == 33) av1_fn_00136e80(self, 0);
    av1_fn_00125068(&app()->load_screen);
    av1_fn_002ac778(1, av1_fn_0013d450, self);
    av1_fn_002ac778(4, av1_fn_0013d528, self);
    for (j = 0; j < self->channel_count; j++) {
        if (((const Channel *)PS2_PTR(av1_fn_002ae118(self->channel[j])))->state == 1) av1_fn_002af738(self->channel[j], 0);
        else av1_fn_002af738(self->channel[j], 1);
        av1_fn_002adda0(self->channel[j]);
    }
    av1_fn_00274de8(self->part_14f0, 1);
    self->word_19d8 = av1_fn_002a0980();
    if (self->word_19d8) av1_fn_002b03c0(((const Player *)PS2_PTR(self->player[0]))->word_a4, self->word_19d8, 1.0f);
    av1_fn_0013ffb0(self);
    av1_fn_00254ef0(1);
    av1_g_00428ac4 = 1;
    av1_fn_002acf70(av1_fn_001238f8(app()->saved, av1_g_00422018), 0);
    av1_fn_001237a0(app()->saved, av1_g_00421f08, av1_g_00420b48, ((Setup *)PS2_PTR(self->setup))->level, 1);
    if (((Setup *)PS2_PTR(self->setup))->mode == 5) {
        av1_fn_00343b40(&fonts(self)->title);
        av1_fn_00343d20(&fonts(self)->title, levels()->level[((Setup *)PS2_PTR(self->setup))->level].name);
        av1_fn_00340248(&fonts(self)->title, av1_fn_0033f728() * 0.5f, av1_fn_0033f760() * 0.85f);
        av1_fn_003456d0(&fonts(self)->title, 40.0f, -2.0f, 0.5f, 0.0f, 0.0f);
        av1_fn_003402e0(&fonts(self)->title, 0.5f, 0.5f);
        av1_fn_00340f80(&fonts(self)->title);
        av1_fn_00340fc8(&fonts(self)->title, 0);
        av1_fn_00334b58(fade(self), 1);
        av1_fn_00334750(fade(self), 0.0f, 1.0f);
        av1_fn_00334750(fade(self), 2.0f, 1.0f);
        av1_fn_00334750(fade(self), 5.0f, 0.0f);
        av1_fn_00334bb8(fade(self), 0);
    }
    j = 0;
    while (av1_fn_003811d0(av1_g_0042d780[j][0], av1_g_00421c10)) {
        if (!av1_fn_00385298(av1_g_0042d780[j][0], av1_g_00420cf8) && av1_g_0042d780[j][1] == ((Setup *)PS2_PTR(self->setup))->level) av1_fn_001237a0(app()->saved, av1_g_00421ef8, av1_g_00420b48, ((const Setup *)PS2_PTR(((const Session *)PS2_PTR(av1_gp_00421f38))->setup))->level, ((const Music *)PS2_PTR(self->music))->yorbels);
        j++;
    }
    for (i = 0; i < 4; i++) self->flag_214[i] = 1;
    av1_g_00440c20[0x34] = 1;
    return 1;
}
