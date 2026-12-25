#include "ps2_types.h"

#if !defined(__GNUC__) || (__GNUC__ >= 3)
#include <math.h>
#define OPENTAK_SQRTF(x) sqrtf(x)
#else
#define OPENTAK_SQRTF(x) __builtin_sqrtf(x)
#endif

void func_00333A40(const f32 *m, f32 *q) {
    f32 tr = m[0] + m[5] + m[10];
    f32 s;
    s32 i;

    if (tr > 0.0f) {
        s = OPENTAK_SQRTF(tr + 1.0f);
        q[3] = s * 0.5f;
        s = 0.5f / s;
        {
            f32 x = m[6] - m[9];
            f32 y = m[8] - m[2];
            f32 z = m[1] - m[4];
            q[0] = x * s;
            q[1] = y * s;
            q[2] = z * s;
        }
        return;
    }

    i = 0;
    if (m[5] > m[0]) {
        i = 1;
    }
    if (m[10] > m[0] && m[10] > m[5]) {
        i = 2;
    }

    switch (i) {
    case 0:
        s = OPENTAK_SQRTF((m[0] - m[5] - m[10]) + 1.0f);
        q[0] = s * 0.5f;
        s = 0.5f / s;
        q[1] = (m[1] + m[4]) * s;
        q[2] = (m[2] + m[8]) * s;
        q[3] = (m[6] - m[9]) * s;
        break;
    case 1:
        s = OPENTAK_SQRTF((m[5] - m[10] - m[0]) + 1.0f);
        q[1] = s * 0.5f;
        s = 0.5f / s;
        q[0] = (m[4] + m[1]) * s;
        q[2] = (m[6] + m[9]) * s;
        q[3] = (m[8] - m[2]) * s;
        break;
    case 2:
        s = OPENTAK_SQRTF((m[10] - m[0] - m[5]) + 1.0f);
        q[2] = s * 0.5f;
        s = 0.5f / s;
        q[0] = (m[8] + m[2]) * s;
        q[1] = (m[9] + m[6]) * s;
        q[3] = (m[1] - m[4]) * s;
        break;
    }
}
