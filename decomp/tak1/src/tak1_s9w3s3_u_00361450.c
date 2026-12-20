#include "ps2_types.h"

extern void av1_s9w3s3_fn_00362138(void);
extern void av1_s9w3s3_fn_003621d8(void);
extern void av1_s9w3s3_fn_0038d258(const char *fmt, ...);

extern u16 av1_s9w3s3_g_0042cfb0[6];
extern s32 av1_s9w3s3_g_0042cfb4[3];
extern s32 av1_s9w3s3_g_0042cfb8[3];
extern u8 av1_s9w3s3_gp_0042beb0[8];
extern u8 av1_s9w3s3_gp_0042bec0[8];
extern u8 *av1_s9w3s3_gp_0042beac;
extern u8 av1_s9w3s3_g_0041c350[];
extern u8 av1_s9w3s3_g_0041c370[];
extern u8 av1_s9w3s3_g_0041c3a0[];

s32 av1_s9w3s3_00361450(u32 arg0) {
    struct av1_node {
        s32 addr;
        u32 size;
        s32 next;
    };
    s32 i;
    s32 idx;
    u32 best_gap;
    s32 end_addr;
    s32 next_addr;
    u32 gap;
    s32 best_addr;
    struct av1_node *cur;
    struct av1_node *next;
    struct av1_node *best_node;

    best_addr = 0;
    best_node = NULL;
    av1_s9w3s3_fn_00362138();
    if (av1_s9w3s3_gp_0042beac == NULL) {
        av1_s9w3s3_fn_0038d258((const char *)av1_s9w3s3_g_0041c350);
        av1_s9w3s3_fn_0038d258((const char *)av1_s9w3s3_g_0041c370);
        av1_s9w3s3_fn_003621d8();
        return -1;
    } else if (av1_s9w3s3_g_0042cfb0[0] == av1_s9w3s3_g_0042cfb8[0]) {
        av1_s9w3s3_fn_0038d258((const char *)av1_s9w3s3_g_0041c3a0);
        av1_s9w3s3_fn_0038d258((const char *)av1_s9w3s3_gp_0042beb0);
        av1_s9w3s3_fn_003621d8();
        return -1;
    }

    arg0 += 0x3F;
    arg0 &= 0xFFFFFFC0;

    cur = (struct av1_node *)av1_s9w3s3_gp_0042beac;
    best_gap = 0;
    for (i = 0; i < (s32)av1_s9w3s3_g_0042cfb0[0] + 1; i++) {
        next = (struct av1_node *)av1_s9w3s3_gp_0042beac;
        next += cur->next;
        end_addr = cur->addr + (s32)cur->size;
        next_addr = next->addr;
        gap = (u32)(next_addr - end_addr);
        if (gap == arg0) {
            best_node = cur;
            best_addr = end_addr;
            break;
        } else if (gap > arg0 && gap > best_gap) {
            best_gap = gap;
            best_node = cur;
            best_addr = end_addr;
        }
        cur = next;
    }

    if (best_addr == 0) {
        av1_s9w3s3_fn_0038d258((const char *)av1_s9w3s3_g_0041c3a0);
        av1_s9w3s3_fn_0038d258((const char *)av1_s9w3s3_gp_0042bec0);
        av1_s9w3s3_fn_003621d8();
        return -2;
    }

    next = (struct av1_node *)av1_s9w3s3_gp_0042beac;
    next += av1_s9w3s3_g_0042cfb4[0];
    idx = av1_s9w3s3_g_0042cfb4[0];
    av1_s9w3s3_g_0042cfb4[0] = next->next;
    next->size = arg0;
    next->addr = best_addr;
    next->next = best_node->next;
    best_node->next = idx;
    av1_s9w3s3_g_0042cfb0[0] += 1;
    av1_s9w3s3_fn_003621d8();
    return best_addr;
}
