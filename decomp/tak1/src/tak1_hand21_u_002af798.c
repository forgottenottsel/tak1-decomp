#include "ps2_types.h"
#include "ps2_vu0_mmi.h"


typedef struct {
    f32 m[16];
} OPENTAK_MAY_ALIAS Matrix;

typedef struct {
    s32 camera;          /* 0x000 */
    s32 unknown;
    s32 view;            /* 0x008: Matrix */
    u8 pad_00c[4];
    u8 bounds[0xa0];     /* 0x010 */
    u8 frustum[0x3e0];   /* 0x0b0 */
    u8 shadow[0x3f0];    /* 0x490 */
    Matrix inverse;      /* 0x880 */
    ps2_u128 eye;        /* 0x8c0 */
    s32 world;           /* 0x8d0 */
    u8 pad_8d4[0x3e];
    u8 visible;          /* 0x912 */
} Scene;

typedef struct {
    u8 pad_00[0x34];
    s32 scene;           /* 0x34 */
    s32 marks;           /* 0x38 */
    s32 mark_count;      /* 0x3c */
} Renderer;

typedef struct {
    u8 pad_00[0xc];
    u8 has_before;       /* 0x0c */
    s32 before;          /* 0x10 */
    s32 before_arg;      /* 0x14 */
    u8 has_after;        /* 0x18 */
    s32 after;           /* 0x1c */
    s32 after_arg;       /* 0x20 */
} Hooks;

extern u8 av1_g_00440f30[];
extern u8 av1_g_004410b0[];
extern u8 av1_g_00441112[];
extern u8 av1_g_70002300[];
extern u8 av1_g_70002340[];
extern f32 av1_g_0042cdb8;
extern ps2_u128 av1_gp_0042cd50;
extern s32 av1_gp_0042cd60;
extern f32 av1_fn_0037cdc8(f32 y, f32 x);
extern void av1_fn_002af178(void);
extern void av1_fn_00332ea8(const void *matrix, void *inverse);
extern void av1_fn_002ac110(void *scene);
extern void av1_fn_00252698(void *bounds);
extern void av1_fn_00252888(void *bounds);
extern void av1_fn_0028a440(void *frustum, const void *matrix);
extern void *av1_fn_00380e38(void *to, s32 value, u32 size);
extern void av1_fn_00298d50(s32 world, void *frustum);
extern void av1_fn_00298d58(s32 world, void *frustum);
extern void av1_fn_0028aae8(void *a, void *b);
extern void av1_fn_002afba0(void *scene);
extern void av1_fn_00220980(s32 timer);
extern void av1_fn_00220ae0(s32 timer);
extern void av1_fn_00298de8(s32 world);
extern void av1_fn_00257f10(void);
extern void av1_fn_00257f38(void);
extern void av1_fn_0024ce68(void);
extern void av1_fn_003956e0(void *scene, s32 pass);
extern void av1_fn_002b1000(void *scene);
extern void av1_fn_002a37a8(void *scene);
extern void av1_fn_002b5090(void);
extern void av1_fn_002a09e0(void *scene);
extern void av1_fn_00394cb8(s32 matrix);
extern void av1_fn_00256e10(const void *matrix);
extern void av1_fn_00250ef8(void);
extern void av1_fn_00254f30(void);
extern void av1_fn_00298ea8(s32 world);

#define RENDERER ((Renderer *)(void *)av1_g_00440f30)
#define HOOKS ((Hooks *)(void *)av1_g_004410b0)
#define VIEW ((Matrix *)(void *)av1_g_70002300)     /* both are kept in the scratchpad */
#define INVERSE ((Matrix *)(void *)av1_g_70002340)

static __inline__ ps2_u128 vector_make(f32 x, f32 y, f32 z) {
    ps2_u128 v;
    PS2_MMI_PEXTLW_NV(v, z, x);
    PS2_MMI_PEXTLW_NV(v, y, v);
    return v;
}

static __inline__ f32 vector_x(ps2_u128 v) {
    f32 x;
    PS2_MMI_W0_F(x, v);
    return x;
}

static __inline__ f32 vector_z(ps2_u128 v) {
    f32 z;
    PS2_MMI_PEXTUW_Z_W2_NV(z, v);
    return z;
}

static __inline__ void matrix_copy(Matrix *to, const Matrix *from) {
    to->m[0] = from->m[0];
    to->m[1] = from->m[1];
    to->m[2] = from->m[2];
    to->m[3] = from->m[3];
    to->m[4] = from->m[4];
    to->m[5] = from->m[5];
    to->m[6] = from->m[6];
    to->m[7] = from->m[7];
    to->m[8] = from->m[8];
    to->m[9] = from->m[9];
    to->m[10] = from->m[10];
    to->m[11] = from->m[11];
    to->m[12] = from->m[12];
    to->m[13] = from->m[13];
    to->m[14] = from->m[14];
    to->m[15] = from->m[15];
}

static __inline__ ps2_u128 matrix_position(const Matrix *matrix) {
    return vector_make(matrix->m[12], matrix->m[13], matrix->m[14]);
}

/* A direction turned by a matrix. */
static __inline__ ps2_u128 matrix_turn(const Matrix *matrix, const ps2_u128 *direction) {
    const ps2_u128 *row = (const ps2_u128 *)(const void *)matrix;
    ps2_u128 turned;
    PS2_VU0J_ACC(acc);
    PS2_VU0J_ROW_MULAX_H(acc, row[0], *direction);
    PS2_VU0J_ROW_MADDAY_H(acc, row[1], *direction);
    PS2_VU0J_ROW_MADDZ_H(turned, row[2], *direction, acc);
    return turned;
}

static __inline__ const ps2_u128 *x_axis(void) {
    if (av1_gp_0042cd60 == 0) {
        av1_gp_0042cd50 = vector_make(1.0f, 0.0f, 0.0f);
        av1_gp_0042cd60 = 1;
    }
    return &av1_gp_0042cd50;
}

/* Draws a scene. The matrices are kept when it is drawn another time. */
void func_002AF798(Scene *self, s32 again) {
    ps2_u128 right;
    if (self->visible == 0 || self->world == 0) {
        return;
    }
    if (again == 0) {
        av1_fn_002af178();
        av1_fn_00332ea8(PS2_PTR(self->view), &self->inverse);
        self->eye = matrix_position(&self->inverse);
        av1_fn_002ac110(self);
    }
    RENDERER->scene = PS2_ADDR(self);
    matrix_copy(VIEW, (const Matrix *)PS2_PTR(self->view));
    matrix_copy(INVERSE, &self->inverse);
    if (HOOKS->has_before) {
        PS2_CALLFN(void, (s32), HOOKS->before)(HOOKS->before_arg);
    }
    av1_fn_00252698(self->bounds);
    av1_fn_00252888(self->bounds);
    right = matrix_turn(VIEW, x_axis());
    av1_g_0042cdb8 = av1_fn_0037cdc8(vector_z(right), vector_x(right));
    av1_fn_0028a440(self->frustum, INVERSE);
    av1_fn_0028a440(self->shadow, INVERSE);
    av1_fn_00380e38(PS2_PTR(RENDERER->marks), 0, RENDERER->mark_count * 4);
    av1_fn_00298d50(self->world, self->frustum);
    av1_fn_00298d58(self->world, self->shadow);
    av1_fn_0028aae8(self->frustum, self->shadow);
    av1_fn_002afba0(self);
    av1_fn_00220980(7);
    av1_fn_00298de8(self->world);
    av1_fn_00220ae0(7);
    av1_fn_00257f10();
    av1_fn_00257f38();
    av1_fn_0024ce68();
    av1_fn_00220980(8);
    av1_fn_003956e0(self, 0);
    av1_fn_003956e0(self, 1);
    av1_fn_003956e0(self, 2);
    av1_fn_003956e0(self, 3);
    av1_fn_00220ae0(8);
    av1_fn_00220980(9);
    av1_fn_002b1000(self);
    av1_fn_00220ae0(9);
    if (HOOKS->has_after) {
        PS2_CALLFN(void, (s32), HOOKS->after)(HOOKS->after_arg);
    }
    av1_fn_00220980(6);
    av1_fn_002a37a8(self);
    av1_fn_002b5090();
    av1_fn_00220ae0(6);
    av1_fn_002a09e0(self);
    av1_fn_0024ce68();
    av1_fn_00394cb8(1);
    av1_fn_00256e10(VIEW);
    av1_fn_00250ef8();
    av1_fn_00254f30();
    if (av1_g_00441112[0]) {
        av1_fn_00394cb8(1);
        av1_fn_00256e10(VIEW);
        av1_fn_00298ea8(self->world);
    }
    av1_fn_00298d50(self->world, 0);
    av1_fn_00298d58(self->world, 0);
}
