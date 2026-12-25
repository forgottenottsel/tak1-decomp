#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern void av1_fn_00331c98(void *m, ps2_u128 dir, s32 a, s32 b, s32 c);
extern void av1_fn_00333648(void *q);
extern void av1_fn_00333a40(void *m, void *q);

typedef struct {
    u8 pad00[0x20];
    f32 side;       /* 0x20 */
    u8 pad24[0xc];
    ps2_u128 dir;   /* 0x30 */
    u8 pad40[0x10];
    ps2_u128 rot;   /* 0x50: quaternion */
    u8 pad60[0x16];
    u8 no_rotation; /* 0x76 */
    u8 pad77;
    u8 mirrored;    /* 0x78: dir points backwards when side is negative */
    u8 snap;        /* 0x79 */
} Aim;

typedef struct {
    f32 m[3][3];
} Mat3;

typedef struct {
    f32 m[4][4];
} Mat4;

static __inline__ void mat4_from_mat3(Mat4 *out, const Mat3 *in) {
    f32 m00 = in->m[0][0], m01 = in->m[0][1], m02 = in->m[0][2];
    f32 m10 = in->m[1][0], m11 = in->m[1][1], m12 = in->m[1][2];
    f32 m20 = in->m[2][0], m21 = in->m[2][1], m22 = in->m[2][2];
    out->m[0][0] = m00; out->m[0][1] = m01; out->m[0][2] = m02; out->m[0][3] = 0.0f;
    out->m[1][0] = m10; out->m[1][1] = m11; out->m[1][2] = m12; out->m[1][3] = 0.0f;
    out->m[2][0] = m20; out->m[2][1] = m21; out->m[2][2] = m22; out->m[2][3] = 0.0f;
    out->m[3][0] = 0.0f; out->m[3][1] = 0.0f; out->m[3][2] = 0.0f; out->m[3][3] = 1.0f;
}

/* Sets the rotation from the aim direction: identity when rotation is off, else the normalised quaternion of dir. */
void func_00321C90(Aim *self) {
    ps2_u128 quat[2]; /* the rotation, and a copy of it */
    Mat3 basis;
    Mat4 m;

    if (self->no_rotation || self->snap) {
        av1_fn_00333648(quat);
        self->rot = quat[0];
        quat[1] = quat[0];
    } else {
        ps2_u128 dir = self->dir;
        if (self->mirrored && self->side < 0.0f) {
            ps2_u128 sign;
            PS2_VU0J_QMTC2(sign, -1.0f);
            PS2_VU0J_VBC(mul, x, xyzw, dir, dir, sign);
        }
        av1_fn_00331c98(&basis, dir, 2, 1, 1);
        mat4_from_mat3(&m, &basis);
        av1_fn_00333a40(&m, quat);
        PS2_VU0_LQC2(vf3, 0, quat);
        PS2_VU0_VBC(max, w, xyzw, vf2, vf0, vf0);
        PS2_VU0_V3(mul, xyzw, vf1, vf3, vf3);
        PS2_VU0_ABC(add, y, x, vf1, vf1);
        PS2_VU0_ABC(madd, z, x, vf2, vf1);
        PS2_VU0_VBC(madd, w, x, vf1, vf2, vf1);
        PS2_VU0_VRSQRT(vf0, w, vf1, x);
        PS2_VU0_VWAITQ();
        PS2_VU0_VQ(mul, xyzw, vf1, vf3);
        PS2_VU0_SQC2(vf1, 0x50, self);
        PS2_VU0_SQC2(vf1, 0, quat);
        PS2_VU0_SQC2(vf1, 16, quat);
    }
}
