#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { f32 x, y, z, w; } Vec4;
typedef struct { Vec4 row[4]; } Matrix;
typedef struct { u8 pad0[0x10]; Matrix world; u8 pad50[0x78]; s32 filter; } Node;
typedef struct { u8 pad0[0x40]; ps2_u128 pos; } Object;
typedef struct { ps2_u128 from; f32 distance; s32 object; } Search;

extern u8 av1_g_004442a8[];
extern void av1_fn_002bdf98(void *self, s32 out, s32 object);
extern void av1_fn_002bdfe0(void *self, s32 out, f32 value);
extern void av1_fn_002c3920(void *scene, s32 kinds, void *search, s32 filter, s32 flags);

static __inline__ f32 lane_y(ps2_u128 v) { f32 y; PS2_MMI_PROT3W_W1_NV(y, v); return y; }
static __inline__ f32 lane_z(ps2_u128 v) { f32 z; PS2_MMI_PEXTUW_Z_W2_NV(z, v); return z; }
static __inline__ ps2_u128 vec_make(f32 x, f32 y, f32 z) {
    ps2_u128 v;
    PS2_MMI_PEXTLW_NV(v, z, x);
    PS2_MMI_PEXTLW_NV(v, y, v);
    return v;
}
static __inline__ f32 lane_x(ps2_u128 v) { f32 x; PS2_MMI_W0_F(x, v); return x; }
static __inline__ ps2_u128 vec_zero(void) { ps2_u128 v; PS2_MMI_ZERO_NV(v); return v; }
static __inline__ ps2_u128 matrix_position(const Matrix *m) { return vec_make(m->row[3].x, m->row[3].y, m->row[3].z); }
static __inline__ ps2_u128 found_position(const Search *search) {
    if (search->object) return ((Object *)PS2_PTR(search->object))->pos;
    return vec_zero();
}

/* Script op: returns the nearest object, its position and its distance. */
void func_0015F908(Node *self, s32 out) {
    Search search;
    ps2_u128 pos;
    search.object = 0;
    search.distance = 100000.0f;
    search.from = matrix_position(&self->world);
    av1_fn_002c3920(av1_g_004442a8, 0x10000, &search, self->filter, 0);
    pos = found_position(&search);
    av1_fn_002bdf98(self, out, search.object);
    av1_fn_002bdfe0(self, out, lane_x(pos));
    av1_fn_002bdfe0(self, out, lane_y(pos));
    av1_fn_002bdfe0(self, out, lane_z(pos));
    av1_fn_002bdfe0(self, out, search.distance);
}
