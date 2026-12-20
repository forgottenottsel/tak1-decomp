#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_fn_003637d8(s32);
extern s32 av1_fn_00363d58(s32);
extern s32 av1_fn_003637e0(s32);
extern s32 av1_fn_003637f0(s32);
extern s32 av1_fn_00363198(s32, s32, s32);

#define W(p, o) (*(s32 *)PS2_PTR((p) + (o)))

static __inline__ s32 vc_00363848(s32 o) {
    s32 vt = W(o, 0x14);
    return PS2_CALLFN(s32, (s32), W(vt, 0x14))(o + *(s16 *)PS2_PTR(vt + 0x10));
}

s32 func_00363848(s32 a0, s32 a1) {
    s32 cur = W(a0, 0);
    s32 n = W(a1, 4);
    s32 i;
    for (i = 0; i < n; i++) {
        s32 e = W(a1, 0) + i * 12;
        switch (av1_fn_003637d8(e)) {
        case 0:
            while (av1_fn_00363d58(cur) != 0) {
                cur = av1_fn_00363d58(cur);
            }
            break;
        case 1:
            if (vc_00363848(cur) != 1) {
                return 0;
            }
            cur = av1_fn_00363198(cur, av1_fn_003637e0(e), 0);
            if (cur == 0) {
                return 0;
            }
            break;
        case 2:
            if (vc_00363848(cur) != 1) {
                return 0;
            }
            {
                s32 a = av1_fn_003637e0(e);
                cur = av1_fn_00363198(cur, a, av1_fn_003637f0(e));
            }
            if (cur == 0) {
                return 0;
            }
            break;
        case 3:
            if (av1_fn_00363d58(cur) == 0) {
                return 0;
            }
            cur = av1_fn_00363d58(cur);
            break;
        case 4:
            break;
        }
    }
    return cur;
}
