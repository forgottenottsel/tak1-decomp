#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern "C" {
extern s32 av1_fn_0010b390(void *command, s32 token, s32 a2, s32 a3); /* reads what must follow */
extern s32 av1_fn_0010b4e0(void *command, s32 token); /* reads an option, if it is there */
extern s32 av1_fn_0018dfb0(const void *name, const void *new_name, const void *set, void *position, s32 a4, f32 angle);
extern void av1_fn_002893c0(s32 model, s32 a1, s32 a2);
extern void av1_fn_002c3a80(void *events, s32 event, s32 a2, s32 a3, s32 sender);
extern void av1_fn_002dcb08(s32 object, const void *path, const void *set, s32 a3, s32 a4, s32 a5);
extern void av1_fn_002eff90(s32 object);
extern s32 av1_fn_002fed30(const void *name); /* finds an object by name */
extern void av1_fn_0030d218(s32 object, s32 a1);
extern void av1_fn_0032ee80(s32 object);
extern void av1_fn_0032efd0(s32 object, f32 a1, f32 a2);
extern void av1_fn_0032f068(s32 object, s32 a1);
extern void av1_fn_0032f0a8(s32 object, f32 a1);
extern void av1_fn_0038131c(void *to, const void *text); /* strcpy */
extern s32 av1_fn_003821d0(void *to, const void *format, ...); /* sprintf */
extern s32 av1_fn_00385298(const void *a, const void *b); /* strcmp */
extern u8 av1_g_003ef8a0[];
extern u8 av1_g_00420b10[];
extern u8 av1_g_00420b48[];
extern u8 av1_g_00420b68[];
extern s32 av1_g_00421f38; /* the session */
extern s32 av1_g_0042ad84;
extern s32 av1_g_0042c820[2];
extern s32 av1_g_0042c830;
extern s32 av1_g_0042c834;
extern u8 av1_g_004442a8[];
extern u8 av1_g_700023c0[];
}

class Flags {
public:
    s32 bits;
    bool is(const Flags &kind, const Flags &mask) const { return (bits & mask.bits) == kind.bits; }
};
/* A constant that is a Flags object of its own. */
#define FLAGS(global) (*(const Flags *)(const void *)&(global))

/* An entry of a class table. */
struct Method { s16 delta; s16 index; s32 fn; };
struct ObjectTable {
    u8 pad_000[0x60];
    Method show;             /* 0x060 */
    u8 pad_068[0x148];
    Method is_waiting;       /* 0x1b0 */
};

struct Mesh { u8 pad_00[2]; u16 flags; };
struct Model {
    u8 pad_00[0xc];
    s32 parts;               /* 0x0c */
    u8 pad_10[0x68];
    s32 mesh;                /* 0x78 */
    u8 pad_7c[0x1e];
    u16 flags;               /* 0x9a */
};

struct Object {
    Flags kind;              /* 0x000 */
    u8 pad_004[0x2c];
    s32 table;               /* 0x030 */
    u8 pad_034[0x70];
    s32 model;               /* 0x0a4 */
    u8 pad_0a8[0x1dd];
    u8 active_is_set;
    u8 active;
    void set_active(bool on) { active = on; active_is_set = 1; }
};

struct Shadow { u8 pad_00[8]; u8 dirty; };
struct Player : Object { u8 pad_288[0x1a4]; s32 shadow; /* 0x42c */ };
struct Level { s32 unk_00; s32 number; };

struct Session {
    u8 pad_000[0x21c];
    s32 level;               /* 0x21c */
    u8 pad_220[0x2c];
    s32 players[2];          /* 0x24c */
    u32 player_count;        /* 0x254 */
    s32 player(u32 i) const {
        if (i >= player_count) return 0;
        return players[i];
    }
};

/* The objects that are being watched, in a chain. */
struct Watch { s32 object; u8 pad_04[0x10]; s32 next; };
struct Watches {
    u8 pad_00[0x2c];
    s32 first;
    bool contains(s32 object) const {
        const Watch *watch;
        for (watch = (const Watch *)PS2_PTR(first); watch != 0; watch = (const Watch *)PS2_PTR(watch->next)) {
            if (object == watch->object) return true;
        }
        return false;
    }
};

/* A command of a script, with the last value that was read. */
struct Command {
    u8 pad_000[0xe4];
    s32 flags;               /* 0x0e4 */
    u8 pad_0e8[0x6c];
    s32 number;              /* 0x154 */
    f32 real;                /* 0x158 */
    u8 text[0x100];          /* 0x15c */
};

#define OBJECT(address) ((Object *)PS2_PTR(address))
#define MODEL(address) ((Model *)PS2_PTR(OBJECT(address)->model))
#define TABLE(address) ((const ObjectTable *)PS2_PTR(OBJECT(address)->table))
/* A kind of object: the bits it has, and the bits that decide it. */
struct Kind { s32 value; s32 mask; };
#define ACTOR_KIND ((const Kind *)(const void *)av1_g_0042c820)
#define SESSION ((const Session *)PS2_PTR(av1_g_00421f38))

enum { TREASURE_LEVEL = 0x13 };

static inline void show_object(s32 object) {
    const Method *method = &TABLE(object)->show;
    PS2_CALLFN(void, (s32, s32), method->fn)(object + method->delta, 1);
}
static inline s32 is_waiting(s32 object) {
    const Method *method = &TABLE(object)->is_waiting;
    return PS2_CALLFN(s32, (s32), method->fn)(object + method->delta);
}

/* Finds or makes the object that a script command names, and reads the options behind the name. */
extern "C" s32 func_0010B658(Command *self, s32 only_find) {
    s32 object;
    u8 name[100];
    u8 path[200];

    if (av1_fn_00385298(self->text, av1_g_00420b10) == 0) {
        const s32 player = SESSION->player(0);
        ((Shadow *)PS2_PTR(((const Player *)PS2_PTR(player))->shadow))->dirty = 1;
        object = player;
        if (av1_fn_0010b4e0(self, 0x2c) && self->number != 0) self->flags |= 0x8000;
        if (av1_fn_0010b4e0(self, 0x2d) && self->number != 0) self->flags |= 0x10000;
        if (av1_fn_0010b4e0(self, 0x2e) && self->number != 0) self->flags |= 0x20000;
    } else if (only_find) {
        object = av1_fn_002fed30(self->text);
    } else {
        if (!av1_fn_0010b390(self, 0xe, -1, -1)) return 0;
        if (self->number == 1) {
            if (!av1_fn_0010b390(self, 0xf, -1, -1)) return 0;
            av1_fn_0038131c(name, self->text);
            if (!av1_fn_0010b390(self, 0x10, -1, -1)) return 0;
            object = av1_fn_0018dfb0(name, self->text, av1_g_00420b48, av1_g_700023c0, -1, 0.0f);
            if (object != 0) {
                show_object(object);
                if (MODEL(object)->parts != 0 && av1_fn_00385298(name, av1_g_00420b68) != 0) {
                    av1_fn_003821d0(path, av1_g_003ef8a0, name, name);
                    av1_fn_002dcb08(object, path, av1_g_00420b48, 0xffff, 0, 0xffff);
                }
                if (((const Mesh *)PS2_PTR(MODEL(object)->mesh))->flags & 0x100) {
                    MODEL(object)->flags |= 7;
                    if (((const Level *)PS2_PTR(SESSION->level))->number == TREASURE_LEVEL) MODEL(object)->flags |= 8;
                }
            }
            if (av1_fn_0010b4e0(self, 0x28)) {
                if (self->number != 0) {
                    av1_fn_0010b390(self, 0x29, -1, -1);
                    av1_fn_0032efd0(object, self->real, self->real);
                    av1_fn_0010b390(self, 0x2a, -1, -1);
                    av1_fn_0032f0a8(object, self->real);
                    av1_fn_0032f068(object, 1);
                }
            }
            self->flags |= 8;
        } else {
            object = av1_fn_002fed30(self->text);
            if (av1_fn_0010b4e0(self, 0x27) && self->number != 0) self->flags |= 0x2000;
        }
    }
    if (object == 0) return 0;
    if (only_find) return object;
    av1_fn_002c3a80(av1_g_004442a8, 0x300cd, 0, 0, object);
    av1_fn_002893c0(OBJECT(object)->model, 1, -1);
    if (((const Watches *)PS2_PTR(av1_g_0042ad84))->contains(object)) {
        self->flags |= 0x20;
        av1_fn_002eff90(object);
    }
    if ((OBJECT(object)->kind.bits & ACTOR_KIND->mask) == ACTOR_KIND->value) {
        if (OBJECT(object)->active) self->flags |= 0x40;
        OBJECT(object)->set_active(true);
        av1_fn_0032ee80(object);
        if (OBJECT(object)->kind.is(FLAGS(av1_g_0042c830), FLAGS(av1_g_0042c834))) {
            if (is_waiting(object)) self->flags |= 0x10;
            av1_fn_0030d218(object, 1);
        }
    }
    return object;
}
