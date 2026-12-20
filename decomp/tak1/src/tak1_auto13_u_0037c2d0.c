#include "ps2_types.h"
#include "ps2_vu0_mmi.h"
extern void *av1_fn_0021d158(s32 size);
extern void av1_fn_0021d2b8(void *p);
extern void av1_fn_0037c388(void *self, void *node);
extern void *av1_fn_0037c4b8(void *self, void *node);
extern s32 av1_fn_0037c660(s32 key, s32 val);
static __inline__ void node_delete(u8 *n)
{
    if (n != 0) {
        av1_fn_0021d2b8(PS2_PTR(*(s32 *)(n + 8)));
        av1_fn_0021d2b8(n);
    }
}
static __inline__ u8 *node_ctor(u8 *n, s32 key, s32 val)
{
    *(s32 *)(n + 0) = key;
    *(s32 *)(n + 4) = val;
    *(s32 *)(n + 0xc) = 0;
    *(s32 *)(n + 0x10) = PS2_ADDR(n);
    *(s32 *)(n + 0x14) = 0;
    *(s32 *)(n + 8) = av1_fn_0037c660(key, val);
    return n;
}
u8 *func_0037C2D0(u8 *m, s32 key, s32 val)
{
    u8 *r;
    u8 *e;
    r = node_ctor((u8 *)av1_fn_0021d158(0x18), key, val);
    e = (u8 *)av1_fn_0037c4b8(m, r);
    if (e != 0) {
        node_delete(r);
        r = e;
    } else {
        av1_fn_0037c388(m, r);
    }
    return r;
}
