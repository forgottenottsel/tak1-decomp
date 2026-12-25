#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct {
    f32 rows[3][3];
} Rotation;

typedef struct {
    f32 columns[4][4];
} Matrix;

typedef struct {
    s32 matrix;          /* 0x00, Matrix */
    u8 pad04[0x2c];
    ps2_u128 position;   /* 0x30 */
    Rotation rotation;   /* 0x40 */
    u8 pad64[0x8c];
    u8 is_fixed;         /* 0xf0 */
} Body;

extern void av1_fn_00271cf0(void *body);
extern void av1_fn_00271d50(void *body, f32 step);

static __inline__ f32 vec_y(ps2_u128 v) { f32 f; PS2_MMI_PROT3W_W1_NV(f, v); return f; }
static __inline__ f32 vec_z(ps2_u128 v) { f32 f; PS2_MMI_PEXTUW_Z_W2_NV(f, v); return f; }

static __inline__ void matrix_set(Matrix *m, const Rotation *r, ps2_u128 position) {
    f32 z = vec_z(position);
    f32 y = vec_y(position);
    m->columns[0][0] = r->rows[0][0];
    m->columns[0][1] = r->rows[0][1];
    m->columns[0][2] = r->rows[0][2];
    m->columns[0][3] = 0.0f;
    m->columns[1][0] = r->rows[1][0];
    m->columns[1][1] = r->rows[1][1];
    m->columns[1][2] = r->rows[1][2];
    m->columns[1][3] = 0.0f;
    m->columns[2][0] = r->rows[2][0];
    m->columns[2][1] = r->rows[2][1];
    m->columns[2][2] = r->rows[2][2];
    m->columns[2][3] = 0.0f;
    PS2_MMI_SW_W0(&m->columns[3][0], position);
    m->columns[3][1] = y;
    m->columns[3][2] = z;
    m->columns[3][3] = 1.0f;
}

/* Moves a body on and writes out its matrix, unless it is held still. */
void func_00271C20(Body *body, f32 step) {
    if (!body->is_fixed) {
        av1_fn_00271cf0(body);
        av1_fn_00271d50(body, step);
        matrix_set((Matrix *)PS2_PTR(body->matrix), &body->rotation, body->position);
    }
}
