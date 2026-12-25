#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

/* What the caller asks of the player. */
typedef struct {
    s32 work;            /* 0x00: memory of the decoder, and its size */
    s32 work_size;       /* 0x04 */
    s32 picture;         /* 0x08: the decoded picture */
    s32 screen;          /* 0x0c: the two halves of the screen, one after the other */
    s32 sound;           /* 0x10: memory for sound; a header comes first */
    s32 sound_size;      /* 0x14 */
    s32 stream[6];       /* 0x18 */
    u8 pad30[8];
    f32 volume;          /* 0x38 */
} MovieOptions;

typedef struct {
    s32 width;           /* 0x00 */
    s32 height;          /* 0x04 */
    s32 pictures;        /* 0x08: decoded so far */
    u8 pad0c[0x44];
} Movie;

/* Which part of the video memory is shown. */
typedef struct {
    u64 base : 9;
    u64 width : 6;
    u64 format : 5;
    u64 pad20 : 12;
    u64 x : 11;
    u64 y : 11;
    u64 pad54 : 10;
} Shown;

typedef struct {
    u64 mode;            /* 0x00 */
    u64 sync;            /* 0x08 */
    Shown shown;         /* 0x10 */
    u64 display;         /* 0x18 */
    u64 background;      /* 0x20 */
} ScreenSetup;

extern s32 av1_g_0042cfe8; /* the sound plays */
extern s32 av1_g_0042cfec; /* function that reads the file */
extern s32 av1_g_0042cff0; /* clock ticks that one picture takes to copy */
extern s32 av1_g_0042cff4; /* bytes left in the read buffer */
extern s32 av1_g_0042cff8; /* the screen */
extern s32 av1_g_0042cffc; /* sound memory: start, size, and first byte after the header, each kept twice */
extern s32 av1_g_0042d000;
extern s32 av1_g_0042d004;
extern s32 av1_g_0042d008;
extern s32 av1_g_0042d00c;
extern u8 av1_g_0044e7c0[]; /* the sound stream */
extern const char av1_g_0041d088[]; /* "sceMpegGetPicture failed\n" */
extern const char av1_g_0041d0a8[]; /* "Movie: %d x %d, Hardware: %d x %d\n" */


extern void av1_fn_002174f0(const char *format, ...);
extern void av1_fn_0036f630(void);
extern void av1_fn_00369be0(void *sound, s32 a1, s32 a2, s32 a3, s32 a4, s32 a5, s32 a6, s32 a7, f32 volume);
extern void av1_fn_00369798(u32 mode);
extern s32 av1_fn_003696e0(void *movie, s32 wait);
extern void av1_fn_0036f6d0(void *movie, s32 work, s32 size);
extern void av1_fn_0036edc8(void *movie, s32 kind, s32 channel, s32 (*handler)(void), s32 argument);
extern void av1_fn_0036f9f8(void *movie, s32 kind, s32 (*handler)(void), s32 argument);
extern s32 av1_fn_0036f8e8(void *movie, s32 picture, s32 size);
extern s32 av1_fn_0036f940(void *movie);
extern void av1_fn_0036f950(void *movie);
extern void av1_fn_0036f8d8(void *movie);
extern void av1_fn_0036bce8(void *setup, s32 format, s32 width, s32 height, s32 x, s32 y);
extern void av1_fn_0036bf58(void *setup);
extern s32 av1_fn_0036c018(s32 mode);
extern s32 av1_fn_0036a320(s32 screen, s32 picture, s32 x, s32 y, s32 width, s32 height);
extern s32 av1_fn_0036a790(s32 screen);
extern s32 av1_fn_0036a870(s32 a0, s32 a1);
extern s32 av1_fn_00369ed0(void *sound);
extern s32 av1_fn_00369eb8(void *sound);
extern void av1_fn_00369cb8(void *sound);
extern void av1_fn_00369d48(void *sound);
extern void av1_fn_00369c78(void *sound);
/* What the decoder calls. */
extern s32 av1_fn_00369308(void);
extern s32 av1_fn_00369448(void);
extern s32 av1_fn_00369520(void);
extern s32 av1_fn_00369640(void);
extern s32 av1_fn_003696b8(void);

/* The timer that counts lines. */
#define TIMER_COUNT (*(volatile u32 *)PS2_PTR(0x10000000))
#define TIMER_MODE (*(volatile u32 *)PS2_PTR(0x10000010))
enum { TIMER_LINES = 0x83, TIME_TO_READ = 500 };

enum { SCREEN_WIDTH = 640, SCREEN_HEIGHT = 448, HALF_SCREEN = 0x1fb00 };
#define SOUND av1_g_0044e7c0

/* Plays a movie to its end, or until `stop` says so after ten pictures. */
void func_00368E50(s32 read, const MovieOptions *options, s32 a2, s32 stop, s32 argument) {
    Movie movie;
    ScreenSetup setup;
    s32 second_half = 1;
    (void)a2;

    av1_g_0042cff8 = options->screen;
    av1_fn_0036f630();
    av1_fn_00369be0(SOUND, options->stream[0], options->stream[1], options->stream[2], options->stream[3], options->stream[4],
                    options->stream[5], 0x800, options->volume);
    av1_g_0042cfe8 = 0;
    av1_fn_00369798(0x80000000U);
    av1_fn_0036f6d0(&movie, options->work, options->work_size);
    av1_fn_0036edc8(&movie, 0, 0, av1_fn_00369308, 0);
    av1_fn_0036edc8(&movie, 2, 0, av1_fn_00369448, 0);
    av1_fn_0036f9f8(&movie, 1, av1_fn_00369520, 0);
    av1_fn_0036f9f8(&movie, 4, av1_fn_00369640, 0);
    av1_fn_0036f9f8(&movie, 0, av1_fn_003696b8, 0);

    av1_g_0042cff4 = 0;
    av1_g_0042cffc = options->sound;
    av1_g_0042d004 = options->sound + 0x10;
    av1_g_0042d008 = options->sound;
    av1_g_0042d000 = options->sound_size;
    av1_g_0042d00c = options->sound + 0x10;
    av1_g_0042cfec = read;
    while (av1_fn_003696e0(&movie, 1)) {
    }

    av1_fn_0036bce8(&setup, 0, SCREEN_WIDTH, SCREEN_HEIGHT, 0, 0);
    setup.shown.x = 40;
    setup.shown.y = 16;
    setup.shown.width = 12;
    av1_fn_0036bf58(&setup);
    while (av1_fn_0036c018(0) == 1) {
    }

    while (!av1_fn_0036f940(&movie) && !(stop && PS2_CALLFN(s32, (s32), stop)(argument) && movie.pictures > 10)) {
        TIMER_MODE = TIMER_LINES;
        TIMER_COUNT = 0;
        while (av1_fn_0036f8e8(&movie, options->picture, 1350) < 0) av1_fn_002174f0(av1_g_0041d088);
        if (movie.pictures == 0) {
            s32 x = (720 - movie.width) / 2;
            s32 y = (480 - movie.height) / 2;
            av1_fn_0036a320(av1_g_0042cff8, options->picture, x, y, movie.width, movie.height);
            av1_fn_0036a320(av1_g_0042cff8 + HALF_SCREEN, options->picture, x, y + 480, movie.width, movie.height);
            av1_g_0042cff0 = (s32)((f32)movie.width * (f32)movie.height * 0.000151f);
            av1_fn_002174f0(av1_g_0041d0a8, movie.width, movie.height, SCREEN_WIDTH, SCREEN_HEIGHT);
        }
        av1_fn_0036a870(0, 0);
        av1_fn_0036a790(second_half ? av1_g_0042cff8 + HALF_SCREEN : av1_g_0042cff8);
        av1_fn_00369ed0(SOUND);
        if (av1_g_0042cfe8 == 0 && av1_fn_00369eb8(SOUND)) {
            av1_fn_00369cb8(SOUND);
            av1_g_0042cfe8 = 1;
        }
        while (TIMER_COUNT < TIME_TO_READ) av1_fn_003696e0(&movie, 0);
        while (av1_fn_0036c018(0) != 1) {
        }
        if (second_half) {
            second_half = 0;
            setup.shown.base = 180;
        } else {
            second_half = 1;
            setup.shown.base = 0;
        }
        av1_fn_0036bf58(&setup);
    }
    av1_fn_00369d48(SOUND);
    av1_fn_00369c78(SOUND);
    av1_fn_0036f950(&movie);
    av1_fn_0036f8d8(&movie);
}
