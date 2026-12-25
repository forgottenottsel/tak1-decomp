/* Built with -fno-regmove, judged from the code: retail copies the speed before each of its lanes is set.
 * It matches only with that flag. The nearest functions known to break under it, 0x203a00 and 0x22de50, lie outside this file. */
#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern "C" {
extern f32 av1_g_0043f9bc[]; /* seconds in this frame */
extern const f32 av1_g_0042b840; /* pi */
extern const f32 av1_g_0042b844; /* 2 pi */
extern const char av1_g_004271e0[]; /* "ThrowTrail" */
extern f32 av1_gp_004271ec; /* how far the trail's marks have moved on, in seconds */
extern s32 av1_fn_00136bf0(void); /* the level */
extern void av1_fn_0010e228(void *stick, f32 right, f32 up); /* moves the point */
extern void av1_fn_0010e8a8(void *point, const void *stick); /* where the point is, 0 to 1 */
extern void av1_fn_001380a0(s32 level);
extern void av1_fn_001ae080(s32 view);
extern f32 av1_fn_001c6590(const void *weapon); /* how fast it throws */
extern ps2_u128 av1_fn_001c6600(const void *weapon); /* added to the speed */
extern f32 av1_fn_001c67c8(const void *weapon);
extern void av1_fn_001e5fb0(s32 mover);
extern void av1_fn_001eb498(s32 mover);
extern void av1_fn_00204b08(void *self); /* starts to aim */
extern void av1_fn_002058e8(void *self); /* throws */
extern void av1_fn_00206348(void *self, s32 is_shown, const void *hit); /* the mark where it lands */
extern void av1_fn_00206618(void *self, const void *target, const void *speed, f32 time);
extern s32 av1_fn_00226b30(void *views, s32 kind);
extern s32 av1_fn_00226b80(void *views, s32 kind);
extern void av1_fn_002271f8(void *camera, f32 seconds);
extern void av1_fn_00228e80(s32 view, const void *ahead);
extern void av1_fn_00228ea8(s32 view, const void *place);
extern s32 av1_fn_002a31d0(const char *name, s32 a1, s32 a2, s32 a3, s32 a4, s32 a5, s32 a6, f32 width, f32 height);
extern s32 av1_fn_002a72d0(s32 effect, const void *place);
extern s32 av1_fn_002be8c8(s32 animator, s32 layer);
extern void av1_fn_002d13c0(void *path, ps2_u128 from, const void *speed, f32 gravity);
extern const void *av1_fn_002d1b08(const void *path, f32 time);
extern void av1_fn_002dd170(void *actor, f32 height);
void func_00205110(void *state);
}

static __inline__ ps2_u128 vector(f32 x, f32 y, f32 z) {
    ps2_u128 v;
    PS2_MMI_PEXTLW_NV(v, z, x);
    PS2_MMI_PEXTLW_NV(v, y, v);
    return v;
}
static __inline__ f32 lane_x(ps2_u128 v) { f32 f; PS2_MMI_W0_F(f, v); return f; }
static __inline__ f32 lane_y(ps2_u128 v) { f32 f; PS2_MMI_PROT3W_W1_NV(f, v); return f; }
static __inline__ f32 lane_z(ps2_u128 v) { f32 f; PS2_MMI_PEXTUW_Z_W2_NV(f, v); return f; }
static __inline__ ps2_u128 add(ps2_u128 a, ps2_u128 b) { PS2_VU0J_V3(add, xyzw, a, a, b); return a; }
static __inline__ ps2_u128 scaled(ps2_u128 v, f32 by) {
    ps2_u128 k;
    PS2_VU0J_QMTC2(k, by);
    PS2_VU0J_VBC(mul, x, xyzw, v, v, k);
    return v;
}
static __inline__ ps2_u128 raised(ps2_u128 v, f32 by) {
    ps2_u128 h;
    PS2_VU0J_QMTC2(h, by);
    PS2_VU0J_VBCK(add, y, x, h, h, v);
    PS2_VU0J_VBCK_VF0(add, x, y, v, h);
    return v;
}
static __inline__ f32 sine(f32 angle) { f32 r; PS2_VU0J_MICRO1(r, 0x88, angle); return r; }
static __inline__ f32 cosine(f32 angle) { f32 r; PS2_VU0J_MICRO1(r, 0xb0, angle); return r; }

static __inline__ ps2_u128 with_x(ps2_u128 v, f32 to) { PS2_VU0J_SETI_K(x, v, to); return v; }
static __inline__ ps2_u128 with_y(ps2_u128 v, f32 to) { PS2_VU0J_SETI_K(y, v, to); return v; }
static __inline__ ps2_u128 with_z(ps2_u128 v, f32 to) { PS2_VU0J_SETI_K(z, v, to); return v; }

class Vector {
public:
    ps2_u128 v;

    void set_x(f32 to) { v = with_x(v, to); }
    void set_y(f32 to) { v = with_y(v, to); }
    void set_z(f32 to) { v = with_z(v, to); }
};

class Matrix {
public:
    f32 side[3];
    f32 up[3];
    f32 ahead[3];

    Matrix &operator=(const Matrix &from) {
        side[0] = from.side[0];
        side[1] = from.side[1];
        side[2] = from.side[2];
        up[0] = from.up[0];
        up[1] = from.up[1];
        up[2] = from.up[2];
        ahead[0] = from.ahead[0];
        ahead[1] = from.ahead[1];
        ahead[2] = from.ahead[2];
        return *this;
    }
    ps2_u128 front() const { return vector(ahead[0], ahead[1], ahead[2]); }
    ps2_u128 rotated(ps2_u128 v) const {
        f32 x = lane_x(v);
        f32 y = lane_y(v);
        f32 z = lane_z(v);
        return vector(x * side[0] + y * up[0] + z * ahead[0], x * side[1] + y * up[1] + z * ahead[1],
                      x * side[2] + y * up[2] + z * ahead[2]);
    }
};

/* Angle wrapped to [-pi, pi]; anything absurdly large counts as 0. */
static __inline__ f32 wrap_angle(f32 a) {
    if (a > 1000.0f || a < -1000.0f) a = 0.0f;
    while (a < -av1_g_0042b840) a += av1_g_0042b844;
    while (a > av1_g_0042b840) a -= av1_g_0042b844;
    return a;
}

class Point {
public:
    f32 x, y;

    void turn_over() { y = 1.0f - y; }
    f32 height() const { return y; }
};

enum { SLINGSHOT = 4, BLOWGUN = 12, SPEAR = 23 };

typedef struct {
    u8 pad_000[0x318];
    s32 kind;           /* 0x318 */

    bool is(s32 other) const { return kind == other; }
} Load;

typedef struct {
    u8 pad_00[0x40];
    Vector place;       /* 0x40 */
    Matrix axes;        /* 0x50 */
    u8 pad_74[0x14];
    u8 is_cut;          /* 0x88 */
    f32 view;           /* 0x8c */
    f32 last_view;      /* 0x90 */
    u8 pad_94[0x0c];
    Vector last_place;  /* 0xa0 */
    Matrix last_axes;   /* 0xb0 */

    void *views() { return pad_74; }
    void cut(bool to) { is_cut = to; }
    /* Stops the camera from gliding from where it was. */
    void settle() {
        last_view = view;
        last_place = place;
        last_axes = axes;
    }
} Camera;

typedef struct {
    u8 pad_0000[0x40];
    Vector place;       /* 0x0040 */
    Matrix axes;        /* 0x0050 */
    u8 pad_0074[0x30];
    s32 animator;       /* 0x00a4 */
    u8 pad_00a8[0x3d94];
    s32 camera;         /* 0x3e3c: Camera */
    u8 pad_3e40[8];
    s32 load;           /* 0x3e48: Load */
    u8 pad_3e4c[4];
    u8 weapon[4];       /* 0x3e50 */
} Actor;

/* The path of something thrown. */
typedef struct {
    u8 is_valid;        /* 0x00 */
    u8 pad_01[0x4f];
} Path;

#define TRAIL_MARKS 20

typedef struct {
    s32 actor;          /* 0x000: Actor */
    u8 pad_004[0x98];
    s32 mover;          /* 0x09c */
    u8 pad_0a0[0x38];
    s32 stick;          /* 0x0d8 */
    u8 pad_0dc[0x24];
    s32 last_view;      /* 0x100: kind of the view before aiming */
    u8 is_restored;     /* 0x104 */
    u8 pad_105[0x1b];
    f32 yaw;            /* 0x120 */
    f32 throw_yaw;      /* 0x124 */
    f32 right;          /* 0x128 */
    f32 up;             /* 0x12c */
    Point point;        /* 0x130 */
    u8 pad_138[0x0c];
    f32 held;           /* 0x144: seconds */
    u8 pad_148[0x7c];
    u8 is_aiming;       /* 0x1c4 */
    u8 is_throwing;     /* 0x1c5 */
    u8 is_ending;       /* 0x1c6 */
    u8 pad_1c7;
    s32 trail[TRAIL_MARKS]; /* 0x1c8 */
} ThrowState;

#define ACTOR(self) ((Actor *)PS2_PTR((self)->actor))
#define CAMERA(actor) ((Camera *)PS2_PTR((actor)->camera))

/* How far the load of this kind flies. */
static __inline__ f32 load_reach(const Load *load) {
    f32 reach = 10.0f;
    f32 factor = 1.0f;
    if (load->is(BLOWGUN) || load->is(SLINGSHOT)) factor = 1.25f;
    else if (load->is(SPEAR)) factor = 1.5f;
    reach *= factor;
    return reach;
}

/* Lets the player aim a throw while the button is held: turns the actor and the camera, and shows where it would go. */
extern "C" void func_00205110(void *state) {
    ThrowState *self = (ThrowState *)state;
    f32 seconds = av1_g_0043f9bc[0];
    av1_fn_001eb498(self->mover);
    if (av1_fn_001c67c8(ACTOR(self)->weapon) != 0.0f && self->held == 0.0f) av1_fn_002058e8(self);
    self->held += seconds;
    if (!self->is_aiming) {
        if (self->held >= 0.3f) av1_fn_00204b08(self);
        if (!self->is_aiming) return;
    }
    if (self->is_throwing) {
        if (self->is_ending) {
            Camera *camera = CAMERA(ACTOR(self));
            if (self->last_view == 10) av1_fn_001ae080(av1_fn_00226b80(camera->views(), 10));
            if (av1_fn_00226b30(camera->views(), self->last_view)) camera->settle();
            camera->cut(true);
            av1_fn_002271f8(camera, 1.0f);
            av1_fn_001380a0(av1_fn_00136bf0());
            self->is_ending = 0;
            self->is_restored = 1;
        }
        if ((s16)av1_fn_002be8c8(ACTOR(self)->animator, 0) != 0x402) av1_fn_001e5fb0(self->mover);
        return;
    }
    if (self->stick == 0 || seconds == 0.0f) return;

    f32 right = seconds * self->right;
    f32 up = -seconds * self->up;
    av1_fn_0010e228(PS2_PTR(self->stick), right, up + up);
    Point moved;
    av1_fn_0010e8a8(&moved, PS2_PTR(self->stick));
    self->point = moved;
    self->point.turn_over();
    av1_fn_002dd170(ACTOR(self), self->point.height());

    Vector eye;
    eye.v = add(ACTOR(self)->place.v, ACTOR(self)->axes.rotated(vector(0.0f, 1.0f, 0.0f)));
    av1_fn_00228ea8(av1_fn_00226b80(CAMERA(ACTOR(self))->views(), 4), &eye);
    self->yaw -= right;
    self->yaw = wrap_angle(self->yaw);
    self->throw_yaw = self->yaw - av1_g_0042b840 * 0.0625f;
    self->throw_yaw = wrap_angle(self->throw_yaw);
    Vector ahead;
    ahead.v = ACTOR(self)->axes.front();
    av1_fn_00228e80(av1_fn_00226b80(CAMERA(ACTOR(self))->views(), 4), &ahead);

    f32 least = 2.0f;
    f32 most = load_reach((const Load *)PS2_PTR(ACTOR(self)->load));
    Vector speed;
    f32 flat = (most + least) * 0.5f;
    ps2_u128 from = raised(ACTOR(self)->place.v, 0.7f);
    speed.set_y((most - least) * self->point.height() + least);
    speed.set_x(flat * sine(self->throw_yaw));
    speed.set_z(flat * cosine(self->throw_yaw));
    ps2_u128 extra = av1_fn_001c6600(ACTOR(self)->weapon);
    speed.v = add(speed.v, extra);
    f32 force = av1_fn_001c6590(ACTOR(self)->weapon);
    speed.v = scaled(speed.v, force);
    av1_fn_00206618(self, 0, &speed, 1.0f);
    av1_fn_00206348(self, 1, 0);

    if (self->trail[0] == 0) {
        for (s32 i = 0; i < TRAIL_MARKS; i++) {
            self->trail[i] = av1_fn_002a31d0(av1_g_004271e0, 0, 0, 0, 0, 0, 0, 1.0f, 1.0f);
        }
    }
    av1_gp_004271ec += seconds * 0.5f;
    if (av1_gp_004271ec >= 0.125f) av1_gp_004271ec -= 0.125f;
    Path path;
    path.is_valid = 0;
    av1_fn_002d13c0(&path, from, &speed, -9.8f);
    for (s32 i = 0; i < TRAIL_MARKS && self->trail[i] != 0; i++) {
        Vector at = *(const Vector *)av1_fn_002d1b08(&path, i * 0.125f + 0.25f + av1_gp_004271ec);
        av1_fn_002a72d0(self->trail[i], &at);
    }
}
