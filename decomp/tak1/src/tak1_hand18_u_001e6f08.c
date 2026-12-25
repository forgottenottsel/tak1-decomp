#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { s16 delta; s16 pad02; s32 run; } Method;
typedef struct { Method pad00, set, get; } QueryMethods;            /* 0x08, 0x10 */
typedef struct { Method pad00[6]; Method enter, leave; } StateMethods; /* 0x30, 0x38 */
typedef struct { s32 pad00; s32 methods; } Query;
typedef struct { s32 pad00; s32 methods; } State;
typedef struct { s32 methods; } Vehicle;
typedef struct { ps2_u128 data; s32 is_set; } Message;
typedef struct { u8 pad000[0x318]; s32 action; s32 pad31c; s32 next_action; } Hands;
typedef struct {
    u8 pad0000[0x28];
    s32 camera;            /* 0x0028 */
    u8 pad002c[0x268];
    s32 mode;              /* 0x0294 */
    u8 pad0298[0x17c];
    s32 pick_up_query;     /* 0x0414 */
    s32 message_query;     /* 0x0418 */
    s32 vehicle_query;     /* 0x041c */
    u8 pad0420[0x3a28];
    s32 hands;             /* 0x3e48 */
    u8 pad3e4c[0x4dc];
    s32 hang_camera;       /* 0x4328 */
} Body;
typedef struct {
    s32 body;              /* 0x000 */
    u8 pad004[0x310];
    s32 state;             /* 0x314 */
    s32 next_state;        /* 0x318 */
    u8 pad31c[4];
    u8 idle[0x550];        /* 0x320 */
    u8 hang[0xe8];         /* 0x870 */
    u8 carry[0xe8];        /* 0x958 */
    u8 pick_up[0x120];     /* 0xa40 */
    u8 swim[0xfc];         /* 0xb60 */
    u8 slide[0x178];       /* 0xc5c */
    u8 climb[0x100];       /* 0xdd4 */
    u8 ride[0x118];        /* 0xed4 */
    u8 is_pushed;          /* 0xfec */
    u8 padfed[3];
    s32 held;              /* 0xff0 */
    s32 padff4;
    s32 combo;             /* 0xff8 */
} Mover;

enum { ACTION_IDLE = 1, ACTION_SLIDE = 20, ACTION_CLIMB = 26, ACTION_RIDE = 32, ACTION_RIDE_JUMP, ACTION_RIDE_FALL, ACTION_RIDE_LAND, ACTION_RIDE_HIT = 37 };

#define BODY(self) ((Body *)PS2_PTR((self)->body))
#define HANDS(self) ((const Hands *)PS2_PTR(BODY(self)->hands))
#define STATE(address) ((const State *)PS2_PTR(address))
#define STATE_METHODS(address) ((const StateMethods *)PS2_PTR(STATE(address)->methods))
#define QUERY_METHODS(address) ((const QueryMethods *)PS2_PTR(((const Query *)PS2_PTR(address))->methods))
#define VEHICLE_METHODS(address) ((const StateMethods *)PS2_PTR(((const Vehicle *)PS2_PTR(address))->methods))

extern u32 av1_g_0042c8d0[2];         /* flags of something that can be carried, and the bits to compare */
extern const char av1_g_00426178[];
extern const char av1_g_00426310[];
extern s32 av1_fn_001b4df8(void *state, const void *message);
extern void av1_fn_001f0920(void *mover, s32 a1);
extern void av1_fn_001be1d8(s32 body, const char *name, s32 a2, s32 a3);
extern void av1_fn_001e4cb8(s32 state);

static __inline__ void get(s32 query, void *value) {
    const Method *m = &QUERY_METHODS(query)->get;
    PS2_CALLFN(void, (s32, void *), m->run)(query + m->delta, value);
}
static __inline__ void set(s32 query, const void *value) {
    const Method *m = &QUERY_METHODS(query)->set;
    PS2_CALLFN(void, (s32, const void *), m->run)(query + m->delta, value);
}
static __inline__ void leave(s32 state) {
    const Method *m = &STATE_METHODS(state)->leave;
    PS2_CALLFN(void, (s32), m->run)(state + m->delta);
}
static __inline__ void enter(s32 state) {
    const Method *m = &STATE_METHODS(state)->enter;
    PS2_CALLFN(void, (s32), m->run)(state + m->delta);
}
static __inline__ s32 camera_of(s32 vehicle) {
    const Method *m = &VEHICLE_METHODS(vehicle)->enter;
    return PS2_CALLFN(s32, (s32), m->run)(vehicle + m->delta);
}
static __inline__ s32 does_next(const Hands *hands, s32 action) { return hands->next_action == action; }
static __inline__ s32 is_busy(const Body *body) { return body->mode >= 3; }
static __inline__ s32 can_be_carried(s32 item) { return (*(const u32 *)PS2_PTR(item) & av1_g_0042c8d0[1]) == av1_g_0042c8d0[0]; }
static __inline__ void go_to(Mover *self, const void *state) { self->next_state = PS2_ADDR(state); }
static __inline__ s32 goes_to(const Mover *self, const void *state) { return self->next_state == PS2_ADDR(state); }

/* Chooses the state the player moves in from messages, what is held and what the hands do, and changes to it. */
s32 func_001E6F08(Mover *self) {
    Message message;
    u8 is_ready;
    s32 vehicle;
    get(BODY(self)->message_query, &message);
    if (message.is_set) {
        if (av1_fn_001b4df8(self->pick_up, &message)) {
            is_ready = 0;
            set(BODY(self)->pick_up_query, &is_ready);
            self->is_pushed = 0;
            av1_fn_001f0920(self, 0);
            self->combo = 0;
            av1_fn_001be1d8(self->body, av1_g_00426178, 0, 0);
            av1_fn_001be1d8(self->body, av1_g_00426310, 0, 0);
            go_to(self, self->pick_up);
        }
        message.is_set = 0;
        set(BODY(self)->message_query, &message);
    }
    if (self->held && can_be_carried(self->held)) go_to(self, self->carry);
    if (self->next_state == PS2_ADDR(self->idle) || self->next_state == PS2_ADDR(self->slide) || self->next_state == PS2_ADDR(self->climb) ||
        self->next_state == PS2_ADDR(self->ride)) {
        if (does_next(HANDS(self), ACTION_SLIDE)) go_to(self, self->slide);
        else if (does_next(HANDS(self), ACTION_CLIMB)) go_to(self, self->climb);
        else go_to(self, self->idle);
    }
    if (does_next(HANDS(self), ACTION_RIDE) || does_next(HANDS(self), ACTION_RIDE_JUMP) || does_next(HANDS(self), ACTION_RIDE_FALL) ||
        does_next(HANDS(self), ACTION_RIDE_LAND) || does_next(HANDS(self), ACTION_RIDE_HIT))
        go_to(self, self->ride);
    if (self->next_state != self->state) {
        if (!is_busy(BODY(self)) || goes_to(self, self->swim)) {
            if (goes_to(self, self->carry) && self->state == PS2_ADDR(self->idle) && HANDS(self)->action == ACTION_IDLE)
                av1_fn_001e4cb8(self->state);
            leave(self->state);
            enter(self->next_state);
            self->state = self->next_state;
        }
    }
    if (self->state == PS2_ADDR(self->hang)) {
        BODY(self)->camera = BODY(self)->hang_camera;
    } else {
        get(BODY(self)->vehicle_query, &vehicle);
        if (vehicle) BODY(self)->camera = camera_of(vehicle);
        else BODY(self)->camera = 0;
    }
    return self->state;
}
