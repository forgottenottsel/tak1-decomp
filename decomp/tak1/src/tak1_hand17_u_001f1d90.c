#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { f32 x, y, z; } Vec3;
typedef struct { s32 pad00; s32 body; s32 pad08; Vec3 low; Vec3 high; f32 radius; } Box;

static __inline__ void vec3_set(Vec3 *v, f32 x, f32 y, f32 z) { v->x = x; v->y = y; v->z = z; }
static __inline__ const Vec3 *vec3_negate(Vec3 *out, const Vec3 *v) { vec3_set(out, -v->x, -v->y, -v->z); return out; }
static __inline__ const Vec3 *vec3_square(Vec3 *out, const Vec3 *v) { vec3_set(out, v->x * v->x, v->y * v->y, v->z * v->z); return out; }
static __inline__ f32 square_root(f32 f) { f32 r; PS2_FPU_SQRT_S(r, f); return r; }
static __inline__ f32 vec3_sum(const Vec3 *v) { return v->x + v->y + v->z; }
static __inline__ f32 vec3_length(const Vec3 *v) { Vec3 squares; return square_root(vec3_sum(vec3_square(&squares, v))); }

/* Constructs a body's bounding box: ten units wide around its origin. */
void func_001F1D90(Box *self, s32 body) {
    Vec3 low;
    self->body = body;
    vec3_set(&self->high, 5.0f, 5.0f, 5.0f);
    self->low = *vec3_negate(&low, &self->high);
    self->radius = vec3_length(&self->high);
}
