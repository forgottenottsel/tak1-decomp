#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern "C" {
extern f32 av1_g_00429b74[];
}

typedef struct { ps2_u128 row[4]; } Matrix;

typedef struct {
    s32 pad00;
    s32 view_count;
    s32 views;          /* 0x08: the view matrix of each camera, or 0 */
    f32 level_end[3];   /* 0x0c: squared distances */
    f32 always_within;  /* 0x18 */
    f32 never_beyond;   /* 0x1c */
    f32 min_facing;     /* 0x20: smallest z^2 / distance^2 */
} DetailRange;

#define VIEW(self, i) (((const s32 *)PS2_PTR((self)->views))[i])

enum { TOO_FAR = 3, VISIBLE = 4, HIDDEN = 5 };

static __inline__ ps2_u128 transform(ps2_u128 p, const Matrix *m) {
    ps2_u128 v, r;
    PS2_VU0J_QMTC2(v, p);
    PS2_VU0J_MATMUL_POINT_H(r, v, m->row[0], m->row[1], m->row[2], m->row[3]);
    return r;
}
static __inline__ f32 length_squared(ps2_u128 v) {
    ps2_u128 one, sq;
    f32 r;
    PS2_VU0J_ACC(acc);
    PS2_VU0J_V3(mul, xyzw, sq, v, v);
    PS2_VU0J_ONE(one);
    PS2_VU0J_ADDAY_T(acc, sq);
    PS2_VU0J_MADDZK_T(sq, one, acc, sq);
    PS2_VU0J_QMFC2(r, sq);
    return r;
}
static __inline__ f32 lane_z(ps2_u128 v) { f32 z; PS2_MMI_PEXTUW_Z_W2_NV(z, v); return z; }

/* The smallest squared distance from the point to a camera. */
static __inline__ f32 nearest(const DetailRange *self, ps2_u128 point) {
    f32 best = av1_g_00429b74[0];
    s32 i;
    for (i = 0; i < self->view_count; i++) {
        if (VIEW(self, i)) {
            f32 d = length_squared(transform(point, (const Matrix *)PS2_PTR(VIEW(self, i))));
            if (d < best) best = d;
        }
    }
    return best;
}
static __inline__ s32 level_for(const f32 *ends, f32 distance) {
    s32 i;
    for (i = 0; i < 3; i++) {
        if (distance < ends[i]) return i;
    }
    return TOO_FAR;
}
static __inline__ ps2_u128 squared_z(ps2_u128 v) { ps2_u128 sq; PS2_VU0J_VBC(mul, z, z, sq, v, v); return sq; }
/* In front of the camera and close enough to the middle of its view. */
static __inline__ bool in_view(const DetailRange *self, ps2_u128 p, f32 d) {
    return d < self->never_beyond && lane_z(p) > 0.0f && lane_z(squared_z(p)) / d > self->min_facing;
}
static __inline__ s32 any_view(const DetailRange *self, ps2_u128 point) {
    s32 i;
    for (i = 0; i < self->view_count; i++) {
        if (VIEW(self, i)) {
            ps2_u128 p = transform(point, (const Matrix *)PS2_PTR(VIEW(self, i)));
            f32 d = length_squared(p);
            if (d < self->always_within || in_view(self, p, d)) return VISIBLE;
        }
    }
    return HIDDEN;
}

/* With `levels` the detail level for the point's distance, otherwise whether a camera sees it. */
extern "C" s32 func_00298028(const DetailRange *self, ps2_u128 point, s32 levels) {
    if (levels) return level_for(self->level_end, nearest(self, point));
    return any_view(self, point);
}
