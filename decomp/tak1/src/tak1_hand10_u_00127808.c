#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { u8 pad0[0x34]; u8 x[0x30]; u8 y[0x2a0]; u8 alpha[0x30]; } Animation;
typedef struct { u8 pad0[0x170]; s32 animation; u8 pad174[0x404]; s32 align; u8 pad57c[4]; } TextPanel;
typedef struct {
    u8 pad0[0x1bc]; s32 font;
    u8 pad1c0[0x28cb0]; TextPanel goal; TextPanel health; TextPanel feathers;
    u8 pad29ef0[0x4dbe9]; u8 shown;
} Hud;
typedef struct { u8 pad0[0x60]; s32 feathers; } Inventory;
typedef struct {
    u8 pad0[0x298]; f32 health; f32 max_health;
    u8 pad2a0[0x3ba8]; s32 inventory; u8 pad3e4c[0x330]; s32 idle_anim;
} Player;
typedef struct { u8 pad0[0x24c]; s32 first; u8 pad250[4]; s32 count; } PlayerList;

#define PROGRESS ((u8 *)PS2_PTR(av1_gp_00421628) + 0x104)
#define ANIMATION(panel) ((Animation *)PS2_PTR((panel).animation))

extern f32 av1_fn_00335750(void *panel);
extern f32 av1_fn_0033f728(void);
extern f32 av1_fn_0033f760(void);
extern void av1_fn_0011dc30(void *player, s32 anim, s32 a2, s32 a3, s32 a4);
extern s32 av1_fn_001238f8(void *progress, void *name);
extern s32 av1_fn_00123dd0(void *progress, void *name);
extern void av1_fn_00334750(void *track, f32 time, f32 value);
extern void av1_fn_00334b58(void *track, s32 mode);
extern void av1_fn_00334bb8(void *track, s32 loop);
extern void av1_fn_00335660(void *panel, s32 text, s32 font, s32 icon, s32 icon2);
extern void av1_fn_0033f238(s32 animation);
extern void av1_fn_0033f990(void *panel);
extern void av1_fn_00340248(void *panel, f32 x, f32 y);
extern void av1_fn_003404c8(void *panel, f32 r, f32 g, f32 b, f32 a);
extern void av1_fn_00340fc8(void *panel, s32 a1);
extern s32 av1_fn_00343040(void *format, s32 value);
extern u8 av1_g_00420ce0[];
extern u8 av1_g_00420cf8[];
extern u8 av1_g_00421050[];
extern u8 av1_g_00421058[];
extern u8 av1_g_00421b50[];
extern u8 av1_g_00421dd0[];
extern s32 av1_gp_00421628;
extern s32 av1_g_00421f38;

/* Fades a panel in over the first second and out again between the fourth and fifth. */
#define FADE_IN_AND_OUT(panel) \
    av1_fn_0033f238((panel).animation); \
    av1_fn_00334b58(ANIMATION(panel)->alpha, 1); \
    av1_fn_00334750(ANIMATION(panel)->alpha, 0.0f, 0.1f); \
    av1_fn_00334750(ANIMATION(panel)->alpha, 1.0f, 1.0f); \
    av1_fn_00334750(ANIMATION(panel)->alpha, 4.0f, 1.0f); \
    av1_fn_00334750(ANIMATION(panel)->alpha, 5.0f, 0.0f); \
    av1_fn_00334bb8(ANIMATION(panel)->alpha, 0)

/* Slides a panel along one axis from `away` to `rest` and back, both as parts of the screen size. */
#define SLIDE_IN_AND_OUT(panel, axis, screen_size, away, rest) \
    av1_fn_00334b58(ANIMATION(panel)->axis, 1); \
    av1_fn_00334750(ANIMATION(panel)->axis, 0.0f, screen_size() * (away)); \
    av1_fn_00334750(ANIMATION(panel)->axis, 1.0f, screen_size() * (rest)); \
    av1_fn_00334750(ANIMATION(panel)->axis, 4.0f, screen_size() * (rest)); \
    av1_fn_00334750(ANIMATION(panel)->axis, 5.0f, screen_size() * (away)); \
    av1_fn_00334bb8(ANIMATION(panel)->axis, 0)

static __inline__ void panel_set_align(TextPanel *panel, s32 align) { panel->align = align; }

/* Shows the player's status for five seconds: feathers held, the count for the current goal, and health. */
void func_00127808(Hud *self) {
    PlayerList *players = (PlayerList *)PS2_PTR(av1_g_00421f38);
    Player *player = 0;
    s32 goal;
    f32 health_x, screen_width, text_width;

    if (players->count != 0) player = (Player *)PS2_PTR(players->first);
    av1_fn_0011dc30(player, player->idle_anim, -1, 0, 0);
    self->shown = 1;

    av1_fn_0033f990(&self->feathers);
    av1_fn_00335660(&self->feathers, av1_fn_00343040(av1_g_00421050, ((Inventory *)PS2_PTR(player->inventory))->feathers),
                    self->font, 1, 1);
    av1_fn_00340248(&self->feathers, av1_fn_0033f728() * 0.95f, av1_fn_0033f760() * 0.8f);
    av1_fn_003404c8(&self->feathers, 1.0f, 1.0f, 1.0f, 0.0f);
    panel_set_align(&self->feathers, 3);
    av1_fn_00340fc8(&self->feathers, 0);
    FADE_IN_AND_OUT(self->feathers);
    SLIDE_IN_AND_OUT(self->feathers, x, av1_fn_0033f728, 1.02f, 0.815f);

    goal = av1_fn_001238f8(PROGRESS, av1_g_00421b50);
    av1_fn_0033f990(&self->goal);
    switch (goal) {
    case 0:
        av1_fn_00335660(&self->goal, av1_fn_00343040(av1_g_00421050, av1_fn_00123dd0(PROGRESS, av1_g_00420ce0)), self->font, 5, 5);
        break;
    case 1:
        av1_fn_00335660(&self->goal, av1_fn_00343040(av1_g_00421050, av1_fn_00123dd0(PROGRESS, av1_g_00420cf8)), self->font, 8, 8);
        break;
    case 2:
        av1_fn_00335660(&self->goal, av1_fn_00343040(av1_g_00421050, av1_fn_00123dd0(PROGRESS, av1_g_00421dd0)), self->font, 0x1b, 0x1b);
        break;
    }
    av1_fn_00340248(&self->goal, av1_fn_0033f728() * 0.05f, av1_fn_0033f760() * 0.8f);
    av1_fn_003404c8(&self->goal, 1.0f, 1.0f, 1.0f, 0.0f);
    panel_set_align(&self->goal, 2);
    av1_fn_00340fc8(&self->goal, 0);
    FADE_IN_AND_OUT(self->goal);
    SLIDE_IN_AND_OUT(self->goal, x, av1_fn_0033f728, -0.2f, 0.1f);

    av1_fn_0033f990(&self->health);
    av1_fn_00335660(&self->health, av1_fn_00343040(av1_g_00421058, (s32)(player->health / player->max_health * 100.0f)),
                    self->font, 0x1c, 0x1c);
    screen_width = av1_fn_0033f728();
    text_width = av1_fn_00335750(&self->health);
    health_x = screen_width * 0.5f - text_width * 0.5f;
    av1_fn_00340248(&self->health, health_x, av1_fn_0033f760() * 0.05f);
    av1_fn_003404c8(&self->health, 1.0f, 1.0f, 1.0f, 0.0f);
    av1_fn_00340fc8(&self->health, 0);
    FADE_IN_AND_OUT(self->health);
    SLIDE_IN_AND_OUT(self->health, y, av1_fn_0033f760, -0.2f, 0.05f);
}
