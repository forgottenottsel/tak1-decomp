#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern void av1_s9w8s3_fn_002174f0(const void *fmt, ...);
extern s32 av1_s9w8s3_fn_0021e8a8(void *a0);
extern s32 av1_s9w8s3_fn_0021e920(void *a0);
extern void *av1_s9w8s3_fn_0021d5a0(s32 a0);
extern u8 av1_s9w8s3_g_0040d968[];
extern u8 av1_s9w8s3_g_0040d9a8[];

struct s9_21eda0_node {
    s32 next; /* struct s9_21eda0_node * */
    u8 pad4[6];
    u16 flags;
};

struct s9_21eda0_obj {
    u8 pad0[8];
    s32 f08;
    s32 f0c; /* struct s9_21eda0_node * */
    u8 pad10[0x14];
    s32 f24;
};

s32 av1_s9w8s3_0021eda0(s32 a0) {
    struct s9_21eda0_obj *p;
    struct s9_21eda0_node *cur;

    p = (struct s9_21eda0_obj *)av1_s9w8s3_fn_0021d5a0(a0);
    if (p == NULL) {
        av1_s9w8s3_fn_002174f0(av1_s9w8s3_g_0040d968, a0);
        return 0;
    }
    av1_s9w8s3_fn_002174f0(
        av1_s9w8s3_g_0040d9a8,
        p->f24,
        av1_s9w8s3_fn_0021e8a8((struct s9_21eda0_node *)PS2_PTR(p->f0c)),
        av1_s9w8s3_fn_0021e920((struct s9_21eda0_node *)PS2_PTR(p->f0c)),
        av1_s9w8s3_fn_0021e8a8(PS2_PTR(p->f08)),
        av1_s9w8s3_fn_0021e920(PS2_PTR(p->f08))
    );
    for (cur = (struct s9_21eda0_node *)PS2_PTR(p->f0c); cur != NULL; cur = (struct s9_21eda0_node *)PS2_PTR(cur->next)) {
        cur->flags |= 1;
    }
    return 1;
}
