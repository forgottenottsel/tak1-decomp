#include "ps2_types.h"

extern s32 av1_fn_002a8b38(u32 id);
extern s32 av1_fn_002a8ba0(u32 id);
extern s32 av1_g_0042c820;
extern s32 av1_g_0042c824;
extern s32 av1_s9w2s2_fn_002a8b38(u32 id);
extern s32 av1_s9w2s2_fn_002a8ba0(u32 id);
extern s32 av1_s9w2s2_g_0042c820;
extern s32 av1_s9w2s2_g_0042c824;
extern void av1_fn_0010c830(s32 a0, s32 a1);
extern void av1_fn_0028e390(u16 *p0);
extern void av1_fn_0028e3a0(u16 *p0);
extern void av1_fn_0032f068(u8 * a0, u8 * a1);
extern void av1_s9w2s2_fn_0028e390(u16 *p0);
extern void av1_s9w2s2_fn_0028e3a0(u16 *p0);
extern void av1_s9w2s2_fn_0032f068(u8 *a0, s32 a1);

void av1_s9w2s2_0010c830(u8 *arg0, s32 arg1) {
    u8 *node;

    switch (*(s32 *)(arg0 + 0x18)) {
    case 2:
        {
            u8 *obj;
            u8 *vt;
            u8 *obj2;
            obj = *(u8 **)(arg0 + 0x28);
            vt = *(u8 **)(obj + 0x30);
            (*(void (**)(void *, s32))(vt + 0x64))(obj + *(s16 *)(vt + 0x60), arg1);
            obj2 = *(u8 **)(arg0 + 0x28);
            if ((*(s32 *)obj2 & av1_s9w2s2_g_0042c824) == av1_s9w2s2_g_0042c820) {
                av1_s9w2s2_fn_0032f068(obj2, arg1);
            }
        }
        break;
    case 3:
        if (arg1 != 0) {
            av1_s9w2s2_fn_0028e3a0(*(u16 **)(arg0 + 0x2c));
        } else {
            av1_s9w2s2_fn_0028e390(*(u16 **)(arg0 + 0x2c));
        }
        break;
    case 5:
        if (arg1 != 0) {
            av1_s9w2s2_fn_002a8ba0(*(u32 *)(arg0 + 0x38));
        } else {
            av1_s9w2s2_fn_002a8b38(*(u32 *)(arg0 + 0x38));
        }
        break;
    }

    node = *(u8 **)(*(u8 **)(arg0 + 8) + 0x38);
    while (node != NULL) {
        if (*(u8 **)(node + 0x14) == arg0) {
            av1_s9w2s2_0010c830(node, arg1);
        }
        node = *(u8 **)(node + 4);
    }
}
