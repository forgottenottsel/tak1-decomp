#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

#define PATH_CAMERA 12
#define SAND_LEVEL 13
#define SNOW_LEVEL 17
#define NOTHING_BELOW 5000.0f
#define WAIT_FOR_BUTTON 0xffffffffU

struct Matrix { f32 m[4][4]; };
struct Method { s16 delta; s16 pad; s32 fn; };
struct FrameEvent { s32 events, anim, heal; f32 speed; s32 items; };

struct CameraTable { u8 pad00[0x28]; Method kind; };
struct Camera { u8 pad00[0xc]; s32 table; };
struct Scene { u8 pad00[0x84]; s32 camera; };
struct Level { s32 pad00; s32 number; };
struct Session { u8 pad0000[0x21c]; s32 level; u8 pad0220[0x36b8]; s32 message; };
struct Progress { u8 pad000[0x104]; s32 flags; };
struct Pad { s32 pad00; s32 slot; };

struct CurveTable { u8 pad00[0x10]; Method position; Method direction; u8 pad20[0x18]; Method draw; };
struct Curve { u8 pad00[0x14]; s32 table; };

struct Inventory { u8 pad00[0x60]; s32 count; };
struct Mode { u8 pad00[0x74]; u8 active; };

struct Player {
    u8 pad0000[0x40];
    ps2_u128 position;  /* 0x0040 */
    u8 pad0050[0x30];
    ps2_u128 velocity;  /* 0x0080 */
    u8 pad0090[0x14];
    s32 body;           /* 0x00a4 */
    u8 pad00a8[5];
    u8 mortal;          /* 0x00ad */
    u8 pad00ae[2];
    s32 health;         /* 0x00b0 */
    u8 pad00b4[0xb4];
    f32 frozen;         /* 0x0168 */
    u8 pad016c[0x1c4];
    s32 pad;            /* 0x0330 */
    u8 pad0334[0x50];
    f32 heading;        /* 0x0384 */
    u8 pad0388[0x3ab4];
    s32 modes;          /* 0x3e3c */
    u8 pad3e40[8];
    s32 inventory;      /* 0x3e48 */
    u8 pad3e4c[0x484];
    s32 glow;           /* 0x42d0 */
    u8 pad42d4[0x3c];
    s32 trail;          /* 0x4310 */
    u8 pad4314[0x20];
    f32 fade;           /* 0x4334 */
};

/* The tricks: how the board turns under the player, and the path it follows. */
struct Spin {
    s32 mode;           /* 0x00 */
    s32 path;           /* 0x04 */
    f32 tilt[3];        /* 0x08, degrees */
    u8 pad14[0x40];
    s32 count;          /* 0x54 */
    void take_count(const Inventory *inventory) { count = inventory->count; }
    Curve *followed() const { return (Curve *)PS2_PTR(path); }
};

struct Board {
    s32 player;         /* 0x0000 */
    u8 pad0004[0xf40];
    u8 camera_started;  /* 0x0f44 */
    u8 stopped;         /* 0x0f45 */
    u8 hidden;          /* 0x0f46 */
    u8 pad0f47[9];
    u8 grounded;        /* 0x0f50 */
    u8 pad0f51[7];
    u8 was_grounded;    /* 0x0f58 */
    u8 had_trail;       /* 0x0f59 */
    u8 skidding;        /* 0x0f5a */
    u8 force_skid;      /* 0x0f5b */
    u8 pad0f5c[0x20];
    s32 turbo_sound;    /* 0x0f7c */
    u8 pad0f80[0x40];
    f32 stick_x;        /* 0x0fc0 */
    u8 pad0fc4[0x24];
    f32 air_time;       /* 0x0fe8 */
    u8 spinning;        /* 0x0fec */
    ps2_bool8 mirrored;        /* 0x0fed */
    u8 pad0fee[0xa];
    u8 turbo_on;        /* 0x0ff8 */
    u8 pad0ff9[3];
    f32 turbo;          /* 0x0ffc */
    u8 pad1000[0x20];
    u8 waiting;         /* 0x1020 */
    u8 pad1021[3];
    u32 message_time;   /* 0x1024 */
    u8 ready;           /* 0x1028 */
    u8 pad1029[0x17];
    f32 turn;           /* 0x1040 */
    f32 lean;           /* 0x1044 */
    u8 pad1048[8];
    Spin spin;          /* 0x1050 */
    u8 pad10a8[0x138];
    s32 combos;         /* 0x11e0 */
    u8 pad11e4[0xc];
    ps2_u128 angles;    /* 0x11f0 */
    u8 pad1200[0xb0];
    u8 track[0x4c];     /* 0x12b0 */
    f32 height;         /* 0x12fc */
    u8 pad1300[0x10];
    ps2_u128 normal;    /* 0x1310 */
};

extern "C" {
extern void av1_fn_00100750(void *spin, s32 axis, f32 degrees);
extern void av1_fn_00100798(void *spin, f32 dt, s32 a2);
extern void av1_fn_00100bc8(void *spin);
extern void av1_fn_00100bf0(void *spin, const void *combos);
extern void av1_fn_00102338(void *spin, f32 dt, void *event, s32 pad);
extern void av1_fn_00102500(void *spin, f32 dt, void *event, s32 pad, void *position, void *up, void *right, void *normal);
extern void av1_fn_00102790(void *spin, f32 dt, void *event, s32 pad, void *position, void *up, void *right, void *normal, s32 a8);
extern void av1_fn_0011e578(void);
extern void av1_fn_0011ecc8(void);
extern void av1_fn_0011edb8(void);
extern void av1_fn_0011f078(void);
extern void av1_fn_0011f118(void);
extern void av1_fn_00123920(void *flags, const void *name, s32 value);
extern void av1_fn_0012d460(s32 message, const void *text);
extern void av1_fn_0012da80(s32 message);
extern void av1_fn_001be1d8(s32 player, const void *name, s32 value, s32 a3);
extern s32 av1_fn_001c2978(s32 pad, s32 button);
extern s32 av1_fn_001c29c0(s32 pad, s32 button);
extern void *av1_fn_001c8948(void *curve);
extern void av1_fn_001cc600(void *self, void *event, f32 dt);
extern void av1_fn_001ccb70(void *self, const void *angles);
extern void av1_fn_001cd2b0(void *self, f32 dt);
extern void av1_fn_001cd920(const void *self, void *matrix);
extern void av1_fn_001d0020(void *self);
extern void av1_fn_001d0448(void *self, f32 dt);
extern void av1_fn_001d0520(void *self, f32 dt);
extern void av1_fn_001d0a00(void *self, s32 body, f32 dt);
extern void av1_fn_001d0f98(void *self, const void *normal, f32 speed, f32 step, s32 smooth);
extern void av1_fn_001d1308(void *self, s32 body, f32 dt);
extern s32 av1_fn_0021ff30(void);
extern void *av1_fn_00226b80(void *modes, s32 number);
extern void av1_fn_00271060(void *effect, f32 start, s32 id, f32 length);
extern void av1_fn_002712c0(void *effect);
extern void av1_fn_00272ce8(s32 trail, void *track, const void *velocity, s32 joined);
extern void av1_fn_002855b0(ps2_u128 from, ps2_u128 to, s32 colour);
extern void av1_fn_002855e8(ps2_u128 at, s32 colour, f32 size);
extern s32 av1_fn_00288208(const void *name, s32 source, f32 volume, f32 pitch, void *sound);
extern void av1_fn_00288480(void *sound);
extern void av1_fn_002a2f48(const void *name, void *position, void *direction, void *speed, f32 f12, s32 a4, s32 a5, f32 f13, f32 f14, f32 f15,
                            s32 a6, s32 a7, s32 a8);
extern void av1_fn_002a8b38(s32 glow);
extern void av1_fn_002a8ba0(s32 glow);
extern f32 av1_fn_002d27d0(const void *curve);
extern void av1_fn_002d6900(s32 device);

extern f32 av1_g_0042b840;    /* pi */
extern f32 av1_g_0042b844;    /* 2 pi */
extern f32 av1_g_0042b860;    /* degrees to radians */
extern f32 av1_g_0042b864;    /* radians to degrees */
extern s32 av1_g_0042820c;    /* the scene */
extern s32 av1_g_0043f9dc[];  /* the game is paused */
extern s32 av1_gp_00421628;   /* the progress */
extern s32 av1_gp_00421f38;   /* the session */
extern s32 av1_gp_00426068;   /* what to show for testing: 1 = the paths */
extern u8 av1_gp_00426078;
extern f32 av1_gp_0042616c;   /* test: the place on the path */
extern f32 av1_gp_00426170;   /* test: the speed along the path */
extern ps2_bool8 av1_gp_00426174;    /* test: a switch */
extern u8 av1_g_003e3fa8[];   /* the combos of the turbo */
extern u8 av1_g_003fc740[];   /* "SnowPathCameraStarted" */
extern u8 av1_g_003fc758[];   /* "SandPathCameraStarted" */
extern u8 av1_g_003fc888[];   /* "Press    +    to continue" */
extern u8 av1_g_00421158[];   /* "Turbo" */
extern u8 av1_g_00426178[];   /* "onGround" */
extern u8 av1_g_00426188[];   /* "turbo" */
extern u8 av1_g_00437778[];   /* the effect of the turbo on the screen */
extern ps2_u128 av1_g_0042c9d0;
extern ps2_u128 av1_g_0042c9e0;
extern ps2_u128 av1_g_0042c9f0;
extern ps2_u128 av1_g_0042ca00;
extern ps2_u128 av1_g_0042ca10;
extern ps2_u128 av1_g_0042ca20;
extern ps2_u128 av1_g_0042ca30;
extern ps2_u128 av1_g_0042ca40;
}

#define PLAYER(self) ((Player *)PS2_PTR((self)->player))
#define SESSION ((Session *)PS2_PTR(av1_gp_00421f38))
#define LEVEL ((Level *)PS2_PTR(SESSION->level))
#define PROGRESS ((Progress *)PS2_PTR(av1_gp_00421628))

/* The float with these bits. */
static inline f32 as_float(s32 bits) { f32 f; PS2_BITS_F32(f, bits); return f; }
static inline f32 absolute(f32 x) { f32 r; PS2_FPU_ABS_S(r, x); return r; }
static inline u32 exponent(f32 x) {
    union { f32 f; u32 u; } b;
    b.f = x;
    return (b.u >> 23) & 0xff;
}
/* True when num / den could overflow, or den is zero or denormal. */
static inline bool division_overflows(f32 num, f32 den) {
    u32 e = exponent(den);
    if (e != 0) return !(exponent(num) < e + 0x7f);
    return true;
}
static inline ps2_u128 vector(f32 x, f32 y, f32 z) {
    ps2_u128 v;
    PS2_MMI_PEXTLW_NV(v, z, x);
    PS2_MMI_PEXTLW_NV(v, y, v);
    return v;
}
/* A number in lane x of a vector. */
static inline ps2_u128 number(f32 f) { ps2_u128 v; PS2_VU0J_QMTC2(v, f); return v; }
static inline ps2_u128 add(ps2_u128 a, ps2_u128 b) { ps2_u128 r; PS2_VU0J_V3(add, xyzw, r, a, b); return r; }
static inline ps2_u128 subtract(ps2_u128 a, ps2_u128 b) { ps2_u128 r; PS2_VU0J_V3(sub, xyzw, r, a, b); return r; }
static inline ps2_u128 scaled(ps2_u128 v, f32 by) {
    ps2_u128 factor, r;
    PS2_FPU_MFC1_Q(factor, by);
    PS2_VU0J_VBC(mul, x, xyzw, r, v, factor);
    return r;
}
/* The length of a vector, as the bits of a float. */
static inline s32 length_of(ps2_u128 v) {
    ps2_u128 sum;
    ps2_u128 squares;
    f32 length;
    s32 bits;
    PS2_VU0J_ACC(acc);
    ps2_u128 one;
    PS2_VU0J_ONE(one);
    PS2_VU0J_V3(mul, xyzw, squares, v, v);
    PS2_VU0J_ADDAY_H(acc, squares);
    PS2_VU0J_MADDZ_H(sum, one, acc, squares);
    PS2_VU0J_QMFC2(length, sum);
    PS2_FPU_SQRT_S(length, length);
    PS2_FPU_MFC1(bits, length);
    return bits;
}
/* A length as a number again. */
static inline f32 value_of(s32 bits) { f32 f; ps2_u128 n = __extension__ PS2_U128_FROM_S32(bits); PS2_MMI_W0_F(f, n); return f; }
static inline void scale(ps2_u128 *v, f32 by) {
    ps2_u128 r;
    PS2_VU0J_VBC(mul, x, xyzw, r, *v, number(by));
    *v = r;
}
/* Makes a vector one long. */
static inline void normalize(ps2_u128 *v) {
    s32 length = length_of(*v);
    if (!division_overflows(1.0f, as_float(length))) scale(v, 1.0f / value_of(length));
}
/* Lane y of a vector, to be read and changed. */
struct LaneY {
    ps2_u128 *vector;
    void set(ps2_u128 x) {
        ps2_u128 v = *vector;
        PS2_VU0J_VBCK_VF0(add, x, y, v, x);
        *vector = v;
    }
    void operator+=(ps2_u128 by) { ps2_u128 sum; PS2_VU0J_VBC(add, y, x, sum, by, *vector); set(sum); }
    void operator-=(f32 by) {
        ps2_u128 rest;
        PS2_VU0J_VBC(sub, x, y, rest, *vector, number(by));
        PS2_VU0J_VBC_VF0(add, y, x, rest, rest);
        set(rest);
    }
    ps2_u128 operator*(f32 by) const { ps2_u128 r; PS2_VU0J_VBC(mul, y, x, r, number(by), *vector); return r; }
};
static inline LaneY y_of(ps2_u128 &vector) { LaneY y; y.vector = &vector; return y; }

static inline bool no_health(const Player *player) { return player->health <= 0; }
static inline bool is_dead(const Player *player) { return player->mortal && no_health(player); }

/* What kind of camera a scene uses; 0 without one. */
static inline s32 camera_kind(const Scene *scene) {
    Camera *camera = (Camera *)PS2_PTR(scene->camera);
    if (camera == 0) return 0;
    const Method *method = &((CameraTable *)PS2_PTR(camera->table))->kind;
    return PS2_CALLFN(s32, (s32), method->fn)(PS2_ADDR(camera) + method->delta);
}

/* Whether two values have the same sign, or one of them is zero. */
static inline bool same_side(f32 a, f32 b) {
    if (a == 0.0f || b == 0.0f) return true;
    if (a < 0.0f && b < 0.0f) return true;
    if (a > 0.0f && b > 0.0f) return true;
    return false;
}
/* The same angle between minus and plus half a turn. */
static inline f32 wrapped(f32 angle) {
    if (angle > 1000.0f || angle < -1000.0f) angle = 0.0f;
    while (angle < -av1_g_0042b840) angle += av1_g_0042b844;
    while (angle > av1_g_0042b840) angle -= av1_g_0042b844;
    return angle;
}
static inline f32 radians(f32 degrees) { return degrees * av1_g_0042b860; }

/* Test drawing: a cross at a point, with the given arms. */
static inline void draw_cross(const ps2_u128 *at, f32 size, ps2_u128 x, ps2_u128 y, ps2_u128 z, s32 colour) {
    av1_fn_002855b0(subtract(*at, scaled(x, size)), add(*at, scaled(x, size)), colour);
    av1_fn_002855b0(subtract(*at, scaled(y, size)), add(*at, scaled(y, size)), colour);
    av1_fn_002855b0(subtract(*at, scaled(z, size)), add(*at, scaled(z, size)), colour);
}

#define CURVE_TABLE(curve) ((CurveTable *)PS2_PTR((curve)->table))
static inline void curve_draw(Curve *curve) {
    PS2_CALLFN(void, (s32), CURVE_TABLE(curve)->draw.fn)(PS2_ADDR(curve) + CURVE_TABLE(curve)->draw.delta);
}
static inline ps2_u128 curve_position(Curve *curve, f32 at) {
    return PS2_CALLFN(ps2_u128, (s32, f32), CURVE_TABLE(curve)->position.fn)(PS2_ADDR(curve) + CURVE_TABLE(curve)->position.delta, at);
}
static inline ps2_u128 curve_direction(Curve *curve, f32 at) {
    return PS2_CALLFN(ps2_u128, (s32, f32), CURVE_TABLE(curve)->direction.fn)(PS2_ADDR(curve) + CURVE_TABLE(curve)->direction.delta, at);
}
/* Test drawing: the direction of a curve at the chosen place. */
static inline void draw_direction(Curve *curve, const f32 &size) {
    ps2_u128 at = curve_position(curve, av1_gp_0042616c);
    av1_fn_002855b0(at, add(at, curve_direction(curve, av1_gp_0042616c)), 0);
    av1_fn_002855e8(at, 0, size);
}

/* Moves the snow or sand board and its rider on by one frame. */
extern "C" void func_001CB578(Board *self, f32 dt) {
    if (camera_kind((Scene *)PS2_PTR(av1_g_0042820c)) == PATH_CAMERA && !self->camera_started) {
        self->camera_started = 1;
        if (LEVEL->number == SNOW_LEVEL) av1_fn_00123920(&PROGRESS->flags, av1_g_003fc740, 1);
        if (LEVEL->number == SAND_LEVEL) av1_fn_00123920(&PROGRESS->flags, av1_g_003fc758, 1);
    }
    if (self->message_time != 0 && av1_g_0043f9dc[0] != 0 && self->camera_started) {
        bool pressed = false;
        if (av1_fn_001c29c0(PLAYER(self)->pad, 2) || av1_fn_001c29c0(PLAYER(self)->pad, 3)) {
            pressed = true;
            av1_fn_002d6900(*(s32 *)PS2_PTR(((Pad *)PS2_PTR(PLAYER(self)->pad))->slot));
            self->waiting = 0;
        }
        if (self->message_time == WAIT_FOR_BUTTON) {
            if (camera_kind((Scene *)PS2_PTR(av1_g_0042820c)) == PATH_CAMERA) return;
            av1_fn_0011edb8();
            av1_fn_0011ecc8();
            self->message_time = av1_fn_0021ff30() + 30000;
            av1_fn_0012d460(SESSION->message, av1_g_003fc888);
            return;
        }
        av1_fn_0011f078();
        if (!pressed) return;
        av1_fn_0011f118();
        av1_fn_0012da80(SESSION->message);
        av1_fn_0011e578();
        self->message_time = 0;
        return;
    }
    if (PLAYER(self)->fade > 0.0f) return;
    if (av1_gp_00426078) return;
    if (!self->ready) {
        self->ready = 1;
        self->message_time = WAIT_FOR_BUTTON;
    }
    {
        Player *player = PLAYER(self);
        if (player->frozen != 0.0f || is_dead(player)) {
            y_of(PLAYER(self)->position) += y_of(PLAYER(self)->velocity) * dt;
            y_of(PLAYER(self)->velocity) -= dt * 9.8f;
            return;
        }
    }
    self->spin.take_count((const Inventory *)PS2_PTR(PLAYER(self)->inventory));
    s32 body = PLAYER(self)->body;
    if (self->hidden) return;
    av1_fn_001d0020(self);
    if (av1_gp_00426068 == 0 && !self->stopped) {
        if (same_side(self->stick_x, self->lean) && absolute(self->stick_x) > 0.25f) {
            f32 most = av1_g_0042b860 * 180.0f;
            f32 least = av1_g_0042b860 * 60.0f;
            f32 step = dt * 0.5f;
            self->turn += (most - least) * step * absolute(self->stick_x);
            if (self->turn > most) self->turn = most;
        }
        if (self->grounded && self->spin.mode != 2) {
            if (self->was_grounded) {
                av1_fn_001d0f98(self, &self->normal, PLAYER(self)->heading, dt, 1);
            } else {
                av1_fn_001d0f98(self, &self->normal, PLAYER(self)->heading, dt, 1);
            }
        }
        av1_fn_001d0448(self, dt);
    }
    {
        Mode *mode = (Mode *)av1_fn_00226b80(PS2_PTR(PLAYER(self)->modes + 0x74), 11);
        if (self->spin.mode != 0) mode->active = 1;
        else mode->active = 0;
    }
    av1_fn_001d0020(self);
    if (av1_gp_00426068 == 1) {
        ps2_u128 x = vector(1.0f, 0.0f, 0.0f);
        ps2_u128 y = vector(0.0f, 1.0f, 0.0f);
        ps2_u128 z = vector(0.0f, 0.0f, 1.0f);
        av1_fn_002855b0(av1_g_0042c9d0, av1_g_0042c9e0, 1);
        draw_cross(&av1_g_0042c9d0, 0.25f, x, y, z, 2);
        av1_fn_002855b0(av1_g_0042c9f0, av1_g_0042ca00, 0);
        draw_cross(&av1_g_0042c9f0, 0.25f, x, y, z, 2);
        av1_fn_002855b0(av1_g_0042ca10, av1_g_0042ca20, 2);
        draw_cross(&av1_g_0042ca10, 0.25f, x, y, z, 2);
        av1_fn_002855b0(av1_g_0042ca30, av1_g_0042ca40, 2);
        draw_cross(&av1_g_0042ca30, 0.25f, x, y, z, 2);
        Curve *path = self->spin.followed();
        if (path == 0) return;
        Curve *curve = path;
        curve_draw(curve);
        curve_draw((Curve *)av1_fn_001c8948(curve));
        av1_gp_0042616c += av1_gp_00426170 * dt;
        if (av1_gp_0042616c > av1_fn_002d27d0(curve)) av1_gp_0042616c = 0.0f;
        if (av1_gp_0042616c > av1_fn_002d27d0(av1_fn_001c8948(curve))) av1_gp_0042616c = 0.0f;
        draw_direction(path, 0.1f);
        curve = (Curve *)av1_fn_001c8948(path);
        draw_direction(curve, 0.1f);
        if (av1_fn_001c2978(PLAYER(self)->pad, 14)) av1_gp_00426170 *= 0.95f;
        if (av1_fn_001c2978(PLAYER(self)->pad, 12)) av1_gp_00426170 *= 1.05f;
        if (av1_fn_001c2978(PLAYER(self)->pad, 11)) av1_gp_00426174 = !av1_gp_00426174;
        if (av1_gp_00426170 < 0.0f) av1_gp_00426170 = 0.0f;
        if (av1_gp_00426170 > 20.0f) av1_gp_00426170 = 20.0f;
        return;
    }
    if (!self->stopped) {
        FrameEvent event;
        Matrix turned;
        av1_fn_001d0520(self, dt);
        av1_fn_001be1d8(self->player, av1_g_00426178, self->grounded, 0);
        av1_fn_001cd920(self, &turned);
        ps2_u128 position = PLAYER(self)->position;
        ps2_u128 up = vector(turned.m[1][0], turned.m[1][1], turned.m[1][2]);
        ps2_u128 right = vector(turned.m[0][0], turned.m[0][1], turned.m[0][2]);
        ps2_u128 normal = self->normal;
        if (self->turbo > 0.0f && !self->skidding && !self->turbo_on) {
            av1_fn_00271060(av1_g_00437778, 9999.0f, 2, 1.0f);
            av1_fn_00288208(av1_g_00426188, self->player, 1.0f, 1.0f, &self->turbo_sound);
            if (PLAYER(self)->glow) av1_fn_002a8b38(PLAYER(self)->glow);
            ps2_u128 forward = PLAYER(self)->velocity;
            f32 speed = as_float(length_of(forward));
            normalize(&forward);
            if (speed < 0.001f) {
                av1_fn_002a2f48(av1_g_00421158, &PLAYER(self)->position, 0, 0, 0.0f, 0, 0, 1.0f, 1.0f, 1.0f, 0, -1, 0);
            } else {
                av1_fn_002a2f48(av1_g_00421158, &PLAYER(self)->position, &forward, &speed, 0.0f, 0, 0, 1.0f, 1.0f, 1.0f, 0, -1, 0);
            }
            self->turbo_on = 1;
        }
        if ((self->turbo <= 0.0f || self->skidding) && self->turbo_on) {
            self->turbo = 0.0f;
            av1_fn_002712c0(av1_g_00437778);
            av1_fn_00288480(&self->turbo_sound);
            if (PLAYER(self)->glow) av1_fn_002a8ba0(PLAYER(self)->glow);
            self->turbo_on = 0;
        }
        if (self->turbo > 0.0f && self->combos != PS2_ADDR(av1_g_003e3fa8)) {
            av1_fn_00100bc8(&self->spin);
            av1_fn_00100bf0(&self->spin, av1_g_003e3fa8);
            self->combos = PS2_ADDR(av1_g_003e3fa8);
        }
        if (!self->grounded) {
            self->air_time += dt;
            av1_fn_001d0a00(self, body, dt);
            av1_fn_00102338(&self->spin, dt, &event, PLAYER(self)->pad);
            av1_fn_001cc600(self, &event, dt);
        } else {
            self->air_time = 0.0f;
            self->spinning = 0;
            if (!self->was_grounded) {
                f32 turn = wrapped(radians(self->spin.tilt[1])) * av1_g_0042b864;
                f32 degrees = self->spin.tilt[1];
                if (absolute(turn) > 90.0f && self->spin.mode != 2 && self->spin.mode != 3) {
                    if (degrees < 0.0f) av1_fn_00100750(&self->spin, 1, degrees + 180.0f);
                    else av1_fn_00100750(&self->spin, 1, degrees - 180.0f);
                    self->mirrored = !self->mirrored;
                }
                av1_fn_00102790(&self->spin, dt, &event, PLAYER(self)->pad, &position, &up, &right, &normal, 0);
                av1_fn_001cc600(self, &event, dt);
            }
            av1_fn_001d1308(self, body, dt);
            av1_fn_00102500(&self->spin, dt, &event, PLAYER(self)->pad, &position, &up, &right, &normal);
            av1_fn_001cc600(self, &event, dt);
        }
    }
    av1_fn_00100798(&self->spin, dt, 1);
    self->angles = vector(radians(self->spin.tilt[0]), radians(self->spin.tilt[1]), radians(self->spin.tilt[2]));
    av1_fn_001ccb70(self, &self->angles);
    av1_fn_001cd2b0(self, dt);
    bool trail = false;
    if (self->grounded && !self->skidding) trail = !self->force_skid;
    if (self->spin.mode != 0 && self->spin.followed() != 0) trail = false;
    if (trail) {
        ps2_u128 velocity = PLAYER(self)->velocity;
        if (self->had_trail && self->height < NOTHING_BELOW) {
            av1_fn_00272ce8(PLAYER(self)->trail, self->track, &velocity, 1);
        } else {
            av1_fn_00272ce8(PLAYER(self)->trail, self->track, &velocity, 0);
        }
    }
    if (self->turbo > 0.0f) self->turbo -= dt;
    if (self->turbo < 0.0f) self->turbo = 0.0f;
    self->had_trail = trail;
    self->was_grounded = self->grounded;
}
