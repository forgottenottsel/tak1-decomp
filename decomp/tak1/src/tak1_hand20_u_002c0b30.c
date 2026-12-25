#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { f32 m[16]; } Matrix;
typedef struct { u8 pad00[0xc0]; s32 parent; } Bone;

#define PARENT(bone) (((const Bone *)PS2_PTR(bone))->parent)

extern s32 av1_fn_002bfd28(s32 skeleton, s32 index);
extern s32 av1_fn_002c03d0(s32 bone);

static __inline__ void copy(Matrix *to, const Matrix *from) {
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

/* Gives the matrix of a bone's parent, or of the bone itself when it has none. */
void func_002C0B30(s32 skeleton, u8 index, Matrix *matrix) {
    s32 bone = av1_fn_002bfd28(skeleton, index);

    if (bone) {
        if (PARENT(bone)) copy(matrix, (const Matrix *)PS2_PTR(av1_fn_002c03d0(PARENT(bone))));
        else copy(matrix, (const Matrix *)PS2_PTR(av1_fn_002c03d0(bone)));
    }
}
