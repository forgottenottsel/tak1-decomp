#include "ps2_types.h"

struct s9_101168_pair {
    s32 a;
    s32 b;
};

struct s9_101168_a0 {
    u8 pad0[0x68];
    s32 f68;
    struct s9_101168_pair f6c[32];
};

struct s9_101168_a1 {
    u8 pad0[0x18];
    struct s9_101168_pair f18[8];
};

s32 av1_s9w8s3_00101168(register struct s9_101168_a0 *arg0, struct s9_101168_a1 *arg1, s32 arg2) {
    s32 i;
    s32 j;
    s32 idx;
    s32 k;
    u8 arr[16];
    u8 b30;
    u8 b31;

    (void)arg2;
    idx = -1;
    for (i = 0; i < 8; i++) {
        if (arg1->f18[i].a == 0x13) {
            break;
        }
        arr[i] = 0;
        if (arg1->f18[i].b == 0) {
            i++;
            break;
        }
    }
    for (; i < 8; i++) {
        arr[i] = 1;
    }
    i = 0;
    while (i < 8) {
        if (arg1->f18[i].b == 1 || arg1->f18[i].b == 2 || arg1->f18[i].b == 3 ||
            (arg1->f18[i].b == 0 && arg1->f18[i].a != 0x13)) {
            idx = i;
            break;
        }
        i++;
    }
    if (idx == -1) {
    }
    b30 = 0;
    for (i = arg0->f68 - 1; i >= arg0->f68 - 0x20; i--) {
        k = i;
        if (k < 0) {
            k += 0x20;
        }
        if (arg0->f6c[k].b == 0) {
            break;
        } else if (arg0->f6c[k].b == 1 || arg0->f6c[k].b == 3) {
            b31 = 0;
            for (j = 0; j < 8; j++) {
                if (arg1->f18[j].a == arg0->f6c[k].a) {
                    if (arg1->f18[j].b == 1 || arg1->f18[j].b == 2 || arg1->f18[j].b == 3 || arg1->f18[j].b == 0) {
                        arr[j] = 1;
                        b31 = 1;
                    }
                }
            }
            if (!b31) {
                break;
            }
        } else if (arg0->f6c[k].b == 4) {
            b30 = 1;
            break;
        }
    }
    if (b30) {
        while (i >= arg0->f68 - 0x20) {
            k = i;
            if (k < 0) {
                k += 0x20;
            }
            if (arg0->f6c[k].b == 4) {
                b31 = 0;
                for (j = 0; j < 8; j++) {
                    if (arg1->f18[j].a == arg0->f6c[k].a) {
                        if (arg1->f18[j].b == 4 || arg1->f18[j].b == 2) {
                            arr[j] = 1;
                            b31 = 1;
                        }
                    }
                }
                if (!b31) {
                    break;
                }
            } else {
                break;
            }
            i--;
        }
    }
    i = 0;
    while (i < 8) {
        if (!arr[i]) {
            return 0;
        }
        i++;
    }
    return 1;
}
