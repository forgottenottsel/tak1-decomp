#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { ps2_u128 row[4]; } Matrix;
typedef struct { Matrix matrix[3]; } MatrixStack;

extern s32 av1_gp_00428ae0;    /* the matrix stack in use */
extern s32 av1_gp_00428ae8[3]; /* top of each stack */
extern u8 av1_gp_00428af8[3];  /* per stack: the top matrix is known to be affine */
extern u8 av1_gp_00428afb;     /* the matrix sent to the renderer has changed */
extern u8 av1_g_00436f30[];    /* the stacks */
extern s32 av1_fn_00257d70(s32 kind);
extern void av1_fn_00377398(s32 matrix);
extern void av1_fn_00377418(s32 matrix);

static __inline__ void set_identity(Matrix *m) {
    ps2_u128 x, y, z;
    PS2_VU0J_V2_VF0(mr32, xyzw, z);
    PS2_VU0J_V2(mr32, xyzw, y, z);
    PS2_VU0J_V2(mr32, xyzw, x, y);
    PS2_VU0J_SQC2_VF0(0x30, m);
    PS2_VU0J_SQC2(z, 0x20, m);
    PS2_VU0J_SQC2(y, 0x10, m);
    PS2_VU0J_SQC2(x, 0x00, m);
}

/* Makes the top matrix of the current stack the identity, and passes it on when it is the view or the texture stack. */
void func_00394BF8(void) {
    s32 stack = av1_gp_00428ae0;
    if (av1_gp_00428af8[stack]) return;
    set_identity(&((MatrixStack *)(void *)av1_g_00436f30)[stack].matrix[av1_gp_00428ae8[stack]]);
    av1_gp_00428af8[stack] = 1;
    if (stack == 0) {
        av1_fn_00377398(av1_fn_00257d70(0));
        av1_gp_00428afb = 1;
    } else if (stack == 2) {
        av1_fn_00377418(av1_fn_00257d70(2));
    }
}
