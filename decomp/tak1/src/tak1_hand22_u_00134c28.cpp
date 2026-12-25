#include "ps2_types.h"
#include "ps2_vu0_mmi.h"
#include "ps2_new.h"

extern "C" {
extern s32 av1_fn_00125dd8(void *memory); /* constructor of the fonts; gives them back */
/* Constructors. */
extern void *av1_fn_002c3630(void *self);
extern void *av1_fn_00151898(void *self);
extern void *av1_fn_002f54e8(void *self);
extern void *av1_fn_00232500(void *self);
extern void *av1_fn_002f4a28(void *self);
extern void *av1_fn_002f44c8(void *self);
extern void *av1_fn_00274928(void *self);
extern void *av1_fn_0026fd50(void *self);
extern void *av1_fn_0026ac58(void *self);
extern void *av1_fn_00272a58(void *self);
extern void *av1_fn_002c54a8(void *self);
extern void *av1_fn_0033f410(void *self);
extern void *av1_fn_0033b5d0(void *self);
extern void *av1_fn_001100a0(void *self);
extern void *av1_fn_00114090(void *self);
extern void *av1_fn_00226c08(void *self);
extern void *av1_fn_001b1448(void *self);
extern void *av1_fn_00229cc0(void *self);
extern void *av1_fn_00229600(void *self);
extern void *av1_fn_001b1b20(void *self);
extern void *av1_fn_001b15e8(void *self);
extern void *av1_fn_00228bb8(void *self);
extern void *av1_fn_00228db8(void *self);
extern void *av1_fn_00228ed0(void *self);
extern void *av1_fn_001b2820(void *self);
extern void *av1_fn_001a7728(void *self);
extern void *av1_fn_001a5fa0(void *self);
extern void *av1_fn_001b0a90(void *self);
extern void *av1_fn_001b28f0(void *self);
extern void *av1_fn_001b0f00(void *self, s32 a1);
/* Virtual function tables. */
extern u8 av1_g_00404130[];
extern u8 av1_g_00404150[];
extern u8 av1_g_00404430[];
extern u8 av1_g_004065a0[];
extern u8 av1_g_00406a48[];
extern u8 av1_g_00407898[];
extern u8 av1_g_00408ee8[];
extern s32 av1_g_0042820c;
extern s32 av1_g_0042861c;
extern s32 av1_g_00428724;
extern s32 av1_g_00429fc4;
extern s32 av1_g_0042ac60;
extern s32 av1_g_0042ae88;
extern s32 av1_g_0042ae8c;
extern s32 av1_gp_00421f38;
extern s32 av1_g_00422024;

s32 func_00134C28(struct Session *self, s32 game, s32 setup);
}

/* The vectors' constructor does nothing; the loops over arrays of them stay in the program. */
struct Vector {
    ps2_u128 v;
    Vector() {}
};
/* Parts of a session whose constructors are functions of their own. */
struct EventSource {
    u8 data[0x18];
    EventSource() { av1_fn_002c3630(this); }
};
struct Timer {
    u8 data[8];
    Timer() { av1_fn_00151898(this); }
};
struct Part280 {
    u8 data[0x11c];
    Part280() { av1_fn_002f54e8(this); }
};
struct Part3a4 {
    u8 data[4];
    Part3a4() { av1_fn_00232500(this); }
};
struct Part14a4 {
    u8 data[0x14];
    Part14a4() { av1_fn_002f4a28(this); }
};
struct Part14b8 {
    u8 data[0x28];
    Part14b8() { av1_fn_002f44c8(this); }
};
struct Part19e0 {
    u8 data[0x80];
    Part19e0() { av1_fn_0026fd50(this); }
};
struct Part1a60 {
    u8 data[0x54];
    Part1a60() { av1_fn_0026ac58(this); }
};
struct Part1ab4 {
    u8 data[0x3c];
    Part1ab4() { av1_fn_00272a58(this); }
};
struct Part3870 {
    u8 data[0x54];
    Part3870() { av1_fn_002c54a8(this); }
};
struct Part1af0 {
    u8 data[0xf0];
    Part1af0() { av1_fn_00226c08(this); }
};
struct Part1cd0 {
    u8 data[0x460];
    Part1cd0() { av1_fn_001b1448(this); }
};
struct Part2670 {
    u8 data[0x40];
    Part2670() { av1_fn_00229600(this); }
};
struct Part26f0 {
    u8 data[0x200];
    Part26f0() { av1_fn_001b1b20(this); }
};
struct Part2af0 {
    u8 data[0x50];
    Part2af0() { av1_fn_001b15e8(this); }
};
struct Part2b90 {
    u8 data[0x30];
    Part2b90() { av1_fn_00228bb8(this); }
};
struct Part2bf0 {
    u8 data[0x60];
    Part2bf0() { av1_fn_00228db8(this); }
};
struct Part2cb0 {
    u8 data[0x80];
    Part2cb0() { av1_fn_00228ed0(this); }
};
struct Part2db0 {
    u8 data[0x60];
    Part2db0() { av1_fn_001b0f00(this, 0); }
};
struct Part2e70 {
    u8 data[0x30];
    Part2e70() { av1_fn_001b2820(this); }
};
struct Part2ed0 {
    u8 data[0x2a0];
    Part2ed0() { av1_fn_001a7728(this); }
};
struct Part3410 {
    u8 data[0x80];
    Part3410() { av1_fn_001a5fa0(this); }
};
struct Part3510 {
    u8 data[0x50];
    Part3510() { av1_fn_001b0a90(this); }
};
struct Part35b0 {
    u8 data[0x160];
    Part35b0() { av1_fn_001b28f0(this); }
};
struct PoolItem {
    u8 data[0x270];
    PoolItem() { av1_fn_00274928(this); }
};
struct Icon {
    u8 data[0x1b0];
    Icon() { av1_fn_0033f410(this); }
};
struct MenuPage {
    u8 data[0xb340];
    MenuPage() { av1_fn_0033b5d0(this); }
};
struct Emitter {
    u8 pad_00[0xc];
    s32 vtbl;
    u8 pad_10[0x60];
    Emitter() {
        av1_fn_00229cc0(this);
        vtbl = PS2_ADDR(av1_g_00404430);
    }
};
struct PoolState {
    s32 count;
    s32 word_04;
    u8 enabled;
    u8 pad_09[3];
    s32 word_0c;
    PoolState() {
        word_04 = 0;
        count = 0;
        enabled = 1;
        word_0c = 0;
    }
};
struct Pool : PoolState {
    PoolItem items[2];
};
struct Screen {
    s32 vtbl;
    Screen() { vtbl = PS2_ADDR(av1_g_00408ee8); }
};
/* A screen that receives events. */
struct SessionScreen : Screen {
    EventSource events;
    s32 events_vtbl;
    SessionScreen() {
        events_vtbl = PS2_ADDR(av1_g_00404130);
        vtbl = PS2_ADDR(av1_g_00404150);
    }
};
typedef struct {
    u8 pad_00[0x10];
    u32 players;
    u8 pad_14[0x14];
    f32 float_28;
    f32 float_2c;
} Setup;

struct Fonts {
    u8 pad_00000[0x77add];
    u8 flag_77add;
    u8 flag_77ade;
    u8 pad_77adf[0x1f391];
};

struct Session : SessionScreen {
    Timer timer;
    u8 flag_28;
    u8 pad_0029[0x3];
    s32 word_2c;
    u8 pad_0030[0x1];
    u8 flag_31;
    u8 flag_32;
    u8 flag_33;
    u8 flag_34;
    u8 pad_0035[0xb];
    Vector view_offset[2];
    f32 view_angle[2];
    u8 pad_0068[0x8];
    Vector trail[2][10];
    s32 trail_owner[2][10];
    u8 trail_used[2][10];
    u8 pad_0214[0x4];
    s32 game;
    s32 setup;
    u8 flag_220[4];
    u8 flag_224;
    u8 pad_0225[0x3];
    s32 word_228;
    s32 word_22c;
    f32 float_230;
    f32 float_234;
    s32 word_238;
    s32 word_23c;
    u8 pad_0240[0x8];
    s32 word_248;
    s32 players[2];
    s32 player_count;
    s32 lives[2];
    s32 score[2];
    s32 word_268;
    f32 float_26c;
    f32 float_270;
    f32 float_274;
    f32 float_278;
    u8 pad_027c[0x4];
    Part280 part_280;
    s32 word_39c;
    u8 flag_3a0;
    u8 pad_03a1[0x3];
    Part3a4 part_3a4;
    u8 part_3a8[0x10fc];
    Part14a4 part_14a4;
    Part14b8 part_14b8;
    Pool pool;
    u8 pad_19d0[0x10];
    Part19e0 part_19e0;
    Part1a60 part_1a60;
    Part1ab4 part_1ab4;
    Part1af0 parts_1af0[2];
    Part1cd0 parts_1cd0[2];
    Emitter emitters[2];
    Part2670 parts_2670[2];
    Part26f0 parts_26f0[2];
    Part2af0 parts_2af0[2];
    Part2b90 parts_2b90[2];
    Part2bf0 parts_2bf0[2];
    Part2cb0 parts_2cb0[2];
    Part2db0 parts_2db0[2];
    Part2e70 parts_2e70[2];
    Part2ed0 parts_2ed0[2];
    Part3410 parts_3410[2];
    Part3510 parts_3510[2];
    Part35b0 parts_35b0[2];
    Part3870 part_3870;
    s32 word_38c4;
    s32 pause_menu;
    s32 save_menu;
    s32 load_menu;
    u8 pad_38d4[0x1];
    u8 flag_38d5;
    u8 pad_38d6[0x2];
    s32 fonts;
    u8 pad_38dc[0x8];
    s32 word_38e4;
    f32 split[4];
    u8 flag_38f8;
    u8 flag_38f9;
    u8 flag_38fa;
    u8 pad_38fb[0x1];
    s32 word_38fc;
    u8 flag_3900;
    u8 flag_3901;
    u8 flag_3902;
    u8 pad_3903[0x1];
    f32 float_3904;
    u8 pad_3908[0x9];
    u8 flag_3911;
    u8 pad_3912[0xa];
    s32 word_391c[3];
    u8 pad_3928[0x4];
    s32 word_392c;
    Session(s32 game_, s32 setup_);
};

static inline ps2_u128 vec3(f32 x, f32 y, f32 z) {
    ps2_u128 v;
    PS2_MMI_PEXTLW_NV(v, z, x);
    PS2_MMI_PEXTLW_NV(v, y, v);
    return v;
}

static inline void set_vec3(ps2_u128 *vector, f32 x, f32 y, f32 z) { *vector = vec3(x, y, z); }

static inline ps2_u128 zero_vector(void) {
    ps2_u128 zero;
    PS2_MMI_ZERO_NV(zero);
    return zero;
}
static inline void set_to_zero(ps2_u128 *vector) { *vector = zero_vector(); }

/* The menus over a running game: each is built on a general menu and has its own function table. */
struct IconMenu {
    u8 pad_00000[8];
    s32 vtbl;
    u8 pad_0000c[0x35eb4];
    IconMenu() { av1_fn_001100a0(this); }
};
struct PauseMenuBase : IconMenu {
    PauseMenuBase() { vtbl = PS2_ADDR(av1_g_00407898); }
};
struct PauseMenu : PauseMenuBase {
    Icon icons[6];
    Icon back;
    Icon left;
    Icon right;
    PauseMenu() {}
};
struct SlotMenu {
    u8 pad_00000[0x1a0];
    s32 vtbl;
    u8 pad_001a4[0x49aec];
    SlotMenu() { av1_fn_00114090(this); }
};
struct SaveMenuBase : SlotMenu {
    SaveMenuBase() { vtbl = PS2_ADDR(av1_g_00406a48); }
};
struct SaveMenu : SaveMenuBase {
    MenuPage first;
    MenuPage second;
    u8 pad_60310[0x90];
    SaveMenu() {}
};
struct LoadMenu : SlotMenu {
    u8 pad_49c90[0x90];
    LoadMenu() { vtbl = PS2_ADDR(av1_g_004065a0); }
};

inline Session::Session(s32 game_, s32 setup_) : game(game_), setup(setup_) {
    u32 i;
    s32 j;
    fonts = av1_fn_00125dd8(PS2_NEW Fonts);
    pause_menu = PS2_ADDR(PS2_NEW PauseMenu);
    save_menu = PS2_ADDR(PS2_NEW SaveMenu);
    load_menu = PS2_ADDR(PS2_NEW LoadMenu);
    flag_31 = 0;
    flag_32 = 0;
    flag_33 = 1;
    ((Fonts *)PS2_PTR(fonts))->flag_77add = 0;
    ((Fonts *)PS2_PTR(fonts))->flag_77ade = 0;
    av1_gp_00421f38 = PS2_ADDR(this);
    float_3904 = 0.7f;
    player_count = 0;
    word_268 = 0;
    word_38e4 = 0;
    flag_38fa = 0;
    word_38fc = 0;
    flag_3901 = 0;
    flag_3902 = 0;
    word_248 = 0;
    flag_220[0] = 0;
    flag_220[1] = 0;
    flag_220[2] = 0;
    flag_220[3] = 0;
    for (i = 0; i < ((const Setup *)PS2_PTR(setup))->players; i++) {
        split[i] = 0.5f;
        for (j = 0; j < 10; j++) {
            set_to_zero(&trail[i][j].v);
            trail_owner[i][j] = 0;
            trail_used[i][j] = 0;
        }
    }
    flag_28 = 0;
    flag_38f8 = 0;
    flag_38f9 = 0;
    flag_34 = 0;
    flag_38d5 = 0;
    flag_3911 = 0;
    flag_224 = 0;
    word_228 = 0;
    word_22c = 0;
    word_238 = 0;
    word_23c = 0;
    float_234 = ((const Setup *)PS2_PTR(setup))->float_2c;
    float_230 = ((const Setup *)PS2_PTR(setup))->float_28;
    word_39c = 0;
    flag_3a0 = 0;
    float_274 = 1.0f;
    float_278 = 0.95f;
    float_26c = 1.0f;
    float_270 = 0.95f;
    for (i = 0; i < 2; i++) {
        players[i] = 0;
        lives[i] = 3;
    }
    for (i = 0; i < 2; i++) {
        score[i] = 0;
        set_vec3(&view_offset[i].v, i * 3, 0.0f, i * 3);
        view_angle[i] = 0.0f;
    }
    av1_g_0042ac60 = PS2_ADDR(&part_280);
    av1_g_0042861c = PS2_ADDR(&part_3a4);
    av1_g_00428724 = PS2_ADDR(part_3a8);
    av1_g_0042ae8c = PS2_ADDR(&part_14a4);
    av1_g_0042ae88 = PS2_ADDR(&part_14b8);
    av1_g_0042820c = PS2_ADDR(parts_1af0);
    av1_g_00429fc4 = PS2_ADDR(&part_3870);
    flag_3900 = 0;
    word_2c = 0;
    word_391c[0] = 0;
    word_391c[1] = 0;
    word_391c[2] = 0;
    av1_g_00422024 = PS2_ADDR(this);
    word_38c4 = 0;
    word_392c = 0;
}

/* Sets up a new session of play: constructs its parts, creates its menus and clears its state. */
s32 func_00134C28(Session *self, s32 game, s32 setup) {
    return PS2_ADDR(new (self) Session(game, setup));
}
