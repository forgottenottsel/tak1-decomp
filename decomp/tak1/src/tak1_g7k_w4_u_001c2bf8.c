#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern void func_0021d098(void *a0);
extern void func_0021d2b8(void *a0);
extern void func_0021d348(void *a0);
extern s32 func_0028b240(void *a0);
extern void func_002b8610(void *a0, s32 a1);
extern void func_002c23d0(u8 *a0);
extern void func_002db418(u8 *self, s32 flags);
extern void func_002dc850(u8 *a0, void *a1);
extern void func_002de628(u8 *a0, void *a1);

typedef struct Child1c2bf8 {
    u8 pad_0[0xf0];
    s32 arr[4];
    u8 pad_100[0x74];
    s32 p174; /* u8 * */
} Child1c2bf8;

typedef struct Slot1c2bf8 {
    s32 a; /* Child1c2bf8 * */
    s32 b; /* u8 * */
    s32 c;
} Slot1c2bf8;

typedef struct Obj1c2bf8 {
    s32 base; /* u8 * */
    s32 p4;
    s32 pad_8;
    Slot1c2bf8 slots[10];
} Obj1c2bf8;

void func_001C2BF8(Obj1c2bf8 *a0, s32 a1) {
    s32 i;

    if (*(s32 *)((u8 *)a0 + 0x80) != 0) {
        if (a0->slots[0].a != 0) {
            func_002dc850((u8 *)PS2_PTR(a0->base), (Child1c2bf8 *)PS2_PTR(a0->slots[0].a));
            *(u8 **)(((u8 *)PS2_PTR(a0->base)) + 0xbc) = (u8 *)PS2_PTR(a0->slots[0].b);
        }
    }
    if (a0->p4 != 0) {
        func_0021d348(PS2_PTR(a0->p4));
    }
    for (i = 1; i < 10; i++) {
        if (a0->slots[i].b != 0) {
            func_002db418((u8 *)PS2_PTR(a0->slots[i].b), 3);
        }
        if (a0->slots[i].a != 0) {
            s32 j;
            func_002de628((u8 *)PS2_PTR(a0->base), (Child1c2bf8 *)PS2_PTR(a0->slots[i].a));
            for (j = 0; j < 4; j++) {
                if (((Child1c2bf8 *)PS2_PTR(a0->slots[i].a))->arr[j] != 0) {
                    func_002b8610((Child1c2bf8 *)PS2_PTR(a0->slots[i].a), j);
                }
            }
            func_002c23d0((u8 *)PS2_PTR(((Child1c2bf8 *)PS2_PTR(a0->slots[i].a))->p174));
            func_0028b240((Child1c2bf8 *)PS2_PTR(a0->slots[i].a));
            func_0021d098((Child1c2bf8 *)PS2_PTR(a0->slots[i].a));
        }
    }
    if (a1 & 1) {
        func_0021d2b8(a0);
    }
}
