#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern void func_0021d2b8(void *a0);
extern void func_0021d348(void *a0);
extern void func_002ded78(void *a0, s32 a1);
extern void func_002e5458(void *a0, s32 a1);

struct Arr {
    s32 data;
    s32 count;
};

struct Sub {
    u8 pad[8];
    s32 arr; /* struct Arr * */
};

struct Obj {
    u8 pad0[4];
    struct Sub sub;
    u8 pad1[4];
    u8 m14[0xc];
    u8 m20[0xc];
    u8 m2c[0xc];
    u8 m38[0xc];
    u8 m44[0xc];
    u8 m50[0xc];
    u8 m5c[0xc];
    u8 m68[0xc];
    u8 m74[0xc];
    u8 m80[4];
};

static inline void sub_destroy(struct Sub *sub) {
    if (sub->arr != 0) {
        s32 n = ((struct Arr *)PS2_PTR(sub->arr))->count;
        s32 i;
        struct Arr *arr;
        for (i = 0; i < n; i++) {
            void **ptr = (void **)((u8 *)PS2_PTR(((struct Arr *)PS2_PTR(sub->arr))->data) + (i << 2));
            if (*ptr != 0) {
                func_0021d348(*ptr);
            }
        }
        arr = (struct Arr *)PS2_PTR(sub->arr);
        if (arr != 0) {
            if (arr->data != 0) {
                func_0021d2b8((void **)PS2_PTR(arr->data));
            }
            func_0021d2b8(arr);
        }
        sub->arr = 0;
    }
}

void func_002f1628(struct Obj *o, s32 flags) {
    func_002e5458(o->m80, 2);
    func_002ded78(o->m74, 2);
    func_002ded78(o->m68, 2);
    func_002ded78(o->m5c, 2);
    func_002ded78(o->m50, 2);
    func_002ded78(o->m44, 2);
    func_002ded78(o->m38, 2);
    func_002ded78(o->m2c, 2);
    func_002ded78(o->m20, 2);
    func_002ded78(o->m14, 2);
    sub_destroy(&o->sub);
    if (flags & 1) {
        func_0021d2b8(o);
    }
}
