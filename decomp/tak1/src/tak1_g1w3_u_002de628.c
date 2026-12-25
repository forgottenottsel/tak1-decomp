#include "ps2_types.h"

extern void av1_fn_0028e3b0(void *obj);
extern void av1_fn_002de4f8(void *a0, void *a1, s32 i);

struct Entry {
    s32 a;
    s32 b;
};

struct Obj2DE628 {
    u8 pad0[0x1A8];
    struct Entry entries[3];
    s32 vals[3];
};

void func_002DE628(void *a0, struct Obj2DE628 *a1) {
    s32 i = 0;
    do {
        if (a1->entries[i].a != 0 || a1->entries[i].b != 0) {
            av1_fn_002de4f8(a0, a1, i);
            av1_fn_0028e3b0(a1);
        }
        a1->entries[i].a = 0;
        a1->entries[i].b = 0;
        a1->vals[i] = 0;
        i++;
    } while (i < 3);
    av1_fn_002de4f8(a0, a1, 0);
}
