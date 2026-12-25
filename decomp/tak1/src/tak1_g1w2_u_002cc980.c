#include "ps2_types.h"

extern u8 av1_g_00412058[];
extern void av1_fn_002cc270(void *s, void *tree, s32 max_code);
extern void av1_fn_002cbf80(void *s, void *tree);

struct CtData_2cc980 {
    u16 fc;
    u16 dl;
};

struct DeflateState_2cc980 {
    u8 pad0[0x8c];
    struct CtData_2cc980 dyn_ltree[0x23d];  /* 0x8c .. 0x980 */
    struct CtData_2cc980 dyn_dtree[0x3d];   /* 0x980 .. 0xa74 */
    struct CtData_2cc980 bl_tree[0x27];     /* 0xa74 .. 0xb10 */
    u32 pad_b10;
    s32 l_desc_max_code;                    /* 0xb14 */
    u8 pad_b18[8];
    s32 d_desc_max_code;                    /* 0xb20 */
    u32 pad_b24;
    u8 bl_desc[0xb78];                      /* 0xb28 */
    u32 opt_len;                            /* 0x16a0 */
};

s32 func_002CC980(struct DeflateState_2cc980 *s) {
    s32 max_blindex;
    av1_fn_002cc270(s, s->dyn_ltree, s->l_desc_max_code);
    av1_fn_002cc270(s, s->dyn_dtree, s->d_desc_max_code);
    av1_fn_002cbf80(s, s->bl_desc);
    for (max_blindex = 18; max_blindex >= 3; max_blindex--) {
        if (s->bl_tree[av1_g_00412058[max_blindex]].dl != 0) {
            break;
        }
    }
    s->opt_len += 3 * (max_blindex + 1) + 5 + 5 + 4;
    return max_blindex;
}
