#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { ps2_u128 row[4]; } Matrix;
typedef struct { u8 pad00[0x50]; ps2_u128 position; } Point;
typedef struct { u8 pad00[0x10]; Matrix place; } Body;
typedef struct {
    u8 pad00[0x90];
    s32 body;           /* 0x90 */
    u8 pad94[4];
    s32 columns, rows;  /* 0x98 */
} Cloth;

extern s32 av1_fn_002841a0(const void *cloth, s32 column, s32 row);

static __inline__ ps2_u128 none(void) { ps2_u128 r; PS2_MMI_ZERO_NV(r); return r; }
static __inline__ ps2_u128 transform(ps2_u128 v, const Matrix *m) {
    ps2_u128 r;
    PS2_VU0J_MATMUL_POINT(r, v, m->row[0], m->row[1], m->row[2], m->row[3]);
    return r;
}

/* Where a point of a cloth is in the world; the origin when there is no such point. */
ps2_u128 func_00263FF8(const Cloth *cloth, s32 column, s32 row) {
    if (!(column >= 0 && column < cloth->columns && row >= 0 && row < cloth->rows)) return none();
    return transform(((const Point *)PS2_PTR(av1_fn_002841a0(cloth, column, row)))->position, &((const Body *)PS2_PTR(cloth->body))->place);
}
