#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_fn_001238f8(void *saved, const void *name); /* a number in the saved game */
extern void av1_fn_0012ac70(void);
extern s32 av1_fn_00143a48(s32 levels); /* whether the game can be saved here */
extern s32 av1_fn_001b9440(s32 boss);
extern void av1_fn_00335e80(void *help, u8 a1);
extern void av1_fn_00335e88(void *help, s32 which, const void *text, s32 texture, s32 frame);
extern void av1_fn_00336040(void *help, f32 a1, f32 a2, f32 a3);
extern void av1_fn_003360c8(void *help, s32 which, f32 a2, f32 a3, f32 a4);
extern void av1_fn_00336280(void *help, s32 which, f32 x, f32 y);
extern void av1_fn_003362c0(void *help, s32 which, f32 x, f32 y);
extern void av1_fn_0033a9f0(void *list, s32 a1);
extern void av1_fn_0033b310(void *list, const void *title);
extern void av1_fn_0033b338(void *list, f32 r, f32 g, f32 b, f32 a);
extern void av1_fn_0033b358(void *list, f32 size, f32 spacing, f32 z);
extern void av1_fn_0033bc00(void *list, const void *text, s32 event); /* adds a line to a list */
extern void av1_fn_0033bd40(void *list);
extern void av1_fn_0033bf08(void *list, f32 r, f32 g, f32 b, f32 a);
extern void av1_fn_0033bf28(void *list, f32 r, f32 g, f32 b, f32 a);
extern void av1_fn_0033bf80(void *list, f32 a1, f32 a2, f32 a3);
extern void av1_fn_0033c080(void *list, f32 left, f32 top, f32 right, f32 bottom);
extern void av1_fn_0033c310(void *list, void (*callback)(void), void *owner);
extern void av1_fn_0033c630(void *list, s32 on);
extern void av1_fn_0033c848(void *list, f32 a1);
extern void av1_fn_0033f5a8(void *parent, void *child);
extern f32 av1_fn_0033f728(void); /* the width of the screen */
extern f32 av1_fn_0033f760(void); /* the height of the screen */
extern void av1_fn_0033f838(void *sprite, s32 texture, s32 frame, s32 a3, s32 a4, s32 a5);
extern void av1_fn_00340248(void *part, f32 x, f32 y); /* places a part */
extern void av1_fn_00340270(void *part, f32 x, f32 y);
extern void av1_fn_00340318(void *part, f32 x, f32 y); /* scales a part */
extern void av1_fn_00340348(void *part, f32 width, f32 height);
extern void av1_fn_003403f0(void *part, s32 layer);
extern void av1_fn_003404c8(void *part, f32 r, f32 g, f32 b, f32 a); /* colours a part */
extern void av1_fn_00340618(void *part, f32 r, f32 g, f32 b, f32 a);
extern void av1_fn_00340f10(void *part);
extern f32 av1_fn_00341120(const void *part); /* a part's width */
extern void av1_fn_003457c8(void *text, f32 spacing);
extern s32 av1_gp_00421628; /* the program */
extern s32 av1_g_00421f38; /* the session */
extern u8 av1_g_00421e70[]; /* "End of Level" */
extern u8 av1_g_00421e80[]; /* "Paused" */
extern u8 av1_g_003f1bc0[]; /* "bossFightRunning" */
extern u8 av1_g_00421d88[]; /* "Continue" */
extern u8 av1_g_00421e88[]; /* "Restart Level" */
extern u8 av1_g_00421e98[]; /* "Watch Tutorial" */
extern u8 av1_g_003f1bf0[]; /* "Restart Boss Fight" */
extern u8 av1_g_003f1b38[]; /* "Return to Mountain Top" */
extern u8 av1_g_003f1b50[]; /* "Return to Village" */
extern u8 av1_g_003f1b68[]; /* "Return to Chicken Island" */
extern u8 av1_g_003f1b88[]; /* "Return to Mummy Tombs" */
extern u8 av1_g_003f1ba0[]; /* "Return to Dryrock Canyon" */
extern u8 av1_g_00421ea8[]; /* "Quit" */
extern u8 av1_g_00421070[]; /* "Save Game" */
extern u8 av1_g_003f0c18[]; /* "Control Information" */
extern u8 av1_g_00420cb8[]; /* "Options" */
extern u8 av1_g_00420da8[]; /* "Move" */
extern u8 av1_g_00420db0[]; /* "Select" */
extern u8 av1_g_00420eb8[]; /* "Back" */

/* The screen shown when the game is paused or a level ends. */
typedef struct {
    u8 pad_0000[0x1b0];
    s32 texture;
    u8 pad_01b4[0x1248c];
    u8 menu[0x2c];
    f32 menu_width;
    f32 menu_height;
    u8 pad_12674[0x18c];
    u8 menu_title[0x2fa0];
    u8 menu_text[0x31a0];
    u8 menu_help[0x43c0];
    u8 pad_1cd00[0xc80];
    u8 picture[0x1b0];
    u8 question[0x2f50];
    u8 question_title[0x210];
    u8 question_text[0x31a0];
    u8 question_help[0x43c0];
    u8 pad_281f0[0x12770];
    u8 part_3a960[4];
    u8 pad_3a964[0x1b28c];
    u8 part_55bf0[4];
    u8 pad_55bf4[0x21ee6];
    u8 level_ended;
} PauseScreen;

typedef struct {
    u8 pad_0000[0x104];
    u8 saved[4];
    u8 pad_0108[0x50d4];
    s32 player;
    s32 levels;
} App;

typedef struct {
    u8 pad_0000[0x2c];
    s32 flags;
} Player;

typedef struct {
    u8 pad_0000[0x4];
    s32 level;
} Setup;

typedef struct {
    u8 pad_0000[0x21c];
    s32 setup;
    u8 pad_0220[0x2c];
    s32 boss;
    u8 pad_0250[0x4];
    s32 has_boss;
} Session;

static __inline__ App *app(void) { return (App *)PS2_PTR(av1_gp_00421628); }
static __inline__ const Session *session(void) { return (const Session *)PS2_PTR(av1_g_00421f38); }
static __inline__ s32 level(void) { return ((const Setup *)PS2_PTR(session()->setup))->level; }
static __inline__ s32 boss(void) { return session()->has_boss ? session()->boss : 0; }

/* Builds the pause screen: the menu for the level that is being played and the question box. */
void func_0012BB28(PauseScreen *self) {
    const void *title;
    f32 extra_height;
    f32 width;
    s32 fighting_boss;
    av1_fn_0033bd40(self->menu);
    av1_fn_0033f5a8(self, self->menu);
    if (self->level_ended) title = av1_g_00421e70;
    else title = av1_g_00421e80;
    extra_height = 0.0f;
    if (av1_fn_001238f8(app()->saved, av1_g_003f1bc0) || level() == 17 || level() == 13 || level() == 8 || level() == 18 || level() == 15) extra_height = 91.0f;
    av1_fn_0033f838(self->menu, self->texture, 9, 0, 1, 1);
    av1_fn_00340270(self->menu, 0.5f, 0.5f);
    av1_fn_00340348(self->menu, 330.0f, extra_height + 260.0f);
    av1_fn_003404c8(self->menu, 0.0f, 0.0f, 0.0f, 0.0f);
    av1_fn_003403f0(self->menu, 0x7000);
    av1_fn_0033f5a8(self->menu_title, self->picture);
    if (self->level_ended) {
        av1_fn_0033b310(self->menu, title);
        av1_fn_0033b358(self->menu, 75.0f, -4.0f, 0.5f);
        av1_fn_0033b338(self->menu, 0.82f, 0.48f, 0.14f, 1.0f);
        av1_fn_0033f838(self->picture, self->texture, 0x12345678, 0, 1, 1);
        av1_fn_00340f10(self->picture);
    } else {
        av1_fn_0033f838(self->picture, self->texture, 54, 0, 1, 1);
        av1_fn_00340318(self->picture, 0.8f, 0.8f);
        av1_fn_00340248(self->picture, av1_fn_00341120(self->picture) * 0.25f, 10.0f);
        av1_fn_0033b358(self->menu, 60.0f, -4.0f, 0.5f);
        av1_fn_003404c8(self->picture, 1.0f, 1.0f, 1.0f, 1.0f);
        av1_fn_003403f0(self->picture, 0x6000);
        av1_fn_0033b338(self->menu, 0.0f, 0.0f, 0.0f, 0.0f);
    }
    av1_fn_003404c8(self->menu_title, 0.7f, 1.0f, 0.7f, 1.0f);
    av1_fn_003404c8(self->menu_text, 1.0f, 1.0f, 1.0f, 1.0f);
    av1_fn_0033a9f0(self->menu, 1);
    av1_fn_0033bf80(self->menu, 32.0f, -4.0f, 0.0f);
    av1_fn_0033bf08(self->menu, 0.87f, 0.66f, 0.24f, 1.0f);
    av1_fn_0033bf28(self->menu, 0.91f, 0.79f, 0.55f, 1.0f);
    if (level() < 54) {
        av1_fn_00340348(self->menu, self->menu_width, self->menu_height + 32.0f);
        if (!self->level_ended) av1_fn_0033bc00(self->menu, av1_g_00421d88, 0x100);
        if (level() == 17 || level() == 13) {
            av1_fn_0033bc00(self->menu, av1_g_00421e88, 0x112);
            if (self->level_ended) av1_fn_0033bc00(self->menu, av1_g_00421e98, 0x12b);
        }
        fighting_boss = boss();
        if (av1_fn_001238f8(app()->saved, av1_g_003f1bc0) && !((((const Player *)PS2_PTR(app()->player))->flags >> 11) & 1) && fighting_boss && av1_fn_001b9440(fighting_boss)) av1_fn_0033bc00(self->menu, av1_g_003f1bf0, 0x115);
        if (level() == 17) av1_fn_0033bc00(self->menu, av1_g_003f1b38, 0x12c);
        else if (level() == 13) av1_fn_0033bc00(self->menu, av1_g_003f1b50, 0x12c);
        else if (level() == 8 && av1_fn_00143a48(app()->levels)) av1_fn_0033bc00(self->menu, av1_g_003f1b68, 0x12c);
        else if (level() == 18) av1_fn_0033bc00(self->menu, av1_g_003f1b88, 0x12c);
        else if (level() == 15) av1_fn_0033bc00(self->menu, av1_g_003f1ba0, 0x12c);
        av1_fn_0033bc00(self->menu, av1_g_00421ea8, 0x101);
        if (av1_fn_00143a48(app()->levels)) av1_fn_0033bc00(self->menu, av1_g_00421070, 0x108);
        av1_fn_0033bc00(self->menu, av1_g_003f0c18, 0x116);
        av1_fn_0033bc00(self->menu, av1_g_00420cb8, 0x10d);
    }
    av1_fn_0033c630(self->menu, 1);
    av1_fn_0033c848(self->menu, 12.0f);
    av1_fn_00340618(self->menu, 1.0f, 1.0f, 1.0f, 0.0f);
    av1_fn_0033c310(self->menu, av1_fn_0012ac70, self);
    av1_fn_0033c080(self->menu, 8.0f, 8.0f, 0.0f, 48.0f);
    av1_fn_00336040(self->menu_help, 32.0f, -4.0f, 0.5f);
    av1_fn_00335e88(self->menu_help, 0, av1_g_00420da8, self->texture, 30);
    av1_fn_00335e88(self->menu_help, 1, av1_g_00420db0, self->texture, 23);
    av1_fn_00340318(self->menu_help, 1.0f, 1.1f);
    av1_fn_003362c0(self->menu_help, 0, 0.8f, 0.8f);
    av1_fn_003360c8(self->menu_help, 0, 40.0f, -4.0f, 0.0f);
    av1_fn_0033f5a8(self, self->question);
    av1_fn_0033a9f0(self->question, 1);
    av1_fn_0033f838(self->question, self->texture, 9, 0, 1, 1);
    width = av1_fn_0033f728() * 0.7f;
    av1_fn_00340348(self->question, width, av1_fn_0033f760() * 0.62f);
    av1_fn_00340270(self->question, 0.5f, 0.5f);
    av1_fn_003404c8(self->question, 0.0f, 0.0f, 0.0f, 0.0f);
    av1_fn_003403f0(self->question, 0x7000);
    av1_fn_003457c8(self->question_title, -4.0f);
    av1_fn_003404c8(self->question_title, 0.82f, 0.48f, 0.14f, 1.0f);
    av1_fn_003404c8(self->question_text, 1.0f, 1.0f, 1.0f, 1.0f);
    av1_fn_0033c630(self->question, 1);
    av1_fn_0033bf80(self->question, 60.0f, -4.0f, 0.0f);
    av1_fn_0033bf08(self->question, 0.87f, 0.66f, 0.24f, 1.0f);
    av1_fn_0033bf28(self->question, 0.91f, 0.79f, 0.55f, 1.0f);
    av1_fn_0033c310(self->question, av1_fn_0012ac70, self);
    av1_fn_00340618(self->question, 1.0f, 1.0f, 1.0f, 0.0f);
    av1_fn_0033c080(self->question, 8.0f, 8.0f, 0.0f, 48.0f);
    av1_fn_00336040(self->question_help, 32.0f, -4.0f, 0.5f);
    av1_fn_00335e88(self->question_help, 0, av1_g_00420da8, self->texture, 30);
    av1_fn_00335e88(self->question_help, 1, av1_g_00420db0, self->texture, 23);
    av1_fn_00335e88(self->question_help, 2, av1_g_00420eb8, self->texture, 22);
    av1_fn_00340318(self->question_help, 1.0f, 1.1f);
    av1_fn_00335e80(self->question_help, 1);
    av1_fn_003362c0(self->question_help, 0, 0.6f, 0.6f);
    av1_fn_003360c8(self->question_help, 0, 53.3f, -4.0f, 0.0f);
    av1_fn_00336280(self->question_help, 0, 20.0f, -2.0f);
    av1_fn_00336280(self->question_help, 1, 185.0f, -15.0f);
    av1_fn_00336280(self->question_help, 2, 325.0f, -15.0f);
    av1_fn_0033f5a8(self, self->part_3a960);
    av1_fn_0033f5a8(self, self->part_55bf0);
}
