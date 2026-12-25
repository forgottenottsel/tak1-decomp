#include "ps2_types.h"

extern void func_0024b350(void *a0, void *a1);
extern void func_0024c1b0(void **p, void *a, s32 b);

static __inline__ void init_sub(void **sub, void *a, s32 b) {
    sub[0] = 0;
    sub[1] = a;
    *(s32 *)(sub + 2) = b;
}

void func_00248BD0(void *a0, void *a1, u8 *a2) {
    void **self = (void **)a0;
    s32 i;
    u8 *p;

    self[0] = a1;
    self[2] = a2 + 0x40;
    self[1] = a2;
    for (i = 0; i < *(s32 *)(a2 + 0x30); i++) {
    }
    p = (u8 *)self[2] + *(s32 *)((u8 *)self[1] + 0x30) * 0x38;
    self[3] = p;
    func_0024b350(p, a2);
    init_sub(self + 4, self[2], *(s32 *)((u8 *)self[1] + 0x30));
    func_0024c1b0(self + 7, self[2], *(s32 *)((u8 *)self[1] + 0x30));
}
