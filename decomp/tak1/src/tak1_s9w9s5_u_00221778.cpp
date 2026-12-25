#include "ps2_types.h"

#if defined(__mips__)
#define AV1_REG register
#else
#define AV1_REG
#endif

#ifdef __cplusplus
extern "C" {
#endif

extern s32 av1_s9w9s5_fn_00221728(void *);

void av1_s9w9s5_00221778(AV1_REG void *a0, AV1_REG void *a1) {
    struct av1_s9w9s5_00221778_list {
        void *f0;
        void *f4;
        s32 f8;
        s32 fc;
    };
    struct av1_s9w9s5_00221778_node {
        s32 pad[8];
        void *prev;
        void *next;
    };

    if (av1_s9w9s5_fn_00221728(a0) != 0) {
        ((struct av1_s9w9s5_00221778_list *)a0)->f0 =
            ((struct av1_s9w9s5_00221778_list *)a0)->f4 = a1;
        ((struct av1_s9w9s5_00221778_node *)a1)->next = NULL;
        ((struct av1_s9w9s5_00221778_node *)a1)->prev = NULL;
    } else {
        ((struct av1_s9w9s5_00221778_node *)a1)->next = NULL;
        ((struct av1_s9w9s5_00221778_node *)a1)->prev =
            ((struct av1_s9w9s5_00221778_list *)a0)->f4;
        ((struct av1_s9w9s5_00221778_node *)((struct av1_s9w9s5_00221778_list *)a0)->f4)->next = a1;
        ((struct av1_s9w9s5_00221778_list *)a0)->f4 = a1;
    }
    ((struct av1_s9w9s5_00221778_list *)a0)->fc++;
}

#ifdef __cplusplus
}
#endif
