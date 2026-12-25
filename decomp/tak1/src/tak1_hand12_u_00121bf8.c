#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern void av1_fn_0028ada0(void);
extern void *av1_fn_0021d158(s32 size);
extern s32 av1_fn_0010e9e0(void *memory, void *game, void *setup);
extern s32 av1_fn_0010f310(void *memory, void *game, void *setup);
extern s32 av1_fn_00134c28(void *memory, void *game, void *setup);
extern void *av1_fn_00368128(void *memory);
extern void av1_fn_003682b8(void *player, const void *name, s32 count);
extern void av1_fn_00368230(void *player, s32 a1);
extern s32 av1_fn_00368378(void *player, u8 *stopped);
extern s32 av1_fn_00368450(void *player, u8 *stopped);
extern void av1_fn_00368528(void *player);
extern void av1_fn_00368150(void *player, s32 flags);
extern void av1_fn_00123920(s32 counters, const void *name, s32 value);
extern void av1_fn_001401e0(s32 screen, s32 a1);
extern void av1_fn_00141040(s32 levels, s32 level);
extern u8 av1_g_00420d10[]; /* "Credits" */
extern u8 av1_g_00420d28[]; /* "GetRattleFMV" */
extern u8 av1_g_00420d38[]; /* "LokDeadFMV" */
extern u8 av1_g_00420d58[]; /* "LokResFMV" */
extern u8 av1_g_00420d68[]; /* "TakHeroFMV" */
extern u8 av1_g_00420e08[]; /* "intro" */
extern u8 av1_g_00420e10[]; /* "GetRattle" */
extern u8 av1_g_00420e20[]; /* "LokDead" */
extern u8 av1_g_00420e28[]; /* "LokRes" */
extern u8 av1_g_00420e30[]; /* "TakHero" */
extern u8 av1_g_00421b08[]; /* "nick" */
extern u8 av1_g_00421b10[]; /* "thq" */
extern u8 av1_g_00421b18[]; /* "avlogo" */
extern u8 av1_g_00421b20[]; /* "introFMV" */
extern u8 av1_g_00421b30[]; /* "Sandboard" */
extern u8 av1_g_00421b40[]; /* "Snowboard" */
extern u8 av1_g_00421b50[]; /* "phase" */
extern s32 av1_g_00421f38;
extern s32 av1_g_00434934[]; /* the level to start in */
extern s32 av1_gp_00421628;

enum { MOVIE_LOGOS = 1, MOVIE_INTRO, MOVIE_LOOP, MOVIE_GET_RATTLE, MOVIE_LOK_DEAD, MOVIE_LOK_RES, MOVIE_TAK_HERO, MOVIE_CREDITS, MOVIE_SANDBOARD, MOVIE_SNOWBOARD };

typedef struct {
    s16 delta;
    s16 index;
    s32 fn;
} Method;

typedef struct {
    Method first;
    Method destroy;
} ScreenVtbl;

typedef struct {
    s32 vtbl;
} Screen;

typedef struct {
    u8 pad_00[0x24];
    s32 movie;
} Setup;

typedef struct {
    s32 word_00;
    s32 active_screen;
    u8 pad_08[0xbc];
    s32 screen;
    Setup setup;
    u8 pad_f0[0x14];
    u8 counters[4];
} Game;

typedef struct {
    u8 pad_0000[0x51e0];
    s32 levels;
} GameData;

typedef struct {
    u8 pad_00[0x20];
    s32 enabled;
} Hud;

typedef struct {
    u8 pad_000[0x21c];
    s32 hud;
} Session;

/* What the next screen should start with. */
static __inline__ Setup *game_setup(Game *self) { return &self->setup; }

/* Destroys a screen and frees its memory. */
static __inline__ void delete_screen(Screen *screen) {
    if (screen) {
        const Method *method = &((const ScreenVtbl *)PS2_PTR(screen->vtbl))->destroy;
        PS2_CALLFN(void, (void *, s32), method->fn)((u8 *)screen + method->delta, 3);
    }
}

/* Frees the movie player. */
static __inline__ void delete_player(void *player) {
    if (player) av1_fn_00368150(player, 3);
}

/* Replaces the current screen with the given kind of screen; a movie plays before its screen opens. */
void func_00121BF8(Game *self, s32 kind) {
    delete_screen((Screen *)PS2_PTR(self->screen));
    self->screen = 0;
    av1_fn_0028ada0();
    switch (kind) {
    case 1:
        self->screen = av1_fn_0010e9e0(av1_fn_0021d158(0xfb0), self, game_setup(self));
        break;
    case 2:
        self->screen = av1_fn_0010f310(av1_fn_0021d158(0x4a070), self, game_setup(self));
        break;
    case 4: {
        void *player = av1_fn_00368128(av1_fn_0021d158(0x14));
        u8 stopped = 0;
        switch (game_setup(self)->movie) {
        case MOVIE_LOGOS:
        default:
            av1_fn_003682b8(player, av1_g_00421b08, 1);
            av1_fn_003682b8(player, av1_g_00421b10, 1);
            av1_fn_003682b8(player, av1_g_00421b18, 1);
            break;
        case MOVIE_INTRO:
            av1_fn_003682b8(player, av1_g_00420e08, 1);
            av1_fn_00123920(PS2_ADDR(self->counters), av1_g_00421b20, 1);
            break;
        case MOVIE_GET_RATTLE:
            av1_fn_003682b8(player, av1_g_00420e10, 1);
            av1_fn_00123920(PS2_ADDR(self->counters), av1_g_00420d28, 1);
            break;
        case MOVIE_LOK_DEAD:
            av1_fn_003682b8(player, av1_g_00420e20, 1);
            av1_fn_00123920(PS2_ADDR(self->counters), av1_g_00420d38, 1);
            break;
        case MOVIE_LOK_RES:
            av1_fn_003682b8(player, av1_g_00420e28, 1);
            av1_fn_00123920(PS2_ADDR(self->counters), av1_g_00420d58, 1);
            break;
        case MOVIE_TAK_HERO:
            av1_fn_003682b8(player, av1_g_00420e30, 1);
            av1_fn_00123920(PS2_ADDR(self->counters), av1_g_00420d68, 1);
            break;
        case MOVIE_CREDITS:
            av1_fn_003682b8(player, av1_g_00420d10, 1);
            break;
        case MOVIE_SANDBOARD:
            av1_fn_003682b8(player, av1_g_00421b30, 1);
            break;
        case MOVIE_SNOWBOARD:
            av1_fn_003682b8(player, av1_g_00421b40, 1);
            break;
        case MOVIE_LOOP:
            break;
        }
        av1_fn_00368230(player, 0);
        while (!stopped) {
            if (game_setup(self)->movie != MOVIE_LOOP) {
                if (!av1_fn_00368378(player, &stopped)) break;
            } else {
                if (!av1_fn_00368450(player, &stopped)) break;
            }
        }
        av1_fn_00368528(player);
        delete_player(player);
        switch (game_setup(self)->movie) {
        case MOVIE_LOGOS:
        default:
            self->screen = av1_fn_00134c28(av1_fn_0021d158(0x3940), self, game_setup(self));
            break;
        case MOVIE_LOOP:
            self->screen = av1_fn_00134c28(av1_fn_0021d158(0x3940), self, game_setup(self));
            ((Hud *)PS2_PTR(((const Session *)PS2_PTR(av1_g_00421f38))->hud))->enabled = 1;
            av1_g_00434934[0] = 33;
            break;
        case MOVIE_INTRO:
            self->screen = av1_fn_00134c28(av1_fn_0021d158(0x3940), self, game_setup(self));
            av1_g_00434934[0] = 1;
            av1_fn_001401e0(self->screen, 0);
            break;
        case MOVIE_GET_RATTLE:
            self->screen = av1_fn_00134c28(av1_fn_0021d158(0x3940), self, game_setup(self));
            av1_fn_00141040(((const GameData *)PS2_PTR(av1_gp_00421628))->levels, 12);
        av1_g_00434934[0] = 12;
            break;
        case MOVIE_LOK_DEAD:
            self->screen = av1_fn_00134c28(av1_fn_0021d158(0x3940), self, game_setup(self));
            av1_fn_00141040(((const GameData *)PS2_PTR(av1_gp_00421628))->levels, 0);
        av1_g_00434934[0] = 0;
            av1_fn_00123920(av1_gp_00421628 + 0x104, av1_g_00421b50, 1);
            break;
        case MOVIE_TAK_HERO:
            self->screen = av1_fn_00134c28(av1_fn_0021d158(0x3940), self, game_setup(self));
            av1_fn_00141040(((const GameData *)PS2_PTR(av1_gp_00421628))->levels, 19);
        av1_g_00434934[0] = 19;
            break;
        case MOVIE_LOK_RES:
        case MOVIE_CREDITS:
            self->screen = av1_fn_00134c28(av1_fn_0021d158(0x3940), self, game_setup(self));
            av1_fn_00141040(((const GameData *)PS2_PTR(av1_gp_00421628))->levels, 0);
        av1_g_00434934[0] = 0;
            break;
        case MOVIE_SANDBOARD:
            self->screen = av1_fn_00134c28(av1_fn_0021d158(0x3940), self, game_setup(self));
            av1_fn_00141040(((const GameData *)PS2_PTR(av1_gp_00421628))->levels, 13);
        av1_g_00434934[0] = 13;
            break;
        case MOVIE_SNOWBOARD:
            self->screen = av1_fn_00134c28(av1_fn_0021d158(0x3940), self, game_setup(self));
            av1_fn_00141040(((const GameData *)PS2_PTR(av1_gp_00421628))->levels, 17);
        av1_g_00434934[0] = 17;
            break;
        }
        game_setup(self)->movie = 0;
        break;
    }
    case 3:
        self->screen = av1_fn_00134c28(av1_fn_0021d158(0x3940), self, game_setup(self));
        break;
    }
    if (self->screen) self->active_screen = self->screen;
}
