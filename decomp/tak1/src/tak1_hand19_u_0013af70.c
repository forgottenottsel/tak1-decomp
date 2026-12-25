#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct {
    u8 pad00[0x28];
    s16 player_offset;  /* 0x28 */
    s16 pad2a;
    s32 player;         /* 0x2c: finds a player by number */
} GameMethods;

typedef struct { u8 pad00[0x10]; u32 player_count; } Setup;
typedef struct { u8 pad000[0x21c]; s32 setup; } Mode;
typedef struct { u8 pad00[0x6d]; u8 is_ready; } Player;

extern s32 av1_g_0042a8fc;                      /* the game */
extern const char av1_g_003f1f58[];             /* what to say when the second player is missing */
extern s32 av1_fn_001227f0(s32 number);         /* the panel of a player */
extern void av1_fn_00122868(s32 panel, void *player);
extern void av1_fn_002d8620(const char *message); /* reports a fatal error */

static __inline__ Player *find_player(s32 game, s32 number) {
    const GameMethods *methods = (const GameMethods *)PS2_PTR(*(const s32 *)PS2_PTR(game));
    return (Player *)PS2_PTR(PS2_CALLFN(s32, (s32, s32), methods->player)(game + methods->player_offset, number));
}

static __inline__ void give_panel(Player *player, s32 panel) {
    av1_fn_00122868(panel, player);
    player->is_ready = 1;
}

/* Gives each player a panel; the second one only when two play. */
s32 func_0013AF70(const Mode *self) {
    s32 first_panel = av1_fn_001227f0(0);

    give_panel(find_player(av1_g_0042a8fc, 0), first_panel);
    if (((const Setup *)PS2_PTR(self->setup))->player_count >= 2) {
        s32 panel = av1_fn_001227f0(1);
        Player *player = find_player(av1_g_0042a8fc, 1);

        if (!player) {
            av1_fn_002d8620(av1_g_003f1f58);
            PS2_EE_BREAK1();
        }
        give_panel(player, panel);
    }
    return 1;
}
