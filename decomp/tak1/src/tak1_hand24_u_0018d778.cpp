#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { f32 x, y, z; } Vec3;

typedef struct {
    u8 pad000[0x40];
    ps2_u128 position;  /* 0x040 */
    Vec3 axes[3];       /* 0x050 */
    u8 pad074[0x30];
    s32 animator;       /* 0x0a4 */
    u8 pad0a8[0x2dc];
    f32 heading;        /* 0x384: radians */
    u8 pad388[0x410c];
    s32 held;           /* 0x4494: the object in the player's hands */
} Player;

typedef struct {
    u8 pad00[0x40];
    ps2_u128 position;  /* 0x40 */
} Object;

typedef struct {
    u8 pad000[0x108];
    u8 track[0x10];     /* 0x108 */
} Animator;

typedef struct { s32 player; } Task;

extern "C" {
extern void av1_fn_0021f800(s32 frames);    /* lets the other threads run */
extern void av1_fn_0021f948(void);          /* ends this thread */
extern void av1_fn_002a2f48(s32 name, const void *at, const void *up, s32 a3, s32 a4, s32 a5, f32 f0, f32 f1, f32 f2, f32 f3, s32 a6, s32 a7, s32 a8);
extern s32 av1_fn_002a8610(s32 name, const void *at, const void *turn, s32 a3, s32 a4, s32 a5, s32 a6, s32 a7, s32 a8);
extern void av1_fn_002aa0b8(s32 effect);
extern void av1_fn_002aa140(s32 effect, s32 a1, f32 size);
extern u32 av1_fn_002c1660(const void *track); /* the frame an animation is in */
extern void av1_fn_002d24e0(const void *from, void *to, f32 degrees, f32 distance);
extern void av1_fn_002dc8b8(void *object, f32 seconds);
extern s32 av1_fn_002dcd88(void *actor, const void *name, u8 *joint);
extern ps2_u128 av1_fn_002dd218(void *actor, s32 joint);
extern void av1_fn_0032a160(void *object, const void *scale);
extern u8 av1_g_00422f30[]; /* "handleft" */
extern u8 av1_g_00422f40[]; /* "handright" */
extern u8 av1_g_00424770[]; /* "cu_checkpoint" */
extern u8 av1_g_00424780[]; /* "tiki_pickup" */
extern f32 av1_g_0042b864;  /* degrees in a radian */
extern s32 av1_g_0042cb10;
}

static inline ps2_u128 vec3(f32 x, f32 y, f32 z) {
    ps2_u128 xz, v;
    PS2_MMI_PEXTLW_NV(xz, z, x);
    PS2_MMI_PEXTLW_NV(v, y, xz);
    return v;
}

/* A point or direction that is kept in memory. */
struct Vector {
    ps2_u128 v;

    Vector() {}
    Vector(f32 x, f32 y, f32 z) {
        ps2_u128 r;
        PS2_MMI_PEXTLW_NV(r, z, x);
        PS2_MMI_PEXTLW_NV(r, y, r);
        v = r;
    }
    void set_y(f32 y) {
        ps2_u128 r = v;
        PS2_VU0J_SETI_K(y, r, y);
        v = r;
    }
};

static inline f32 vec_x(ps2_u128 v) { f32 f; PS2_MMI_W0_F(f, v); return f; }
static inline f32 vec_y(ps2_u128 v) { f32 f; PS2_MMI_PROT3W_W1_NV(f, v); return f; }
static inline f32 vec_z(ps2_u128 v) { f32 f; PS2_MMI_PEXTUW_Z_W2_NV(f, v); return f; }
/* The x coordinate, kept in a general register. */
static inline f32 word_x(ps2_u128 v) { f32 f; PS2_MMI_W0_MOVE_NV(f, v); return f; }

static inline ps2_u128 vec_add(const ps2_u128 &a, const ps2_u128 &b) { ps2_u128 r; PS2_VU0J_V3(add, xyzw, r, a, b); return r; }
static inline ps2_u128 vec_sub(const ps2_u128 &a, const ps2_u128 &b) { ps2_u128 r; PS2_VU0J_V3(sub, xyzw, r, a, b); return r; }
static inline ps2_u128 vec_scaled(ps2_u128 v, f32 factor) {
    ps2_u128 k, r;
    PS2_VU0J_QMTC2(k, factor);
    PS2_VU0J_VBC(mul, x, xyzw, r, v, k);
    return r;
}

/* The way from one point to another. */
static inline ps2_u128 vec_from_to(ps2_u128 from, ps2_u128 to) { ps2_u128 r; PS2_VU0J_V3(sub, xyzw, r, to, from); return r; }

/* The point a part of the way from a to b. */
static inline ps2_u128 between(const ps2_u128 &a, const ps2_u128 &b, f32 part) { return vec_add(a, vec_scaled(vec_sub(b, a), part)); }

/* The height a given distance above a point. */
static inline f32 height_above(f32 distance, ps2_u128 point) {
    ps2_u128 k, height;
    PS2_VU0J_QMTC2(k, distance);
    PS2_VU0J_VBC(add, y, x, height, k, point);
    return vec_x(height);
}

/* A direction given in the frame of the axes, in world space. */
static inline ps2_u128 to_world(const Vec3 *axes, ps2_u128 v) {
    f32 x = vec_x(v);
    f32 y = vec_y(v);
    f32 z = vec_z(v);
    return vec3(x * axes[0].x + y * axes[1].x + z * axes[2].x, x * axes[0].y + y * axes[1].y + z * axes[2].y,
                x * axes[0].z + y * axes[1].z + z * axes[2].z);
}

/* A direction in world space, in the frame of the axes. */
static inline ps2_u128 to_local(const Vec3 *axes, ps2_u128 v) {
    f32 x = vec_x(v);
    f32 y = vec_y(v);
    f32 z = vec_z(v);
    return vec3(x * axes[0].x + y * axes[0].y + z * axes[0].z, x * axes[1].x + y * axes[1].y + z * axes[1].z,
                x * axes[2].x + y * axes[2].y + z * axes[2].z);
}

static inline u32 current_frame(const Player *player) { return av1_fn_002c1660(((const Animator *)PS2_PTR(player->animator))->track); }

/* Script thread: the player picks up a checkpoint idol: it sinks, follows the hands, is thrown up, drawn to the player and sinks again. */
extern "C" void func_0018D778(void) {
    u8 right, left;
    Vector zero(0.0f, 0.0f, 0.0f);
    Vector scale, position;
    Vector up(0.0f, 1.0f, 0.0f);
    Player *player = (Player *)PS2_PTR(((Task *)PS2_PTR(*(s32 *)PS2_PTR(av1_g_0042cb10)))->player);
    Object *idol;
    f32 high, start_height, duration;
    s32 effect;
    u32 frame;

    av1_fn_002dcd88(player, av1_g_00422f40, &right);
    av1_fn_002dcd88(player, av1_g_00422f30, &left);
    idol = (Object *)PS2_PTR(player->held);
    scale = Vector(0.4f, 0.4f, 0.4f);
    av1_fn_0032a160(idol, &scale);

    position.v = player->position;
    high = height_above(0.5f, position.v);
    start_height = height_above(0.35f, position.v);
    av1_fn_002d24e0(&position, &position, player->heading * av1_g_0042b864, 0.3f);
    position.set_y(start_height + 0.5f);
    effect = av1_fn_002a8610(PS2_ADDR(av1_g_00424770), &position, &zero, 0, 0, 0, 0, 0, -1);
    if (effect != 0) av1_fn_002aa140(effect, 0, 0.3f);

    for (frame = current_frame(player); frame < 54; frame = current_frame(player)) {
        position.set_y((54.0f - (f32)frame) / 54.0f * 0.5f + start_height);
        idol->position = position.v;
        av1_fn_0021f800(0);
    }
    for (; frame < 118; frame = current_frame(player)) {
        ps2_u128 from_right = av1_fn_002dd218(player, right);
        ps2_u128 from_left = av1_fn_002dd218(player, left);
        ps2_u128 offset = to_world(player->axes, vec3(0.0f, -0.15f, 0.11f));

        position.v = vec_add(vec_scaled(vec_add(from_left, from_right), 0.5f), offset);
        idol->position = position.v;
        av1_fn_0021f800(0);
    }
    start_height = vec_y(position.v);
    duration = 27.0f;
    for (; frame < 145; frame = current_frame(player)) {
        position.set_y(((f32)frame - 118.0f) / duration * 1.25f + start_height);
        idol->position = position.v;
        av1_fn_0021f800(0);
    }
    av1_fn_002a2f48(PS2_ADDR(av1_g_00424780), &position, &up, 0, 0, 0, 0.0f, 1.0f, 1.0f, 1.0f, 0, -1, 0);
    {
        u32 start = frame, end = 195;
        ps2_u128 from, target;

        from = to_local(player->axes, vec_from_to(player->position, position.v));
        target = Vector(word_x(from), vec_y(from), -0.2f).v;
        for (; frame < end; frame = current_frame(player)) {
            f32 part = (f32)(frame - start) / (f32)(end - start);

            position.v = vec_add(to_world(player->axes, between(from, target, part)), player->position);
            idol->position = position.v;
            av1_fn_0021f800(0);
        }
    }
    start_height = vec_y(position.v);
    duration = 10.0f;
    for (; frame < 205; frame = current_frame(player)) {
        position.set_y((1.0f - ((f32)frame - 195.0f) / duration) * (start_height - high) + high);
        idol->position = position.v;
        av1_fn_0021f800(0);
    }
    av1_fn_002dc8b8(idol, 0.0f);
    player->held = 0;
    av1_fn_002a2f48(PS2_ADDR(av1_g_00424780), &position, &up, 0, 0, 0, 0.0f, 1.0f, 1.0f, 1.0f, 0, -1, 0);
    if (effect != 0) av1_fn_002aa0b8(effect);
    av1_fn_0021f948();
}
