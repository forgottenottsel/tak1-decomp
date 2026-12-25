#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { f32 m[16]; } Matrix;

extern s32 av1_gp_00428ae0;
extern s32 av1_gp_00428ae8[2];
extern u8 av1_g_00436f30[];
#define STACKS ((Matrix (*)[3])av1_g_00436f30)

static __inline__ void copy(Matrix *to, const Matrix *from) {
    to->m[0] = from->m[0]; to->m[1] = from->m[1]; to->m[2] = from->m[2]; to->m[3] = from->m[3];
    to->m[4] = from->m[4]; to->m[5] = from->m[5]; to->m[6] = from->m[6]; to->m[7] = from->m[7];
    to->m[8] = from->m[8]; to->m[9] = from->m[9]; to->m[10] = from->m[10]; to->m[11] = from->m[11];
    to->m[12] = from->m[12]; to->m[13] = from->m[13]; to->m[14] = from->m[14]; to->m[15] = from->m[15];
}

/* Pushes a copy of the top matrix on the current stack. */
void func_00257C30(void) {
    s32 stack = av1_gp_00428ae0;
    s32 top = ++av1_gp_00428ae8[stack];
    copy(&STACKS[stack][top], &STACKS[stack][top - 1]);
}
