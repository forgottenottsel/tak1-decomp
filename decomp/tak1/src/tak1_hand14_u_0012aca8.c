#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern void av1_fn_0011a7d0(void *panel);
extern void av1_fn_0011c6f0(void *panel);
extern s32 av1_fn_001233c8(void *saved, s32 level, const void *entry);
extern void av1_fn_00123920(void *saved, const void *name, s32 value);
extern void av1_fn_0012ac70(void);
extern void *av1_fn_00136bf0(void); /* gives the session */
extern void av1_fn_00137b48(void *session, s32 a1, s32 a2, s32 a3, s32 a4, s32 a5);
extern void av1_fn_00138808(void *session, s32 level, s32 a2); /* goes to another level */
extern void av1_fn_00138a88(void *session, s32 a1, u8 a2, u8 a3);
extern void av1_fn_0013d530(void *session, s32 a1);
extern void av1_fn_00140010(void *session);
extern void av1_fn_00140070(void *session);
extern void av1_fn_001400e0(void *session);
extern void av1_fn_00140170(void *session);
extern void av1_fn_00140e80(void *a0);
extern void av1_fn_00141040(void *a0, s32 level);
extern void av1_fn_001bab58(void *player);
extern void av1_fn_001c9880(void *a0);
extern void av1_fn_001d1f70(void *a0);
extern void av1_fn_00287fe0(const void *name, s32 a1, f32 volume, f32 a3); /* plays a sound */
extern void av1_fn_002c3920(void *dispatcher, u32 event, s32 a2, void *sender, s32 a4);
extern void av1_fn_002d6900(void *a0);
extern void av1_fn_002db940(void *a0);
extern void av1_fn_0033aaa8(void *part, s32 a1, f32 time); /* fades a part of the menu in */
extern void av1_fn_0033b0f8(void *part, s32 a1, f32 time); /* fades a part of the menu out */
extern u8 av1_fn_0033b3e0(const void *part);
extern void av1_fn_0033c328(void *question, s32 event);
extern void av1_fn_0034df28(void *channel, f32 volume);
extern void av1_fn_0034e128(void *channel);
extern s32 av1_gp_00421628; /* the program */
extern s32 av1_g_00421f38; /* the session */
extern s32 av1_g_0042a8fc; /* the controllers */
extern s32 av1_g_0042b988; /* the sound player */
extern u8 av1_g_004442a8[]; /* the event dispatcher */
extern u8 av1_g_00420dc0[]; /* "menu_entry" */
extern u8 av1_g_00420f20[]; /* "Yes" */
extern u8 av1_g_00420f28[]; /* "No" */
extern u8 av1_g_00421e08[]; /* "Quit?" */
extern u8 av1_g_00421e10[]; /* "Restart Level?" */
extern u8 av1_g_00421e20[]; /* "End Game?" */
extern u8 av1_g_00421e30[]; /* "entrypoint3" */
extern u8 av1_g_00421e40[]; /* "entrypoint6" */
extern u8 av1_g_00421e50[]; /* "entrypoint1" */
extern u8 av1_g_00421e60[]; /* "entrypoint2" */
extern u8 av1_g_003f1b38[]; /* "Return to Mountain Top" */
extern u8 av1_g_003f1b50[]; /* "Return to Village" */
extern u8 av1_g_003f1b68[]; /* "Return to Chicken Island" */
extern u8 av1_g_003f1b88[]; /* "Return to Mummy Tombs" */
extern u8 av1_g_003f1ba0[]; /* "Return to Dryrock Canyon" */
extern u8 av1_g_003f1bc0[]; /* "bossFightRunning" */
extern u8 av1_g_003f1bd8[]; /* "Restart Boss Fight?" */

typedef struct {
    s16 delta;
    s16 index;
    s32 fn;
} Method;

typedef struct {
    u8 pad_0000[0x370];
    Method ask;
    u8 pad_0378[0x8];
    Method close;
} MenuVtbl;

/* The pause menu with its pages. */
typedef struct {
    u8 pad_0000[0x1a0];
    s32 vtbl;
    u8 pad_01a4[0x1249c];
    u8 entries[0xb4f0];
    u8 question[0x1ce30];
    u8 options[0x1b290];
    u8 extras[0x16690];
    u8 other_entries[0xb85a];
    u8 is_open;
    u8 pad_77adb[0x2];
    u8 is_page_open;
} PauseMenu;

typedef struct {
    u8 pad_0000[0xac];
    s32 word_ac;
    u8 pad_00b0[0x9];
    u8 flag_b9;
    u8 pad_00ba[0x32];
    s32 word_ec;
    u8 pad_00f0[0x14];
    u8 saved[0x50dc];
    s32 word_51e0;
} App;

typedef struct {
    u8 pad_0000[0x4];
    s32 level;
    u8 pad_0008[0x8];
    u32 players;
} Setup;

typedef struct {
    u8 pad_0000[0x21c];
    s32 setup;
    u8 pad_0220[0x2c];
    s32 player[2];
    s32 player_count;
} Session;

typedef struct {
    u8 pad_0000[0xbc];
    s32 word_bc;
    u8 pad_00c0[0xa8];
    s32 word_168;
    u8 pad_016c[0x304];
    u8 part_470[0x4078];
    f32 value_44e8;
} Player;

typedef struct {
    u8 pad_0000[0x28];
    Method get;
} ControllersVtbl;

typedef struct {
    s32 vtbl;
} Controllers;

typedef struct {
    u8 pad_0000[0xc8];
    u8 channel[4];
} SoundPlayer;

static __inline__ App *app(void) { return (App *)PS2_PTR(av1_gp_00421628); }
static __inline__ Session *session(void) { return (Session *)PS2_PTR(av1_g_00421f38); }
static __inline__ const Setup *setup(const Session *self) { return (const Setup *)PS2_PTR(self->setup); }
static __inline__ SoundPlayer *sound(void) { return (SoundPlayer *)PS2_PTR(av1_g_0042b988); }
static __inline__ Player *first_player(const Session *self) {
    if (!self->player_count) return 0;
    return (Player *)PS2_PTR(self->player[0]);
}

/* Asks a yes or no question; each answer sends its own event back to the menu. */
static __inline__ void ask(PauseMenu *self, const void *question, s32 yes_event, s32 no_event) {
    const Method *method = &((const MenuVtbl *)PS2_PTR(self->vtbl))->ask;
    PS2_CALLFN(void, (void *, const void *, const void *, const void *, s32, s32, void (*)(void), void *), method->fn)((u8 *)self + method->delta, question, av1_g_00420f20, av1_g_00420f28, yes_event, no_event, av1_fn_0012ac70, self);
}

static __inline__ void close_menu(PauseMenu *self) {
    const Method *method = &((const MenuVtbl *)PS2_PTR(self->vtbl))->close;
    PS2_CALLFN(void, (void *), method->fn)((u8 *)self + method->delta);
}

static __inline__ void play_entry_sound(void) { av1_fn_00287fe0(av1_g_00420dc0, 0, 1.0f, 0.0f); }

static __inline__ void stop_sound(void) {
    av1_fn_0034df28(sound()->channel, 0.0f);
    av1_fn_0034e128(sound()->channel);
}

static __inline__ void *player_controller(u32 i) {
    const Controllers *controllers = (const Controllers *)PS2_PTR(av1_g_0042a8fc);
    const Method *method = &((const ControllersVtbl *)PS2_PTR(controllers->vtbl))->get;
    return PS2_PTR(PS2_CALLFN(s32, (const void *, s32), method->fn)((const u8 *)controllers + method->delta, (s32)i));
}

/* Does what the player chose in the pause menu. */
void func_0012ACA8(PauseMenu *self, s32 event) {
    u32 i;
    switch (event) {
    case 0x100:
        av1_fn_0033b0f8(self->entries, 0, 0.2f);
        self->is_page_open = 0;
        av1_fn_00138a88(session(), 0, 0, 1);
        for (i = 0; i < setup(session())->players; i++) av1_fn_002d6900(player_controller(i));
        break;
    case 0x127:
        av1_fn_0033b0f8(self->other_entries, 0, 0.2f);
        self->is_page_open = 0;
        av1_fn_00138a88(session(), 0, 0, 1);
        for (i = 0; i < setup(session())->players; i++) av1_fn_002d6900(player_controller(i));
        break;
    case 0x110:
        self->is_page_open = 1;
        av1_fn_0033b0f8(self->entries, 0, 0.2f);
        ask(self, av1_g_00421e08, 0x111, 0x106);
        av1_fn_0033c328(self->question, 0x106);
        play_entry_sound();
        break;
    case 0x12b: {
        s32 level;
        self->is_page_open = 0;
        self->is_open = 0;
        app()->word_ac = 0;
        level = 52;
        if (setup(session())->level == 17) level = 53;
        av1_fn_00141040(PS2_PTR(app()->word_51e0), level);
        av1_fn_00138808(av1_fn_00136bf0(), level, -1);
        stop_sound();
        close_menu(self);
        break;
    }
    case 0x112:
        av1_fn_0033b0f8(self->entries, 0, 0.2f);
        self->is_page_open = 1;
        ask(self, av1_g_00421e10, 0x113, 0x114);
        av1_fn_0033c328(self->question, 0x114);
        play_entry_sound();
        break;
    case 0x104:
        av1_fn_0033b0f8(self->entries, 0, 0.2f);
        self->is_page_open = 1;
        ask(self, av1_g_00421e08, 0x102, 0x106);
        av1_fn_0033c328(self->question, 0x106);
        play_entry_sound();
        break;
    case 0x12c:
        av1_fn_0033b0f8(self->entries, 0, 0.2f);
        self->is_page_open = 1;
        if (setup(session())->level == 17) {
            ask(self, av1_g_003f1b38, 0x137, 0x106);
        } else if (setup(session())->level == 13) {
            ask(self, av1_g_003f1b50, 0x137, 0x106);
        } else if (setup(session())->level == 8) {
            ask(self, av1_g_003f1b68, 0x137, 0x106);
        } else if (setup(session())->level == 18) {
            ask(self, av1_g_003f1b88, 0x137, 0x106);
        } else if (setup(session())->level == 15) {
            ask(self, av1_g_003f1ba0, 0x137, 0x106);
        }
        av1_fn_0033c328(self->question, 0x106);
        play_entry_sound();
        break;
    case 0x101:
        av1_fn_0033b0f8(self->entries, 0, 0.2f);
        self->is_page_open = 1;
        ask(self, av1_g_00421e20, 0x102, 0x103);
        av1_fn_0033c328(self->question, 0x103);
        break;
    case -0x7ffffffe: /* the menu was closed without a choice */
    case 0x103:
    case 0x106:
    case 0x114:
        if (!av1_fn_0033b3e0(self->entries)) {
            av1_fn_0033aaa8(self->entries, 0, 0.75f);
            close_menu(self);
        }
        break;
    case 0x137:
        self->is_page_open = 0;
        self->is_open = 0;
        app()->word_ac = 0;
        av1_fn_00123920(app()->saved, av1_g_003f1bc0, 0);
        if (setup(session())->level == 17) {
            av1_fn_001233c8(app()->saved, 5, av1_g_00421e30);
        } else if (setup(session())->level == 13) {
            av1_fn_001233c8(app()->saved, 0, av1_g_00421e40);
        } else if (setup(session())->level == 8) {
            av1_fn_001233c8(app()->saved, 6, av1_g_00421e30);
        } else if (setup(session())->level == 18) {
            av1_fn_001233c8(app()->saved, 4, av1_g_00421e50);
        } else if (setup(session())->level == 15) {
            av1_fn_001233c8(app()->saved, 9, av1_g_00421e60);
        }
        stop_sound();
        close_menu(self);
        break;
    case 0x102:
        self->is_page_open = 0;
        self->is_open = 0;
        app()->word_ac = 0;
        av1_fn_00123920(app()->saved, av1_g_003f1bc0, 0);
        av1_fn_00140070(session());
        stop_sound();
        close_menu(self);
        break;
    case 0x111:
        self->is_open = 0;
        if (self->is_page_open) self->is_page_open = 0;
        av1_fn_00140070(session());
        close_menu(self);
        break;
    case 0x105:
        self->is_open = 0;
        self->is_page_open = 0;
        app()->word_ac = 0;
        av1_fn_001400e0(session());
        close_menu(self);
        break;
    case 0x108:
        self->is_page_open = 1;
        av1_fn_0033b0f8(self->entries, 0, 0.2f);
        av1_fn_00140170(session());
        break;
    case 0x107:
        self->is_page_open = 1;
        av1_fn_0033b0f8(self->entries, 0, 0.2f);
        break;
    case 0x128:
        close_menu(self);
        app()->word_ec = 2;
        av1_fn_00138808(session(), -1, 0);
        break;
    case 0x129:
        close_menu(self);
        av1_fn_00140010(session());
        break;
    case 0x10d:
        self->is_page_open = 1;
        av1_fn_0033b0f8(self->entries, 0, 0.2f);
        app()->flag_b9 = 0;
        av1_fn_0011a7d0(self->options);
        play_entry_sound();
        break;
    case 0x116:
        self->is_page_open = 1;
        av1_fn_0033b0f8(self->entries, 0, 0.2f);
        av1_fn_0011c6f0(self->extras);
        play_entry_sound();
        break;
    case 0x115:
        av1_fn_0033b0f8(self->entries, 0, 0.2f);
        self->is_page_open = 1;
        ask(self, av1_g_003f1bd8, 0x12a, 0x114);
        av1_fn_0033c328(self->question, 0x114);
        break;
    case 0x12a: {
        Player *player;
        self->is_open = 0;
        av1_fn_002c3920(av1_g_004442a8, 0x800bd, 0, self, 0);
        player = first_player(session());
        player->value_44e8 = 1.0f;
        av1_fn_002db940(PS2_PTR(player->word_bc));
        av1_fn_0033b0f8(self->entries, 0, 0.2f);
        close_menu(self);
        self->is_page_open = 0;
        av1_fn_00138a88(session(), 0, 0, 1);
        for (i = 0; i < setup(session())->players; i++) av1_fn_002d6900(player_controller(i));
        break;
    }
    case 0x113:
        if (setup(session())->level == 17 || setup(session())->level == 13) {
            Player *player;
            self->is_open = 0;
            player = first_player(session());
            av1_fn_001bab58(player);
            av1_fn_0013d530(session(), 0);
            av1_fn_00140e80(PS2_PTR(app()->word_51e0));
            player->word_168 = 0;
            av1_fn_001c9880(player->part_470);
            av1_fn_001d1f70(player->part_470);
            close_menu(self);
            av1_fn_0033b0f8(self->entries, 0, 0.2f);
            self->is_page_open = 0;
            av1_fn_00138a88(session(), 0, 0, 1);
            for (i = 0; i < setup(session())->players; i++) av1_fn_002d6900(player_controller(i));
        } else {
            Session *current;
            s32 level;
            self->is_page_open = 0;
            current = (Session *)av1_fn_00136bf0();
            level = setup(current)->level;
            av1_fn_00137b48(current, 3, 0, 0, 0, 0);
            close_menu(self);
            av1_fn_00138808(current, level, -1);
        }
        break;
    }
}
