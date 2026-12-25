#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct {
    u8 pad_000[0x264];
    s32 unk_264;            /* 0x264 */
    u8 pad_268[0x4];
    s32 unk_26c;            /* 0x26c */
    u8 pad_270[0x4];
    u8 turned;              /* 0x274 */
    u8 turning_x;           /* 0x275 */
    u8 turning_y;           /* 0x276 */
    u8 turning_z;           /* 0x277 */
    u8 turn_delayed;        /* 0x278 */
    u8 scaled;              /* 0x279 */
    u8 collapsed;           /* 0x27a */
    u8 scaling;             /* 0x27b */
    u8 scale_delayed;       /* 0x27c */
    u8 pad_27d[0x4];
    u8 has_offset;          /* 0x281 */
    u8 offset_turns;        /* 0x282 */
    u8 pad_283[0x2];
    u8 flag_285;            /* 0x285 */
    u8 flag_286;            /* 0x286 */
    u8 pad_287[0x1];
    u8 flag_288;            /* 0x288 */
    u8 flag_289;            /* 0x289 */
    u8 flag_28a;            /* 0x28a */
    u8 flag_28b;            /* 0x28b */
    u8 pad_28c[0x14];
    ps2_u128 quad_2a0;      /* 0x2a0 */
    ps2_u128 quad_2b0;      /* 0x2b0 */
    ps2_u128 rotation;      /* 0x2c0 */
    ps2_u128 rotation_goal; /* 0x2d0 */
    ps2_u128 rotation_delay;/* 0x2e0 */
    ps2_u128 scale;         /* 0x2f0 */
    ps2_u128 base_scale;    /* 0x300 */
    ps2_u128 scale_goal;    /* 0x310 */
    ps2_u128 scale_speed;   /* 0x320 */
    ps2_u128 scale_delay;   /* 0x330 */
    f32 unk_340;            /* 0x340 */
    f32 unk_344;            /* 0x344 */
    u8 pad_348[0x8];
    ps2_u128 offset;        /* 0x350 */
    u8 pad_360[0x78];
    s32 unk_3d8;            /* 0x3d8 */
    s32 link;               /* 0x3dc */
    u8 pad_3e0[0x10];
    ps2_u128 quad_3f0;      /* 0x3f0 */
    f32 unk_400;            /* 0x400 */
    f32 unk_404;            /* 0x404 */
    u8 pad_408[0x3c];
    s32 look_target;        /* 0x444 */
    u8 look_mode;           /* 0x448 */
    u8 pad_449[0x3];
    f32 look_limit;         /* 0x44c */
    ps2_u128 quad_450;      /* 0x450 */
    u8 pad_460[0x30];
    u8 flag_490;            /* 0x490 */
    u8 flag_491;            /* 0x491 */
    u8 flag_492;            /* 0x492 */
} Actor;

/* What a saved game keeps of an actor. */
typedef struct {
    s32 magic;
    u8 pad_004[0xc];
    ps2_u128 quad_2a0;
    ps2_u128 quad_2b0;
    ps2_u128 rotation;
    ps2_u128 rotation_goal;
    ps2_u128 rotation_delay;
    ps2_u128 scale;
    ps2_u128 base_scale;
    ps2_u128 scale_goal;
    ps2_u128 scale_speed;
    ps2_u128 scale_delay;
    ps2_u128 offset;
    ps2_u128 quad_3f0;
    ps2_u128 quad_450;
    f32 unk_340;            /* 0x0e0 */
    f32 unk_344;
    f32 unk_400;
    f32 unk_404;
    u8 pad_0f0[4];
    s32 unk_3d8;            /* 0x0f4 */
    s32 unk_26c;
    s32 look_target_id;
    u8 look_mode;           /* 0x100 */
    u8 pad_101[3];
    f32 look_limit;
    s32 unk_264;
    s32 link_id;
    u64 flags;              /* 0x110: one bit for each SAVED_ number */
} SavedActor;

enum { SAVED_ACTOR_MAGIC = 0x12345678 };

/* Bit numbers in SavedActor.flags. */
enum {
    SAVED_TURNING_X = 0,
    SAVED_TURNING_Y = 1,
    SAVED_TURNING_Z = 2,
    SAVED_TURN_DELAYED = 3,
    SAVED_TURNED = 4,
    SAVED_SCALED = 5,
    SAVED_COLLAPSED = 6,
    SAVED_SCALING = 7,
    SAVED_SCALE_DELAYED = 8,
    SAVED_HAS_OFFSET = 9,
    SAVED_OFFSET_TURNS = 10,
    SAVED_FLAG_285 = 12,
    SAVED_FLAG_286 = 13,
    SAVED_FLAG_288 = 14,
    SAVED_FLAG_289 = 15,
    SAVED_FLAG_28A = 16,
    SAVED_FLAG_28B = 17,
    SAVED_FLAG_490 = 18,
    SAVED_FLAG_491 = 19,
    SAVED_FLAG_492 = 20
};

/* A flag of a word, as 0 or 1. */
#define GET_FLAG(flags, bit) ((u8)((flags) >> (bit)) & 1)

typedef struct { u8 pad_00[0x160]; s32 id; } Object;
typedef struct { u8 pad_00[0xb8]; s32 link; } Owner;
typedef struct { u8 pad_00[0x30]; s16 offset; u8 pad_32[2]; s32 get_owner; } LinkMethods;

extern s32 av1_fn_002b8c28(s32 id); /* the object with an id */
extern void av1_fn_0032ee80(void *self);
extern s32 av1_fn_0032f178(void *self);
extern void av1_fn_002f0020(void *self, void *data, s32 saving);
extern void av1_fn_0032f180(void *self);

static __inline__ void set_flag(u64 *flags, s32 bit, u8 on) { *flags = (*flags & ~((u64)1 << bit)) | ((u64)(on & 1) << bit); }

/* The object that a link belongs to: its first virtual method. */
static __inline__ s32 link_owner(s32 link) {
    const LinkMethods *methods = (const LinkMethods *)PS2_PTR(*(const s32 *)PS2_PTR(link));
    return PS2_CALLFN(s32, (s32), methods->get_owner)(link + methods->offset);
}

/* Copies the actor's state into a saved game, or back from it. */
void func_0032F1C0(Actor *self, SavedActor *data, s32 saving) {
    if (saving) {
        data->magic = SAVED_ACTOR_MAGIC;
        data->quad_2a0 = self->quad_2a0;
        data->quad_2b0 = self->quad_2b0;
        data->rotation = self->rotation;
        data->rotation_goal = self->rotation_goal;
        data->rotation_delay = self->rotation_delay;
        data->scale = self->scale;
        data->base_scale = self->base_scale;
        data->scale_goal = self->scale_goal;
        data->scale_speed = self->scale_speed;
        data->scale_delay = self->scale_delay;
        data->offset = self->offset;
        data->quad_3f0 = self->quad_3f0;
        data->quad_450 = self->quad_450;
        data->unk_340 = self->unk_340;
        data->unk_344 = self->unk_344;
        data->unk_400 = self->unk_400;
        data->unk_404 = self->unk_404;
        data->unk_3d8 = self->unk_3d8;
        data->unk_26c = self->unk_26c;
        data->look_target_id = 0;
        if (self->look_target) {
            data->look_target_id = ((const Object *)PS2_PTR(self->look_target))->id;
            data->look_mode = self->look_mode;
            data->look_limit = self->look_limit;
        }
        set_flag(&data->flags, SAVED_TURNING_X, self->turning_x);
        set_flag(&data->flags, SAVED_TURNING_Y, self->turning_y);
        set_flag(&data->flags, SAVED_TURNING_Z, self->turning_z);
        set_flag(&data->flags, SAVED_TURN_DELAYED, self->turn_delayed);
        set_flag(&data->flags, SAVED_TURNED, self->turned);
        set_flag(&data->flags, SAVED_SCALED, self->scaled);
        set_flag(&data->flags, SAVED_COLLAPSED, self->collapsed);
        set_flag(&data->flags, SAVED_SCALING, self->scaling);
        set_flag(&data->flags, SAVED_SCALE_DELAYED, self->scale_delayed);
        set_flag(&data->flags, SAVED_HAS_OFFSET, self->has_offset);
        set_flag(&data->flags, SAVED_OFFSET_TURNS, self->offset_turns);
        set_flag(&data->flags, SAVED_FLAG_285, self->flag_285);
        set_flag(&data->flags, SAVED_FLAG_286, self->flag_286);
        set_flag(&data->flags, SAVED_FLAG_288, self->flag_288);
        set_flag(&data->flags, SAVED_FLAG_289, self->flag_289);
        set_flag(&data->flags, SAVED_FLAG_28A, self->flag_28a);
        set_flag(&data->flags, SAVED_FLAG_28B, self->flag_28b);
        set_flag(&data->flags, SAVED_FLAG_490, self->flag_490);
        set_flag(&data->flags, SAVED_FLAG_491, self->flag_491);
        set_flag(&data->flags, SAVED_FLAG_492, self->flag_492);
        data->unk_264 = self->unk_264;
        data->link_id = 0;
        if (self->link) {
            s32 owner = link_owner(self->link);
            if (owner) {
                data->link_id = ((const Object *)PS2_PTR(owner))->id;
            }
        }
    } else {
        self->quad_2a0 = data->quad_2a0;
        self->quad_2b0 = data->quad_2b0;
        self->rotation = data->rotation;
        self->rotation_goal = data->rotation_goal;
        self->rotation_delay = data->rotation_delay;
        self->scale = data->scale;
        self->base_scale = data->base_scale;
        self->scale_goal = data->scale_goal;
        self->scale_speed = data->scale_speed;
        self->scale_delay = data->scale_delay;
        self->offset = data->offset;
        self->quad_3f0 = data->quad_3f0;
        self->quad_450 = data->quad_450;
        self->unk_340 = data->unk_340;
        self->unk_344 = data->unk_344;
        self->unk_400 = data->unk_400;
        self->unk_404 = data->unk_404;
        self->unk_3d8 = data->unk_3d8;
        self->unk_26c = data->unk_26c;
        self->look_target = av1_fn_002b8c28(data->look_target_id);
        self->look_mode = data->look_mode;
        self->look_limit = data->look_limit;
        self->turning_x = GET_FLAG(data->flags, SAVED_TURNING_X);
        self->turning_y = GET_FLAG(data->flags, SAVED_TURNING_Y);
        self->turning_z = GET_FLAG(data->flags, SAVED_TURNING_Z);
        self->turn_delayed = GET_FLAG(data->flags, SAVED_TURN_DELAYED);
        self->turned = GET_FLAG(data->flags, SAVED_TURNED);
        self->scaled = GET_FLAG(data->flags, SAVED_SCALED);
        self->collapsed = GET_FLAG(data->flags, SAVED_COLLAPSED);
        self->scaling = GET_FLAG(data->flags, SAVED_SCALING);
        self->scale_delayed = GET_FLAG(data->flags, SAVED_SCALE_DELAYED);
        self->has_offset = GET_FLAG(data->flags, SAVED_HAS_OFFSET);
        self->offset_turns = GET_FLAG(data->flags, SAVED_OFFSET_TURNS);
        self->flag_285 = GET_FLAG(data->flags, SAVED_FLAG_285);
        self->flag_286 = GET_FLAG(data->flags, SAVED_FLAG_286);
        self->flag_288 = GET_FLAG(data->flags, SAVED_FLAG_288);
        self->flag_289 = GET_FLAG(data->flags, SAVED_FLAG_289);
        self->flag_28a = GET_FLAG(data->flags, SAVED_FLAG_28A);
        self->flag_28b = GET_FLAG(data->flags, SAVED_FLAG_28B);
        self->flag_490 = GET_FLAG(data->flags, SAVED_FLAG_490);
        self->flag_491 = GET_FLAG(data->flags, SAVED_FLAG_491);
        self->flag_492 = GET_FLAG(data->flags, SAVED_FLAG_492);
        self->unk_264 = data->unk_264;
        self->link = 0;
        if (data->link_id) {
            s32 owner = av1_fn_002b8c28(data->link_id);
            if (owner) {
                self->link = ((const Owner *)PS2_PTR(owner))->link;
            }
        }
        av1_fn_0032ee80(self);
    }
    av1_fn_002f0020(self, (u8 *)data + av1_fn_0032f178(self), saving);
    av1_fn_0032f180(self);
}
