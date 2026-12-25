#include "ps2_types.h"

extern s32 av1_fn_002a27e0(void *a0, s32 *a1, s32 *a2);
extern s32 av1_fn_002a43f8(s32 a0, s32 a1);
extern u8 av1_g_00441550[];

typedef struct {
    u8 pad[0x2c];
    s32 handles[10];
    s32 vals[10];
    s32 flags[10];
} Tbl;

#define TBL ((Tbl *)av1_g_00441550)

s32 func_002B4EA0(void *a0, s32 a1) {
    s32 x, y;
    if (av1_fn_002a27e0(a0, &x, &y)) {
        s32 handle = av1_fn_002a43f8(x, y);
        s32 i = 0;
        while (i < 10 && TBL->handles[i] != 0) {
            i++;
        }
        if (i != 10) {
            TBL->handles[i] = handle;
            TBL->vals[i] = a1;
            TBL->flags[i] = 0;
            return 1;
        }
    }
    return 0;
}
