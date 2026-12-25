/* 0x1b5118: builds the player in the memory given, with its base classes, its parts and its empty lists. */
#include "ps2_types.h"
#include "ps2_new.h"
#include "ps2_vu0_mmi.h"

extern "C" {

typedef struct { u8 bytes[8]; } Pair;

extern u8 av1_g_0042c860[4]; /* the class name; the next global starts at 0x42c864 */
extern u8 av1_g_00408da8[];
extern u8 av1_g_00404108[];
extern u8 av1_g_004030f0[]; /* base classes' methods */
extern u8 av1_g_004013a8[];
extern u8 av1_g_00401380[];
extern u8 av1_g_00401470[];
extern u8 av1_g_004013c8[];
extern u8 av1_g_004015e8[];
extern u8 av1_g_004345a0[]; /* the world */

extern void *av1_fn_002edfa0(void *self, const void *name);
extern void *av1_fn_002c3630(void *part);
extern void *av1_fn_001c56a0(void *part);
extern void *av1_fn_001c8ee0(void *part, void *player);
extern void *av1_fn_001dc720(void *part, void *player);
extern void *av1_fn_001f5ae0(void *part, void *player);
extern void *av1_fn_00207a98(void *part, void *player);
extern void *av1_fn_001e5328(void *part, void *player);
extern void *av1_fn_00206c50(void *part, void *player);
extern void *av1_fn_001fffe8(void *part, void *player);
extern void *av1_fn_001e1118(void *part, void *player);
extern void *av1_fn_001f9070(void *part, void *player);
extern void *av1_fn_001d5c58(void *part, void *player);
extern void *av1_fn_001c6210(void *part, void *player);
extern void *av1_fn_001c2bb0(void *part, void *player);
extern void *av1_fn_002c2fa0(void *part, void *player);
extern void *av1_fn_00343a58(void *part);
extern void av1_fn_00380e38(void *dst, s32 value, u32 size);
extern void av1_fn_001c2630(void *player);


struct Listener {
    u8 pad0000[9];
    u8 active;
    u8 pad000a[0xa];
    s32 listener_methods; /* 0x14 */

    Listener() {
        listener_methods = PS2_ADDR(av1_g_00404108);
        active = 0;
    }
};

struct Object {
    u8 pad0000[0x24];
    s32 word_24;               /* 0x24 */
    u8 pad0028[0x8];
    s32 methods_30;            /* 0x30 */
    u8 pad0034[0x84];
    s32 body;                  /* 0xb8 */
    u8 pad00bc[0x134];

    Object(const void *name) { av1_fn_002edfa0(this, name); }
};

struct Body {
    s32 methods_1f0;           /* 0x1f0 */
    u8 pad01f4[0xc];
    u8 part_200[0x18];         /* 0x200 */
    s32 methods_218;           /* 0x218 */

    Body() {
        methods_1f0 = PS2_ADDR(av1_g_00408da8);
        av1_fn_002c3630(part_200);
    }
};

struct Timer {
    u8 running;
    s32 methods; /* 0x04 */
    s32 word_08;
    Pair range;  /* 0x0c */

    Timer() {
        Pair none;
        methods = PS2_ADDR(av1_g_004030f0);
        running = 0;
        methods = PS2_ADDR(av1_g_004015e8);
        av1_fn_00380e38(&none, 0, sizeof(none));
        word_08 = 0;
        range = none;
    }
};

struct Vector {
    s32 data;
    s32 count;
    s32 capacity;
    s32 grow;
    u8 zero_fill;
    u8 byte_11;

    Vector(s32 size) {
        data = PS2_ADDR(PS2_NEW u8[size * 4]);
        capacity = size;
        grow = size;
        count = 0;
        zero_fill = 0;
        byte_11 = 0;
    }
};

struct Point {
    ps2_u128 position;

    Point() {}
    void set(const ps2_u128 &value) { position = value; }
};

/* The parts of a player. Each is built by a function of its own, most of them with the player they belong to. */
struct Part2a8 {
    u8 bytes[0x88];

    Part2a8() { av1_fn_001c56a0(this); }
};

struct Part460 {
    u8 bytes[0x1390];

    Part460(void *player) { av1_fn_001c8ee0(this, player); }
};

struct Part17f0 {
    u8 bytes[0x160];

    Part17f0(void *player) { av1_fn_001dc720(this, player); }
};

struct Part1950 {
    u8 bytes[0x230];

    Part1950(void *player) { av1_fn_001f5ae0(this, player); }
};

struct Part1b80 {
    u8 bytes[0x140];

    Part1b80(void *player) { av1_fn_00207a98(this, player); }
};

struct Part1cc0 {
    u8 bytes[0x1270];

    Part1cc0(void *player) { av1_fn_001e5328(this, player); }
};

struct Part2f30 {
    u8 bytes[0x320];

    Part2f30(void *player) { av1_fn_00206c50(this, player); }
};

struct Part3250 {
    u8 bytes[0x5e0];

    Part3250(void *player) { av1_fn_001fffe8(this, player); }
};

struct Part3830 {
    u8 bytes[0x390];

    Part3830(void *player) { av1_fn_001e1118(this, player); }
};

struct Part3bc0 {
    u8 bytes[0x250];

    Part3bc0(void *player) { av1_fn_001f9070(this, player); }
};

struct Part3e10 {
    u8 bytes[0x14];

    Part3e10(void *player) { av1_fn_001d5c58(this, player); }
};

struct Part3e50 {
    u8 bytes[0x280];

    Part3e50(void *player) { av1_fn_001c6210(this, player); }
};

struct Part40d0 {
    u8 bytes[0xb0];

    Part40d0(void *player) { av1_fn_001c2bb0(this, player); }
};

struct Part4338 {
    u8 bytes[0x1c];

    Part4338(void *player) { av1_fn_002c2fa0(this, player); }
};

struct Part4500 {
    u8 bytes[0x210];

    Part4500() { av1_fn_00343a58(this); }
};

/* What a player inherits. */
struct PlayerBase : Object, Body, Listener {
    PlayerBase(const void *name) : Object(name) {
        methods_1f0 = PS2_ADDR(av1_g_004013c8);
        methods_218 = PS2_ADDR(av1_g_004013a8);
        listener_methods = PS2_ADDR(av1_g_00401380);
        methods_30 = PS2_ADDR(av1_g_00401470);
    }
};

struct Player : PlayerBase {
    s32 word_234;              /* 0x234 */
    u8 pad0238[0x20];
    u8 byte_258;               /* 0x258 */
    u8 pad0259[0x3];
    s32 word_25c;              /* 0x25c */
    s32 word_260;              /* 0x260 */
    u8 pad0264[0x2c];
    s32 word_290;              /* 0x290 */
    u8 pad0294[0x14];
    Part2a8 part_2a8;  /* 0x2a8 */
    s32 word_330;              /* 0x330 */
    u8 pad0334[0x4c];
    u8 is_player;              /* 0x380 */
    u8 pad0381[0x6f];
    s32 states[14];            /* 0x3f0 */
    s32 word_428;              /* 0x428 */
    s32 state_3e10;            /* 0x42c */
    s32 state_3bc0;            /* 0x430 */
    s32 state_460;             /* 0x434 */
    s32 state_3830;            /* 0x438 */
    s32 state_1b80;            /* 0x43c */
    s32 state_1950;            /* 0x440 */
    s32 state_3250;            /* 0x444 */
    s32 state_2f30;            /* 0x448 */
    s32 state_17f0;            /* 0x44c */
    s32 state_1cc0;            /* 0x450 */
    u8 pad0454[0xc];
    Part460 part_460;  /* 0x460 */
    Part17f0 part_17f0;  /* 0x17f0 */
    Part1950 part_1950;  /* 0x1950 */
    Part1b80 part_1b80;  /* 0x1b80 */
    Part1cc0 part_1cc0;  /* 0x1cc0 */
    Part2f30 part_2f30;  /* 0x2f30 */
    Part3250 part_3250;  /* 0x3250 */
    Part3830 part_3830;  /* 0x3830 */
    Part3bc0 part_3bc0;  /* 0x3bc0 */
    Part3e10 part_3e10;  /* 0x3e10 */
    Timer timer;               /* 0x3e24 */
    u8 pad3e38[0x4];
    s32 word_3e3c;             /* 0x3e3c */
    u8 pad3e40[0x8];
    s32 world;                 /* 0x3e48 */
    u8 pad3e4c[0x4];
    Part3e50 part_3e50;  /* 0x3e50 */
    Part40d0 part_40d0;  /* 0x40d0 */
    u8 byte_4180;              /* 0x4180 */
    u8 pad4181[0x5f];
    Point points[10];       /* 0x41e0 */
    s32 owners[10];            /* 0x4280 */
    u8 used[10];               /* 0x42a8 */
    u8 byte_42b2;              /* 0x42b2 */
    u8 pad42b3[0x61];
    Vector vector;             /* 0x4314 */
    s32 word_4328;             /* 0x4328 */
    u8 pad432c[0x4];
    s32 word_4330;             /* 0x4330 */
    s32 word_4334;             /* 0x4334 */
    Part4338 part_4338;  /* 0x4338 */
    s32 ids_4354[9];           /* 0x4354 */
    s32 ids_4378[2];           /* 0x4378 */
    s32 ids_4380[24];          /* 0x4380 */
    s32 ids_43e0[3];           /* 0x43e0 */
    s32 ids_43ec[16];          /* 0x43ec */
    s32 ids_442c[12];          /* 0x442c */
    u8 byte_445c;              /* 0x445c */
    u8 pad445d[0x3];
    s32 word_4460;             /* 0x4460 */
    u8 byte_4464;              /* 0x4464 */
    u8 pad4465[0x2b];
    s32 word_4490;             /* 0x4490 */
    s32 word_4494;             /* 0x4494 */
    s32 word_4498;             /* 0x4498 */
    s32 word_449c;             /* 0x449c */
    u8 pad44a0[0x44];
    f32 scale_a;               /* 0x44e4 */
    f32 scale_b;               /* 0x44e8 */
    s32 word_44ec;             /* 0x44ec */
    u8 pad44f0[0x10];
    Part4500 part_4500;  /* 0x4500 */

    Player(const void *name);
}; /* 0x4710 */

typedef struct { u8 pad0000[0x380]; s32 player; } World;

/* Constructor of the player. */
inline Player::Player(const void *name)
    : PlayerBase(name), part_2a8(), part_460(this), part_17f0(this), part_1950(this), part_1b80(this), part_1cc0(this),
      part_2f30(this), part_3250(this), part_3830(this), part_3bc0(this), part_3e10(this),
      timer(), world(0), part_3e50(this), part_40d0(this), vector(8), part_4338(this) {
    s32 i;

    state_1b80 = PS2_ADDR(&part_1b80);
    state_1950 = PS2_ADDR(&part_1950);
    state_1cc0 = PS2_ADDR(&part_1cc0);
    state_2f30 = PS2_ADDR(&part_2f30);
    state_3250 = PS2_ADDR(&part_3250);
    state_460 = PS2_ADDR(&part_460);
    state_17f0 = PS2_ADDR(&part_17f0);
    state_3830 = PS2_ADDR(&part_3830);
    state_3bc0 = PS2_ADDR(&part_3bc0);
    state_3e10 = PS2_ADDR(&part_3e10);
    word_428 = 0;
    world = PS2_ADDR(av1_g_004345a0);
    ((World *)PS2_PTR(world))->player = PS2_ADDR(this);
    body = PS2_ADDR(&methods_1f0);
    is_player = 1;
    word_3e3c = 0;
    word_330 = 0;
    word_4460 = 0;
    byte_4464 = 0;
    word_4490 = 0;
    word_4494 = 0;
    word_4498 = 0;
    word_4328 = 0;
    word_449c = 0;
    word_234 = 0;
    for (i = 13; i >= 0; i--) states[i] = 0;
    byte_4180 = 0;
    word_290 = 0;
    ps2_u128 origin;
    PS2_MMI_ZERO_NV(origin);
    for (i = 0; i < 10; i++) {
        points[i].set(origin);
        owners[i] = 0;
        used[i] = 0;
    }
    word_44ec = 0;
    scale_a = 1.0f;
    scale_b = 1.0f;
    word_4330 = 0;
    word_4334 = 0;
    {
        s32 none = -1;
        for (i = 23; i >= 0; i--) ids_4380[i] = none;
    }
    {
        s32 none = -1;
        for (i = 2; i >= 0; i--) ids_43e0[i] = none;
    }
    {
        s32 none = -1;
        for (i = 15; i >= 0; i--) ids_43ec[i] = none;
    }
    {
        s32 none = -1;
        for (i = 11; i >= 0; i--) ids_442c[i] = none;
    }
    {
        s32 none = -1;
        for (i = 8; i >= 0; i--) ids_4354[i] = none;
    }
    {
        s32 none = -1;
        for (i = 1; i >= 0; i--) ids_4378[i] = none;
    }
    byte_258 = 0;
    word_25c = 0;
    word_260 = 0;
    word_24 = 0;
    byte_445c = 0;
    byte_42b2 = 0;
    av1_fn_001c2630(this);
}

void *func_001B5118(void *self) { return new (self) Player(av1_g_0042c860); }

}
