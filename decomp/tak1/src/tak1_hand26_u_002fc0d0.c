#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

/* An entry of a C++ virtual table. */
typedef struct { s16 this_offset; s16 pad; s32 function; } Virtual;

typedef struct { u8 pad00[0x48]; Virtual farthest; u8 pad50[0x10]; Virtual shape_at; } ShapeTable;
typedef struct { u8 pad00[0xa0]; Virtual add; } QueryTable;
typedef struct { s32 table; } Object;

#define THIS(self, entry) ((u8 *)(self) + (entry).this_offset)
#define SHAPE(shape) ((const ShapeTable *)PS2_PTR((shape)->table))
#define QUERY(self) ((const QueryTable *)PS2_PTR((self)->table))

static __inline__ ps2_u128 negated(ps2_u128 v) {
    ps2_u128 r;
    PS2_VU0J_V3_VF0(sub, xyzw, r, v);
    return r;
}

static __inline__ ps2_u128 farthest_point(Object *shape, ps2_u128 way) {
    return PS2_CALLFN(ps2_u128, (void *, ps2_u128), SHAPE(shape)->farthest.function)(THIS(shape, SHAPE(shape)->farthest), way);
}

static __inline__ s32 shape_at(Object *shape, ps2_u128 position, ps2_u128 way, u32 mask) {
    return PS2_CALLFN(s32, (void *, ps2_u128, ps2_u128, u32), SHAPE(shape)->shape_at.function)(
        THIS(shape, SHAPE(shape)->shape_at), position, way, mask);
}

static __inline__ void add_point(Object *self, ps2_u128 position, ps2_u128 point, ps2_u128 direction, s32 part) {
    PS2_CALLFN(void, (void *, ps2_u128, ps2_u128, ps2_u128, s32), QUERY(self)->add.function)(
        THIS(self, QUERY(self)->add), position, point, direction, part);
}

/* Adds the point of the shape that lies farthest along a direction to the query. */
void func_002FC0D0(Object *self, Object *shape, ps2_u128 position, ps2_u128 direction) {
    ps2_u128 point = farthest_point(shape, position);
    s32 part = shape_at(shape, position, negated(direction), 0xffffffffU);

    add_point(self, position, point, direction, part);
}
