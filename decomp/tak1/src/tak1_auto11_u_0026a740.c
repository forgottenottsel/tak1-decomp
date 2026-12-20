#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern void *av1_fn_0021d208(s32 size);
extern void av1_fn_00380e38(void *dst, s32 val, u32 len);

static __inline__ void hand6_arr_init_a740(u8 *self, s32 n, s32 flag)
{
    void *p = av1_fn_0021d208(n * 8);
    *(void **)(self + 0x0) = p;
    *(s32 *)(self + 0x4) = 0;
    *(s32 *)(self + 0x8) = n;
    *(s32 *)(self + 0xc) = n;
    *(u8 *)(self + 0x10) = flag;
    *(u8 *)(self + 0x11) = 0;
    if (p != 0) {
        av1_fn_00380e38(p, 0, n * 8);
    }
}

static __inline__ void hand6_sub_init_a740(u8 *p)
{
    *(s32 *)(p + 4) = 0;
    *(s32 *)(p + 0) = 0;
    *(u8 *)(p + 8) = 0;
    *(s32 *)(p + 0xc) = 0;
}

u8 *func_0026A740(u8 *a0)
{
    hand6_arr_init_a740(a0, 4, 1);
    hand6_sub_init_a740(a0 + 0x14);
    return a0;
}
