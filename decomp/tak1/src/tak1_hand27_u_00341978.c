#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct OPENTAK_MAY_ALIAS { f32 m[4][4]; } Matrix;

/* A virtual function, as the game's compiler stores it. */
typedef struct { s16 this_offset; s16 index; s32 function; } Method;

typedef struct {
    s32 parent;          /* 0x000: Widget */
    u8 pad004[0x11c];
    Matrix transform;    /* 0x120 */
    u8 pad160[0x40];
    s32 methods;         /* 0x1a0 */
} Widget;

enum { GET_TRANSFORM = 66 };

static __inline__ void copy_rows(Matrix *to, const Matrix *from) {
    ps2_u128 *t = (ps2_u128 *)(void *)to;
    const ps2_u128 *f = (const ps2_u128 *)(const void *)from;
    t[0] = f[0];
    t[1] = f[1];
    t[2] = f[2];
    t[3] = f[3];
}
/* a * b */
static __inline__ void multiply(Matrix *r, const Matrix *a, const Matrix *b) {
    const ps2_u128 *p = (const ps2_u128 *)(const void *)a;
    const ps2_u128 *q = (const ps2_u128 *)(const void *)b;
    ps2_u128 *out = (ps2_u128 *)(void *)r;
    ps2_u128 a0 = p[0], a1 = p[1], a2 = p[2], a3 = p[3];
    ps2_u128 b0 = q[0], b1 = q[1], b2 = q[2], b3 = q[3];
    PS2_VU0J_MATMUL_ROW_IP_V(a0, b0, b1, b2, b3);
    PS2_VU0J_MATMUL_ROW_IP_V(a1, b0, b1, b2, b3);
    PS2_VU0J_MATMUL_ROW_IP_V(a2, b0, b1, b2, b3);
    PS2_VU0J_MATMUL_ROW_IP_V(a3, b0, b1, b2, b3);
    out[0] = a0;
    out[1] = a1;
    out[2] = a2;
    out[3] = a3;
}
static __inline__ void copy_floats(Matrix *to, const Matrix *from) {
    to->m[0][0] = from->m[0][0];
    to->m[0][1] = from->m[0][1];
    to->m[0][2] = from->m[0][2];
    to->m[0][3] = from->m[0][3];
    to->m[1][0] = from->m[1][0];
    to->m[1][1] = from->m[1][1];
    to->m[1][2] = from->m[1][2];
    to->m[1][3] = from->m[1][3];
    to->m[2][0] = from->m[2][0];
    to->m[2][1] = from->m[2][1];
    to->m[2][2] = from->m[2][2];
    to->m[2][3] = from->m[2][3];
    to->m[3][0] = from->m[3][0];
    to->m[3][1] = from->m[3][1];
    to->m[3][2] = from->m[3][2];
    to->m[3][3] = from->m[3][3];
}

/* Works out where the widget is on the screen. */
void func_00341978(Widget *self) {
    Matrix result;
    Matrix product;
    const Method *method = &((const Method *)PS2_PTR(self->methods))[GET_TRANSFORM];
    PS2_CALLFN(void, (void *, Matrix *), method->function)((u8 *)self + method->this_offset, &self->transform);
    if (self->parent) {
        multiply(&product, &self->transform, &((const Widget *)PS2_PTR(self->parent))->transform);
        copy_rows(&result, &product);
        copy_floats(&self->transform, &result);
    }
}
