#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern void av1_fn_0021d2b8(void *a0);
extern void av1_fn_0027be48(void *a0, s32 a1);
extern void av1_fn_00282428(void *self, u32 flags);
extern void av1_fn_00380e38(void *dst, s32 val, u32 len);

typedef struct {
    s32 vec; /* u8 * */
    s32 own;
} Pair;

typedef struct {
    Pair a;
    Pair b;
} Obj;

static inline void **vec_at(u8 *vec, s32 idx) {
    if (idx < 0) {
        idx = *(s32 *)(vec + 4) - 1;
    } else if (idx >= *(s32 *)(vec + 4)) {
        return 0;
    }
    return (void **)(*(u8 **)vec + idx * 4);
}

static inline void vec_clear(u8 *vec) {
    if (*(u8 *)(vec + 0x10) != 0) {
        if (*(void **)vec != 0) {
            av1_fn_00380e38(*(void **)vec, 0, (u32)(*(s32 *)(vec + 8) * 4));
        }
    }
    *(s32 *)(vec + 4) = 0;
}

static inline void vec_delete(u8 *vec) {
    if (vec != 0) {
        if (*(void **)vec != 0) {
            av1_fn_0021d2b8(*(void **)vec);
        }
        av1_fn_0021d2b8(vec);
    }
}

void func_0020C6B8(void *a0, s32 a1) {
    Obj *obj = (Obj *)a0;
    Pair *pb = &obj->b;
    Pair *pa = &obj->a;

    if (pb->own != 0) {
        u32 n = (u32)*(s32 *)(((u8 *)PS2_PTR(pb->vec)) + 4);
        u32 i;
        for (i = 0; i < n; i++) {
            void **slot = vec_at((u8 *)PS2_PTR(pb->vec), (s32)i);
            if (*slot != 0) {
                av1_fn_00282428(*slot, 3);
            }
        }
    }
    vec_clear((u8 *)PS2_PTR(pb->vec));
    vec_delete((u8 *)PS2_PTR(pb->vec));

    if (pa->own != 0) {
        u32 n = (u32)*(s32 *)(((u8 *)PS2_PTR(pa->vec)) + 4);
        u32 i;
        for (i = 0; i < n; i++) {
            void **slot = vec_at((u8 *)PS2_PTR(pa->vec), (s32)i);
            if (*slot != 0) {
                av1_fn_0027be48(*slot, 3);
            }
        }
    }
    vec_clear((u8 *)PS2_PTR(pa->vec));
    vec_delete((u8 *)PS2_PTR(pa->vec));

    if ((a1 & 1) != 0) {
        av1_fn_0021d2b8(obj);
    }
}
