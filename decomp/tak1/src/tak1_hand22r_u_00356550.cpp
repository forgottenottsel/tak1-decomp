#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

/* Sound functions, which retail emitted unoptimised: a first parameter marked IN_REG stays in a register. */
#if defined(__mips__)
#define IN_REG register
#else
#define IN_REG
#endif

enum { PLAYER_VOICES = 300, STREAMS = 48 };

typedef struct {
    u8 state[0x20];
    s32 pad20;
    u8 used;           /* 0x24 */
    u8 pad25[3];
} Stream;

typedef struct {
    u8 pad000[0x20];
    s32 methods;     /* 0x020 */
    u8 pad024[0x24];
    u8 lock[0x10];     /* 0x048 */
    u32 current;       /* 0x058: -1 for none */
    s32 state05c[2];
    s32 voice[PLAYER_VOICES]; /* 0x064 */
    s32 state514[2];
    Stream stream[STREAMS]; /* 0x51c */
    s32 statec9c[2];
    u8 names[4];       /* 0xca4 */
} Player;

extern "C" {
extern void *av1_fn_0034cbd8(void *player);
extern void *av1_fn_00359a98(void *lock, s32 count);
extern void *av1_fn_0034f2e8(void *names);
extern void *av1_fn_00380e38(void *to, s32 value, u32 size); /* memset */
extern u8 av1_g_0041a908[];
}

/* Constructor of the sound player. */
extern "C" Player *func_00356550(IN_REG Player *player) {
    s32 i;
    s32 k;

    av1_fn_0034cbd8(player);
    player->methods = PS2_ADDR(av1_g_0041a908);
    av1_fn_00359a98(player->lock, 0);
    av1_fn_0034f2e8(player->names);
    player->current = 0xffffffffU;
    for (i = 0; i < PLAYER_VOICES; i++) player->voice[i] = 0;
    player->state05c[0] = 0;
    player->state05c[1] = 0;
    player->state514[0] = 0;
    player->state514[1] = 0;
    player->statec9c[0] = 0;
    player->statec9c[1] = 0;
    for (k = 0; k < STREAMS; k++) {
        av1_fn_00380e38(player->stream[k].state, 0, sizeof(player->stream[k].state));
        player->stream[k].used = 0;
    }
    return player;
}

typedef struct {
    s32 kind;     /* 0x0 */
    f32 loudness; /* 0x4 */
    s32 delay;    /* 0x8 */
    s32 feedback; /* 0xc */
} ReverbMode;

typedef struct {
    u8 pad00[0x40];
    s32 mode;   /* 0x40 */
    s32 volume; /* 0x44 */
} Reverb;

enum { LONGEST_WAIT = 4000 };

extern "C" {
extern s32 av1_fn_00360d98(void);
extern void av1_fn_00357ca8(s32 microseconds);
extern s32 av1_fn_0035da78(u32 at_once);
}

/* Sends the waiting sound commands, after waiting for the last ones if asked to; returns whether it worked. */
extern "C" bool func_00357D80(bool wait) {
    s32 longest = wait ? LONGEST_WAIT : 0;
    const s32 step = 33;
    s32 tries = (u32)(longest * 1000) / (u32)step;
    s32 i;
    s32 result;
    for (i = 0; i < tries && av1_fn_00360d98(); i++) {
        av1_fn_00357ca8(step);
    }
    if (av1_fn_00360d98()) return false;
    result = av1_fn_0035da78(wait ? 0 : 1);
    return result >= 0;
}

extern "C" {
extern s32 av1_fn_00381438(const char *text); /* strlen */
}

/* Takes the bare name out of a path: no folders and no extension. */
extern "C" void func_00358D70(IN_REG void *self, const char *path, char *name) {
    (void)self;
    s32 from;
    for (from = av1_fn_00381438(path) - 1; from > 0 && path[from] != '\\'; from--) {
    }
    if (path[from] == '\\') from++;
    s32 to = 0;
    while (path[from] != 0 && path[from] != '.') name[to++] = path[from++];
    name[to] = 0;
}

#define MAX(a, b) __extension__({ s32 result; PS2_MMI_PMAXW_S32(result, a, b); result; })

/* The larger of two numbers. */
extern "C" s32 func_00359E08(IN_REG s32 a, IN_REG s32 b) {
    return MAX(a, b);
}

enum { VOICES = 48, OUTPUTS = 4, SERVICE = 0x12345, MIDDLE = 0x1000 };

extern "C" {
extern s32 av1_gp_0042be7c;
extern s32 av1_g_0044dd40[];
extern s32 av1_g_0044d580[];
extern s32 av1_g_0042cf70[];
extern s32 av1_gp_0042bd88;
extern s32 av1_g_0044ddfc[];
extern s32 av1_g_0044de00[];
extern s32 av1_gp_0042be68;
extern u8 av1_gp_0042be6c;
extern s32 av1_gp_0042bd98;
extern u8 av1_g_0044d780[]; /* for each voice: state */
extern u8 av1_g_0044d810[];
extern u8 av1_g_0044d7b0[];
extern u8 av1_g_003e78a8[];
extern u16 av1_g_003e7908[]; /* left volume */
extern u16 av1_g_003e7968[]; /* right volume */
extern s32 av1_g_003e79c8[]; /* pitch */
extern s8 av1_g_003e78d8[];
extern s16 av1_gp_0042be40[4];
extern s16 av1_gp_0042be48[4];
extern u8 av1_g_0044ddc0[]; /* the connection to the sound program */
extern s32 av1_g_0044dde4[]; /* its server, 0 until there is one */
extern const char av1_g_0041aa80[];
extern void av1_fn_00362138(void);
extern void av1_fn_0038d9b0(s32 mode);
extern s32 av1_fn_0038dec8(void *connection, s32 service, s32 mode);
extern void av1_fn_0038d258(const char *format, ...);
extern void av1_fn_003621d8(void);
}

/* Clears what is known about the voices and connects to the sound program on the other processor. */
extern "C" s32 func_0035A8E0(void) {
    s32 i;
    av1_gp_0042be7c = -1;
    av1_fn_00362138();
    av1_g_0044dd40[0] = 0;
    av1_g_0044d580[0] = 0;
    av1_g_0042cf70[0] = 0;
    av1_gp_0042bd88 = 40;
    av1_g_0044ddfc[0] = 0;
    av1_g_0044de00[0] = 0;
    av1_gp_0042be68 = 0;
    av1_gp_0042be6c = 0;
    av1_gp_0042bd98 = 0x5010;
    for (i = 0; i < VOICES; i++) {
        av1_g_0044d780[i] = 0;
        av1_g_0044d810[i] = 0;
        av1_g_0044d7b0[i] = 0;
        av1_g_003e78a8[i] = 0;
        av1_g_003e7908[i] = 0;
        av1_g_003e7968[i] = 0;
        av1_g_003e79c8[i] = 0;
        av1_g_003e78d8[i] = -1;
    }
    for (i = 0; i < OUTPUTS; i++) {
        av1_gp_0042be40[i] = MIDDLE;
        av1_gp_0042be48[i] = MIDDLE;
    }
    av1_fn_0038d9b0(0);
    while (1) {
        if (av1_fn_0038dec8(av1_g_0044ddc0, SERVICE, 0) < 0) {
            av1_fn_0038d258(av1_g_0041aa80);
            while (1) {
                PS2_EE_NOP();
                PS2_EE_NOP();
            }
        }
        i = 10000;
        while (i-- != 0) {
        }
        if (av1_g_0044dde4[0] != 0) break;
    }
    av1_fn_003621d8();
    return 0;
}

extern "C" {
extern s16 av1_gp_0042be30; /* is the list closed? */
extern const char av1_g_0041ac38[];
extern const char av1_g_0041ac50[];
extern s32 av1_gp_0042be50; /* how many half words are in the list */
extern u16 av1_g_0044c280[];
extern void av1_fn_0038d258(const char *format, ...);
}

/* Adds a half word to the list of sound commands. */
extern "C" void func_0035AEF8(s16 value) {
    if (av1_gp_0042be30 == 1) {
        av1_fn_0038d258(av1_g_0041ac38);
        av1_fn_0038d258(av1_g_0041ac50);
    } else {
        av1_g_0044c280[av1_gp_0042be50++] = value;
    }
}

extern "C" {
extern s16 av1_gp_0042be30; /* is the list closed? */
extern const char av1_g_0041ac80[];
extern const char av1_g_0041ac50[];
extern s32 av1_gp_0042be50; /* how many half words are in the list */
extern u16 av1_g_0044c280[];
extern void av1_fn_0038d258(const char *format, ...);
}

/* Adds a word to the list of sound commands, high half first. */
extern "C" void func_0035AF98(u32 value) {
    if (av1_gp_0042be30 == 1) {
        av1_fn_0038d258(av1_g_0041ac80);
        av1_fn_0038d258(av1_g_0041ac50);
    } else {
        av1_g_0044c280[av1_gp_0042be50++] = value >> 16;
        av1_g_0044c280[av1_gp_0042be50++] = value;
    }
}

struct Sound {
    s32 kind;       /* 0x00 */
    u32 count;      /* 0x04 */
    u32 sounds;     /* 0x08 */
    s32 offset;     /* 0x0c */
    u32 rate;       /* 0x10 */
    s32 unknown14;
    s32 unknown18;
    u32 pitch;      /* 0x1c */
};

extern "C" {
extern const char av1_g_0041b3b8[];
extern const char av1_g_0041b3d8[];
extern const char av1_g_0041b3f8[];
extern const char av1_g_0041b420[];
extern const char av1_g_0041b468[];
extern const char av1_g_0041b488[];
extern const char av1_g_0041b4c8[];
extern const char av1_g_0041b4e0[];
extern const char av1_g_0041b500[];
extern void av1_fn_0038d258(const char *format, ...);
}

/* Reads what a bank says about one of its sounds; returns -1 when the bank has no such sound. */
extern "C" s32 func_0035E8E8(const s32 *bank, Sound *sound, u32 number) {
    const s32 *next = bank;
    sound->kind = *next++;
    sound->count = *next;
    sound->count &= 0xff;
    sound->pitch = *next++;
    sound->pitch >>= 8;
    sound->pitch &= 0xffffff;
    sound->sounds = *next++;
    sound->unknown18 = *next++;
    sound->rate = *next++;
    sound->unknown14 = *next++;
    if (number >= sound->sounds) {
        av1_fn_0038d258(av1_g_0041b3b8);
        av1_fn_0038d258(av1_g_0041b3d8, sound->sounds);
        av1_fn_0038d258(av1_g_0041b3f8, number);
        return -1;
    }
    if (sound->pitch < sound->rate / 2) {
        av1_fn_0038d258(av1_g_0041b420);
        av1_fn_0038d258(av1_g_0041b468);
        av1_fn_0038d258(av1_g_0041b488, sound->pitch, sound->rate / 2);
        av1_fn_0038d258(av1_g_0041b4c8, sound->rate);
        av1_fn_0038d258(av1_g_0041b4e0, sound->rate / 2);
        av1_fn_0038d258(av1_g_0041b500);
        av1_fn_0038d258(av1_g_0041b420);
        sound->pitch = sound->rate / 2;
    }
    next += number;
    sound->offset = *next;
    return 0;
}

extern "C" {
extern u8 av1_gp_0042be64;    /* a request has come in */
extern s32 av1_g_0044dde8[];  /* the request: command */
extern s32 av1_g_0044ddec[];
extern s32 av1_g_0044ddf0[];  /* size */
extern s32 av1_g_0044ddf4[];
extern s32 av1_g_0044de08[];  /* address */
extern s32 av1_g_0044de0c[];
extern s32 av1_g_0044de10[];
extern s32 av1_g_0044ddf8[];  /* the half of the buffer that plays */
extern s32 av1_g_0044de80[];  /* the answer: state */
extern s32 av1_g_0044de84[];  /* address of new data, 0 for none */
extern s32 av1_g_0044de88[];
extern s32 av1_g_0044de98[];
extern s32 av1_gp_0042be5c;   /* the function that supplies data */
extern s32 av1_gp_0042be60;   /* busy in that function */
extern void av1_fn_0038bdd0(u32 first, u32 last); /* drops an address range from the data cache */
}

enum { COMMAND_LOADED = 999 };

/* Answers a request from the sound processor: more data for a stream, or word that data has been loaded. */
extern "C" s32 *func_00360160(s32 function, const s32 *request, s32 size) {
    const s32 *next;
    s32 data;
    s32 address;
    (void)function;
    (void)size;
    av1_gp_0042be64 = 1;
    next = request;
    av1_g_0044dde8[0] = *next++;
    av1_g_0044ddec[0] = *next++;
    av1_g_0044ddf0[0] = *next++;
    av1_g_0044ddf4[0] = *next++;
    av1_g_0044de08[0] = *next++;
    av1_g_0044de0c[0] = *next++;
    av1_g_0044de10[0] = *next;
    if (av1_g_0044dde8[0] == COMMAND_LOADED) {
        av1_fn_0038bdd0(av1_g_0044de08[0], av1_g_0044de08[0] + av1_g_0044ddf0[0] - 1);
        return av1_g_0044de80;
    }
    if (av1_gp_0042be5c != 0) {
        av1_gp_0042be60 = 1;
        av1_g_0044de88[0] = 0;
        av1_g_0044de98[0] = 0;
        data = PS2_CALLFN(s32, (void), av1_gp_0042be5c)();
        address = data & 0xfffffff0U;
        data &= 0xf;
        av1_g_0044de84[0] = address;
        av1_gp_0042be60 = 0;
        if (data == 2 || data == 4) av1_g_0044ddf8[0] = data;
    } else {
        av1_g_0044de84[0] = 0;
    }
    if (av1_g_0044ddf8[0] == 3) av1_g_0044ddf8[0] = 2;
    if (av1_g_0044ddf8[0] != 2) {
        av1_g_0044de80[0] = 1;
    } else {
        av1_g_0044de80[0] = 0;
    }
    return av1_g_0044de80;
}
