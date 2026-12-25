#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { s16 delta; s16 pad02; s32 run; } Method;
typedef struct { Method pad00, set, get; } QueryMethods;            /* 0x08, 0x10 */
typedef struct { Method pad00[3]; Method start; } StateMethods;     /* 0x18 */
typedef struct { s32 pad00; s32 methods; } Query;
typedef struct { s32 pad00; s32 methods; } State;
typedef struct { f32 m[9]; } Mat3;
typedef struct { ps2_u128 data; s32 is_set; } Message;
typedef struct { u8 yes; u8 pad01[3]; s32 pad04; } Answer; /* 8 bytes on the stack; only the first is read */
typedef struct {
    s32 pad00;
    s32 body;              /* 0x04: what is stood on */
    s32 pad08[2];
    ps2_u128 point;        /* 0x10 */
    ps2_u128 normal;       /* 0x20 */
    u8 pad30[2];
    u8 surface;            /* 0x32 */
} Ground;
typedef struct {
    u8 pad000[0x40];
    ps2_u128 position;     /* 0x040 */
    Mat3 rotation;         /* 0x050 */
    u8 pad074[0xc];
    ps2_u128 velocity;     /* 0x080 */
    ps2_u128 spin;         /* 0x090 */
    u8 pad0a0[0x2e4];
    f32 heading;           /* 0x384 */
    u8 pad388[0x68];
    s32 pushed_query;      /* 0x3f0 */
    s32 ground_query;      /* 0x3f4 */
    s32 height_query;      /* 0x3f8 */
    u8 pad3fc[0x18];
    s32 pick_up_query;     /* 0x414 */
    s32 message_query;     /* 0x418 */
    s32 vehicle_query;     /* 0x41c */
} Body;
typedef struct {
    s32 body;              /* 0x0000 */
    u8 pad0004[0x314];
    s32 next_state;        /* 0x0318 */
    s32 pad031c;
    State idle;            /* 0x0320 */
    u8 pad0328[0xcc4];
    u8 is_pushed;          /* 0x0fec */
    u8 pad0fed[3];
    s32 held;              /* 0x0ff0 */
    s32 pad0ff4;
    s32 combo;             /* 0x0ff8 */
    u8 pad0ffc[0x24];
    ps2_u128 place;        /* 0x1020 */
    u8 pad1030[0x80];
    ps2_u128 push;         /* 0x10b0 */
    u8 pad10c0[6];
    u8 is_falling;         /* 0x10c6 */
    s32 fall_time;         /* 0x10c8 */
    u8 pad10cc[0xc];
    f32 rise;              /* 0x10d8 */
} Mover;

#define BODY(self) ((Body *)PS2_PTR((self)->body))
#define QUERY_METHODS(address) ((const QueryMethods *)PS2_PTR(((const Query *)PS2_PTR(address))->methods))

enum { NO_SURFACE = 0xff };

extern f32 av1_g_0042b840;            /* pi */
extern f32 av1_g_0042b844;            /* 2 pi */
extern const char av1_g_00426178[];
extern const char av1_g_00426ad0[];
extern const char av1_g_003fce08[];
extern const char av1_g_00426ae0[];
extern const char av1_g_00426310[];
extern void av1_fn_001f0920(void *mover, s32 held);
extern void av1_fn_001f09f0(void *mover, const void *ground);
extern void av1_fn_001f0a78(void *mover, s32 held, ps2_u128 point, void *velocity);
extern void av1_fn_001be1d8(s32 body, const char *name, s32 a2, s32 a3);
extern void av1_fn_001be208(s32 body, const char *name, f32 value, s32 a2);

static __inline__ void get(s32 query, void *value) {
    const Method *m = &QUERY_METHODS(query)->get;
    PS2_CALLFN(void, (s32, void *), m->run)(query + m->delta, value);
}
static __inline__ void set(s32 query, const void *value) {
    const Method *m = &QUERY_METHODS(query)->set;
    PS2_CALLFN(void, (s32, const void *), m->run)(query + m->delta, value);
}
static __inline__ void start(State *state, ps2_u128 position, f32 heading) {
    const Method *m = &((const StateMethods *)PS2_PTR(state->methods))->start;
    PS2_CALLFN(void, (s32, ps2_u128, f32), m->run)(PS2_ADDR(state) + m->delta, position, heading);
}

/* The angle within -pi to pi; one far out of range becomes 0. */
static __inline__ f32 wrap_angle(f32 angle) {
    if (angle > 1000.0f || angle < -1000.0f) angle = 0.0f;
    while (angle < -av1_g_0042b840) angle += av1_g_0042b844;
    while (angle > av1_g_0042b840) angle -= av1_g_0042b844;
    return angle;
}

typedef struct { f32 sine, cosine; } SineCosine;

/* VU0 micro program at 0xd0: sine in vf2.x and cosine in vf3.x of the angle in vf1.x. */
static __inline__ void sine_cosine(SineCosine *r, f32 angle) { PS2_VU0J_MICRO2(r->sine, r->cosine, 0xd0, angle); }
static __inline__ void rotation_y(Mat3 *r, const SineCosine *turn) {
    f32 s = turn->sine;
    f32 c = turn->cosine;
    r->m[0] = c; r->m[1] = 0.0f; r->m[2] = -s;
    r->m[3] = 0.0f; r->m[4] = 1.0f; r->m[5] = 0.0f;
    r->m[6] = s; r->m[7] = 0.0f; r->m[8] = c;
}
static __inline__ ps2_u128 zero(void) { ps2_u128 v; PS2_MMI_ZERO_NV(v); return v; }
static __inline__ ps2_u128 vec3(f32 x, f32 y, f32 z) {
    ps2_u128 v;
    PS2_MMI_PEXTLW_NV(v, z, x);
    PS2_MMI_PEXTLW_NV(v, y, v);
    return v;
}
static __inline__ f32 get_y(ps2_u128 v) { f32 y; PS2_MMI_PROT3W_W1_NV(y, v); return y; }
static __inline__ void set_y(ps2_u128 *v, f32 y) { ps2_u128 q = *v; PS2_VU0J_SETI_K(y, q, y); *v = q; }
static __inline__ void copy_y(ps2_u128 *v, ps2_u128 from) { ps2_u128 q = *v; PS2_VU0J_VBCK_VF0(add, y, y, q, from); *v = q; }
/* v * m */
static __inline__ ps2_u128 rotate(ps2_u128 v, const Mat3 *m) {
    f32 x, y, z;
    PS2_MMI_W0_F(x, v);
    PS2_MMI_PROT3W_W1_NV(y, v);
    PS2_MMI_PEXTUW_Z_W2_NV(z, v);
    return vec3(x * m->m[0] + y * m->m[3] + z * m->m[6], x * m->m[1] + y * m->m[4] + z * m->m[7],
                x * m->m[2] + y * m->m[5] + z * m->m[8]);
}

/* Tells the character that the player can pick things up, or not. */
static __inline__ void allow_pick_up(const Mover *self, Answer *answer, u8 yes) {
    answer->yes = yes;
    set(BODY(self)->pick_up_query, answer);
}
/* Sets a script flag to 0 or 1. */
static __inline__ void send_flag(s32 body, const char *name, u8 on) {
    s32 value = 0;
    if (on) value = 1;
    av1_fn_001be1d8(body, name, value, 0);
}
/* Puts the player at a place facing a heading, on the ground there, and starts the idle state. */
void func_001E62C0(Mover *self, ps2_u128 position, f32 heading) {
    SineCosine turn;
    Ground ground;
    Answer is_ready;
    Message message;
    f32 height;
    s32 vehicle;
    BODY(self)->heading = wrap_angle(heading);
    sine_cosine(&turn, BODY(self)->heading);
    rotation_y(&BODY(self)->rotation, &turn);
    BODY(self)->position = position;
    BODY(self)->velocity = zero();
    BODY(self)->spin = zero();
    self->push = zero();
    ground.body = 0;
    get(BODY(self)->ground_query, &ground);
    if (ground.surface != NO_SURFACE) {
        copy_y(&BODY(self)->position, ground.point);
        height = get_y(ground.point);
        set(BODY(self)->height_query, &height);
        set_y(&ground.point, height);
    }
    self->place = BODY(self)->position;
    self->fall_time = 0;
    self->is_falling = 0;
    if (ground.surface != NO_SURFACE && get_y(ground.normal) >= 1e-6f) {
        av1_fn_001f0920(self, ground.body);
        av1_fn_001f09f0(self, &ground);
        if (self->held) {
            const Body *held = (const Body *)PS2_PTR(self->held);
            BODY(self)->spin = vec3(0.0f, get_y(rotate(held->spin, &held->rotation)), 0.0f);
            av1_fn_001f0a78(self, self->held, self->place, &BODY(self)->velocity);
        }
        self->is_pushed = 1;
    } else {
        av1_fn_001f0920(self, 0);
        self->combo = 0;
        self->is_pushed = 0;
    }
    self->rise = get_y(BODY(self)->velocity);
    set(BODY(self)->pushed_query, &self->is_pushed);
    allow_pick_up(self, &is_ready, 1);
    vehicle = 0;
    set(BODY(self)->vehicle_query, &vehicle);
    message.is_set = 0;
    set(BODY(self)->message_query, &message);
    send_flag(self->body, av1_g_00426178, self->is_pushed);
    av1_fn_001be208(self->body, av1_g_00426ad0, 0.0f, 0);
    av1_fn_001be208(self->body, av1_g_003fce08, 0.0f, 0);
    av1_fn_001be208(self->body, av1_g_00426ae0, 0.0f, 0);
    av1_fn_001be1d8(self->body, av1_g_00426310, 1, 0);
    self->next_state = PS2_ADDR(&self->idle);
    start(&self->idle, position, heading);
}
