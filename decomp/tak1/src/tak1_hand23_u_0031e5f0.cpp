#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern "C" {
extern void av1_fn_0021d2b8(s32 block);
extern s32 av1_fn_002b8c28(s32 id);
extern void av1_fn_0030d438(void *self, void *buffer, s32 saving);
extern s32 av1_fn_0031d358(void *self);
extern void av1_fn_0031e5b0(void *self);
extern void av1_fn_00321680(s32 path, void *buffer, s32 saving);
void func_0031E5F0(void *actor, void *buffer, s32 saving);
}

typedef struct {
    ps2_u128 rows[5];
} Placement;

typedef struct {
    u8 pad_000[0x160];
    s32 id;             /* 0x160 */
} Object;

typedef struct {
    u8 pad_000[0x564];
    bool flags[9];       /* 0x564 */
    u8 pad_56d[0x0b];
    f32 unk_578;
    f32 unk_57c;
    s32 unk_580;
    f32 unk_584;
    f32 unk_588;
    u8 pad_58c[4];
    Placement placement; /* 0x590 */
    u8 pad_5e0[8];
    s32 target;         /* 0x5e8: Object */
    s32 unk_5ec;
    s32 path;           /* 0x5f0 */
    s32 rider;          /* 0x5f4: Object */
    u8 pad_5f8[4];
    f32 unk_5fc;
} Actor;

#define SAVED_MAGIC 0x12345678

/* The saved form; the state of the path follows when there is one, then that of the base class. */
typedef struct {
    s32 magic;          /* 0x00 */
    f32 unk_04;
    f32 unk_08;
    f32 unk_0c;
    f32 unk_10;
    s32 unk_14;
    s32 unk_18;
    u8 pad_1c[4];
    f32 unk_20;
    u8 pad_24[0x0c];
    Placement placement; /* 0x30 */
    s32 unk_80;
    s32 target_id;      /* 0x84 */
    s32 rider_id;       /* 0x88 */
    bool flag_0 : 1; /* 0x8c */
    bool flag_1 : 1;
    bool has_path : 1;
    bool flag_2 : 1;
    bool flag_3 : 1;
    bool flag_4 : 1;
    bool flag_5 : 1;
    bool flag_6 : 1;
    bool flag_7 : 1;
    bool flag_8 : 1;
} Saved;

#define PATH_SIZE 0x90

static __inline__ s32 object_id(s32 object) {
    return object != 0 ? ((const Object *)PS2_PTR(object))->id : 0;
}

static __inline__ s32 align_16(s32 size) { return size + (((size ^ 0xf) + 1) & 0xf); }

/* Writes the state of an actor to a buffer, or reads it back. */
void func_0031E5F0(void *actor, void *buffer, s32 saving) {
    Actor *self = (Actor *)actor;
    Saved *saved = (Saved *)buffer;
    s32 size = sizeof(Saved);
    if (saving) {
        saved->magic = SAVED_MAGIC;
        saved->unk_04 = self->unk_578;
        saved->unk_08 = self->unk_57c;
        saved->unk_0c = self->unk_584;
        saved->unk_10 = self->unk_588;
        saved->unk_14 = self->unk_580;
        saved->unk_18 = self->unk_5ec;
        saved->unk_20 = self->unk_5fc;
        saved->placement = self->placement;
        saved->flag_0 = self->flags[0];
        saved->flag_1 = self->flags[1];
        saved->unk_80 = 0;
        saved->has_path = 0;
        saved->flag_2 = self->flags[2];
        saved->flag_3 = self->flags[3];
        saved->flag_4 = self->flags[4];
        saved->flag_5 = self->flags[5];
        saved->flag_6 = self->flags[6];
        saved->flag_7 = self->flags[7];
        saved->target_id = object_id(self->target);
        saved->rider_id = object_id(self->rider);
        saved->flag_8 = self->flags[8];
        if (self->path != 0) {
            saved->has_path = 1;
            av1_fn_00321680(self->path, saved + 1, 1);
            size += PATH_SIZE;
        }
        size = align_16(size);
        av1_fn_0030d438(self, (u8 *)buffer + size, saving);
    } else {
        self->unk_578 = saved->unk_04;
        self->unk_57c = saved->unk_08;
        self->unk_584 = saved->unk_0c;
        self->unk_588 = saved->unk_10;
        self->unk_580 = saved->unk_14;
        self->unk_5ec = saved->unk_18;
        self->unk_5fc = saved->unk_20;
        self->placement = saved->placement;
        self->flags[0] = saved->flag_0;
        self->flags[1] = saved->flag_1;
        self->flags[2] = saved->flag_2;
        self->flags[3] = saved->flag_3;
        self->flags[4] = saved->flag_4;
        self->flags[5] = saved->flag_5;
        self->flags[6] = saved->flag_6;
        self->flags[7] = saved->flag_7;
        self->target = av1_fn_002b8c28(saved->target_id);
        self->rider = av1_fn_002b8c28(saved->rider_id);
        self->flags[8] = saved->flag_8;
        if (saved->has_path) {
            void *state = saved + 1;
            if (self->path == 0) {
                av1_fn_0031d358(self);
            }
            av1_fn_00321680(self->path, state, 0);
            size += PATH_SIZE;
        } else {
            if (self->path != 0) {
                av1_fn_0021d2b8(self->path);
            }
            self->path = 0;
        }
        size = align_16(size);
        av1_fn_0030d438(self, (u8 *)buffer + size, saving);
    }
    av1_fn_0031e5b0(self);
}
