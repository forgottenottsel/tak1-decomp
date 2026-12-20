#include "ps2_types.h"

extern void av1_s9w8s3_fn_002174f0(const void *fmt, ...);
extern s32 av1_s9w8s3_fn_0021e8a8(void *a0);
extern s32 av1_s9w8s3_fn_0021e920(void *a0);
extern void *av1_s9w8s3_fn_0021d5a0(s32 a0);
extern u8 av1_s9w8s3_g_0040d968[];
extern u8 av1_s9w8s3_g_0040d9a8[];

struct s9_21eda0_node {
    struct s9_21eda0_node *next;
    u8 pad4[6];
    u16 flags;
};

struct s9_21eda0_obj {
    u8 pad0[8];
    void *f08;
    struct s9_21eda0_node *f0c;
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
        av1_s9w8s3_fn_0021e8a8(p->f0c),
        av1_s9w8s3_fn_0021e920(p->f0c),
        av1_s9w8s3_fn_0021e8a8(p->f08),
        av1_s9w8s3_fn_0021e920(p->f08)
    );
    for (cur = p->f0c; cur != NULL; cur = cur->next) {
        cur->flags |= 1;
    }
    return 1;
}
