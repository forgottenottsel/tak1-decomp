#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct ElemB0 {
    u8 pad[0xb0];
} ElemB0;

typedef struct Arr302548 {
    u32 f0;
    s32 count;
    u32 f8;
    s32 data; /* ElemB0 * */
} Arr302548;

typedef struct Obj302548 {
    u8 pad0[0xa4];
    s32 fa4; /* u8 * */
    u8 pad1[0x18];
    s32 fc0; /* Arr302548 * */
} Obj302548;

extern void *av1_fn_002be098(void);
extern void av1_fn_002aeb28(u8 *a0, u8 *a1);

void func_00302548(void) {
    Obj302548 *obj = (Obj302548 *)av1_fn_002be098();
    av1_fn_002aeb28((u8 *)PS2_PTR(obj->fa4), 0);
    if (obj->fc0 != 0) {
        s32 i = 0;
        if (i < ((Arr302548 *)PS2_PTR(obj->fc0))->count) {
            do {
                av1_fn_002aeb28((u8 *)&((ElemB0 *)PS2_PTR(((Arr302548 *)PS2_PTR(obj->fc0))->data))[i], 0);
                i++;
            } while (i < ((Arr302548 *)PS2_PTR(obj->fc0))->count);
        }
    }
}
