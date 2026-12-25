#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern f32 av1_g_00423c60[]; /* largest float */
extern f32 av1_g_0042b840;   /* pi */
extern f32 av1_g_0042b844;   /* two pi */
extern f32 av1_g_0042b860;   /* one degree */
extern s32 av1_fn_002be098(void *script, s32 ctx);
extern void av1_fn_00329d08(void *body, f32 angle, f32 seconds, f32 delay);

#define S32_AT(p, o) (*(s32 *)PS2_PTR((p) + (o)))

typedef struct { f32 x, y, z; } Vec3;
typedef struct {
    u8 pad_00[0x40];
    ps2_u128 position;
    Vec3 axes[3];
    u8 pad_74[0x24c];
    ps2_u128 angles;
} Body;

static __inline__ f32 lane_x(ps2_u128 q) { f32 f; PS2_MMI_W0_F(f, q); return f; }
static __inline__ f32 lane_y(ps2_u128 q) { f32 f; PS2_MMI_PROT3W_W1_NV(f, q); return f; }
static __inline__ f32 lane_z(ps2_u128 q) { f32 f; PS2_MMI_PEXTUW_Z_W2_NV(f, q); return f; }
static __inline__ ps2_u128 vector(f32 x, f32 y, f32 z) {
    ps2_u128 t;
    PS2_MMI_PEXTLW_NV(t, z, x);
    PS2_MMI_PEXTLW_NV(t, y, t);
    return t;
}
/* v times the 3x3 matrix whose rows are m[0..2]. */
static __inline__ ps2_u128 rotate(const Vec3 *m, ps2_u128 v) {
    f32 x = lane_x(v);
    f32 y = lane_y(v);
    f32 z = lane_z(v);
    return vector(x * m[0].x + y * m[1].x + z * m[2].x, x * m[0].y + y * m[1].y + z * m[2].y,
                  x * m[0].z + y * m[1].z + z * m[2].z);
}

static __inline__ ps2_u128 add(ps2_u128 a, ps2_u128 b) {
    ps2_u128 r;
    PS2_VU0J_V3(add, xyzw, r, a, b);
    return r;
}

/* An angle plus the y angle of v. */
static __inline__ ps2_u128 plus_y(f32 angle, ps2_u128 v) {
    ps2_u128 r;
    PS2_VU0J_QMTC2(r, angle);
    PS2_VU0J_VBC(add, y, x, r, r, v);
    return r;
}

/* Difference of two angles; a wild value counts as zero. */
static __inline__ f32 angle_sub(f32 a, f32 b) {
    f32 d = a - b;
    if (1000.0f < d || d < -1000.0f) d = 0.0f;
    return d;
}

/* Wraps an angle into -pi..pi. */
static __inline__ f32 wrap(f32 x) {
    while (x < -av1_g_0042b840) x += av1_g_0042b844;
    while (av1_g_0042b840 < x) x -= av1_g_0042b844;
    return x;
}

static __inline__ f32 absolute(f32 x) { PS2_FPU_ABS_S(x, x); return x; }

/* Squared distance on the ground. */
static __inline__ f32 ground_dist2(ps2_u128 a, ps2_u128 b) {
    ps2_u128 d;
    PS2_VU0J_V3(sub, xyzw, d, a, b);
    PS2_VU0J_V3(mul, xyzw, d, d, d);
    PS2_VU0J_VBC(add, z, x, d, d, d);
    return lane_x(d);
}

typedef struct { u8 pad_00[0xc8]; s32 self; } Script;

/* Script function: when the object stands at one of the two places next to another one and faces it, snaps it there. */
void func_001642E0(Script *script, s32 ctx) {
    const Body *other = (const Body *)PS2_PTR(av1_fn_002be098(script, ctx));

    if (other) {
        ps2_u128 places[2];
        const ps2_u128 *place;
        f32 angle = av1_g_00423c60[0];
        s32 self;
        const Body *body;

        places[0] = vector(-1.0f, 0.0f, -0.45f);
        places[0] = add(rotate(other->axes, places[0]), other->position);
        places[1] = vector(-1.0f, 0.0f, 0.45f);
        places[1] = add(rotate(other->axes, places[1]), other->position);
        self = script->self;
        body = (const Body *)PS2_PTR(self);
#if !defined(__mips__)
        place = &places[0]; /* retail leaves it unset */
#endif
        if (ground_dist2(body->position, places[0]) < 0.2f * 0.2f) {
            angle = angle_sub(lane_y(other->angles), lane_y(body->angles));
            angle = wrap(angle);
            place = &places[0];
        } else if (ground_dist2(body->position, places[1]) < 0.2f * 0.2f) {
            ps2_u128 back = plus_y(av1_g_0042b840, other->angles);
            f32 yaw = lane_y(body->angles);
            angle = angle_sub(lane_x(back), yaw);
            angle = wrap(angle);
            place = &places[1];
        }
        if (absolute(angle) < av1_g_0042b860 * 30.0f) {
            s32 vtable;
            av1_fn_00329d08(PS2_PTR(self), angle, 0.25f, 0.0f);
            vtable = S32_AT(self, 0x30);
            PS2_CALLFN(void, (s32, const void *, f32), S32_AT(vtable, 0x1c4))(self + *(s16 *)PS2_PTR(vtable + 0x1c0), place, 0.25f);
        }
    }
}
