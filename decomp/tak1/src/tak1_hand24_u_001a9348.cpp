#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct {
    u8 pad000[0x90];
    s32 action;            /* 0x090 */
    u8 pad094[0x2ec];
    s32 climb;             /* 0x380: Climb * */
} State;

typedef struct {
    u8 pad000[0x268];
    s32 phase;             /* 0x268 */
} Climb;

typedef struct {
    u8 pad000[0x320];
    s32 kind;              /* 0x320 */
} Mount;

typedef struct {
    s16 offset;
    s16 index;
    s32 function;
} Method;

typedef struct {
    s32 pad00;
    s32 methods;           /* 0x04: Method * */
} Ground;

typedef struct {
    u8 pad000[0x289];
    u8 turning;            /* 0x289 */
} Platform;

typedef struct {
    u8 pad000[0x40];
    ps2_u128 position;     /* 0x040 */
    u8 pad050[0x30];
    ps2_u128 velocity;     /* 0x080 */
    u8 pad090[0x29c];
    s32 state;             /* 0x32c */
    u8 pad330[0x54];
    f32 heading;           /* 0x384: radians */
    u8 pad388[0x84];
    s32 ground;            /* 0x40c: Ground * */
    u8 pad410[0x1c];
    s32 states[1];         /* 0x42c: State * */
    u8 pad430[0x3a18];
    s32 mount;             /* 0x3e48: Mount * */
} Player;

typedef struct {
    u8 pad000[0x10];
    s32 player;            /* 0x010: Player * */
    u32 flags;             /* 0x014 */
    u8 pad018[0x18];
    ps2_u128 angles;       /* 0x030: degrees */
    ps2_u128 position;     /* 0x040 */
    u8 pad050[0x10];
    ps2_u128 rest;         /* 0x060: where the player came to a stop */
    u8 pad070[0x88];
    s32 mode;              /* 0x0f8 */
    u8 pad0fc[0x28];
    f32 turn;              /* 0x124 */
    u8 pad128[0x2c];
    f32 last_heading;      /* 0x154 */
    u8 pad158;
    u8 can_rest;           /* 0x159 */
    u8 hanging;            /* 0x15a */
    u8 riding;             /* 0x15b */
    u8 pad15c[0x13c];
    s32 blocked;           /* 0x298 */
} Camera;

extern "C" {
extern f32 av1_g_0042b840; /* pi */
extern f32 av1_g_0042b844; /* two pi */
extern f32 av1_g_0042b860; /* degrees to radians */
extern f32 av1_g_0042b864; /* radians to degrees */
extern s32 av1_gp_00425690; /* frames left of the slow turn on a turning platform */
extern s32 av1_fn_001a91e8(const ps2_u128 *position, f32 *degrees, f32 x, f32 z);
extern void av1_fn_001ae280(void *camera);
extern void av1_fn_001ae588(void *vector);
extern void av1_fn_001b00e0(void *camera, f32 distance);
}

enum { CLIMBING = 3, STATE_4 = 4, STATE_5 = 5, STATE_8 = 8, STATE_1 = 1 };
#define FLAG_TURNED 0x200U
#define FLAG_AWAY 0x8000U
#define FLAG_FIXED 0x800000U
#define FLAG_FREE 0x1000000U
#define FLAG_STILL 0x4000000U
#define FLAGS_SLOWED 0x180040U /* any of these keeps the turn down to 45 degrees a second */
#define MODE_RESTING 4
#define MODE_MOVING 8
#define NO_HEADING -10000.0f

static inline f32 vec_x(ps2_u128 v) { f32 f; PS2_MMI_W0_F(f, v); return f; }
static inline f32 vec_y(ps2_u128 v) { f32 f; PS2_MMI_PROT3W_W1_NV(f, v); return f; }
static inline f32 vec_z(ps2_u128 v) { f32 f; PS2_MMI_PEXTUW_Z_W2_NV(f, v); return f; }
static inline f32 absolute(f32 a) { f32 r; PS2_FPU_ABS_S(r, a); return r; }

/* Length of a vector, as the bits of a float. */
static inline s32 vec_length(ps2_u128 v) {
    ps2_u128 one, sum, squares;
    PS2_VU0J_ACC(acc);
    s32 bits;
    f32 length;
    PS2_VU0J_ONE(one);
    PS2_VU0J_V3(mul, xyzw, squares, v, v);
    PS2_VU0J_ADDAY_H(acc, squares);
    PS2_VU0J_MADDZ_H(sum, one, acc, squares);
    PS2_MMI_W0_F(length, sum);
    PS2_FPU_SQRT_S(length, length);
    PS2_FPU_MFC1(bits, length);
    return bits;
}
static inline f32 as_float(s32 bits) { f32 f; PS2_FPU_MTC1(f, bits); return f; }

static inline ps2_u128 vec_sub(ps2_u128 a, ps2_u128 b) { ps2_u128 r; PS2_VU0J_V3(sub, xyzw, r, a, b); return r; }

/* The square of a vector's length along the ground. */
static inline f32 flat_length_squared(ps2_u128 v) {
    ps2_u128 squares;
    f32 r;
    PS2_VU0J_V3(mul, xyzw, squares, v, v);
    PS2_VU0J_VBC(add, z, x, squares, squares, squares);
    PS2_VU0J_QMFC2(r, squares);
    return r;
}

/* Angle wrapped to [-pi, pi]; anything absurdly large counts as 0. */
static inline f32 wrap_angle(f32 angle) {
    if (angle > 1000.0f || angle < -1000.0f) angle = 0.0f;
    while (angle < -av1_g_0042b840) angle += av1_g_0042b844;
    while (angle > av1_g_0042b840) angle -= av1_g_0042b844;
    return angle;
}
static inline f32 wrap_degrees(f32 degrees) { return wrap_angle(degrees * av1_g_0042b860) * av1_g_0042b864; }

static inline Player *player_of(const Camera *self) { return (Player *)PS2_PTR(self->player); }
static inline State *state_at(const Player *player, s32 state) { return (State *)PS2_PTR(player->states[state]); }
static inline State *current_state(const Player *player) { return state_at(player, player->state); }
static inline bool is_flying(const Player *player) { return ((Mount *)PS2_PTR(player->mount))->kind == 0x18; }
static inline f32 heading_of(const Player *player) { return player->heading * av1_g_0042b864; }

/* Whether the player stands still, so that the camera may come to rest. */
static inline bool is_at_rest(const Camera *self, s32 state, ps2_u128 velocity) {
    return (vec_x(velocity) == 0.0f && vec_z(velocity) == 0.0f && absolute(vec_y(velocity)) < 0.3f && self->can_rest) ||
           (state == STATE_5 && current_state(player_of(self))->action == 6);
}

/* Whether the player moved away from where the camera came to rest. */
static inline bool has_left(const Camera *self, s32 state, ps2_u128 position) {
    ps2_u128 way = vec_sub(position, self->rest);
    return flat_length_squared(way) > 0.1f * 0.1f || absolute(vec_y(way)) > 2.25f || state == STATE_8 || state == CLIMBING ||
           state == STATE_5 || state == STATE_1 || state == STATE_4 || is_flying(player_of(self));
}

/* Finds the heading of a follow camera for this frame: it turns from `heading` towards the target, faster the further it is off. */
extern "C" void func_001A9348(Camera *self, const ps2_u128 *target, f32 heading, f32 seconds, f32 *result) {
    ps2_u128 velocity;
    s32 platform;
    f32 wanted, difference, off, speed, part, rate;
    s32 state;
    const State *doing;

    self->hanging = 0;
    self->riding = 0;
    self->flags &= ~FLAG_AWAY;
    if (self->flags & FLAG_FIXED) {
        *result = heading;
        return;
    }
    state = player_of(self)->state;
    doing = state_at(player_of(self), state);
    if (state == CLIMBING) {
        const Climb *climb = (const Climb *)PS2_PTR(doing->climb);
        if (climb != 0) {
            if (climb->phase == 12) self->hanging = 1;
            else if (climb->phase == 5) self->riding = 1;
        }
    }
    velocity = player_of(self)->velocity;
    av1_fn_001ae588(&velocity);
    speed = as_float(vec_length(velocity));

    if (!(self->flags & FLAG_FREE)) {
        if ((self->mode & MODE_MOVING) && state != CLIMBING && state != STATE_5 && state != STATE_4 && state != STATE_8 && state != STATE_1 &&
            !is_flying(player_of(self))) {
            if (is_at_rest(self, state, velocity)) {
                self->rest = player_of(self)->position;
                self->mode = (self->mode & ~MODE_MOVING) | MODE_RESTING;
                *result = vec_y(self->angles);
                return;
            }
        } else if (self->mode & MODE_RESTING) {
            ps2_u128 position = player_of(self)->position;
            if (self->turn != 0.0f) {
                av1_fn_001ae280(self);
                self->turn = 0.0f;
            }
            if (has_left(self, state, position)) {
                self->mode = (self->mode | MODE_MOVING) & ~MODE_RESTING;
                *result = vec_y(self->angles);
                return;
            }
            *result = vec_y(self->angles);
            return;
        }
    }

    if (state == CLIMBING) {
        if (!self->hanging) heading = heading_of(player_of(self));
        if (self->riding) {
            const Ground *ground;
            const Method *method;
            f32 turned;

            if (self->last_heading == NO_HEADING) self->last_heading = heading;
            turned = heading - self->last_heading;
            if (av1_gp_00425690 != 0) av1_gp_00425690--;
            ground = (const Ground *)PS2_PTR(player_of(self)->ground);
            method = (const Method *)PS2_PTR(ground->methods) + 2;
            PS2_CALLFN(void, (s32, s32 *), method->function)(PS2_ADDR(ground) + method->offset, &platform);
            if (((const Platform *)PS2_PTR(platform))->turning || av1_gp_00425690 != 0) {
                turned *= 0.05f;
                if (((const Platform *)PS2_PTR(platform))->turning) av1_gp_00425690 = 12;
            }
            heading = self->last_heading + turned;
            self->last_heading = heading;
        }
    } else if (state == STATE_4) {
        heading += 15.0f;
    }

    av1_fn_001a91e8(&self->position, &wanted, vec_x(*target), vec_z(*target));
    difference = wanted - heading;
    difference = wrap_degrees(difference);
    off = absolute(difference);
    if (off >= 110.0f && !(self->flags & FLAG_TURNED)) {
        av1_fn_001b00e0(self, 14.5f);
        if (!self->blocked) self->flags |= FLAG_AWAY;
    } else if (off < 2.0f) {
        if (self->flags & FLAG_STILL) self->flags &= ~(FLAG_STILL | FLAG_FREE);
    }

    if ((state != CLIMBING || self->hanging) && state != STATE_5 && state != STATE_4 && !is_flying(player_of(self))) {
        if (speed > 10.0f || off < 95.0f || (self->flags & FLAG_TURNED) || (self->flags & FLAG_FREE)) {
            if (!(self->flags & FLAG_FREE) && off < 95.0f) {
                part = off / 95.0f;
                rate = 2.0f * part;
                if (rate > 2.0f) rate = 2.0f;
            } else {
                rate = 2.0f;
                if (self->flags & FLAG_FREE) rate = 140.0f;
            }
        } else {
            rate = 2.0f;
            if (self->flags & FLAG_AWAY) rate = 0.0f;
        }
    } else {
        if (self->flags & FLAG_TURNED) {
            rate = 0.0f;
        } else {
            if ((off < 45.0f || (self->flags & FLAG_FREE)) && state != STATE_5 && state != STATE_4 && !self->riding) {
                if (state != STATE_5) {
                    part = off / 45.0f;
                    if (part < 0.2f) part = 0.2f;
                } else {
                    part = 2.0f;
                }
                rate = 2.0f * part * part;
                if (rate > 160.0f) rate = 160.0f;
            } else {
                rate = 160.0f;
                if (self->flags & FLAGS_SLOWED) rate = 45.0f;
            }
        }
    }

    if (rate != 0.0f) {
        f32 step = rate * seconds;
        if (step < off) *result = difference > 0.0f ? wanted - step : wanted + step;
        else *result = heading;
    } else {
        self->turn = 0.0f;
        *result = vec_y(self->angles);
    }
    if (self->riding && av1_gp_00425690 == 0) *result = heading_of(player_of(self));
}
