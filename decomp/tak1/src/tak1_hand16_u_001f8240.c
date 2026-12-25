#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { u8 pad000[0x160]; s32 id; } Object;
typedef struct { u8 pad00[0x40]; s16 restored_delta; s16 pad42; s32 restored; } Methods;
typedef struct {
    s32 pad000;
    s32 methods;         /* 0x004 */
    u8 pad008[0x8c];
    u16 segment;         /* 0x094 */
    u8 pad096[2];
    s32 state;           /* 0x098 */
    u16 last_segment;    /* 0x09c */
    u8 pad09e[2];
    f32 distance;        /* 0x0a0 */
    f32 last_distance;   /* 0x0a4 */
    s32 track;           /* 0x0a8 */
    s32 level;           /* 0x0ac */
    s32 target;          /* 0x0b0 */
    f32 angle;           /* 0x0b4 */
    f32 goal_angle;      /* 0x0b8 */
    f32 tilt;            /* 0x0bc */
    f32 turn_rate;       /* 0x0c0 */
    f32 speed;           /* 0x0c4 */
    u16 start_segment;   /* 0x0c8 */
    u8 pad0ca[2];
    f32 start_distance;  /* 0x0cc */
    u8 turned;           /* 0x0d0 */
    u8 pad0d1[3];
    s32 partner;         /* 0x0d4 */
    s32 mode;            /* 0x0d8 */
    f32 wait;            /* 0x0dc */
    f32 blend;           /* 0x0e0 */
    f32 blend_rate;      /* 0x0e4 */
    s32 count;           /* 0x0e8 */
    s32 limit;           /* 0x0ec */
    u8 pad0f0[0x10];
    ps2_u128 position;   /* 0x100 */
    ps2_u128 direction;  /* 0x110 */
} Follower;
/* What a saved game keeps of a follower; the objects it uses are kept by id. */
typedef struct {
    ps2_u128 position, direction;
    f32 distance, last_distance, angle, goal_angle, tilt, turn_rate, speed, start_distance, wait, blend, blend_rate;
    s32 track_id, level_id, target_id, partner_id;
    s32 state, mode, count, limit;
    u16 segment, last_segment, start_segment;
    __extension__ u64 turned : 1;
} Saved;

extern void av1_fn_001f8220(void *follower);
extern void av1_fn_001f6f08(void *follower, s32 track);
extern s32 av1_fn_002b8c28(s32 id); /* finds an object by its id */

static __inline__ s32 id_of(s32 object) { return ((const Object *)PS2_PTR(object))->id; }
static __inline__ void set_flag(u8 *flag, u8 on) { *flag = on; }
static __inline__ s32 restored(s32 address) {
    const Methods *methods = (const Methods *)PS2_PTR(((const Follower *)PS2_PTR(address))->methods);
    return PS2_CALLFN(s32, (s32), methods->restored)(address + methods->restored_delta);
}

/* Copies a follower's state to a saved game, or back from it. */
void func_001F8240(Follower *self, Saved *saved, s32 is_saving) {
    if (is_saving) {
        saved->position = self->position;
        saved->direction = self->direction;
        saved->distance = self->distance;
        saved->last_distance = self->last_distance;
        saved->angle = self->angle;
        saved->goal_angle = self->goal_angle;
        saved->tilt = self->tilt;
        saved->turn_rate = self->turn_rate;
        saved->speed = self->speed;
        saved->start_distance = self->start_distance;
        saved->wait = self->wait;
        saved->blend = self->blend;
        saved->blend_rate = self->blend_rate;
        saved->track_id = 0;
        saved->level_id = 0;
        saved->target_id = 0;
        saved->partner_id = 0;
        saved->state = self->state;
        saved->mode = self->mode;
        saved->count = self->count;
        saved->limit = self->limit;
        saved->segment = self->segment;
        saved->last_segment = self->last_segment;
        saved->start_segment = self->start_segment;
        saved->turned = self->turned;
        if (self->track) saved->track_id = id_of(self->track);
        if (self->level) saved->level_id = id_of(self->level);
        if (self->target) saved->target_id = id_of(self->target);
        if (self->partner) saved->partner_id = id_of(self->partner);
    } else {
        self->position = saved->position;
        self->direction = saved->direction;
        self->distance = saved->distance;
        self->last_distance = saved->last_distance;
        self->angle = saved->angle;
        self->goal_angle = saved->goal_angle;
        self->tilt = saved->tilt;
        self->turn_rate = saved->turn_rate;
        self->speed = saved->speed;
        self->start_distance = saved->start_distance;
        self->wait = saved->wait;
        self->blend = saved->blend;
        self->blend_rate = saved->blend_rate;
        self->state = saved->state;
        self->mode = saved->mode;
        self->count = saved->count;
        self->limit = saved->limit;
        self->segment = saved->segment;
        self->last_segment = saved->last_segment;
        self->start_segment = saved->start_segment;
        set_flag(&self->turned, saved->turned);
        if (saved->track_id) self->track = av1_fn_002b8c28(saved->track_id);
        if (saved->level_id) self->level = av1_fn_002b8c28(saved->level_id);
        if (saved->target_id) self->target = av1_fn_002b8c28(saved->target_id);
        if (saved->partner_id) self->partner = av1_fn_002b8c28(saved->partner_id);
        av1_fn_001f6f08(self, self->track);
        restored(PS2_ADDR(self));
    }
    av1_fn_001f8220(self);
}
