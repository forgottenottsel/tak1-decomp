#include "ps2_types.h"

extern void *av1_fn_00377ce8(void *a0, u32 a1, s32 a2, s32 a3, s32 t0);

void func_00377B80(u8 *obj, u32 sz)
{
    u32 i;
    u32 n = *(u32 *)(obj + 0xc) / sz;
    for (i = 0; i < n; i++) {
        av1_fn_00377ce8(obj, sz, 0, 0, 0);
    }
}
void func_00377BF8(u8 *obj, u32 cnt)
{
    u32 i;
    u32 sz = *(u32 *)(obj + 0xc) / cnt;
    for (i = 0; i < cnt; i++) {
        av1_fn_00377ce8(obj, sz, 0, 0, 0);
    }
}
