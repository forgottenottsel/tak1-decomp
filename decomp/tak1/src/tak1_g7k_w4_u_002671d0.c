#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct Arr2671D0 {
    s32 data; /* u8 ** */
    s32 count;
} Arr2671D0;

typedef void (*VFn2671D0)(u8 *, s32, s32, s32, s32, u8, u8, f32, f32);

static inline u8 **get_at_2671d0(Arr2671D0 *arr, s32 idx) {
    if (idx < 0) {
        idx = arr->count - 1;
    } else if (idx >= arr->count) {
        return 0;
    }
    return &((u8 **)PS2_PTR(arr->data))[idx];
}

void func_002671D0(void *a0, s32 a1, s32 a2, s32 a3, s32 t0, u8 t1, u8 t2, f32 f12, f32 f13) {
    Arr2671D0 *arr = *(Arr2671D0 **)((u8 *)a0 + 4);
    u32 count = (u32)arr->count;
    u32 i;
    for (i = 0; i < count; i++) {
        u8 *obj = *get_at_2671d0(*(Arr2671D0 **)((u8 *)a0 + 4), (s32)i);
        u8 *vt = *(u8 **)obj;
        s16 adj = *(s16 *)(vt + 0x20);
        VFn2671D0 fn = *(VFn2671D0 *)(vt + 0x24);
        fn(obj + adj, a1, a2, a3, t0, t1, t2, f12, f13);
    }
}
