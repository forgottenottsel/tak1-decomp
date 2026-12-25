#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_s9w13s1_fn_001c0c98(void);
extern s32 av1_s9w13s1_fn_002effe0(u8 *a0);

typedef struct {
    u8 pad0[0x32c];
    s32 idx;
    u8 pad330[0xfc];
    s32 arr[1]; /* u8 * */
    u8 pad430[0x3a18];
    s32 obj; /* u8 * */
} av1_c0_t;

s32 av1_s9w13s1_001c0ca8(av1_c0_t *a0) {
    s32 r0;
    u8 *p1;
    u8 *vt1;
    s32 r1;
    s32 r2;
    u8 *p2;
    u8 *vt2;
    s32 r3;

    r0 = av1_s9w13s1_fn_001c0c98();
    p1 = (u8 *)PS2_PTR(a0->obj);
    vt1 = *(u8 **)(p1 + 0x384);
    r1 = ((s32 (*)(u8 *))(size_t)(*(u32 *)(vt1 + 0xc)))(p1 + *(s16 *)(vt1 + 8));
    r2 = av1_s9w13s1_fn_002effe0((u8 *)a0);
    p2 = (u8 *)PS2_PTR(a0->arr[a0->idx]);
    vt2 = *(u8 **)(p2 + 4);
    r3 = ((s32 (*)(u8 *))(size_t)(*(u32 *)(vt2 + 0x6c)))(p2 + *(s16 *)(vt2 + 0x68));
    return r0 + r1 + r2 + r3;
}
