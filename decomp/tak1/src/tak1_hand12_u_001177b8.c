#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_fn_0033c3e0(void *dialog);
extern void av1_fn_00143928(s32 saves, s32 slot);
extern s32 av1_fn_00141438(s32 saves);
extern s32 av1_fn_00143d18(s32 saves);
extern s32 av1_fn_00143538(s32 saves, void *info);
extern void av1_fn_0033b310(void *dialog, const void *title);
extern void av1_fn_0033bfb8(void *dialog, const void *text);
extern void av1_fn_003402f0(void *box, f32 x, f32 y);
extern void av1_fn_00340618(void *box, f32 r, f32 g, f32 b, f32 a);
extern const void *av1_fn_00343040(const void *format, ...);
extern s32 av1_fn_003821d0(void *out, const void *format, ...);
extern void av1_fn_00335e88(void *lines, s32 line, const void *text, s32 font, s32 icon);
extern void av1_fn_003362c0(void *lines, s32 line, f32 width, f32 height);
extern void av1_fn_00336280(void *lines, s32 line, f32 x, f32 y);
extern void av1_fn_00336230(void *lines, s32 line, f32 a2);
extern s32 av1_g_003ded38[][7]; /* the levels: 0x1c bytes each, the name is the second word */
extern u8 av1_g_003f0728[]; /* what a new game does */
extern u8 av1_g_003f0798[]; /* "Game File unavailable" */
extern u8 av1_g_003f07b0[]; /* "No game file to load..." */
extern u8 av1_g_003f07c8[]; /* "Game in Progress" */
extern u8 av1_g_003f07e0[]; /* "%02d:%02d:%02d AM" */
extern u8 av1_g_003f07f8[]; /* "%02d:%02d:%02d PM" */
extern u8 av1_g_003f0810[]; /* "%s %04d/%02d/%02d" */
extern u8 av1_g_003f0828[]; /* "%s %02d/%02d/%04d" */
extern u8 av1_g_00420ed0[]; /* "New Game" */
extern u8 av1_g_00421028[]; /* "New adventure" */
extern u8 av1_g_00421038[]; /* "Empty" */
extern u8 av1_g_00421040[]; /* "Continue Game" */
extern u8 av1_g_00421050[]; /* "%d" */
extern u8 av1_g_00421058[]; /* "%d%%" */
extern u8 av1_g_00421060[]; /* "%02d:%02d:%02d" */
extern s32 av1_g_00421628;
extern s32 av1_g_00421f38;

typedef struct {
    s32 year, month, day;
    s32 hour, minute, second;
    u8 twelve_hour; /* show AM and PM */
    u8 pad_19[3];
    s32 order; /* 0: year first, 1: month first, 2: day first */
} Date;

typedef struct {
    s32 level;
    u8 pad_04[0x68];
    s32 collected_kind;
    s32 collected;
    u8 pad_74[8];
    f32 progress;
    Date date;
    u8 pad_a0[0x10];
} SaveInfo;

typedef struct {
    u8 pad_0000[0x51e0];
    s32 saves;
} GameData;

typedef struct {
    u8 pad_00[0x44];
    s32 slot;
} Saves;

typedef struct {
    u8 pad_000[0x1b0];
    s32 small_font;
    u8 pad_1b4[8];
    s32 font;
} Fonts;

typedef struct {
    u8 pad_0000[0x38d5];
    u8 new_game; /* choosing where to start a new game, not which one to load */
    u8 pad_38d6[2];
    s32 fonts;
} Session;

typedef struct {
    u8 pad_00000[0x23b30];
    u8 slot_list[0xb340];
    u8 panel[0x6100];
    u8 picture[0x5240];
    u8 lines[4];
} SaveScreen;

static __inline__ s32 saves(void) { return ((const GameData *)PS2_PTR(av1_g_00421628))->saves; }
static __inline__ const Fonts *fonts(void) { return (const Fonts *)PS2_PTR(((const Session *)PS2_PTR(av1_g_00421f38))->fonts); }

/* Shows how many items were collected, with the icon for their kind. */
static __inline__ void show_collected(SaveScreen *self, s32 kind, s32 count) {
    switch (kind) {
    case 0:
        av1_fn_00335e88(self->lines, 0, av1_fn_00343040(av1_g_00421050, count), fonts()->font, 5);
        break;
    case 1:
        av1_fn_00335e88(self->lines, 0, av1_fn_00343040(av1_g_00421050, count), fonts()->font, 8);
        break;
    case 2:
        av1_fn_00335e88(self->lines, 0, av1_fn_00343040(av1_g_00421050, count), fonts()->font, 27);
        break;
    }
}

static __inline__ s32 new_game(void) { return ((const Session *)PS2_PTR(av1_g_00421f38))->new_game; }

/* Shows what is in the save slot under the cursor when starting or loading a game. */
void func_001177B8(SaveScreen *self) {
    s32 choice = av1_fn_0033c3e0(self->slot_list);
    s32 slot;
    switch (choice) {
    case 0x213:
        av1_fn_0033b310(self->panel, av1_g_00420ed0);
        av1_fn_0033bfb8(self->panel, av1_g_003f0728);
        av1_fn_00340618(self->lines, 1.0f, 1.0f, 1.0f, 0.0f);
        break;
    default:
        slot = choice - 0x210;
        if ((u32)slot >= 3) break;
    ((Saves *)PS2_PTR(saves()))->slot = slot;
    av1_fn_00143928(saves(), ((Saves *)PS2_PTR(saves()))->slot);
    if (av1_fn_00141438(saves())) {
        if (new_game()) {
            if (av1_fn_00143d18(saves()) + 1 < slot) {
                av1_fn_0033bfb8(self->panel, av1_g_003f0798);
            } else {
                av1_fn_0033bfb8(self->panel, av1_g_00421028);
            }
            av1_fn_0033b310(self->panel, av1_g_00421028);
        } else {
            av1_fn_0033b310(self->panel, av1_g_00421038);
            av1_fn_0033bfb8(self->panel, av1_g_003f07b0);
        }
        av1_fn_003402f0(self->picture, 0.0f, 0.0f);
        av1_fn_00340618(self->lines, 1.0f, 1.0f, 1.0f, 0.0f);
    } else {
        SaveInfo info;
        if (new_game()) {
            av1_fn_0033b310(self->panel, av1_g_003f07c8);
        } else {
            av1_fn_0033b310(self->panel, av1_g_00421040);
        }
        if (!av1_fn_00143538(saves(), &info)) {
            Date date;
            u8 time[16];
            s32 morning;
            av1_fn_0033bfb8(self->panel, PS2_PTR(av1_g_003ded38[info.level][1]));
            av1_fn_003402f0(self->picture, 0.0f, -55.0f);
            show_collected(self, info.collected_kind, info.collected);
            av1_fn_003362c0(self->lines, 0, 0.9f, 0.9f);
            av1_fn_00336280(self->lines, 0, 20.0f, 80.0f);
            av1_fn_00335e88(self->lines, 1, av1_fn_00343040(av1_g_00421058, (s32)(info.progress * 100.0f)), fonts()->font, 28);
            av1_fn_003362c0(self->lines, 1, 0.9f, 0.9f);
            av1_fn_00336280(self->lines, 1, 20.0f, 80.0f);
            date = info.date;
            if (date.hour < 12) {
                morning = 1;
                if (date.twelve_hour && date.hour == 0) date.hour = 12;
            } else {
                morning = 0;
                if (date.twelve_hour && date.hour > 12) date.hour -= 12;
            }
            if (date.twelve_hour) {
                if (morning) {
                    av1_fn_003821d0(time, av1_g_003f07e0, date.hour, date.minute, date.second);
                } else {
                    av1_fn_003821d0(time, av1_g_003f07f8, date.hour, date.minute, date.second);
                }
            } else {
                av1_fn_003821d0(time, av1_g_00421060, date.hour, date.minute, date.second);
            }
            switch (date.order) {
            case 0:
                av1_fn_00335e88(self->lines, 2, av1_fn_00343040(av1_g_003f0810, time, date.year, date.month, date.day), fonts()->small_font, 0x12345678);
                break;
            case 2:
                av1_fn_00335e88(self->lines, 2, av1_fn_00343040(av1_g_003f0828, time, date.day, date.month, date.year), fonts()->small_font, 0x12345678);
                break;
            case 1:
            default:
                av1_fn_00335e88(self->lines, 2, av1_fn_00343040(av1_g_003f0828, time, date.month, date.day, date.year), fonts()->small_font, 0x12345678);
                break;
            }
            av1_fn_003362c0(self->lines, 2, 0.7f, 0.7f);
            av1_fn_00336230(self->lines, 2, 0.0f);
            if (date.twelve_hour) {
                av1_fn_00336280(self->lines, 2, -300.0f, 130.0f);
            } else {
                av1_fn_00336280(self->lines, 2, -270.0f, 130.0f);
            }
        }
        av1_fn_00340618(self->lines, 1.0f, 1.0f, 1.0f, 1.0f);
    }
    }
}
