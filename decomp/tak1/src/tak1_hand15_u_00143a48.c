#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_fn_001238f8(void *saved, const void *name); /* a number in the saved game */
extern u8 av1_fn_001b9440(const void *player);
extern u8 av1_g_003f1bc0[]; /* "bossFightRunning" */
extern s32 av1_gp_00421628; /* the program */
extern s32 av1_gp_00421f38; /* the game being played */

typedef struct {
    u8 pad_0000[0x294];
    s32 word_294;
    u8 pad_0298[0x94];
    s32 state;
} Player;

typedef struct {
    u8 pad_0000[0x24c];
    s32 player;
    u8 pad_0250[0x4];
    s32 player_count;
} Session;

typedef struct {
    u8 pad_0000[0x2c];
    s32 flags;
} Loader;

typedef struct {
    u8 pad_0000[0x104];
    u8 saved[4];
    u8 pad_0108[0x50d4];
    s32 loader;
} App;

static __inline__ Session *session(void) { return (Session *)PS2_PTR(av1_gp_00421f38); }
static __inline__ App *app(void) { return (App *)PS2_PTR(av1_gp_00421628); }
static __inline__ const Player *player(void) { return session()->player_count ? (const Player *)PS2_PTR(session()->player) : (const Player *)0; }

/* May the game be saved now: not while loading, in a boss fight or while the player is busy. */
s32 func_00143A48(void) {
    const Player *who = 0;
    s32 in_state_1 = 0;
    s32 in_state_3 = 0;
    s32 is_low = 0;
    if (session()->player_count) who = (const Player *)PS2_PTR(session()->player);
    if (who) {
        in_state_3 = who->state == 3;
        is_low = who->word_294 >= 3;
        in_state_1 = who->state == 1;
    }
    if ((((const Loader *)PS2_PTR(app()->loader))->flags >> 11) & 1) return 0;
    if (av1_fn_001238f8(app()->saved, av1_g_003f1bc0)) return 0;
    if (in_state_3) return 0;
    if (in_state_1) return 0;
    if (is_low) return 0;
    if (who && !av1_fn_001b9440(who)) return 0;
    return 1;
}
