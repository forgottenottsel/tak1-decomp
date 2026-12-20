#include "ps2_types.h"

extern u8 *av1_s9w16s4_fn_002be098();
extern u8 av1_s9w16s4_g_004029e8[];
extern u8 av1_s9w16s4_g_004442a8[];
extern void *av1_s9w16s4_fn_0021d158(s32 a0);
extern void *av1_s9w16s4_fn_00378210(void *a0, s32 a1);
extern void av1_s9w16s4_fn_001e1bd0(u8 *a0, u32 a1);
extern void av1_s9w16s4_fn_001f4530(u8 *a0, u32 a1);
extern void av1_s9w16s4_fn_001fc6c8(u8 *self, u32 a1);
extern void av1_s9w16s4_fn_00204a18(u8 *self, u32 a1);
extern void av1_s9w16s4_fn_0021d2b8(void *a0);
extern void av1_s9w16s4_fn_0021d348(void *a0);
extern void av1_s9w16s4_fn_00288480(u8 *obj);
extern void av1_s9w16s4_fn_002c3a80(u8 *obj, void *a1, void *a2, void *a3, u8 *t0);

void av1_s9w16s4_0016e898(s32 arg0, s32 arg1) {
    s32 i;
    u8 *s3;
    void *s0;

    i = 0;
    s3 = av1_s9w16s4_fn_002be098(arg0, arg1);
    s0 = av1_s9w16s4_fn_002be098(arg0, arg1);
    for (i = 0; i < *(s32 *)(s3 + 0); i++) {
        u8 *elem = (*(u8 ***)(s3 + 4))[i];
        if (elem != NULL) {
            av1_s9w16s4_fn_002c3a80(av1_s9w16s4_g_004442a8, s0, NULL, NULL, elem);
        }
    }
}
void av1_s9w16s4_001e5b30(u8 *arg0, s32 arg1) {
    void *tmp;

    *(u8 **)(arg0 + 4) = av1_s9w16s4_g_004029e8;
    tmp = *(void **)(arg0 + 0xfc0);
    if (tmp != NULL) {
        av1_s9w16s4_fn_0021d348(tmp);
    }
    if (*(s32 *)(arg0 + 0x115c) != 0) {
        av1_s9w16s4_fn_00288480(arg0 + 0x115c);
    }
    av1_s9w16s4_fn_001f4530(arg0 + 0x870, 2);
    av1_s9w16s4_fn_00204a18(arg0 + 0x650, 2);
    av1_s9w16s4_fn_001fc6c8(arg0 + 0x510, 2);
    av1_s9w16s4_fn_001e1bd0(arg0 + 0x320, 2);
    if (arg1 & 1) {
        av1_s9w16s4_fn_0021d2b8(arg0);
    }
}
void av1_s9w16s4_00378008(void *arg0, s32 arg1, s32 arg2, s32 arg3) {
    u8 *node;
    u8 *link;
    void *prev;

    node = (u8 *)av1_s9w16s4_fn_00378210(arg0, arg2);
    if (node == NULL) {
        node = (u8 *)av1_s9w16s4_fn_0021d158(0xc);
        *(s32 *)(node + 0) = arg3;
        *(s32 *)(node + 4) = arg2;
        *(s32 *)(node + 8) = 0;
        link = (u8 *)av1_s9w16s4_fn_0021d158(8);
        prev = *(void **)((u8 *)arg0 + 4);
        *(void **)((u8 *)arg0 + 4) = link;
        *(void **)(link + 0) = prev;
        *(void **)(link + 4) = node;
    } else if (arg3 != 0) {
        *(s32 *)(node + 0) = 1;
    }
    link = (u8 *)av1_s9w16s4_fn_0021d158(8);
    prev = *(void **)(node + 8);
    *(s32 *)(link + 4) = arg1;
    *(void **)(link + 0) = prev;
    *(void **)(node + 8) = link;
}
