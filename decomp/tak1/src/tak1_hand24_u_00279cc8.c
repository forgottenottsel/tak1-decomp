#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { ps2_u128 row[4]; } Matrix4;
typedef struct { ps2_u128 from, to; } Segment;

typedef struct {
    u8 pad_00[0x50];
    Matrix4 to_local;   /* 0x50 */
} Mesh;

/* Finds where a segment in the mesh's own space hits it. */
extern s32 av1_fn_0027a070(void *mesh, const void *segment, const void *step, void *hit);

static __inline__ ps2_u128 transform_point(const Matrix4 *m, ps2_u128 p) {
    ps2_u128 v;
    PS2_VU0J_MATMUL_POINT_H(v, p, m->row[0], m->row[1], m->row[2], m->row[3]);
    return v;
}
static __inline__ ps2_u128 vec_sub(ps2_u128 a, ps2_u128 b) { ps2_u128 v; PS2_VU0J_V3(sub, xyzw, v, a, b); return v; }

/* Finds where a segment of the world hits the mesh. */
s32 func_00279CC8(Mesh *mesh, const Segment *segment, void *hit) {
    Segment local;
    ps2_u128 step;
    local.from = transform_point(&mesh->to_local, segment->from);
    local.to = transform_point(&mesh->to_local, segment->to);
    step = vec_sub(local.to, local.from);
    return av1_fn_0027a070(mesh, &local, &step, hit);
}
