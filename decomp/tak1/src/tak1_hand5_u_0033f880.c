#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct B_33f880 { ps2_u128 q[22]; } B_33f880;

void func_0033F880(void *a0, void *a1) {
    if (a1 != 0) {
        *(B_33f880 *)PS2_PTR(PS2_ADDR(a0) + 0x10) = *(B_33f880 *)PS2_PTR(PS2_ADDR(a1) + 0x10);
    }
}
