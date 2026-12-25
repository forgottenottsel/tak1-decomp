#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { s16 delta, pad02; s32 fn; } Method;
typedef struct {
    Method methods0[122];
    Method show;             /* 0x3d0 */
    Method finish;           /* 0x3d8 */
} HudTable;
typedef struct { u8 pad000[0x1a0]; s32 table; } Hud;
typedef struct {
    u8 pad0000[0x24c];
    s32 player;              /* 0x024c */
    s32 pad250;
    u32 player_count;        /* 0x0254 */
    u8 pad0258[0x3680];
    s32 hud;                 /* 0x38d8: Hud */
} Game;
typedef struct {
    char name[0x38];
    s32 place;               /* 0x38: -1 for anywhere */
    s32 count;               /* 0x3c */
} Item;
typedef struct {
    s32 item;                /* 0x00: name of the item, "-1" ends the table */
    s32 place;               /* 0x04: -1 when only the player's own count matters */
    u8 pad08;
    u8 kind;                 /* 0x09 */
    u8 pad0a[0xe];
    s32 count;               /* 0x18 */
    u8 pad1c[8];
    s32 speech;              /* 0x24: 0 for none */
} Message;
typedef struct { Message entries[1]; } MessageTable; /* as many as there are, up to the one named "-1" */

extern "C" {
extern s32 av1_g_00421f38;          /* Game */
extern const char av1_g_00420ce0[]; /* "plant" */
extern const char av1_g_00420cf8[]; /* "yorbel" */
extern const char av1_g_00421b50[]; /* "phase" */
extern const char av1_g_00421c10[]; /* "-1" */
extern const char av1_g_00421c48[]; /* a variable of the player's script */
extern const u8 av1_g_0042d780[];   /* MessageTable: what to say at which item */
extern s32 av1_fn_00123dd0(const void *bag, const char *item); /* how many of an item are in the bag */
extern s32 av1_fn_001238f8(const void *bag, const char *item);
extern void av1_fn_0013dd08(s32 game, s32 speech, s32 flags);
extern void av1_fn_001be1d8(s32 player, const char *variable, s32 value, s32 flags);
extern s32 av1_fn_003811d0(const char *a, const char *b);
extern s32 av1_fn_00385298(const char *a, const char *b);
}

#define GAME ((const Game *)PS2_PTR(av1_g_00421f38))
#define MESSAGES ((const MessageTable *)(const void *)av1_g_0042d780)

static __inline__ void show_hud(void) {
    const Hud *hud = (const Hud *)PS2_PTR(GAME->hud);
    const Method *m = &((const HudTable *)PS2_PTR(hud->table))->show;
    PS2_CALLFN(void, (s32), m->fn)(PS2_ADDR(hud) + m->delta);
}
static __inline__ void finish_hud(void) {
    const Hud *hud = (const Hud *)PS2_PTR(GAME->hud);
    const Method *m = &((const HudTable *)PS2_PTR(hud->table))->finish;
    PS2_CALLFN(void, (s32), m->fn)(PS2_ADDR(hud) + m->delta);
}
/* The address of a player, 0 if there is no such one. */
static __inline__ s32 player_at(const Game *game, u32 index) {
    if (index >= game->player_count) return 0;
    return game->player;
}
/* After an item is picked up: tells the player's script, shows the counter and says what belongs to it. */
extern "C" void func_00123AD0(const void *bag, const Item *item) {
    s32 i = 0;
    if (item == 0) return;
    if (av1_fn_00385298(item->name, av1_g_00420cf8) == 0 && av1_fn_00123dd0(bag, av1_g_00420cf8) >= 200) finish_hud();
    if (av1_fn_00385298(item->name, av1_g_00420ce0) == 0) {
        s32 player = player_at(GAME, 0);
        if (av1_fn_00123dd0(bag, av1_g_00420ce0) == 9 || av1_fn_00123dd0(bag, av1_g_00420ce0) == 12) {
            if (av1_fn_001238f8(bag, av1_g_00421b50) == 0) {
                show_hud();
                av1_fn_001be1d8(player, av1_g_00421c48, 3, 0);
            }
            if (av1_fn_00123dd0(bag, av1_g_00420ce0) == 12) finish_hud();
        } else if (item->count == 3) {
            show_hud();
            av1_fn_001be1d8(player, av1_g_00421c48, 4, 0);
        }
        return;
    }
    while (av1_fn_003811d0((const char *)PS2_PTR(MESSAGES->entries[i].item), av1_g_00421c10) != 0) {
        if (av1_fn_00385298((const char *)PS2_PTR(MESSAGES->entries[i].item), item->name) == 0) {
            if (MESSAGES->entries[i].place == -1) {
                if (av1_fn_00123dd0(bag, item->name) == MESSAGES->entries[i].count) {
                    av1_fn_0013dd08(av1_g_00421f38, MESSAGES->entries[i].speech, 2);
                    return;
                }
            } else if (MESSAGES->entries[i].place == item->place || (item->place == -1 && (MESSAGES->entries[i].kind == 1 || MESSAGES->entries[i].kind == 2))) {
                if (item->count == MESSAGES->entries[i].count) {
                    show_hud();
                    if (MESSAGES->entries[i].speech != 0) av1_fn_0013dd08(av1_g_00421f38, MESSAGES->entries[i].speech, 2);
                }
                return;
            }
        }
        i++;
    }
}
