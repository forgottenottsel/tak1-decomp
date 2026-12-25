#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern void av1_fn_0011a7d0(s32 options);
extern void av1_fn_00138808(s32 game, s32 level, s32 a2);
extern void av1_fn_00140010(s32 game);
extern s32 av1_fn_00287fe0(const char *sound, s32 a1, f32 volume, f32 pan);
/* "menu_entry" */
extern const char av1_g_00420dc0[];
/* "Fairly Odd ParentsSony" */
extern const char av1_g_003efeb0[];
/* "Jimmy Neutron PS2 Trailer" */
extern const char av1_g_003efec8[];
/* "cutscene\\mumking" */
extern const char av1_g_003efee8[];
/* "cutscene\\srbf_beg" */
extern const char av1_g_003eff00[];
/* "cutscene\\hubdink" */
extern const char av1_g_003eff18[];
/* "cutscene\\UndDoor" */
extern const char av1_g_003eff30[];
/* "cutscene\\pulfingr" */
extern const char av1_g_003eff48[];
/* "cutscene\\chknboth" */
extern const char av1_g_003eff60[];
/* "cutscene\\deadburi" */
extern const char av1_g_003eff78[];
/* "cutscene\\sprtwrld" */
extern const char av1_g_003eff90[];
/* "cutscene\\coconut" */
extern const char av1_g_003effa8[];
/* "cutscene\\gtsnwbrd" */
extern const char av1_g_003effc0[];
/* "cutscene\\tlocapr" */
extern const char av1_g_003effd8[];
/* "Credits" */
extern const char av1_g_00420d10[];
/* "Wakefield" */
extern const char av1_g_00420dd0[];
/* "SBSP SONY" */
extern const char av1_g_00420de0[];
/* "Paramount" */
extern const char av1_g_00420df0[];
/* "concept" */
extern const char av1_g_00420e00[];
/* "intro" */
extern const char av1_g_00420e08[];
/* "GetRattle" */
extern const char av1_g_00420e10[];
/* "LokDead" */
extern const char av1_g_00420e20[];
/* "LokRes" */
extern const char av1_g_00420e28[];
/* "TakHero" */
extern const char av1_g_00420e30[];
/* "cutscene\\Final" */
extern const char av1_g_00420e38[];
/* "sintro" */
extern const char av1_g_00420e48[];
/* "sGetRattle" */
extern const char av1_g_00420e50[];
/* "sLokDead" */
extern const char av1_g_00420e60[];
/* "sLokRes" */
extern const char av1_g_00420e70[];
/* "sTakHero" */
extern const char av1_g_00420e78[];
/* The menu state. */
extern s32 av1_g_00421628;
/* The game. */
extern s32 av1_g_00421f38;
extern s32 av1_g_00434930[];

typedef struct { u8 pad00[0xac]; s32 page; u8 padb0[8]; u8 leaving; u8 entry_pending; } MenuState;
typedef struct { u8 pad00[0x20]; s32 mode; } Session;
typedef struct {
    u8 pad0000[0x21c];
    s32 session;      /* 0x021c */
    u8 pad0220[0x36a8];
    s32 movie_page;   /* 0x38c8: the list of movies */
    u8 pad38cc[9];
    u8 resume;        /* 0x38d5 */
    u8 pad38d6[2];
    s32 profile;      /* 0x38d8 */
} Game;
typedef struct { s32 unk00; s32 current; s32 unk08; s32 chosen; } LevelChoice;
typedef struct { s16 delta; s16 pad02; s32 function; } Method;
typedef struct { u8 pad00[0x10]; Method open; u8 pad18[0x30]; Method close; u8 pad50[0xe8]; Method play_movie; } ScreenVtbl;
typedef struct { u8 pad00[8]; s32 vtable; } Screen;

#define MENU ((MenuState *)PS2_PTR(av1_g_00421628))
#define GAME ((Game *)PS2_PTR(av1_g_00421f38))
#define LEVEL ((LevelChoice *)av1_g_00434930)
#define VTABLE(screen) ((const ScreenVtbl *)PS2_PTR((screen)->vtable))
#define NO_LEVEL (-1)

static __inline__ void screen_open(Screen *screen) {
    PS2_CALLFN(void, (void *), VTABLE(screen)->open.function)((u8 *)screen + VTABLE(screen)->open.delta);
}
static __inline__ void screen_close(Screen *screen) {
    PS2_CALLFN(void, (void *), VTABLE(screen)->close.function)((u8 *)screen + VTABLE(screen)->close.delta);
}
static __inline__ void screen_play_movie(Screen *screen, const char *name) {
    PS2_CALLFN(void, (void *, const char *), VTABLE(screen)->play_movie.function)((u8 *)screen + VTABLE(screen)->play_movie.delta, name);
}
static __inline__ void start_level(void) {
    MENU->page = 0;
    LEVEL->current = LEVEL->chosen;
    ((Session *)PS2_PTR(GAME->session))->mode = 5;
    av1_fn_00138808(av1_g_00421f38, LEVEL->current, 0);
}
static __inline__ void leave_menu(u8 resume) {
    MENU->leaving = 1;
    MENU->page = 0;
    GAME->resume = resume;
    av1_fn_00140010(av1_g_00421f38);
}
static __inline__ void open_movie_page(s32 page) {
    MENU->page = page;
    screen_open((Screen *)PS2_PTR(GAME->movie_page));
}
/* Plays a movie; the menu comes back at the page it was chosen from. */
static __inline__ void play_from_page(Screen *self, s32 page, const char *name) {
    MENU->page = page;
    screen_play_movie(self, name);
}

/* Does what a chosen menu entry says. */
void func_00112388(Screen *self, s32 command) {
    switch (command) {
        case 0x110:
            start_level();
            screen_close(self);
            break;
        case 0x100:
            if (LEVEL->chosen == NO_LEVEL) leave_menu(1);
            else start_level();
            screen_close(self);
            break;
        case 0x101:
            leave_menu(0);
            screen_close(self);
            break;
        case 0x12d:
            screen_close(self);
            open_movie_page(1);
            break;
        case 0x136:
            screen_close(self);
            open_movie_page(2);
            break;
        case 0x13a:
            screen_close(self);
            open_movie_page(3);
            break;
        case 0x14e:
            screen_close(self);
            open_movie_page(4);
            break;
        case 0x150:
            screen_close(self);
            open_movie_page(5);
            break;
        case 0x14d:
            screen_close(self);
            open_movie_page(6);
            break;
        case 0x10d:
            screen_close(self);
            MENU->entry_pending = 1;
            av1_fn_0011a7d0(GAME->profile + 0x3a960);
            av1_fn_00287fe0(av1_g_00420dc0, 0, 1.0f, 0.0f);
            break;
        case 0x122: play_from_page(self, 1, av1_g_00420dd0); break;
        case 0x123: play_from_page(self, 1, av1_g_003efeb0); break;
        case 0x124: play_from_page(self, 1, av1_g_003efec8); break;
        case 0x125: play_from_page(self, 1, av1_g_00420de0); break;
        case 0x126: play_from_page(self, 1, av1_g_00420df0); break;
        case 0x12e: play_from_page(self, 2, av1_g_00420e00); break;
        case 0x135: play_from_page(self, 2, av1_g_00420d10); break;
        case 0x130: play_from_page(self, 3, av1_g_00420e08); break;
        case 0x131: play_from_page(self, 3, av1_g_00420e10); break;
        case 0x132: play_from_page(self, 3, av1_g_00420e20); break;
        case 0x133: play_from_page(self, 3, av1_g_00420e28); break;
        case 0x134: play_from_page(self, 3, av1_g_00420e30); break;
        case 0x141: play_from_page(self, 3, av1_g_003efee8); break;
        case 0x142: play_from_page(self, 4, av1_g_003eff00); break;
        case 0x143: play_from_page(self, 4, av1_g_003eff18); break;
        case 0x144: play_from_page(self, 4, av1_g_003eff30); break;
        case 0x145: play_from_page(self, 4, av1_g_003eff48); break;
        case 0x146: play_from_page(self, 4, av1_g_003eff60); break;
        case 0x147: play_from_page(self, 5, av1_g_003eff78); break;
        case 0x148: play_from_page(self, 5, av1_g_003eff90); break;
        case 0x149: play_from_page(self, 5, av1_g_003effa8); break;
        case 0x14a: play_from_page(self, 5, av1_g_003effc0); break;
        case 0x14b: play_from_page(self, 5, av1_g_003effd8); break;
        case 0x14c: play_from_page(self, 5, av1_g_00420e38); break;
        case 0x13b: play_from_page(self, 6, av1_g_00420e48); break;
        case 0x13c: play_from_page(self, 6, av1_g_00420e50); break;
        case 0x13d: play_from_page(self, 6, av1_g_00420e60); break;
        case 0x13e: play_from_page(self, 6, av1_g_00420e70); break;
        case 0x140: play_from_page(self, 6, av1_g_00420e78); break;
    }
}
