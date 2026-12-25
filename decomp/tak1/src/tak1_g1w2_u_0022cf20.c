#include "ps2_types.h"
#include "ps2_vu0_mmi.h"
#if defined(__GNUC__) && (__GNUC__ < 3) && !defined(__clang__)
typedef s32 tak_ptr_22cf20;
#else
typedef uintptr_t tak_ptr_22cf20;
#endif
extern void *av1_fn_0022aa80(void *a0, const char *a1);
extern void *av1_fn_0021d158(s32 size);
extern void *av1_fn_0022ec28(void *p, const char *a1, s32 a2);
extern s32 av1_fn_0022a7d8(void *a0, void *item);
extern void av1_fn_0022ee80(void *item, s32 a1);
struct Arr_22cf20 { s32 data; s32 count; };
struct Obj_22cf20 { u8 pad0[0x8]; s32 arr; u32 padC; s32 empty_item; };
static inline void **arr_at(struct Arr_22cf20 *arr, s32 i) {
    if (i >= arr->count) return 0;
    return &((void **)PS2_PTR(arr->data))[i];
}
void *func_0022CF20(struct Obj_22cf20 *a0, const char *a1) {
    void *item;
    if (a1 == 0) {
        item = *arr_at((struct Arr_22cf20 *)PS2_PTR(a0->arr), (s32)(tak_ptr_22cf20)a1);
    } else if (*a1 == '\0') {
        item = PS2_PTR(a0->empty_item);
    } else {
        item = av1_fn_0022aa80(a0, a1);
    }
    if (item == 0) {
        item = av1_fn_0022ec28(av1_fn_0021d158(0x34), a1, 0);
        if (!av1_fn_0022a7d8(a0, item)) {
            if (item != 0) {
                av1_fn_0022ee80(item, 3);
            }
            return 0;
        }
    }
    return item;
}
