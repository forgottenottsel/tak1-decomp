#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern "C" {
extern u8 av1_g_00440ff0[];
extern f32 av1_fn_002be900(void);
extern f32 av1_fn_002be990(void *curve, u16 time, f32 scale);
}

typedef union {
    ps2_u128 q;
    f32 f[4];
} Quat;

typedef struct {
    ps2_u128 position;   /* 0x00 */
    ps2_u128 scale;      /* 0x10 */
    Quat rotation;          /* 0x20: quaternion */
} Transform;

typedef struct {
    u8 bytes[0x10];
} Curve;

typedef struct {
    u8 pad_00[0x10];
    u16 channels;        /* 0x10 */
    u8 pad_12[0x26];
    s32 curves;          /* 0x38: Curve, one for each channel in use */
} Track;

enum {
    CHANNEL_POSITION_X = 0x001, CHANNEL_POSITION_Y = 0x002, CHANNEL_POSITION_Z = 0x004, CHANNEL_POSITION = 0x007,
    CHANNEL_SCALE_X = 0x008, CHANNEL_SCALE_Y = 0x010, CHANNEL_SCALE_Z = 0x020, CHANNEL_SCALE = 0x038,
    CHANNEL_ROTATION_X = 0x040, CHANNEL_ROTATION_Y = 0x080, CHANNEL_ROTATION_Z = 0x100, CHANNEL_ROTATION_W = 0x200
};

#define SHORT_TO(range) ((f32)(range) / 32767.0f)   /* scale of a curve whose values go up to the range */

static __inline__ void set_x(ps2_u128 *v, f32 x) { ps2_u128 r = *v; PS2_VU0J_SETI_K(x, r, x); *v = r; }
static __inline__ void set_y(ps2_u128 *v, f32 y) { ps2_u128 r = *v; PS2_VU0J_SETI_K(y, r, y); *v = r; }
static __inline__ void set_z(ps2_u128 *v, f32 z) { ps2_u128 r = *v; PS2_VU0J_SETI_K(z, r, z); *v = r; }

static __inline__ void vec_scale(ps2_u128 *v, f32 factor) {
    ps2_u128 k, r;
    PS2_VU0J_QMTC2(k, factor);
    PS2_VU0J_VBC(mul, x, xyzw, r, *v, k);
    *v = r;
}

static __inline__ void negate_x(ps2_u128 *v) {
    ps2_u128 r = *v;
    ps2_u128 k;
    ps2_u128 x;
    PS2_VU0J_QMTC2(k, -1.0f);
    PS2_VU0J_VBC(mul, x, x, x, *v, k);
    PS2_VU0J_VBCK_VF0(add, x, x, r, x);
    *v = r;
}

/* A vector as the game's classes hand it around: by value, through its copy constructor. */
struct Vector {
    ps2_u128 q;
    Vector(ps2_u128 from) { q = from; }
    Vector(const Vector &from) { q = from.q; }
};

static __inline__ Vector quat_normalized(ps2_u128 v) {
    ps2_u128 one;
    ps2_u128 squares;
    PS2_VU0J_ONE(one);
    PS2_VU0J_SQR(squares, v);
    PS2_VU0J_DOT4_TAIL(squares, one);
    PS2_VU0J_MUL_RSQRT(squares, v, squares);
    return squares;
}

/* The place of a bone at a time of an animation; channels without a curve keep their default. A mirrored bone is
 * reflected in x. Returns whether the animation moves the bone. */
extern "C" s32 func_002BEB60(Transform *out, const Track *track, u16 time, s32 mirrored) {
    u16 channels = track->channels;
    Curve *curve = (Curve *)PS2_PTR(track->curves);
    s32 moves = 0;
    *out = *(const Transform *)(const void *)av1_g_00440ff0;
    if (channels & CHANNEL_POSITION) {
        moves = 1;
        if (channels & CHANNEL_POSITION_X) {
            set_x(&out->position, av1_fn_002be990(curve++, time, SHORT_TO(256)));
        }
        if (channels & CHANNEL_POSITION_Y) {
            set_y(&out->position, av1_fn_002be990(curve++, time, SHORT_TO(256)));
        }
        if (channels & CHANNEL_POSITION_Z) {
            set_z(&out->position, av1_fn_002be990(curve++, time, SHORT_TO(256)));
        }
        vec_scale(&out->position, av1_fn_002be900());
    }
    if (channels & CHANNEL_SCALE) {
        if (channels & CHANNEL_SCALE_X) {
            set_x(&out->scale, av1_fn_002be990(curve++, time, SHORT_TO(128)));
        }
        if (channels & CHANNEL_SCALE_Y) {
            set_y(&out->scale, av1_fn_002be990(curve++, time, SHORT_TO(128)));
        }
        if (channels & CHANNEL_SCALE_Z) {
            set_z(&out->scale, av1_fn_002be990(curve++, time, SHORT_TO(128)));
        }
    }
    if (channels & CHANNEL_ROTATION_X) {
        out->rotation.f[0] = av1_fn_002be990(curve++, time, SHORT_TO(2));
    }
    if (channels & CHANNEL_ROTATION_Y) {
        out->rotation.f[1] = av1_fn_002be990(curve++, time, SHORT_TO(2));
    }
    if (channels & CHANNEL_ROTATION_Z) {
        out->rotation.f[2] = av1_fn_002be990(curve++, time, SHORT_TO(2));
    }
    if (channels & CHANNEL_ROTATION_W) {
        out->rotation.f[3] = av1_fn_002be990(curve++, time, SHORT_TO(2));
    }
    if (mirrored) {
        out->rotation.f[0] = -out->rotation.f[0];
        out->rotation.f[3] = -out->rotation.f[3];
        negate_x(&out->position);
    }
    out->rotation.q = quat_normalized(out->rotation.q).q;
    return moves;
}
