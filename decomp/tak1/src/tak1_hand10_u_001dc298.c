#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { s16 delta; s16 pad2; s32 fn; } Slot;
typedef struct { u8 pad0[0x58]; Slot get_position; } ShapeVtbl;
typedef struct { u8 pad0[0x30]; s32 vt; } Shape;
typedef struct { s32 shape; } Marker;
extern void av1_fn_002855b0(ps2_u128 from, ps2_u128 to, s32 color);

static __inline__ ps2_u128 from_f32(f32 f) { ps2_u128 q; PS2_VU0J_QMTC2(q, f); return q; }
static __inline__ f32 word_x(ps2_u128 q) { f32 w; PS2_VU0J_QMFC2(w, q); return w; }
static __inline__ f32 word_y(ps2_u128 q) { f32 w; PS2_MMI_PROT3W_W1_NV(w, q); return w; }
static __inline__ f32 word_z(ps2_u128 q) { f32 w; PS2_MMI_PEXTUW_Z_W2_NV(w, q); return w; }
static __inline__ ps2_u128 vec_pack(f32 x, f32 y, f32 z) { ps2_u128 q; PS2_MMI_PEXTLW_NV(q, z, x); PS2_MMI_PEXTLW_NV(q, y, q); return q; }
static __inline__ f32 x_plus(ps2_u128 v, ps2_u128 d) { PS2_VU0J_VBC(add, x, x, v, v, d); return word_x(v); }
static __inline__ f32 x_minus(ps2_u128 v, ps2_u128 d) { PS2_VU0J_VBC(sub, x, x, v, v, d); return word_x(v); }
static __inline__ f32 y_plus(ps2_u128 v, ps2_u128 d) { PS2_VU0J_VBC(add, y, x, d, d, v); return word_x(d); }
static __inline__ f32 y_minus(ps2_u128 v, ps2_u128 d) { PS2_VU0J_VBC(sub, x, y, v, v, d); PS2_VU0J_VBC_VF0(add, y, x, v, v); return word_x(v); }
static __inline__ f32 z_plus(ps2_u128 v, ps2_u128 d) { PS2_VU0J_VBC(add, z, x, d, d, v); return word_x(d); }
static __inline__ f32 z_minus(ps2_u128 v, ps2_u128 d) { PS2_VU0J_VBC(sub, x, z, v, v, d); PS2_VU0J_VBC_VF0(add, z, x, v, v); return word_x(v); }

/* Draws a small three-axis cross at a shape's position. */
void func_001DC298(const Marker *self) {
    const Shape *shape = (const Shape *)PS2_PTR(self->shape);
    const ps2_u128 *position = (const ps2_u128 *)PS2_CALLFN(void *, (void *self), ((const ShapeVtbl *)PS2_PTR(shape->vt))->get_position.fn)((u8 *)PS2_PTR(self->shape) + ((const ShapeVtbl *)PS2_PTR(shape->vt))->get_position.delta);
    ps2_u128 half = from_f32(0.5f);
    av1_fn_002855b0(vec_pack(x_plus(*position, half), word_y(*position), word_z(*position)), vec_pack(x_minus(*position, half), word_y(*position), word_z(*position)), 5);
    av1_fn_002855b0(vec_pack(word_x(*position), y_plus(*position, half), word_z(*position)), vec_pack(word_x(*position), y_minus(*position, half), word_z(*position)), 5);
    av1_fn_002855b0(vec_pack(word_x(*position), word_y(*position), z_plus(*position, half)), vec_pack(word_x(*position), word_y(*position), z_minus(*position, half)), 5);
}
